"""Joue un scénario du harnais sur un exécutable MSVC 4.2 (original ou EXE du decomp), sans le modifier.

Le jeu tourne sous un petit débogueur qui pose quatre points d'arrêt, les mêmes que les crochets
du harnais intégré à la recomp (ft_harness.c) :
- ReadApplicationClockMilliseconds : remplacée, rend tick × 28 ms (horloge déterministe) ;
- IDirectInputDevice::GetDeviceData (dans dinput.dll) : remplacée, livre les touches du scénario ;
- UploadRgbPaletteToDirectDraw : observée, garde la palette courante ;
- CopyDirectDrawSurfacePixels : observée, chaque copie de l'image vers l'écran donne une ligne
  de trace (somme de contrôle de l'image et de la palette, temps de course, position des voitures).

Adresses : celles de l'original par défaut, ou celles d'un fichier .map (EXE du decomp).

usage : python oracle_driver.py <exe> --scenario <fichier> --output <dossier> [--map <fichier.map>]
                                [--game <dossier>]
Le jeu est lancé depuis le dossier --game (par défaut celui de l'exécutable), avec la
compatibilité DWM8And16BitMitigation.
"""
from __future__ import annotations

import argparse
import ctypes
import ctypes.wintypes as wt
import os
import pathlib
import re
import struct
import sys
import time

sys.path.insert(0, str(pathlib.Path(__file__).parent))
import harness_script as hs  # noqa: E402

kernel32 = ctypes.WinDLL("kernel32", use_last_error=True)
kernel32.ReadProcessMemory.argtypes = [wt.HANDLE, ctypes.c_void_p, ctypes.c_void_p, ctypes.c_size_t,
                                       ctypes.c_void_p]
kernel32.WriteProcessMemory.argtypes = [wt.HANDLE, ctypes.c_void_p, ctypes.c_void_p, ctypes.c_size_t,
                                        ctypes.c_void_p]
kernel32.VirtualProtectEx.argtypes = [wt.HANDLE, ctypes.c_void_p, ctypes.c_size_t, wt.DWORD,
                                      ctypes.POINTER(wt.DWORD)]
kernel32.FlushInstructionCache.argtypes = [wt.HANDLE, ctypes.c_void_p, ctypes.c_size_t]
kernel32.Wow64GetThreadContext.argtypes = [wt.HANDLE, ctypes.c_void_p]
kernel32.Wow64SetThreadContext.argtypes = [wt.HANDLE, ctypes.c_void_p]
kernel32.ContinueDebugEvent.argtypes = [wt.DWORD, wt.DWORD, wt.DWORD]
kernel32.TerminateProcess.argtypes = [wt.HANDLE, wt.UINT]
kernel32.OpenThread.restype = wt.HANDLE

# Adresses de l'original FUN_WIN.EXE (marqueurs FUNCTION / GLOBAL du decomp).
ORIGINAL_SYMBOLS = {
    "ReadApplicationClockMilliseconds": 0x004123A0,
    "CopyDirectDrawSurfacePixels": 0x0045C300,
    "UploadRgbPaletteToDirectDraw": 0x0045C800,
    "g_FtKeyboardDirectInputDevice": 0x0050E26C,
    "g_FtCarStateBase": 0x00563DC0,
    "g_FtActiveCarCount": 0x005A20C0,
    "g_FtRaceElapsedSeconds": 0x00553090,
}
CAR_RECORD_SIZE = 0x484C        # enregistrement d'une voiture ; x, y, z en double à +0, +8, +16
CAR_COUNT_MAX = 8
GET_DEVICE_DATA_SLOT = 0x28     # IDirectInputDevice::GetDeviceData dans la table virtuelle

DEBUG_ONLY_THIS_PROCESS = 0x2
EXCEPTION_DEBUG_EVENT, CREATE_THREAD_DEBUG_EVENT, CREATE_PROCESS_DEBUG_EVENT = 1, 2, 3
EXIT_PROCESS_DEBUG_EVENT = 5
DBG_CONTINUE, DBG_EXCEPTION_NOT_HANDLED = 0x00010002, 0x80010001
SINGLE_STEP_CODES = (0x80000004, 0x4000001E)
BREAKPOINT_CODES = (0x80000003, 0x4000001F)
CONTEXT_FULL = 0x00010007
TRAP_FLAG = 0x100
PAGE_EXECUTE_READWRITE = 0x40


