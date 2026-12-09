"""Keep complete signs, vehicle panels and the tunnel continuous before UV slicing."""
import json,math
import numpy as np
from PIL import Image,ImageDraw,ImageOps
from prepare_track_02_units import OUT
def prepare_groups(OUT, definitions):
    manifest=json.loads((OUT/'manifest.json').read_text(encoding='utf-8'));resources={r['id']:r for r in manifest['resources']}
    groups=[];grouped=set()
    for name,ids in definitions:
        original=Image.new('RGB',(64*len(ids),64))
        for i,id in enumerate(ids):original.paste(Image.open(OUT/resources[id]['reference']),(i*64,0));grouped.add(id);resources[id]['joint_group']=name
        ref=f'references/materials/joint_{name}_original.png';original.save(OUT/ref)
        genref=ref;layout=None
        if name=='cave_band':
            crop=original.crop(original.getbbox());logical=(144,48);ox=(144-crop.width)//2;oy=(48-crop.height)//2
            padded=Image.fromarray(np.pad(np.asarray(crop),((oy,48-crop.height-oy),(ox,144-crop.width-ox),(0,0)),mode='edge'));genref='references/materials/joint_cave_band_padded.png';padded.save(OUT/genref)
            layout=dict(logical_canvas=list(logical),crop=[ox,oy,ox+crop.width,oy+crop.height],native_destination=list(original.getbbox()))
        groups.append(dict(id='joint_'+name,name=name,ids=ids,reference=ref,generation_reference=genref,native_size=list(original.size),raw=f'raw/joint_{name}-generated.png',material_layout=layout))
    (OUT/'joint_groups.json').write_text(json.dumps(groups,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
    tasks=[r for r in manifest['resources'] if r['method']=='imagegen_builtin' and r['id'] not in grouped]
    tasks+=groups
    (OUT/'generation_tasks.json').write_text(json.dumps(tasks,ensure_ascii=False,indent=2)+'\n',encoding='utf-8');(OUT/'manifest.json').write_text(json.dumps(manifest,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
    board=Image.new('RGB',(1300,len(groups)*230),'#35353d');d=ImageDraw.Draw(board)
    for row,g in enumerate(groups):
        d.text((5,row*230+5),g['name']+' - '+', '.join(g['ids']),fill='white');im=ImageOps.contain(Image.open(OUT/g['reference']),(1250,200),Image.Resampling.NEAREST);board.paste(im,(10,row*230+25))
    board.save(OUT/'previews/original_joint_groups.png');print(json.dumps(dict(generation_tasks=len(tasks),joint_groups=len(groups))))
def main():
    definitions=[('rv_side',['base_p00_c02','base_p00_c03']),('coach_side',['base_p00_c05','base_p00_c06','base_p00_c07']),('sheriff_sign',['base_p06_c09','base_p06_c12']),('saloon_sign',['base_p06_c14','base_p07_c00']),('tunnel',['base_p08_c12','base_p08_c13']),('cave_band',['base_p15_c13','base_p15_c14'])]
    prepare_groups(OUT, definitions)

if __name__=='__main__':main()
