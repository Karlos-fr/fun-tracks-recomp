"""Renomme les champs anonymes des structures de resource_memory.h (--header), puis corrige les accès d'après
les erreurs C2039 du compilateur (structure et champ connus), ligne par ligne, jusqu'à compiler."""
import re, subprocess, pathlib, sys
ROOT = pathlib.Path(r'D:\VibeCoding\recomp-step4-A')
H = ROOT / 'legacy/engine/renderer/resource_memory.h'
MAP = {
 'FtResourceLookupRecord': {'field_28': 'extra_word'},
 'FtStoredResourceLookupRecord': {'unknown_00': 'prefix_bytes'},
 'FtResourceRecordPayloadAllocationView': {'unknown_00': 'header_words', 'unknown_2c': 'trailing_words'},
 'FtResourceRecordReleaseState': {'unknown_04': 'fields_04_to_30'},
 'FtResourceRecordVariant2Payload': {'field_08': 'center_y', 'field_0c': 'center_x', 'unknown_10': 'unused_10', 'unknown_1c_to_24': 'zeroed_words'},
 'FtResourceRecordVariant3Payload': {'field_00': 'header_word', 'field_10': 'unused_10', 'unknown_14': 'range_start_bits', 'unknown_18': 'range_end_bits', 'field_1c': 'intensity', 'field_20': 'allocation_chain'},
 'FtResourceRecordVariant4Payload': {'field_25': 'word_after_flag'},
 'FtLinkedSizedAllocationPartial': {'unknown_04': 'reserved_04'},
 'FtSizedAllocationCopySlotPartial': {'unknown_04': 'reserved_04'},
 'FtDefaultResourceRecord': {'field_04': 'reference_count', 'field_08': 'delete_when_unreferenced', 'field_0c': 'shading_scale', 'field_10': 'shading_coefficient_a', 'field_14': 'diffuse_coefficient', 'field_18': 'shading_coefficient_c', 'field_1c': 'shading_word_d', 'field_20': 'option_byte'},
 'FtCopiedRendererResourceDescriptor': {'unknown_0c': 'reserved_0c', 'unknown_20': 'unused_tail'},
 'FtStoredResourceRecord': {'unknown_04': 'fields_04_to_20', 'unknown_25': 'trailing_bytes'},
 'FtNamedResourceRecord': {'unknown_04': 'fields_04_to_20', 'unknown_25': 'trailing_bytes'},
 'FtRendererRegistryNode': {'unknown_00': 'range_start', 'unknown_04': 'range_end'},
 'FtSizedPayload': {'field_20': 'allocation_chain'},
 'Ft3dsMesh': {'field_08': 'transient_08', 'field_18': 'transient_18'},
 'Ft3dsMaterialNode': {'field_08': 'unused_08'},
 'Ft3dsMeshAllocationNode': {'unknown_04': 'mesh_fields'},
 'Ft3dsMaterialAllocationNode': {'unknown_04': 'material_fields'},
 'FtCopiedResourceRecord': {'unknown_08': 'fields_08_to_20', 'unknown_2d': 'trailing_bytes'},
 'FtTextureRendererDescriptorView': {'unknown_0c': 'reserved_0c', 'unknown_20': 'unused_tail'},
 'FtTextureResourceReferenceBlock': {'unknown_0c': 'reserved_0c'},
 'FtPreparedMesh': {'field_08': 'transient_08', 'field_18': 'transient_18'},
 'FtRgbDescriptor': {'field_0c': 'reserved_0c', 'unknown_20': 'unused_tail'},
 'FtCopiedMaterial': {'unknown_04': 'fields_04_to_20', 'unknown_2d': 'trailing_bytes'},
 'FtTextureReference': {'field_0c': 'reserved_0c'},
 'FtMeshResourceLocals': {'unknown_280': 'unused_stack_280', 'unknown_2c8': 'unused_stack_2c8', 'unknown_365': 'unused_stack_365'},
 'FtRgb24ImageDescriptor': {'field_00': 'name', 'field_0c': 'reserved_0c'},
 'FtRgb24MappingCorners': {'field_00': 'x0', 'field_04': 'y0', 'field_08': 'z0', 'u0_0c': 'u0', 'v0_10': 'v0',
                           'field_14': 'x1', 'field_18': 'y1', 'field_1c': 'z1', 'u1_20': 'u1', 'v1_24': 'v1',
                           'field_28': 'x2', 'field_2c': 'y2', 'field_30': 'z2', 'field_34': 'u2', 'field_38': 'v2',
                           'field_3c': 'x3', 'field_40': 'y3', 'field_44': 'z3', 'u2_48': 'u3', 'v2_4c': 'v3'},
 'FtRgbGeometryScalePartial': {'field_00': 'header_word', 'field_10': 'unused_10', 'field_14': 'range_start', 'field_18': 'range_end'},
 'FtRgbGeometryControlPartial': {'pad_00': 'leading_fields', 'field_14': 'diffuse_coefficient'},
 'FtProjectionContextPartial': {'unknown_00': 'leading_fields'},
 'FtCopiedResourceRecordPartial': {'unknown_04': 'fields_04_to_20', 'unknown_2d': 'trailing_bytes'},
 'FtRendererBucketSourcePartial': {'pad_00': 'leading_fields', 'field_18': 'transient_18'},
 'FtRendererFaceIndexRecordPartial': {'field_00': 'vertex_count'},
 'FtRendererResourceDescriptorPartial': {'field_00': 'name', 'field_0c': 'reserved_0c', 'field_10': 'pixels_or_color', 'field_14': 'pitch',
                                         'field_1c': 'word_7', 'field_20': 'word_8', 'field_24': 'word_9', 'field_28': 'word_10',
                                         'field_2c': 'word_11', 'field_30': 'word_12', 'field_34': 'word_13', 'field_38': 'word_14', 'field_3c': 'word_15'},
 'FtRendererDispatchCommand': {'field_08': 'parameter_a', 'field_0c': 'parameter_b', 'field_10': 'state_word', 'unknown_14': 'unused_words'},
}

