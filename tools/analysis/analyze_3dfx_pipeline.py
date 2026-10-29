"""Passe statique du pipeline 3dfx : commandes, primitives, états et appels Glide par registre.

L'EXE reste intact. Nécessite pefile et capstone. Les noms d'effets des commandes sont descriptifs,
pas des noms de symboles retrouvés. La présence d'un chemin ne prouve pas qu'il est joué.
"""
from __future__ import annotations
import argparse
import bisect
import csv
import hashlib
import io
import json
import struct
from collections import Counter, deque
from pathlib import Path
import pefile
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
from capstone.x86 import X86_OP_IMM, X86_OP_MEM, X86_OP_REG
from analyze_3dfx_render import EXPECTED_SHA256, ROOT

BLENDS={0x451540:'opaque',0x451630:'alpha',0x451960:'additive',0x451EC0:'darkening'}
COMMAND_NAMES={0:'clear',1:'opaque_point',2:'alpha_point',7:'alpha_sprite',11:'opaque_line',
13:'additive_gradient_line',15:'opaque_flat_triangle',17:'perspective_texture',18:'perspective_cutout',
19:'perspective_alpha',20:'palette_shadow',24:'perspective_additive',26:'additive_sprite',
27:'darkening_sprite',28:'additive_flat_triangle',29:'darkening_flat_triangle',117:'affine_texture',
118:'affine_cutout',119:'affine_alpha',124:'affine_additive'}
PRIMITIVES=set([0x451440,0x451460,0x451560,0x451650,0x451780,0x451980,0x451AD0,0x451C20,0x451D70,
0x451EE0,0x452250,0x4525A0,0x452900,0x452C60,0x452F30,0x453200,0x4534D0,0x4537A0,0x453A80,0x453D70])
FOCUSED_RANGES={
'glide_initial_state':(0x459726,0x459785), 'texture_allocation':(0x450C80,0x450D18),
'palette_upload':(0x459C10,0x459CC6), 'palette_rgb332':(0x450C40,0x450C74),
'shadow_command':(0x450F12,0x450F8E), 'additive_flat_command':(0x45112A,0x451188),
'frontend_texture_commands':(0x4498A4,0x44993E),
'material_cell_index':(0x449950,0x4499C8), 'common_texture_loader':(0x409CE0,0x409E40),
'level_tfx_loader':(0x414D92,0x414DD2),
'initial_buffers':(0x459790,0x4597EF), 'synchronised_present':(0x459AB0,0x459AC2),
'lfb_access':(0x459AD0,0x459BBC), 'cpu_image_lock':(0x4559A0,0x4559E2),
'perspective_vertices':(0x451EE0,0x45220B), 'affine_vertices':(0x4534D0,0x453795),
'cpu_clip_dispatch':(0x450D30,0x450DD5), 'weather':(0x4336A0,0x434225),
'lightning':(0x42E690,0x42EB12), 'texture_page_cache':(0x450B40,0x450C40),
}


def register_states(instructions, imports):
    """Propage les pointeurs d'import dans le flot direct ; une jonction ambiguë les oublie."""
    if not instructions:return {}
    by_address={item.address:item for item in instructions}
    states={instructions[0].address:{}}
    pending=deque([instructions[0].address])
    aliases={'al':'eax','ah':'eax','ax':'eax','cl':'ecx','ch':'ecx','cx':'ecx','dl':'edx','dh':'edx','dx':'edx',
             'bl':'ebx','bh':'ebx','bx':'ebx','si':'esi','di':'edi','bp':'ebp','sp':'esp'}
    while pending:
        address=pending.popleft(); item=by_address[address]; before=states[address]; after=dict(before)
        if item.id==0:continue
        for register in item.regs_access()[1]:
            name=item.reg_name(register);after.pop(aliases.get(name,name),None)
        operands=item.operands
        if item.mnemonic=='mov' and len(operands)==2 and operands[0].type==X86_OP_REG:
            destination=item.reg_name(operands[0].reg); source=operands[1]; value=None
            if source.type==X86_OP_REG:value=before.get(item.reg_name(source.reg))
            if source.type==X86_OP_MEM and not source.mem.base and not source.mem.index:
                value=imports.get(source.mem.disp)
            if value is not None:after[destination]=value
        if item.mnemonic=='call':
            for register in ('eax','ecx','edx'):after.pop(register,None)
        successors=[]
        if item.mnemonic.startswith('ret') or item.mnemonic in ('int3','hlt'):pass
        elif item.mnemonic=='jmp':
            if operands and operands[0].type==X86_OP_IMM:successors=[operands[0].imm]
        elif item.mnemonic.startswith('j') or item.mnemonic.startswith('loop'):
            successors=[address+item.size]
            if operands and operands[0].type==X86_OP_IMM:successors.append(operands[0].imm)
        else:successors=[address+item.size]
        for successor in successors:
            if successor not in by_address:continue
            previous=states.get(successor)
            merged=after if previous is None else {key:value for key,value in previous.items() if after.get(key)==value}
            if previous is None or merged!=previous:
                states[successor]=dict(merged);pending.append(successor)
    return states


