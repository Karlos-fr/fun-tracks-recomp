"""Normalise les sorties ImageGen et assemble les atlas x16 sans changer les UV."""
from pathlib import Path
from html import escape
import argparse,hashlib,json
from PIL import Image,ImageDraw,ImageChops,ImageFilter
from track_uv_support import coverage_stats
ROOT=Path(__file__).resolve().parents[1]/'assets/tracks_png/01_moosejaw_falls_units'

def digest(path): return hashlib.sha256(path.read_bytes()).hexdigest()

def mean_error(a,b):
    difference=ImageChops.difference(a,b)
    return sum(sum(v) for v in difference.get_flattened_data())/(a.width*a.height*3)

def main():
    ap=argparse.ArgumentParser()
    ap.add_argument('--root',type=Path,default=ROOT)
    args=ap.parse_args(); root=args.root
    manifest=json.loads((root/'manifest.json').read_text(encoding='utf-8'))
    constraint_file=root/'uv_support_constraints.json'
    constraints={r['id']:r for r in json.loads(constraint_file.read_text(encoding='utf-8'))['resources']} if constraint_file.exists() else {}
    alerts=[]; flagged=[]; completed=0; exported={}
    for r in manifest['resources']:
        raw=root/r['raw']; provenance=root/'prompts'/(r['id']+'.json'); target=root/r['png']
        if not raw.exists() or not provenance.exists(): continue
        meta=json.loads(provenance.read_text(encoding='utf-8'))
        assert meta['tool']=='image_gen.imagegen (outil intégré)',r['id']
        im=Image.open(raw); im.load()
        if im.format!='PNG' or im.width!=im.height or im.width<1024:
            alerts.append(r['id']+' : format/résolution brute à revoir'); continue
        if 'A' in im.getbands() and im.getchannel('A').getextrema()[0]!=255:
            alerts.append(r['id']+' : alpha inattendu pour cette texture opaque'); continue
        raw_hash=digest(raw)
        previous_checks=r.get('checks',{})
        visual_review=(previous_checks.get('visual_review')
            if previous_checks.get('exported_raw_sha256')==raw_hash else None)
        if not target.exists() or r.get('checks',{}).get('exported_raw_sha256')!=raw_hash:
            # Export technique pour un facteur entier de 16 ; le brut génératif reste intact.
            normalized=im.convert('RGB').resize((1024,1024),Image.Resampling.LANCZOS)
            temp=target.with_suffix('.tmp.png'); normalized.save(temp); temp.replace(target)
        image=Image.open(target).convert('RGB'); assert image.size==(1024,1024)
        original=Image.open(root/r['reference']).convert('RGB')
        small=image.resize((64,64),Image.Resampling.BOX)
        error=mean_error(original,small)
        edges=[(0,0,64,1),(0,63,64,64),(0,0,1,64),(63,0,64,64)]
        edge_error=sum(mean_error(original.crop(b),small.crop(b)) for b in edges)/4
        mask_image=Image.new('L',(64,64)); mask_image.putdata([255 if max(p)==0 else 0 for p in original.get_flattened_data()])
        mask=list(mask_image.filter(ImageFilter.MinFilter(3)).get_flattened_data())
        total=sum(v>0 for v in mask); leaks=sum(v>0 and max(p)>32 for v,p in zip(mask,small.get_flattened_data()))
        fraction=leaks/total if total else 0
        if error>40 or edge_error>50 or fraction>.15: flagged.append(r['id'])
        r.update(status='generated_exported',checks=dict(raw_size=list(im.size),export_size=[1024,1024],
            exported_raw_sha256=raw_hash,png_sha256=digest(target),native_rgb_mae=error,edge_rgb_mae=edge_error,
            black_region_leak_fraction=fraction,visual_review=visual_review or 'requires comparison; metrics do not certify fidelity'))
        if r['id'] in constraints:
            constraint=constraints[r['id']]
            assert hashlib.sha256(original.tobytes()).hexdigest()==constraint['source_rgb_sha256'],r['id']
            coverage=coverage_stats(original,image);r['checks']['uv_support']=coverage
            required=['missing_used_native_texels','missing_bright_native_texels','outside_native_tolerance_hd_pixels']
            if constraint['strict_material']:required+=['missing_used_hd_pixels','missing_bright_hd_pixels','outside_native_zero_hd_pixels']
            if any(coverage[key] for key in required):alerts.append(r['id']+' : native UV support regression')
        exported[r['id']]=r; completed+=1
    if (root/'flag_pair_constraints.json').exists():
        from select_joint_start_flag import verify_pair
        verify_pair(root,exported)
    atlas_count=0
    for page in manifest['pages']:
        slots=[p for p in manifest['placements'] if p['page']==page['page'] and p['variant']==page['variant']]
        assert len(slots)==16
        if any(s['asset'] not in exported for s in slots): page['status']='pending_units'; continue
        stamp=hashlib.sha256(''.join(exported[s['asset']]['checks']['png_sha256'] for s in slots).encode()).hexdigest()
        target=root/page['output']
        if not target.exists() or page.get('assembly_stamp')!=stamp:
            atlas=Image.new('RGB',(4096,4096))
            for s in slots:
                x,y,w,h=s['target_rect']; assert w==h==1024 and 0<=x<=3072 and 0<=y<=3072
                tile=Image.open(root/exported[s['asset']]['png']).convert('RGB'); atlas.paste(tile,(x,y))
            # Vérification exacte de chaque case après composition, avant écriture.
            for s in slots:
                x,y,w,h=s['target_rect']; tile=Image.open(root/exported[s['asset']]['png']).convert('RGB')
                assert atlas.crop((x,y,x+w,y+h)).tobytes()==tile.tobytes(),s['asset']
            temp=target.with_suffix('.tmp.png'); atlas.save(temp); temp.replace(target)
            page['assembly_stamp']=stamp; page['png_sha256']=digest(target)
        page['status']='assembled_pixel_verified'; atlas_count+=1
    for page in manifest['pages']:
        slots=[p for p in manifest['placements'] if p['page']==page['page'] and p['variant']==page['variant']]
        if not any(s['asset'] in exported for s in slots): continue
        board=Image.new('RGB',(1360,4*220),'#303038'); draw=ImageDraw.Draw(board)
        for s in slots:
            c=s['cell']; x=(c%4)*340; y=(c//4)*220; draw.text((x+5,y+5),s['asset'],fill='white')
            source=root/'references/units'/(s['asset']+'.png')
            original=Image.open(source).convert('RGB').resize((150,150),Image.Resampling.NEAREST); board.paste(original,(x+5,y+28))
            if s['asset'] in exported:
                hd=Image.open(root/exported[s['asset']]['png']).convert('RGB').resize((150,150),Image.Resampling.LANCZOS); board.paste(hd,(x+175,y+28))
            draw.text((x+5,y+190),'Original',fill='#ccc');draw.text((x+175,y+190),'PNG ImageGen',fill='#ccc')
        board.save(root/'previews'/f"comparison_{page['variant']}_p{page['page']:02d}.png")
    articles=[]
    for r in manifest['resources']:
        fig=f'<figure><img loading="lazy" src="{escape(r["reference"])}"><figcaption>Original 64 × 64</figcaption></figure>'
        if r['id'] in exported: fig+=f'<figure><a href="{escape(r["raw"])}"><img loading="lazy" src="{escape(r["png"])}"></a><figcaption>ImageGen — export 1024 × 1024</figcaption></figure>'
        articles.append(f'<article><h2>{escape(r["id"])}</h2><div>{fig}</div></article>')
    style='body{background:#202027;color:#eee;font:16px system-ui;margin:28px}main{display:grid;grid-template-columns:repeat(auto-fit,minmax(360px,1fr));gap:14px}article{background:#303038;border-radius:10px;padding:14px}h2{font-size:16px}article div{display:flex;gap:10px}figure{margin:0;flex:1;min-width:0}img{width:100%;height:180px;object-fit:contain}figure:first-child img{image-rendering:pixelated}figcaption{font-size:12px;text-align:center;margin-top:8px}a{color:#8cd0ff}'
    page='<!doctype html><meta charset="utf-8"><title>Moosejaw Falls — textures unitaires</title><style>'+style+'</style><h1>Moosejaw Falls — textures unitaires</h1><p>'+str(completed)+' / '+str(len(manifest['resources']))+' textures générées, '+str(atlas_count)+' / 17 atlas 4096 × 4096 assemblés. Cliquer une image HD ouvre le brut génératif. Lot non installé : conditionnement en pack et validation en jeu restent à faire, notamment pour les pages animées et les variantes 3DFX.</p><main>'+''.join(articles)+'</main>'
    (root/'index.html').write_text(page,encoding='utf-8')
    manifest['completed_units']=completed; manifest['assembled_pages']=atlas_count
    (root/'manifest.json').write_text(json.dumps(manifest,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
    report=dict(completed=completed,expected=len(manifest['resources']),assembled=atlas_count,expected_atlases=17,
        uv_support_constraints_checked=len(constraints),
        alerts=alerts,flagged_units=flagged,atlas_size=4096,unit_size=1024,
        assembly_validation='chaque case assemblée est identique pixel par pixel à son export unitaire',
        limits='La fidélité à la source, les raccords et les animations doivent aussi être vérifiés visuellement et dans le moteur.',integrated=False)
    (root/'quality_report.json').write_text(json.dumps(report,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
    print(json.dumps(report,ensure_ascii=False))
if __name__=='__main__': main()
