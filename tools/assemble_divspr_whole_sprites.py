"""Pack complete generated sprites first, slice their shared UV pages last."""
import json,shutil,hashlib
import numpy as np
from scipy.ndimage import distance_transform_edt
from PIL import Image,ImageDraw,ImageOps
from prepare_non_level_completion import OUT
from assemble_non_level_completion import generated_export,sha
def main():
    plan=json.loads((OUT/'divspr_parts.json').read_text(encoding='utf-8'));manifest=json.loads((OUT/'manifest.json').read_text(encoding='utf-8'))
    pages={family:Image.new('RGBA',(4096,4096)) for family in ['tex','tfx']};records=[]
    for p in plan['parts']:
        material=OUT/'raw'/(p['master']+'.png');assert material.exists(),p['master']
        x,y,x1,y1=p['native_rect'];size=((x1-x)*16,(y1-y)*16)
        sprite,packing=generated_export(OUT/p['reference'],material,size);a=np.array(sprite)
        if p['tint']:
            v=a[:,:,:3].max(axis=2).astype(float)
            a[:,:,:3]=np.rint(np.stack([v*.02,v*.52,v],axis=2) if p['tint']=='blue' else np.stack([v,v,v],axis=2)).astype('uint8')
        # Mask once per COMPLETE original symbol; never restart at UV-cell edges.
        support=np.asarray(Image.open(OUT/p['reference']).getchannel('A'))>0
        field=(distance_transform_edt(support)-distance_transform_edt(~support)).astype('float32')
        field=np.asarray(Image.fromarray(field).resize(size,Image.Resampling.BICUBIC));a[:,:,3]=np.rint(a[:,:,3]*np.clip(field*16+.5,0,1)).astype('uint8')
        sprite=Image.fromarray(a);pages[p['family']].alpha_composite(sprite,(x*16,y*16))
        output=OUT/'png'/(p['id']+'.png');sprite.save(output)
        records.append(dict(**p,material=material.relative_to(OUT).as_posix(),material_sha256=sha(material),png=output.relative_to(OUT).as_posix(),png_sha256=sha(output),packing=packing))
    # This rectangle is intentionally obsolete: the runtime then restores TEX
    # arrows over the whole region. Keep its generated material for provenance.
    snapshots=OUT/'history/divspr_source_units'
    for id,box,dest in [('effect_divspr_tfx_c04',(512,768,1024,1024),(512,1792)),('effect_divspr_tfx_c08',(512,0,1024,256),(512,2048))]:
        pages['tfx'].paste(Image.open(snapshots/(id+'.png')).crop(box),dest)
    configs={}
    for family,page in pages.items():
        master=OUT/'raw'/('effect_divspr_'+family+'_joint.png');page.save(master)
        config=dict(master=master.relative_to(OUT).as_posix(),master_sha256=sha(master),parts=[r for r in records if r['family']==family],slice_after_whole_sprite_assembly=True)
        configs[family]=config
        resource=next(r for r in manifest['resources'] if r['id']=='effect_divspr_'+family);resource['joint_sprite_master']=config
        for placement in resource['placements']:
            if placement.get('empty'):continue
            id=placement['asset'];raw=OUT/'raw'/(id+'.png');prompt=OUT/'prompts'/(id+'.json');png=OUT/'png'/(id+'.png')
            history=OUT/'history/divspr_split_before_fix'/id;history.mkdir(parents=True,exist_ok=True)
            for src,label in [(raw,'raw.png'),(prompt,'prompt.json'),(png,'png.png')]:
                if not (history/label).exists():shutil.copy2(src,history/label)
            cell=placement['cell'];x=cell%4*1024;y=cell//4*1024;box=[x,y,x+1024,y+1024];page.crop(box).save(raw)
            meta=json.loads(prompt.read_text(encoding='utf-8'));meta.update(packed_joint_tile=True,joint_master=config['master'],joint_master_sha256=config['master_sha256'],joint_slice=box,exported_raw_sha256=None,
                assembly_note='Whole generated sprites assembled in native coordinates, then sliced; previous split-sprite candidate retained in history. See divspr_joint_masters.json for sources and prompts.')
            prompt.write_text(json.dumps(meta,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
    (OUT/'divspr_joint_masters.json').write_text(json.dumps(configs,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
    (OUT/'manifest.json').write_text(json.dumps(manifest,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
    board=Image.new('RGB',(1400,1400),'#34343d');d=ImageDraw.Draw(board)
    for col,family in enumerate(['tex','tfx']):
        for row,(im,label) in enumerate([(Image.open(OUT/f'references/effect_divspr_{family}.png'),'Original'),(pages[family],'Motifs entiers assembles')]):
            d.text((col*700+10,row*700+10),family+' - '+label,fill='white');im=im.convert('RGBA').resize((640,640),Image.Resampling.NEAREST if row==0 else Image.Resampling.LANCZOS);board.paste(im,(col*700+20,row*700+40),im)
    board.save(OUT/'previews/divspr_whole_sprite_comparison.png');print(json.dumps(dict(complete_sprite_placements=len(records),joint_pages=2,uv_cells_sliced=15)))
if __name__=='__main__':main()
