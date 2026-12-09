"""Normalize individual generated PNGs and rebuild effect pages without moving UVs."""
from pathlib import Path
import argparse,hashlib,json,math,shutil
import numpy as np
from html import escape
from PIL import Image,ImageDraw,ImageOps
from prepare_non_level_completion import REPO,OUT
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def generated_export(reference,raw,size):
    source=Image.open(reference).convert('RGBA');image=Image.open(raw).convert('RGBA')
    source_box=source.getchannel('A').getbbox()
    box=image.getchannel('A').point(lambda a:255 if a>12 else 0).getbbox()
    assert source_box and box,(reference,raw)
    sx=size[0]/source.width;sy=size[1]/source.height
    dest=tuple(round(v*(sx if k%2==0 else sy)) for k,v in enumerate(source_box))
    cropped=image.crop(box);scaled=ImageOps.contain(cropped,(dest[2]-dest[0],dest[3]-dest[1]),Image.Resampling.LANCZOS)
    out=Image.new('RGBA',size);xy=(dest[0]+(dest[2]-dest[0]-scaled.width)//2,dest[1]+(dest[3]-dest[1]-scaled.height)//2);out.paste(scaled,xy)
    return out,dict(generated_alpha_crop=list(box),native_alpha_box=list(source_box),uniform_scale_size=list(scaled.size),destination=list(xy),axis_stretch=False)
def main():
    parser=argparse.ArgumentParser();parser.add_argument('--require-complete',action='store_true');args=parser.parse_args()
    manifest=json.loads((OUT/'manifest.json').read_text(encoding='utf-8'));tasks=json.loads((OUT/'generation_tasks.json').read_text(encoding='utf-8'))
    available={};pending=[]
    for t in tasks:
        raw=OUT/t['raw'];prompt=OUT/'prompts'/(t['id']+'.json')
        if not raw.exists() or not prompt.exists():pending.append(t['id']);continue
        size=(1024,1024) if t['kind']=='effect_tile' else tuple(next(r['target_size'] for r in manifest['resources'] if r['id']==t['id']))
        png=OUT/'png'/(t['id']+'.png');meta=json.loads(prompt.read_text(encoding='utf-8'));stamp=sha(raw)
        revision_path=OUT/'prompts'/(t['id']+'-emblem-v2.json')
        if revision_path.exists():
            backup=OUT/'history/trophy_emblem'/t['id']/'previous_png.png'
            if not backup.exists():
                prior=OUT/'history/trophy_emblem'/t['id']/'previous_raw.png'
                previous,_=generated_export(OUT/t['reference'],prior,size);previous.save(backup)
            revision=json.loads(revision_path.read_text(encoding='utf-8'));revision['edit_inputs'][0]=backup.relative_to(OUT).as_posix()
            revision_path.write_text(json.dumps(revision,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
            meta['emblem_revision']=revision;meta['prompt']=revision['prompt']
        if not png.exists() or meta.get('exported_raw_sha256')!=stamp or (t['kind']=='effect_tile' and meta.get('effect_mask_version')!=3):
            if meta.get('packed_joint_tile'):
                im=Image.open(raw).convert('RGBA');assert im.size==size
                packing=dict(joint_master=meta['joint_master'],slice=meta['joint_slice'],axis_stretch=False,native_contour='complete sprites assembled once, sliced without separate tile normalization')
            else:im,packing=generated_export(OUT/t['reference'],raw,size)
            im.save(png)
            if t['kind']=='effect_tile' and Path(t['source']).stem.upper()=='DIVSPR' and not meta.get('packed_joint_tile'):
                from scipy.ndimage import distance_transform_edt
                source_mask=np.asarray(Image.open(OUT/t['reference']).getchannel('A'))>0
                field=(distance_transform_edt(source_mask)-distance_transform_edt(~source_mask)).astype('float32')
                field=np.asarray(Image.fromarray(field).resize(size,Image.Resampling.BICUBIC));limit=np.clip(field*16+.5,0,1)
                a=np.array(im);a[:,:,3]=np.rint(a[:,:,3]*limit).astype('uint8');im=Image.fromarray(a);im.save(png)
                packing['native_contour']='smooth signed-distance support for separate geometric motifs'
            if t['kind']=='effect_tile':
                meta['effect_mask_version']=3
                if Path(t['source']).stem.upper()!='DIVSPR':packing['native_contour']='exact native occupied bounding box; generated continuous alpha retained instead of enlarging original particle dithering'
            meta.update(exported_raw_sha256=stamp,png=png.relative_to(OUT).as_posix(),png_sha256=sha(png),packing=packing,status='exported_requires_visual_review');prompt.write_text(json.dumps(meta,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
        if revision_path.exists():prompt.write_text(json.dumps(meta,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
        available[t['id']]=png
    for r in manifest['resources']:
        if r['kind']=='interface':
            png=OUT/r['png']
            if png.exists():r.update(status='exported',png_sha256=sha(png))
            continue
        missing=[p['asset'] for p in r['placements'] if not p.get('empty') and p['asset'] not in available]
        if missing:r.update(status='pending_tiles',pending_tiles=missing);continue
        atlas=Image.new('RGBA',(4096,4096))
        for p in r['placements']:
            if p.get('empty'):continue
            tile=Image.open(available[p['asset']]).convert('RGBA');cell=p['cell'];atlas.paste(tile,(cell%4*1024,cell//4*1024))
        # The runtime deliberately preserves these TEX arrows when it loads
        # DIVSPR.TFX, so its HD page must preserve the identical rectangle too.
        if r['id']=='effect_divspr_tfx':
            original=next(s for s in manifest['resources'] if s['id']=='effect_divspr_tex')
            original_path=OUT/original['png']
            if not original_path.exists():r['status']='pending_tex_arrows';continue
            native=(31,112,96,160);rect=tuple(v*16 for v in native)
            atlas.paste(Image.open(original_path).convert('RGBA').crop(rect),rect[:2]);r['preserved_tex_arrows_rect']=list(native)
        target=OUT/r['png'];atlas.save(target);r.update(status='assembled',png_sha256=sha(target))
    manifest.update(completed=sum(r['status'] in ['exported','assembled'] for r in manifest['resources']),pending_generation=pending)
    (OUT/'manifest.json').write_text(json.dumps(manifest,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
    # Compact pages let a reviewer inspect every generated unit against source.
    for start in range(0,len(tasks),24):
        batch=tasks[start:start+24];board=Image.new('RGB',(1600,math.ceil(len(batch)/4)*260),'#34343d');d=ImageDraw.Draw(board)
        for i,t in enumerate(batch):
            x=i%4*400;y=i//4*260;d.text((x+5,y+5),t['id'],fill='white')
            for k,path in enumerate([OUT/t['reference'],available.get(t['id'])]):
                if path is None:continue
                im=Image.open(path).convert('RGBA');im=ImageOps.contain(im,(188,205),Image.Resampling.NEAREST if k==0 else Image.Resampling.LANCZOS);board.paste(im,(x+5+k*198+(188-im.width)//2,y+30),im)
            d.text((x+5,y+238),'Original',fill='#ccc');d.text((x+205,y+238),'HD',fill='#ccc')
        board.save(OUT/f'previews/comparison_{start//24:02d}.png')
    cards=[]
    for r in manifest['resources']:
        figures=[]
        for label,key in [('Original','reference'),('PNG HD','png')]:
            if (OUT/r[key]).exists():figures.append('<figure><a href="'+escape(r[key])+'"><img loading="lazy" src="'+escape(r[key])+'"></a><figcaption>'+label+'</figcaption></figure>')
        cards.append('<article><h2>'+escape(r['title'])+'</h2><p>'+escape(r['source'])+'</p><div>'+''.join(figures)+'</div></article>')
    style='body{background:#24242b;color:#eee;font:15px system-ui;margin:24px}main{display:grid;grid-template-columns:repeat(auto-fit,minmax(400px,1fr));gap:16px}article{background:#35353e;padding:16px;border-radius:10px}article div{display:flex;gap:12px}h2{font-size:17px}figure{margin:0;flex:1;min-width:0}img{width:100%;height:230px;object-fit:contain}figure:first-child img{image-rendering:pixelated}figcaption{text-align:center;margin:8px}a{color:#9ddaff}'
    (OUT/'index.html').write_text('<!doctype html><meta charset="utf-8"><title>Complement HD hors niveaux</title><style>'+style+'</style><h1>Complement HD hors niveaux</h1><p>'+str(manifest['completed'])+' / 117 ressources exportees. Originaux et PNG HD ; cliquer pour ouvrir le fichier. Les cases individuelles des effets sont egalement disponibles dans png/.</p><main>'+''.join(cards)+'</main>',encoding='utf-8')
    result=dict(completed=manifest['completed'],expected=len(manifest['resources']),generated=len(available),generation_tasks=len(tasks),pending=len(pending));print(json.dumps(result))
    if args.require_complete:assert not pending and manifest['completed']==len(manifest['resources']),result
if __name__=='__main__':main()
