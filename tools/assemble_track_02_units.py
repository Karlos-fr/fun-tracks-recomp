"""Export Gold Rush PNGs with native band coverage; never installs a game pack."""
import argparse,hashlib,json,math
from pathlib import Path
from html import escape
import numpy as np
from scipy import ndimage
from PIL import Image,ImageDraw,ImageOps
from prepare_track_02_units import OUT,REPO,GAME,sha,pack_snapshot
from track_uv_support import enforce_native_support,coverage_stats
FOLIAGE={'base_p05_c02','base_p05_c11','base_p06_c01'}|{f'base_p10_c{i:02d}' for i in range(12,16)}|{f'base_p11_c{i:02d}' for i in range(4,8)}
def rgb_image(path):
    im=Image.open(path).convert('RGBA')
    return Image.alpha_composite(Image.new('RGBA',im.size,(0,0,0,255)),im).convert('RGB')
def pack_material(source,raw,layout):
    if not layout:return raw.resize((source.width*16,source.height*16),Image.Resampling.LANCZOS)
    if 'regions' in layout:
        out=Image.new('RGB',(source.width*16,source.height*16))
        for region in layout['regions']:
            x0,y0,x1,y1=region['native_destination']
            material=raw.crop(tuple(region['raw_crop']))
            material=material.resize(((x1-x0)*16,(y1-y0)*16),Image.Resampling.LANCZOS)
            out.paste(material,(x0*16,y0*16))
        return out
    if 'raw_crop' in layout:
        raw=raw.crop(tuple(layout['raw_crop']))
    logical=layout['logical_canvas'];padded=ImageOps.fit(raw,(logical[0]*16,logical[1]*16),Image.Resampling.LANCZOS)
    crop=tuple(v*16 for v in layout['crop']);dest=layout['native_destination'];out=Image.new('RGB',(source.width*16,source.height*16))
    out.paste(padded.crop(crop),(dest[0]*16,dest[1]*16));return out
def constrain(source,image,strict=False,foliage=False):
    before=coverage_stats(source,image)
    if strict:
        out,repair=enforce_native_support(source,image,True)
    else:
        original=np.asarray(source);support=original.max(axis=2)>0
        if foliage:support=ndimage.binary_closing(support,iterations=1,border_value=1)
        # Zero-valued ink inside a material is not an exterior UV void.
        support=ndimage.binary_fill_holes(support)
        a=np.array(image);bbox=source.getbbox()
        if bbox and not support.all():
            field=(ndimage.distance_transform_edt(support)-ndimage.distance_transform_edt(~support)).astype('float32')
            field=np.asarray(Image.fromarray(field).resize(image.size,Image.Resampling.BICUBIC));alpha=np.clip(field*16+.5,0,1)
            x0,y0,x1,y1=[v*16 for v in bbox];bounds=np.zeros(alpha.shape,bool);bounds[y0:y1,x0:x1]=True
            a=np.rint(a*alpha[:,:,None]*bounds[:,:,None]).astype('uint8')
        # Guard missing material at the native sampling resolution without
        # painting bright source pixels into the generated drawing.
        cell=np.asarray(Image.fromarray(a).resize(source.size,Image.Resampling.BOX)).max(axis=2)
        holes=(original.max(axis=2)>8)&(cell<=8)
        hd=np.asarray(Image.fromarray(holes.astype('uint8')*255).resize(image.size,Image.Resampling.NEAREST))>0
        a[hd]=np.maximum(a[hd],np.array([9,9,9],dtype='uint8'))
        near=(original.max(axis=2)>0)&(original.max(axis=2)<=8)&(cell==0)
        near_hd=np.asarray(Image.fromarray(near.astype('uint8')*255).resize(image.size,Image.Resampling.NEAREST))>0
        guide=np.asarray(source.resize(image.size,Image.Resampling.NEAREST));a[near_hd]=np.maximum(a[near_hd],guide[near_hd])
        out=Image.fromarray(a);repair=dict(missing_native_material_cells_neutralized=int(holes.sum()),foliage_dither_closed=foliage,exterior_mask='hole-filled original support, smooth SDF within source bounding box')
    after=coverage_stats(source,out)
    assert after['missing_bright_native_texels']==0 and after['missing_used_native_texels']==0,after
    if strict:assert after['missing_bright_hd_pixels']==0 and after['missing_used_hd_pixels']==0 and after['outside_native_zero_hd_pixels']==0,after
    return out,dict(before=before,after=after,strict_material=strict,repair=repair)
