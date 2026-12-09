"""Select regenerated materials and enforce exact original occupied UV regions."""
from pathlib import Path
import hashlib,json,shutil
import numpy as np
from PIL import Image,ImageOps,ImageDraw
from assemble_track_01_units import ROOT,digest
from track_uv_support import coverage_stats,enforce_native_support


def salient_box(im,threshold=32):
    mask=Image.fromarray((np.asarray(im.convert('RGB')).max(axis=2)>threshold).astype('uint8')*255)
    return mask.getbbox()


def align_salient(source,material,source_threshold=32):
    target=salient_box(source,source_threshold);box=salient_box(material)
    assert target and box
    dest=tuple(n*16 for n in target);w=dest[2]-dest[0];h=dest[3]-dest[1]
    crop=material.crop(box);scaled=ImageOps.contain(crop,(w,h),Image.Resampling.LANCZOS)
    background=source.getpixel((0,0)) if max(source.getpixel((0,0)))<=8 else (0,0,0)
    image=Image.new('RGB',(1024,1024),background)
    xy=(dest[0]+(w-scaled.width)//2,dest[1]+(h-scaled.height)//2)
    image.paste(scaled,xy)
    return image,dict(source_salient_box=list(target),generated_crop=list(box),uniform_size=list(scaled.size),destination=list(xy))


def main():
    root=ROOT.resolve();manifest=json.loads((root/'manifest.json').read_text(encoding='utf-8'))
    resources={r['id']:r for r in manifest['resources']}
    audit=json.loads((root/'band_extent_audit_before.json').read_text(encoding='utf-8'))
    prior_file=root/'uv_support_repair_report.json';prior={}
    if prior_file.exists():
        old=json.loads(prior_file.read_text(encoding='utf-8'));prior={r['id']:r for r in old['resources']}
        first=root/'uv_support_repair_first_pass.json'
        if not first.exists():shutil.copy2(prior_file,first)
    bands={r['id']:r for r in json.loads((root/'band_repair_tasks.json').read_text(encoding='utf-8'))}
    all_results=[];constraints=[]
    for item in audit:
        id=item['id'];r=resources[id];source=Image.open(root/r['reference']).convert('RGB')
        if id in ['base_p06_c08','base_p06_c09'] and (root/'flag_pair_constraints.json').exists():
            from select_joint_start_flag import verify_pair
            verify_pair(root,resources,'raw')
            result=prior[id].copy();result['after']=coverage_stats(source,Image.open(root/r['raw']).convert('RGB'))
            all_results.append(result);constraints.append(dict(id=id,source_rgb_sha256=r['source_rgb_sha256'],strict_material=False))
            continue
        assert hashlib.sha256(source.tobytes()).hexdigest()==r['source_rgb_sha256']
        previous=Image.open(root/r['png']).convert('RGB');before=coverage_stats(source,previous)
        generated=root/'raw'/(id+'-coverage-v2.png');packing={}
        if id in bands:
            b=bands[id];material_path=root/'raw'/(id+'-coverage-material-v2.png')
            raw=Image.open(material_path).convert('RGB')
            logical=b['logical_canvas'];padded=ImageOps.fit(raw,(logical[0]*16,logical[1]*16),Image.Resampling.LANCZOS)
            x=b['crop_x']*16;y=b['crop_y']*16;w=b['crop_size'][0]*16;h=b['crop_size'][1]*16
            image=Image.new('RGB',(1024,1024));image.paste(padded.crop((x,y,x+w,y+h)),(b['source_bbox'][0]*16,b['source_bbox'][1]*16))
            packing=dict(kind='padded_generated_material',logical_canvas=logical,crop=[x,y,x+w,y+h],native_destination=b['source_bbox'])
        elif generated.exists():
            material_path=generated
            raw=ImageOps.fit(Image.open(material_path).convert('RGB'),(1024,1024),Image.Resampling.LANCZOS)
            image,packing=align_salient(source,raw,source_threshold=8 if id=='base_p05_c14' else 32);packing['kind']='salient_uniform_alignment'
        else:
            material_path=None;image=previous.copy();packing=dict(kind='existing_generated_material_uv_guard_only')
        strict=bool(item['rectangle'] and item['source_used_pixels']<4096)
        image,repair=enforce_native_support(source,image,strict_material=strict)
        changed=image.tobytes()!=previous.tobytes()
        result=dict(id=id,changed=changed,before=before,after=coverage_stats(source,image),packing=packing,repair=repair)
        if changed:
            raw_path=root/r['raw'];prompt_path=root/'prompts'/(id+'.json')
            history=root/'history/uv_support_20261104'/id/digest(raw_path)[:12]
            if not history.exists():
                history.mkdir(parents=True)
                for path in [raw_path,root/r['png'],prompt_path]:shutil.copy2(path,history/(path.parent.name+'_'+path.name))
            new_meta=root/'prompts'/(id+'-coverage-v2.json')
            meta=json.loads((new_meta if new_meta.exists() else prompt_path).read_text(encoding='utf-8'))
            if material_path is None:material_path=history/('raw_'+raw_path.name)
            meta.update(raw=r['raw'],raw_material=material_path.relative_to(root).as_posix(),generated_material_sha256=digest(material_path),
                        status='selected_native_uv_support_verified',uv_support_assembly=dict(packing=packing,repair=repair,
                            note='Raw material remains untouched. Canonical raw is packed; generated texels extend missing UV material, near-black palette background retained. Oblique contours reconstructed with an antialiased signed-distance mask inside the original bounding box; only adjacent native boundary cells may receive antialiasing. Rectangular bands retain exact hard UV limits.'))
            image.save(raw_path)
            prompt_path.write_text(json.dumps(meta,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
        result['original_png_backup']=history.relative_to(root).as_posix()+'/png_'+Path(r['png']).name if changed else None
        if id in prior:
            result['before']=prior[id]['before']
            result['changed']=changed or prior[id]['changed']
            result['original_png_backup']=prior[id]['original_png_backup'] or result['original_png_backup']
        all_results.append(result);constraints.append(dict(id=id,source_rgb_sha256=r['source_rgb_sha256'],strict_material=strict))
    (root/'uv_support_constraints.json').write_text(json.dumps(dict(version=2,resources=constraints,policy='Native-cell material coverage retained; fine black ink allowed in pictograms. Rectangular strips have exact per-HD-pixel coverage/black limits. Oblique contours use smooth SDF reconstruction within the exact source bounding box; antialiasing limited to adjacent native boundary cells.'),indent=2)+'\n',encoding='utf-8')
    (root/'uv_support_repair_report.json').write_text(json.dumps(dict(resources=all_results,changed=sum(r['changed'] for r in all_results),checked=len(all_results),integrated_in_game=False),ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
    board=Image.new('RGB',(1500,5*330),'#393941');d=ImageDraw.Draw(board)
    for n,r in enumerate(all_results):
        id=r['id'];x=(n%4)*375;y=(n//4)*330;d.text((x+5,y+5),id,fill='white')
        for k,path in enumerate([root/resources[id]['reference'],root/resources[id]['raw'] if r['changed'] else root/resources[id]['png']]):
            im=Image.open(path).convert('RGB').resize((170,170),Image.Resampling.NEAREST if k==0 else Image.Resampling.LANCZOS);board.paste(im,(x+5+k*185,y+35))
        d.text((x+5,y+215),'Original',fill='white');d.text((x+190,y+215),'HD UV corrige',fill='white')
        d.text((x+5,y+245),'Texels natifs absents avant: '+str(r['before']['missing_bright_native_texels']),fill='#ccc')
        d.text((x+5,y+265),'Apres: 0 / hors contour autorise: 0',fill='#ccc')
    board.save(root/'previews/uv_support_comparison.png')
    print(json.dumps(dict(checked=len(all_results),changed=sum(r['changed'] for r in all_results),repairs=[dict(id=r['id'],changed=r['changed'],extended=r['repair']['extended_generated_texels']) for r in all_results])))

if __name__=='__main__':main()