def rewrite_header():
    raw = H.read_bytes().decode('utf-8')
    for name, fields in MAP.items():
        m = re.search(r'typedef (?:struct|union) ' + name + r' \{(.*?)\} ' + name + ';', raw, re.S)
        assert m, name
        body = m.group(1)
        new = body
        for old, nw in fields.items():
            new, n = re.subn(r'\b' + old + r'\b', nw, new)
            assert n >= 1, (name, old)
        raw = raw[:m.start(1)] + new + raw[m.end(1):]
    H.write_bytes(raw.encode('utf-8'))

ERR = re.compile(r"^(.*?)\((\d+),\d+\): error C2039: '(\w+)' n'est pas membre de '(\w+)'")

def build():
    p = subprocess.run(['cmake', '--build', '--preset', 'windows-x86'], cwd=ROOT, capture_output=True, text=True, encoding='utf-8', errors='replace')
    return p.stdout + p.stderr

if '--header' in sys.argv:
    rewrite_header()
for it in range(12):
    out = build()
    errs = set()
    for line in out.splitlines():
        m = ERR.match(line.strip())
        if m:
            errs.add((m.group(1), int(m.group(2)), m.group(3), m.group(4)))
    others = [l for l in out.splitlines() if ' error ' in l and 'C2039' not in l]
    print('pass', it, len(errs), 'erreurs C2039', len(others), 'autres')
    if not errs:
        for l in sorted(set(others))[:20]:
            print(l)
        break
    byfile = {}
    for f, ln, old, st in errs:
        byfile.setdefault(f, []).append((ln, old, st))
    for f, items in byfile.items():
        p = pathlib.Path(f)
        t = p.read_bytes().decode('utf-8')
        nl = '\r\n' if '\r\n' in t else '\n'
        lines = t.split(nl)
        for ln, old, st in items:
            nw = MAP.get(st, {}).get(old)
            if nw is None:
                print('sans correspondance', f, ln, old, st)
                continue
            lines[ln - 1] = re.sub(r'((?:\.|->)\s*)' + old + r'\b', r'\g<1>' + nw, lines[ln - 1])
        p.write_bytes(nl.join(lines).encode('utf-8'))