def main(default_output=OUT):
    parser=argparse.ArgumentParser()
    parser.add_argument('--require-complete',action='store_true')
    parser.add_argument('--directory',type=Path,default=default_output)
    args=parser.parse_args()
    OUT=args.directory.resolve()
    manifest=json.loads((OUT/'manifest.json').read_text(encoding='utf-8'));rows={r['id']:r for r in manifest['resources']};groups=json.loads((OUT/'joint_groups.json').read_text(encoding='utf-8'))
    track_name=escape(manifest['track_name'])
    foliage=FOLIAGE if manifest['track_index']==1 else set()
    for g in groups:
        raw=OUT/g['raw'];prompt=OUT/g.get('prompt','prompts/'+g['id']+'.json')
        if not raw.exists() or not prompt.exists():continue
        stamp=sha(raw);packed_path=OUT/'raw'/(g['id']+'-packed.png')
        if g.get('selected_material_sha256')!=stamp or not packed_path.exists() or any(not (OUT/rows[id]['png']).exists() for id in g['ids']):
            source=Image.open(OUT/g['reference']).convert('RGB');im=pack_material(source,rgb_image(raw),g.get('material_layout'))
            strict=bool((np.asarray(source).max(axis=2)>8).all() or g['name']=='cave_band')
            im,checks=constrain(source,im,strict);im.save(packed_path);g.update(selected_material_sha256=stamp,packed=packed_path.relative_to(OUT).as_posix(),packed_sha256=sha(packed_path),coverage=checks)
            for i,id in enumerate(g['ids']):
                r=rows[id];piece=im.crop((i*1024,0,(i+1)*1024,1024));piece.save(OUT/r['png'])
                r.update(status='exported',method='joint_imagegen_master_slice',material_sha256=stamp,png_sha256=sha(OUT/r['png']),joint_slice=[i*1024,0,(i+1)*1024,1024],coverage=coverage_stats(Image.open(OUT/r['reference']).convert('RGB'),piece))
    for r in rows.values():
        if 'joint_group' in r:continue
        source=Image.open(OUT/r['reference']).convert('RGB');target=OUT/r['png']
        if r['method']=='exact_solid_colour':
            colour=tuple(r['solid_colour'])
            image=Image.new('RGB',(1024,1024),colour if 'solid_rect' not in r else (0,0,0))
            if 'solid_rect' in r:
                image.paste(colour,tuple(v*16 for v in r['solid_rect']))
            image.save(target);r.update(status='exported',png_sha256=sha(target));continue
        if r['method']=='reuse_exact_native_match':
            raw=REPO/r['reused_master'];stamp=sha(raw)
        else:
            raw=OUT/r['raw'];prompt=OUT/'prompts'/(r['id']+'.json')
            if not raw.exists() or not prompt.exists():continue
            stamp=sha(raw)
        if r.get('material_sha256')==stamp and target.exists():continue
        im=pack_material(source,rgb_image(raw),r.get('material_layout'));im,checks=constrain(source,im,r['strict_material'],r['id'] in foliage)
        im.save(target);r.update(status='exported',material_sha256=stamp,png_sha256=sha(target),coverage=checks)
    exported={id:r for id,r in rows.items() if r['status']=='exported'};atlas_count=0
    for page in manifest['pages']:
        slots=[s for s in manifest['placements'] if s['variant']==page['variant'] and s['page']==page['page']]
        if any(s['asset'] not in exported for s in slots):continue
        stamp=hashlib.sha256(''.join(rows[s['asset']]['png_sha256'] for s in slots).encode()).hexdigest();target=OUT/page['output']
        if page.get('assembly_stamp')!=stamp or not target.exists():
            atlas=Image.new('RGB',(4096,4096))
            for s in slots:atlas.paste(Image.open(OUT/rows[s['asset']]['png']),tuple(s['target_rect'][:2]))
            atlas.save(target);page.update(assembly_stamp=stamp,png_sha256=sha(target))
        atlas_count+=1
        board=Image.new('RGB',(1440,4*245),'#35353d');d=ImageDraw.Draw(board)
        for s in slots:
            i=s['cell'];x=i%4*360;y=i//4*245;id=s['asset'];d.text((x+4,y+4),id,fill='white')
            for k,path in enumerate([OUT/rows[id]['reference'],OUT/rows[id]['png']]):board.paste(Image.open(path).resize((168,168),Image.Resampling.NEAREST if k==0 else Image.Resampling.LANCZOS),(x+4+k*178,y+30))
            d.text((x+4,y+210),'Original',fill='#ccc');d.text((x+182,y+210),'HD',fill='#ccc')
        board.save(OUT/f"previews/comparison_{page['variant']}_p{page['page']:02d}.png")
    manifest.update(completed_units=len(exported),assembled_pages=atlas_count,integrated=False)
    (OUT/'manifest.json').write_text(json.dumps(manifest,ensure_ascii=False,indent=2)+'\n',encoding='utf-8');(OUT/'joint_groups.json').write_text(json.dumps(groups,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
    cards=[]
    for r in rows.values():
        images=''.join('<figure><a href="'+escape(r[k])+'"><img loading="lazy" src="'+escape(r[k])+'"></a><figcaption>'+label+'</figcaption></figure>' for k,label in [('reference','Original'),('png','PNG 1024 x 1024')] if (OUT/r[k]).exists())
        note='<p>'+escape(r.get('review_note',''))+'</p>' if r.get('review_note') else ''
        cards.append('<article><h2>'+r['id']+'</h2>'+note+'<div>'+images+'</div></article>')
    css='body{background:#24242b;color:#eee;font:15px system-ui;margin:24px}main{display:grid;grid-template-columns:repeat(auto-fit,minmax(370px,1fr));gap:14px}article{background:#35353e;padding:14px}article div{display:flex;gap:10px}figure{margin:0;flex:1;min-width:0}img{width:100%;height:190px;object-fit:contain}figure:first-child img{image-rendering:pixelated}h2{font-size:16px}figcaption{text-align:center;margin:8px}'
    notice='<p>Export partiel. Voir remaining_tasks.json pour les textures restantes.</p>' if len(exported)<len(rows) else ''
    (OUT/'index.html').write_text('<!doctype html><meta charset="utf-8"><title>'+track_name+' HD</title><style>'+css+'</style><h1>'+track_name+' - PNG HD unitaires</h1><p>'+str(len(exported))+' / '+str(len(rows))+' textures. Aucun fichier installe dans le jeu. Atlas de controle uniquement.</p>'+notice+'<main>'+''.join(cards)+'</main>',encoding='utf-8')
    result=dict(completed=len(exported),expected=len(rows),remaining=len(rows)-len(exported),complete=len(exported)==len(rows),atlases=atlas_count,expected_atlases=len(manifest['pages']),visual_revisions=[r['id'] for r in rows.values() if r.get('visual_review')=='needs_revision'],integrated=False)
    (OUT/'quality_report.json').write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8');print(json.dumps(result))
    if args.require_complete:assert len(exported)==len(rows) and atlas_count==len(manifest['pages']),result
if __name__=='__main__':main()
