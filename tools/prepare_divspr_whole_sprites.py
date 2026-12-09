"""Restore complete DIVSPR motifs before slicing the UV grid; no split-star seams."""
import json,shutil,hashlib,math
import numpy as np
from PIL import Image,ImageDraw,ImageOps
from prepare_non_level_completion import OUT
def main():
    refs={k:Image.open(OUT/f'references/effect_divspr_{k}.png').convert('RGBA') for k in ['tex','tfx']}
    for im in refs.values():im.putalpha(im.convert('RGB').convert('L').point(lambda v:255 if v else 0))
    tasks=[];parts=[]
    snapshots=OUT/'history/divspr_source_units';snapshots.mkdir(parents=True,exist_ok=True)
    def snapshot(id):
        dest=snapshots/(id+'.png')
        if not dest.exists():shutil.copy2(OUT/'png'/(id+'.png'),dest)
        return dest
    def add(family,name,rect,master,generate=False,extract=None,tint=None,hollow=False):
        id='divspr_'+family+'_'+name;ref='references/'+id+'.png';im=refs[family].crop(rect)
        if name=='arrows':
            a=np.array(im);a[:,:3,3]=0;im=Image.fromarray(a)
        im.save(OUT/ref)
        item=dict(id=id,family=family,native_rect=list(rect),reference=ref,master=master,tint=tint,hollow=hollow)
        if generate:
            tasks.append(dict(id=master,reference=ref,raw='raw/'+master+'.png',title=name,family=family))
        if extract:
            source_id,global_box=extract;source=snapshot(source_id);cell=int(source_id[-2:]);x=cell%4*64;y=cell//4*64
            local=tuple((v-(x if j%2==0 else y))*16 for j,v in enumerate(global_box))
            patch=Image.open(source).convert('RGBA').crop(local);patch.save(OUT/'raw'/(master+'.png'))
            item.update(extracted_source=source.relative_to(OUT).as_posix(),extracted_source_sha256=hashlib.sha256(source.read_bytes()).hexdigest(),extracted_hd_rect=list(local))
        parts.append(item)
    red_disc=(3,4,38,39);red_star=(42,0,84,41);red_diamond=(86,3,123,40);small_red=(137,11,158,32)
    gold_disc=(3,46,38,81);gold_star=(42,42,84,84);gold_diamond=(86,45,123,82);small_gold=(137,53,158,74)
    sparks=[(0,83,34,116),(32,83,68,116),(70,88,95,113),(106,91,125,110),(139,91,158,110)]
    for family in ['tex','tfx']:
        prefix='divspr_part_'+family+'_'
        add(family,'red_circle',red_disc,prefix+'red_circle',extract=(f'effect_divspr_{family}_c00',red_disc))
        add(family,'red_star',red_star,prefix+'red_star',generate=True)
        add(family,'red_diamond',red_diamond,prefix+'red_diamond',generate=True)
        add(family,'small_red_circle',small_red,prefix+'red_circle')
        if family=='tex':
            add(family,'gold_circle',gold_disc,prefix+'gold_circle',generate=True)
            add(family,'gold_star',gold_star,prefix+'gold_star',generate=True)
            add(family,'gold_diamond',gold_diamond,prefix+'gold_diamond',generate=True)
            add(family,'small_gold_circle',small_gold,prefix+'gold_circle')
        else:
            add(family,'blue_circle',gold_disc,prefix+'red_circle',tint='blue')
            add(family,'blue_star',gold_star,prefix+'red_star',tint='blue')
            add(family,'blue_diamond',gold_diamond,prefix+'red_diamond',tint='blue')
            add(family,'small_blue_circle',small_gold,prefix+'red_circle',tint='blue')
        for i,rect in enumerate(sparks):
            add(family,f'spark_{i}',rect,prefix+'spark',extract=(f'effect_divspr_{family}_c04',sparks[0]) if i==0 else None)
        if family=='tex':
            add(family,'ring',(0,114,34,149),prefix+'gold_circle',hollow=True)
            add(family,'arrows',(31,112,96,160),prefix+'arrows',generate=True)
        else:
            # The obsolete rectangle is overwritten by TEX arrows at runtime.
            # Preserve its generated texels until that final shared operation.
            add(family,'white_orb',(0,114,34,149),'divspr_part_white_orb',tint='white')
            source=snapshot('effect_light_tfx_c04');Image.open(source).save(OUT/'raw/divspr_part_white_orb.png')
        add(family,'bottom_star',(0,148,34,182),prefix+'bottom_star',extract=(f'effect_divspr_{family}_c08',(0,148,34,182)))
    (OUT/'divspr_parts.json').write_text(json.dumps(dict(parts=parts,generation_tasks=tasks),ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
    board=Image.new('RGB',(1200,math.ceil(len(tasks)/4)*300),'#34343d');d=ImageDraw.Draw(board)
    for i,t in enumerate(tasks):
        x=i%4*300;y=i//4*300;d.text((x+5,y+5),t['id'],fill='white');im=ImageOps.contain(Image.open(OUT/t['reference']),(280,250),Image.Resampling.NEAREST);board.paste(im,(x+10+(280-im.width)//2,y+35),im)
    board.save(OUT/'previews/divspr_whole_originals.png');print(json.dumps(dict(parts=len(parts),new_masters=len(tasks))))
if __name__=='__main__':main()
