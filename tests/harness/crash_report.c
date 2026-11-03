/**
 * @file crash_report.c
 * @brief Rapport de plantage : avec la variable FT_CRASH_LOG, une exception non traitée écrit son
 * code, l'adresse fautive et la pile d'appels (noms et lignes lus dans le PDB) dans ce fichier.
 *
 * Outil de mise au point (étape 8.6, passage au 64 bits) ; sans la variable, rien n'est installé.
 * Windows seulement : ailleurs, ft_crash_report_install ne fait rien.
 */
#ifdef _WIN32
#include <windows.h>
#include <dbghelp.h>
#include <stdio.h>
#include <stdlib.h>

#pragma comment(lib, "dbghelp.lib")

/** Fichier du rapport (FT_CRASH_LOG). */
static char s_log_path[MAX_PATH];

/**
 * @brief Écrit une adresse avec sa fonction et sa ligne.
 * @param file Rapport.
 * @param process Processus du jeu.
 * @param address Adresse de la pile.
 */
static void write_frame(FILE *file, HANDLE process, DWORD64 address)
{
    char buffer[sizeof(SYMBOL_INFO) + 256];
    SYMBOL_INFO *symbol = (SYMBOL_INFO *)buffer;
    DWORD64 displacement = 0;
    IMAGEHLP_LINE64 line;
    DWORD line_displacement = 0;

    symbol->SizeOfStruct = sizeof(SYMBOL_INFO);
    symbol->MaxNameLen = 255;
    line.SizeOfStruct = sizeof(line);
    if (SymFromAddr(process, address, &displacement, symbol)) {
        if (SymGetLineFromAddr64(process, address, &line_displacement, &line)) {
            fprintf(file, "  %016llx %s+0x%llx (%s:%lu)\n", (unsigned long long)address, symbol->Name,
                    (unsigned long long)displacement, line.FileName, line.LineNumber);
        } else {
            fprintf(file, "  %016llx %s+0x%llx\n", (unsigned long long)address, symbol->Name,
                    (unsigned long long)displacement);
        }
    } else {
        fprintf(file, "  %016llx ?\n", (unsigned long long)address);
    }
}

/**
 * @brief Filtre des exceptions non traitées : écrit le rapport puis laisse le programme s'arrêter.
 * @param exception Exception.
 * @return EXCEPTION_CONTINUE_SEARCH.
 */
static LONG WINAPI report_crash(EXCEPTION_POINTERS *exception)
{
    HANDLE process = GetCurrentProcess();
    HANDLE thread = GetCurrentThread();
    CONTEXT context = *exception->ContextRecord;
    STACKFRAME64 frame;
    DWORD machine;
    FILE *file = fopen(s_log_path, "w");
    int depth;

    if (file == NULL) {
        return EXCEPTION_CONTINUE_SEARCH;
    }
    SymSetOptions(SYMOPT_LOAD_LINES | SYMOPT_UNDNAME);
    SymInitialize(process, NULL, TRUE);
    fprintf(file, "exception 0x%08lx à %p\n", exception->ExceptionRecord->ExceptionCode,
            exception->ExceptionRecord->ExceptionAddress);
    if (exception->ExceptionRecord->NumberParameters >= 2) {
        fprintf(file, "accès %s à %p\n", exception->ExceptionRecord->ExceptionInformation[0] ? "en écriture" : "en lecture",
                (void *)exception->ExceptionRecord->ExceptionInformation[1]);
    }
    ZeroMemory(&frame, sizeof(frame));
#if defined(_M_X64)
    machine = IMAGE_FILE_MACHINE_AMD64;
    frame.AddrPC.Offset = context.Rip;
    frame.AddrFrame.Offset = context.Rbp;
    frame.AddrStack.Offset = context.Rsp;
#else
    machine = IMAGE_FILE_MACHINE_I386;
    frame.AddrPC.Offset = context.Eip;
    frame.AddrFrame.Offset = context.Ebp;
    frame.AddrStack.Offset = context.Esp;
#endif
    frame.AddrPC.Mode = AddrModeFlat;
    frame.AddrFrame.Mode = AddrModeFlat;
    frame.AddrStack.Mode = AddrModeFlat;
    for (depth = 0; depth < 40; ++depth) {
        if (!StackWalk64(machine, process, thread, &frame, &context, NULL, SymFunctionTableAccess64,
                         SymGetModuleBase64, NULL) || frame.AddrPC.Offset == 0) {
            break;
        }
        write_frame(file, process, frame.AddrPC.Offset);
    }
    fclose(file);
    return EXCEPTION_CONTINUE_SEARCH;
}

/** Installe le rapport si FT_CRASH_LOG est donnée. */
void ft_crash_report_install(void)
{
    DWORD length = GetEnvironmentVariableA("FT_CRASH_LOG", s_log_path, sizeof(s_log_path));

    if (length > 0 && length < sizeof(s_log_path)) {
        SetUnhandledExceptionFilter(report_crash);
    }
}

#else

/** Hors Windows : pas de rapport de plantage. */
void ft_crash_report_install(void)
{
}

#endif
