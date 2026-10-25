import re, pathlib
root = pathlib.Path(r'D:\VibeCoding\recomp-step4-A\legacy')
TABLES = r'(?:g_FtPointerTableFreeCursorByOffset51FC88|g_FtResourceLookupStateByOffset520360|g_FtRendererStateByOffset51FE30|g_FtRendererStateByOffset51FE98|g_FtResourceRecordStateByOffset5203B8|g_render_empty_pointer_table|g_render_resource_next_slot|g_render_unused_pointer_table)'
pat = re.compile(r'(' + TABLES + r'\)?\s*(?:\.|->)\s*)unknown_0([04])\b')
files = [root / 'engine/renderer/resource_memory.c', root / 'engine/renderer/resource_memory.h',
         root / 'game/renderer/renderer_state_initialization.c', root / 'engine/renderer/resource_lookup_render.c']
for p in files:
    t = p.read_bytes().decode('utf-8')
    n = 0
    def sub(m):
        return m.group(1) + ('free_slot_hint' if m.group(2) == '0' else 'scan_hint')
    t2, n = pat.subn(sub, t)
    if n:
        p.write_bytes(t2.encode('utf-8'))
    print(n, p.name)
h = root / 'engine/renderer/resource_memory.h'
t = h.read_bytes().decode('utf-8')
nl = '\r\n' if '\r\n' in t else '\n'
old = """/* Partial x86 views: unknown fields remain unnamed; storage owners are separate. */
typedef struct FtPointerTableState {
    unsigned long unknown_00;
    unsigned long unknown_04;
    long capacity;
    FtAddress32 *entries;
} FtPointerTableState;""".replace('\n', nl)
new = """/**
 * Table extensible de pointeurs (allocations, enregistrements de ressources, instances...) : la
 * capacité croît de 1000 entrées ; une entrée nulle est libre.
 */
typedef struct FtPointerTableState {
    unsigned long free_slot_hint;   /**< Plus petit indice peut-être libre ; certaines tables y gardent un premier indice réservé. */
    unsigned long scan_hint;        /**< Indice de départ d'une recherche (haut de pile des allocations, prochaine place des instances). */
    long capacity;
    FtAddress32 *entries;
} FtPointerTableState;""".replace('\n', nl)
assert t.count(old) == 1
t = t.replace(old, new)
for a, b in [('    long cursor_00;\n    unsigned long unknown_04;\n    long capacity_08;', '    long cursor_00;\n    unsigned long scan_hint;\n    long capacity_08;'),
             ('    long next_slot_00;\n    long unknown_04;\n    long capacity_08;', '    long next_slot_00;\n    long scan_hint;\n    long capacity_08;')]:
    a = a.replace('\n', nl); b = b.replace('\n', nl)
    assert t.count(a) == 1, a
    t = t.replace(a, b)
h.write_bytes(t.encode('utf-8'))
print('header ok')