class FLOATING_SAVE_AREA(ctypes.Structure):
    _fields_ = [("ControlWord", wt.DWORD), ("StatusWord", wt.DWORD), ("TagWord", wt.DWORD),
                ("ErrorOffset", wt.DWORD), ("ErrorSelector", wt.DWORD), ("DataOffset", wt.DWORD),
                ("DataSelector", wt.DWORD), ("RegisterArea", ctypes.c_byte * 80),
                ("Cr0NpxState", wt.DWORD)]


class WOW64_CONTEXT(ctypes.Structure):
    _fields_ = [("ContextFlags", wt.DWORD), ("Dr0", wt.DWORD), ("Dr1", wt.DWORD), ("Dr2", wt.DWORD),
                ("Dr3", wt.DWORD), ("Dr6", wt.DWORD), ("Dr7", wt.DWORD),
                ("FloatSave", FLOATING_SAVE_AREA), ("SegGs", wt.DWORD), ("SegFs", wt.DWORD),
                ("SegEs", wt.DWORD), ("SegDs", wt.DWORD), ("Edi", wt.DWORD), ("Esi", wt.DWORD),
                ("Ebx", wt.DWORD), ("Edx", wt.DWORD), ("Ecx", wt.DWORD), ("Eax", wt.DWORD),
                ("Ebp", wt.DWORD), ("Eip", wt.DWORD), ("SegCs", wt.DWORD), ("EFlags", wt.DWORD),
                ("Esp", wt.DWORD), ("SegSs", wt.DWORD), ("ExtendedRegisters", ctypes.c_byte * 512)]


class EXCEPTION_RECORD(ctypes.Structure):
    _fields_ = [("ExceptionCode", wt.DWORD), ("ExceptionFlags", wt.DWORD),
                ("ExceptionRecord", ctypes.c_void_p), ("ExceptionAddress", ctypes.c_void_p),
                ("NumberParameters", wt.DWORD), ("ExceptionInformation", ctypes.c_size_t * 15)]


class EXCEPTION_DEBUG_INFO(ctypes.Structure):
    _fields_ = [("ExceptionRecord", EXCEPTION_RECORD), ("dwFirstChance", wt.DWORD)]


class CREATE_PROCESS_DEBUG_INFO(ctypes.Structure):
    _fields_ = [("hFile", wt.HANDLE), ("hProcess", wt.HANDLE), ("hThread", wt.HANDLE),
                ("lpBaseOfImage", ctypes.c_void_p), ("dwDebugInfoFileOffset", wt.DWORD),
                ("nDebugInfoSize", wt.DWORD), ("lpThreadLocalBase", ctypes.c_void_p),
                ("lpStartAddress", ctypes.c_void_p), ("lpImageName", ctypes.c_void_p),
                ("fUnicode", wt.WORD)]


class CREATE_THREAD_DEBUG_INFO(ctypes.Structure):
    _fields_ = [("hThread", wt.HANDLE), ("lpThreadLocalBase", ctypes.c_void_p),
                ("lpStartAddress", ctypes.c_void_p)]


class DEBUG_EVENT_UNION(ctypes.Union):
    _fields_ = [("Exception", EXCEPTION_DEBUG_INFO), ("CreateThread", CREATE_THREAD_DEBUG_INFO),
                ("CreateProcessInfo", CREATE_PROCESS_DEBUG_INFO), ("raw", ctypes.c_byte * 256)]


class DEBUG_EVENT(ctypes.Structure):
    _fields_ = [("dwDebugEventCode", wt.DWORD), ("dwProcessId", wt.DWORD),
                ("dwThreadId", wt.DWORD), ("u", DEBUG_EVENT_UNION)]