def analyze(exe, output):
    """Inventorie les familles de rendu et écrit des preuves couvrant toutes les entrées du répartiteur."""
    raw=exe.read_bytes()
    if hashlib.sha256(raw).hexdigest()!=EXPECTED_SHA256:raise ValueError('Empreinte incompatible')
    pe=pefile.PE(data=raw);base=pe.OPTIONAL_HEADER.ImageBase;memory=pe.get_memory_mapped_image()
    md=Cs(CS_ARCH_X86,CS_MODE_32);md.detail=True;md.skipdata=True
    all_imports={s.address:s.name.decode() for dll in pe.DIRECTORY_ENTRY_IMPORT for s in dll.imports if s.name}
    imports={s.address:s.name.decode() for dll in pe.DIRECTORY_ENTRY_IMPORT if b'glide' in dll.dll.lower() for s in dll.imports if s.name}
    text=next(s for s in pe.sections if s.Name.startswith(b'.text'))
    thunks={}
    code=memory[text.VirtualAddress:text.VirtualAddress+text.Misc_VirtualSize]
    for offset in range(len(code)-5):
        if code[offset:offset+2]==b'\xff\x25':
            name=imports.get(int.from_bytes(code[offset+2:offset+6],'little'))
            if name:thunks[base+text.VirtualAddress+offset]=name
    rows=list(csv.DictReader((ROOT/'reference/decomp/fun_3dfx/ROUTINES.csv').open(encoding='utf-8')))
    instructions={int(r['id_3dfx'],16):list(md.disasm(memory[int(r['id_3dfx'],16)-base:int(r['id_3dfx'],16)-base+int(r['size'])],int(r['id_3dfx'],16))) for r in rows}
    calls=[]; unresolved=[]; call_graph={}; writes=[]
    for routine,items in instructions.items():
        states=register_states(items,all_imports);direct=[]
        for index,item in enumerate(items):
            if item.id==0:continue
            if item.mnemonic=='mov' and len(item.operands)==2 and item.operands[0].type==X86_OP_MEM and item.operands[1].type==X86_OP_IMM:
                tag=item.operands[1].imm
                if tag in COMMAND_NAMES:
                    writes.append({'routine':f'{routine:08X}','site':f'{item.address:08X}','immediate':tag,'instruction':item.op_str})
            if item.mnemonic!='call':continue
            operand=item.operands[0];name=None;method=None;other_import=None
            if operand.type==X86_OP_IMM:
                direct.append(operand.imm);name=thunks.get(operand.imm);method='direct_thunk'
            elif operand.type==X86_OP_MEM and not operand.mem.base and not operand.mem.index:
                name=imports.get(operand.mem.disp);method='direct_iat'
            elif operand.type==X86_OP_REG:
                candidate=states.get(item.address,{}).get(item.reg_name(operand.reg));method='register_cfg'
                name=candidate if candidate in imports.values() else None
                other_import=candidate if candidate and not name else None
            if name:
                calls.append({'routine':f'{routine:08X}','site':f'{item.address:08X}','api':name,'resolution':method,
                              'context':[f'{i.address:08X} {i.mnemonic} {i.op_str}' for i in items[max(0,index-16):index+1]]})
            elif operand.type==X86_OP_REG and other_import is None:
                unresolved.append({'routine':f'{routine:08X}','site':f'{item.address:08X}','operand':item.op_str})
        call_graph[routine]=direct
    # Balayage de toute .text, indépendant du découpage des routines : les signatures candidates
    # sont recoupées avec les instructions décodées avant d'être considérées comme des appels.
    raw_candidates={}
    for index in range(len(code)-5):
        address=base+text.VirtualAddress+index
        if code[index]==0xE8:
            target=address+5+int.from_bytes(code[index+1:index+5],'little',signed=True)
            if target in thunks:raw_candidates[f'{address:08X}']=thunks[target]
        if code[index:index+2]==b'\xff\x15':
            target=int.from_bytes(code[index+2:index+6],'little')
            if target in imports:raw_candidates[f'{address:08X}']=imports[target]
    decoded_sites={call['site']:call['api'] for call in calls}
    unmatched=[{'site':address,'api':api} for address,api in raw_candidates.items() if address not in decoded_sites]
    handlers={tag:int.from_bytes(memory[0x451364-base+memory[0x4513B8-base+tag]*4:0x451368-base+memory[0x4513B8-base+tag]*4],'little') for tag in range(125)}
    starts=sorted(set(handlers.values()))
    commands=[]
    for tag,handler in handlers.items():
        following=next((address for address in starts if address>handler),0x45135C)
        calls_in_block=[i.operands[0].imm for i in md.disasm(memory[handler-base:following-base],handler) if i.id and i.mnemonic=='call' and i.operands[0].type==X86_OP_IMM]
        primitive=next((target for target in calls_in_block if target in PRIMITIVES),None)
        targets=call_graph.get(primitive,[]) if primitive else []
        leaf=[c for c in calls if c['routine']==f'{primitive:08X}'] if primitive else []
        commands.append({'tag':tag,'handler':f'{handler:08X}','active':handler!=0x451351,
                         'role':COMMAND_NAMES.get(tag,'skip'),'primitive':f'{primitive:08X}' if primitive else '',
                         'blend':','.join(BLENDS[target] for target in targets if target in BLENDS),
                         'glide_apis':','.join(sorted({c['api'] for c in leaf})),
                         'reciprocal_divisions':sum(i.mnemonic in ('fdiv','fdivr','fdivp','fdivrp') for i in instructions.get(primitive,[]))})
    summaries=[]
    for routine in sorted({int(c['routine'],16) for c in calls}):
        row=next(row for row in rows if int(row['id_3dfx'],16)==routine)
        apis=sorted({c['api'] for c in calls if c['routine']==f'{routine:08X}'})
        if routine in PRIMITIVES:domain='primitives'
        elif 0x451500<=routine<=0x452230:domain='state_cache'
        elif routine==0x450D30:domain='command_dispatch'
        elif routine==0x450C80:domain='texture_upload'
        elif routine==0x459C10:domain='palette_upload'
        elif routine==0x459650:domain='initialization'
        elif routine==0x44A850:domain='scene_resources'
        elif 0x459790<=routine<0x459C10:domain='presentation_and_lfb'
        else:domain='game_ui_and_cpu_images'
        summaries.append({'routine':f'{routine:08X}','size':row['size'],'domain':domain,'paired_unit':row['c_unit'],
                          'apis':','.join(apis),'sites':sum(c['routine']==f'{routine:08X}' for c in calls)})
    focused={label:[f'{i.address:08X} {i.mnemonic} {i.op_str}' for i in md.disasm(memory[start-base:stop-base],start)] for label,(start,stop) in FOCUSED_RANGES.items()}
    cells=[]
    for page in range(16):
        for cell in range(16):
            packed=struct.unpack_from('<H',memory,0x48BE40-base+page*32+cell*2)[0]
            cells.append({'page':page,'cell_x':cell%4,'cell_y':cell//4,'mode':packed&255,'alpha':packed>>8,
                          'command':{1:117,2:118,3:119,4:124}.get(packed&255,117)})
    result={'sha256':EXPECTED_SHA256,'api_sites':calls,'api_counts':dict(Counter(c['api'] for c in calls)),
            'register_resolved_sites':[c for c in calls if c['resolution']=='register_cfg'],
            'unresolved_register_calls':unresolved,
            'whole_text_direct_glide_candidates':len(raw_candidates),'whole_text_unmatched_candidates':unmatched,'commands':commands,'rendering_routines':summaries,
            'possible_command_writes':writes,'material_cells':cells,
            'fixed_constants':{'screen_width_initial':struct.unpack_from('<I',memory,0x48FBB8-base)[0],
            'screen_height_initial':struct.unpack_from('<I',memory,0x48FBBC-base)[0],
            'coordinate_scale':struct.unpack_from('<d',memory,0x46DC98-base)[0],
            'reciprocal_numerator':struct.unpack_from('<d',memory,0x46DCA0-base)[0],
            'texture_coordinate_scale':struct.unpack_from('<d',memory,0x46DCA8-base)[0]},'focused_disassembly':focused,
            'limits':['Les écritures immédiates sont des candidats, pas toutes des commandes.',
                      'Les appels par registre sont résolus seulement si le flot direct donne un import unique.',
                      'Les sauts indirects, tables et rappels peuvent cacher des chemins.',
                      'Une commande disponible ne prouve pas son utilisation en partie.',
                      'Aucune capture ni comparaison visuelle.']}
    output.mkdir(parents=True,exist_ok=True)
    (output/'pipeline_inventory.json').write_text(json.dumps(result,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
    for name,table in [('commands.csv',commands),('rendering_routines.csv',summaries)]:
        with (output/name).open('w',encoding='utf-8',newline='') as handle:
            writer=csv.DictWriter(handle,fieldnames=list(table[0]));writer.writeheader();writer.writerows(table)
    return result


def main():
    """Choisit l'original et affiche les nouveaux résultats utiles à la revue."""
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--exe',type=Path,required=True)
    parser.add_argument('--output',type=Path,default=ROOT/'docs/analysis/3dfx')
    args=parser.parse_args();result=analyze(args.exe,args.output)
    print('Entrées du répartiteur:',len(result['commands']),'actives:',sum(c['active'] for c in result['commands']))
    print('Appels Glide:',len(result['api_sites']),'par registre résolus:',len(result['register_resolved_sites']))
    print('Balayage .text indépendant:',result['whole_text_direct_glide_candidates'],'candidats ; hors inventaire:',len(result['whole_text_unmatched_candidates']))
    print('Routines appelantes:',len(result['rendering_routines']))
    for row in result['commands']:
        if row['active']:print(row['tag'],row['role'],row['primitive'],row['blend'],row['reciprocal_divisions'])
    print('Appels par registre retrouvés:',[(c['site'],c['api']) for c in result['register_resolved_sites']])


if __name__=='__main__':main()