class STARTUPINFO(ctypes.Structure):
    _fields_ = [("cb", wt.DWORD), ("lpReserved", wt.LPWSTR), ("lpDesktop", wt.LPWSTR),
                ("lpTitle", wt.LPWSTR), ("dwX", wt.DWORD), ("dwY", wt.DWORD),
                ("dwXSize", wt.DWORD), ("dwYSize", wt.DWORD), ("dwXCountChars", wt.DWORD),
                ("dwYCountChars", wt.DWORD), ("dwFillAttribute", wt.DWORD), ("dwFlags", wt.DWORD),
                ("wShowWindow", wt.WORD), ("cbReserved2", wt.WORD), ("lpReserved2", ctypes.c_void_p),
                ("hStdInput", wt.HANDLE), ("hStdOutput", wt.HANDLE), ("hStdError", wt.HANDLE)]


class PROCESS_INFORMATION(ctypes.Structure):
    _fields_ = [("hProcess", wt.HANDLE), ("hThread", wt.HANDLE), ("dwProcessId", wt.DWORD),
                ("dwThreadId", wt.DWORD)]


def load_map_symbols(path: pathlib.Path) -> dict[str, int]:
    """Adresses des symboles d'un fichier .map du linker MSVC (noms C décorés d'un _)."""
    symbols = {}
    for line in path.open(encoding="latin-1"):
        match = re.match(r"\s*[0-9a-f]{4}:[0-9a-f]+\s+_(\w+)\s+([0-9a-f]{8})\s", line, re.I)
        if match and match.group(1) in ORIGINAL_SYMBOLS:
            symbols[match.group(1)] = int(match.group(2), 16)
    missing = set(ORIGINAL_SYMBOLS) - set(symbols)
    if missing:
        raise SystemExit(f"{path} : symboles absents : {', '.join(sorted(missing))}")
    return symbols


class OracleRun:
    """Une exécution du jeu sous débogueur, pilotée par un scénario."""

    def __init__(self, exe: pathlib.Path, game: pathlib.Path, scenario: hs.Scenario,
                 output: pathlib.Path, symbols: dict[str, int]):
        self.exe, self.game, self.scenario = exe, game, scenario
        self.output, self.symbols = output, symbols
        self.process = None
        self.threads: dict[int, int] = {}
        self.original_bytes: dict[int, int] = {}
        self.pending_rearm: dict[int, int] = {}   # thread → point d'arrêt à remettre
        self.tick = -1
        self.frame = 0
        self.next_key = 0
        self.sequence = 0
        self.palette = bytes(768)
        self.image_ticks = list(scenario.image_ticks)
        self.get_device_data = None
        self.trace = []
        self.is_finished = False

    # Mémoire du jeu.
    def read(self, address: int, size: int) -> bytes:
        buffer = ctypes.create_string_buffer(size)
        if not kernel32.ReadProcessMemory(self.process, address, buffer, size, None):
            raise OSError(f"lecture impossible à {address:#010x} ({size} octets)")
        return buffer.raw

    def read_dword(self, address: int) -> int:
        return struct.unpack("<I", self.read(address, 4))[0]

    def write(self, address: int, data: bytes) -> None:
        old = wt.DWORD()
        kernel32.VirtualProtectEx(self.process, address, len(data), PAGE_EXECUTE_READWRITE,
                                  ctypes.byref(old))
        kernel32.WriteProcessMemory(self.process, address, data, len(data), None)
        kernel32.VirtualProtectEx(self.process, address, len(data), old.value, ctypes.byref(old))
        kernel32.FlushInstructionCache(self.process, address, len(data))

    def set_breakpoint(self, address: int) -> None:
        if address not in self.original_bytes:
            self.original_bytes[address] = self.read(address, 1)[0]
        self.write(address, b"\xCC")

    # Crochets.
    def hook_clock(self, context: WOW64_CONTEXT) -> None:
        """Remplace ReadApplicationClockMilliseconds (cdecl, sans argument)."""
        self.tick += 1
        if self.tick >= self.scenario.end_tick:
            self.is_finished = True
        if self.get_device_data is None:
            device = self.read_dword(self.symbols["g_FtKeyboardDirectInputDevice"])
            if device:
                table = self.read_dword(device)
                self.get_device_data = self.read_dword(table + GET_DEVICE_DATA_SLOT)
                self.set_breakpoint(self.get_device_data)
        self.return_from_call(context, self.tick * hs.TICK_MILLISECONDS, 0)

    def hook_get_device_data(self, context: WOW64_CONTEXT) -> None:
        """Remplace GetDeviceData(this, taille, données, *nombre, options), stdcall."""
        _, record_size, records, count_address, _ = struct.unpack(
            "<5I", self.read(context.Esp + 4, 20))
        capacity = self.read_dword(count_address)
        delivered = 0
        while (delivered < capacity and self.next_key < len(self.scenario.key_events)
               and self.scenario.key_events[self.next_key].tick <= self.tick):
            event = self.scenario.key_events[self.next_key]
            self.sequence += 1
            record = struct.pack("<4I", event.code, 0x80 if event.is_pressed else 0,
                                 self.tick * hs.TICK_MILLISECONDS, self.sequence)
            self.write(records + delivered * record_size, record.ljust(record_size, b"\0"))
            delivered += 1
            self.next_key += 1
        self.write(count_address, struct.pack("<I", delivered))
        self.return_from_call(context, 0, 20)

    def hook_palette(self, context: WOW64_CONTEXT) -> None:
        source = self.read_dword(context.Esp + 4)
        self.palette = self.read(source, 768)

    def hook_frame_copy(self, context: WOW64_CONTEXT) -> None:
        source, pitch, source_x, source_y, width, height = struct.unpack(
            "<6i", self.read(context.Esp + 4, 24))
        origin = source + source_y * pitch + source_x
        pixels = b"".join(self.read(origin + y * pitch, width) for y in range(height))
        race_seconds = self.read(self.symbols["g_FtRaceElapsedSeconds"], 8)
        cars = []
        base = self.read_dword(self.symbols["g_FtCarStateBase"])
        count = struct.unpack("<i", self.read(self.symbols["g_FtActiveCarCount"], 4))[0]
        if base and 0 < count <= CAR_COUNT_MAX:
            cars = [self.read(base + index * CAR_RECORD_SIZE, 24) for index in range(count)]
        self.trace.append(hs.format_frame_line(self.frame, self.tick, pixels, self.palette,
                                               width, height, race_seconds, cars))
        if self.image_ticks and self.tick >= self.image_ticks[0]:
            self.image_ticks.pop(0)
            hs.write_bmp(self.output / f"frame_{self.frame:06d}.bmp", pixels, self.palette,
                         width, height)
        self.frame += 1

    def return_from_call(self, context: WOW64_CONTEXT, value: int, argument_bytes: int) -> None:
        context.Eip = self.read_dword(context.Esp)
        context.Esp += 4 + argument_bytes
        context.Eax = value & 0xFFFFFFFF

    # Boucle du débogueur.
    def run(self) -> int:
        # Sans _NO_DEBUG_HEAP, un processus lancé sous débogueur a un tas de débogage qui remplit
        # la mémoire non initialisée (motif BAADF00D) : le jeu ne serait plus dans son état normal.
        environment = dict(os.environ, __COMPAT_LAYER="DWM8And16BitMitigation", _NO_DEBUG_HEAP="1")
        block = ctypes.create_unicode_buffer(
            "".join(f"{key}={value}\0" for key, value in environment.items()) + "\0")
        startup = STARTUPINFO()
        startup.cb = ctypes.sizeof(startup)
        info = PROCESS_INFORMATION()
        if not kernel32.CreateProcessW(str(self.exe), None, None, None, False,
                                       DEBUG_ONLY_THIS_PROCESS | 0x400, block,
                                       str(self.game), ctypes.byref(startup),
                                       ctypes.byref(info)):
            raise SystemExit(f"CreateProcess a échoué ({ctypes.get_last_error()})")
        self.process = info.hProcess
        replaced = {self.symbols["ReadApplicationClockMilliseconds"]: self.hook_clock}
        observed = {self.symbols["UploadRgbPaletteToDirectDraw"]: self.hook_palette,
                    self.symbols["CopyDirectDrawSurfacePixels"]: self.hook_frame_copy}
        event = DEBUG_EVENT()
        exit_code = None
        while not self.is_finished:
            if not kernel32.WaitForDebugEvent(ctypes.byref(event), 1000):
                continue
            status = DBG_CONTINUE
            code = event.dwDebugEventCode
            if code == CREATE_PROCESS_DEBUG_EVENT:
                self.threads[event.dwThreadId] = event.u.CreateProcessInfo.hThread
                for address in list(replaced) + list(observed):
                    self.set_breakpoint(address)
            elif code == CREATE_THREAD_DEBUG_EVENT:
                self.threads[event.dwThreadId] = event.u.CreateThread.hThread
            elif code == EXIT_PROCESS_DEBUG_EVENT:
                exit_code = "le jeu s'est arrêté avant la fin du scénario"
                break
            elif code == EXCEPTION_DEBUG_EVENT:
                status = self.on_exception(event, replaced, observed)
            kernel32.ContinueDebugEvent(event.dwProcessId, event.dwThreadId, status)
        kernel32.TerminateProcess(self.process, 0)
        self.output.mkdir(parents=True, exist_ok=True)
        (self.output / "trace.txt").write_text(
            hs.TRACE_HEADER + "\n" + "".join(line + "\n" for line in self.trace), encoding="ascii")
        print(f"{self.frame} images, {self.tick} ticks" + (f" ; {exit_code}" if exit_code else ""))
        return 1 if exit_code else 0

    def thread_context(self, thread_id: int) -> tuple[int, WOW64_CONTEXT]:
        thread = self.threads.get(thread_id) or kernel32.OpenThread(0x001F03FF, False, thread_id)
        context = WOW64_CONTEXT()
        context.ContextFlags = CONTEXT_FULL
        kernel32.Wow64GetThreadContext(thread, ctypes.byref(context))
        return thread, context

    def on_exception(self, event: DEBUG_EVENT, replaced: dict, observed: dict) -> int:
        record = event.u.Exception.ExceptionRecord
        address = record.ExceptionAddress or 0
        if record.ExceptionCode in BREAKPOINT_CODES and address in self.original_bytes:
            thread, context = self.thread_context(event.dwThreadId)
            if address in replaced:
                replaced[address](context)
            elif address == self.get_device_data:
                self.hook_get_device_data(context)
            else:
                observed[address](context)
                # Exécuter l'instruction d'origine pas à pas, puis remettre le point d'arrêt.
                self.write(address, bytes((self.original_bytes[address],)))
                context.Eip = address
                context.EFlags |= TRAP_FLAG
                self.pending_rearm[event.dwThreadId] = address
            kernel32.Wow64SetThreadContext(thread, ctypes.byref(context))
            return DBG_CONTINUE
        if record.ExceptionCode in SINGLE_STEP_CODES and event.dwThreadId in self.pending_rearm:
            self.set_breakpoint(self.pending_rearm.pop(event.dwThreadId))
            return DBG_CONTINUE
        if record.ExceptionCode in BREAKPOINT_CODES:
            return DBG_CONTINUE          # point d'arrêt initial du chargeur
        return DBG_EXCEPTION_NOT_HANDLED


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("exe", type=pathlib.Path)
    parser.add_argument("--scenario", type=pathlib.Path, required=True)
    parser.add_argument("--output", type=pathlib.Path, required=True)
    parser.add_argument("--map", type=pathlib.Path, help="fichier .map de l'EXE du decomp")
    parser.add_argument("--game", type=pathlib.Path, help="dossier d'une installation du jeu")
    options = parser.parse_args()
    symbols = load_map_symbols(options.map) if options.map else ORIGINAL_SYMBOLS
    options.output.mkdir(parents=True, exist_ok=True)
    started = time.time()
    exe = options.exe.resolve()
    scenario = hs.load_scenario(options.scenario)
    if scenario.is_autopilot or scenario.language != "fr":
        raise SystemExit(f"{options.scenario} : commande autopilot ou language, propre à la recomp (pas d'oracle)")
    run = OracleRun(exe, (options.game or exe.parent).resolve(), scenario, options.output, symbols)
    with hs.game_lock(), hs.fresh_saves(run.game):
        result = run.run()
    print(f"durée {time.time() - started:.1f} s")
    return result


if __name__ == "__main__":
    raise SystemExit(main())
