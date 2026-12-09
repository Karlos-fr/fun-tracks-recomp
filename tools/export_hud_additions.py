"""Pack generated HUD sprites into their original canvas geometry, without stretching."""
from pathlib import Path
from html import escape
import hashlib,json,math
import numpy as np
from PIL import Image,ImageDraw,ImageOps
ROOT=Path(__file__).resolve().parents[1]/'assets/hud_additions_png'

def digest(path):return hashlib.sha256(path.read_bytes()).hexdigest()

def opaque_bbox(image,threshold=24):
    return image.getchannel('A').point(lambda v:255 if v>=threshold else 0).getbbox()

def main():
    manifest=json.loads((ROOT/'manifest.json').read_text(encoding='utf-8'));articles=[];warnings=[];complete=0
    for r in manifest['resources']:
        source=Image.open(ROOT/r['reference']).convert('RGBA');target=ROOT/r['png'];target.parent.mkdir(parents=True,exist_ok=True)
        r['prompt']=r.get('prompt','prompts/'+r['id']+'.json')
        if source.getchannel('A').getbbox() is None:
            image=Image.new('RGBA',tuple(r['target_size']));r['method']='Empty native slot: transparent canvas, no generation'
            r['raw']=None;r['prompt']=None
        elif r['id'].startswith('pursuit_scale'):
            # These are axis-aligned one-pixel lines/end caps, with no material
            # to hallucinate. Integer packing preserves their exact geometry.
            image=source.resize(tuple(r['target_size']),Image.Resampling.NEAREST)
            r['method']='Exact geometric PNG of native straight scale; no AI material required'
            r['raw']=None;r['prompt']=None
        elif (ROOT/r['raw']).exists():
            raw=Image.open(ROOT/r['raw']);raw.load()
            if r.get('opaque_material_alpha_master'):
                alpha_path=ROOT/r['opaque_material_alpha_master']
                master=Image.open(alpha_path).convert('RGBA')
                template_source=Image.open(ROOT/'references/signs/sign_09.png').getchannel('A')
                assert source.getchannel('A').tobytes()==template_source.tobytes()
                raw=raw.convert('RGBA');raw.putalpha(master.getchannel('A').resize(raw.size,Image.Resampling.LANCZOS))
                r['alpha_master_sha256']=digest(alpha_path)
            assert raw.mode=='RGBA',r['id']
            extrema=raw.getchannel('A').getextrema()
            assert extrema[0]==0 and extrema[1]>=250,(r['id'],extrema)
            sb=source.getchannel('A').getbbox();rb=opaque_bbox(raw);assert sb and rb
            # Crop only transparent model margins, retaining antialiasing fringe.
            rb=(max(0,rb[0]-2),max(0,rb[1]-2),min(raw.width,rb[2]+2),min(raw.height,rb[3]+2))
            destination=tuple(v*r['scale'] for v in sb);w=destination[2]-destination[0];h=destination[3]-destination[1]
            crop=raw.crop(rb);scale=min(w/crop.width,h/crop.height)
            scaled=crop.resize((max(1,round(crop.width*scale)),max(1,round(crop.height*scale))),Image.Resampling.LANCZOS)
            image=Image.new('RGBA',tuple(r['target_size']));xy=(destination[0]+(w-scaled.width)//2,destination[1]+(h-scaled.height)//2)
            image.alpha_composite(scaled,xy)
            r.update(raw_size=list(raw.size),raw_sha256=digest(ROOT/r['raw']),method='ImageGen; transparent-margin crop, uniform scale, original native-canvas placement',
                     packing=dict(raw_crop=list(rb),native_opaque_bbox=list(sb),scaled_size=list(scaled.size),destination=list(xy),nonuniform_stretch=False))
            aspect_error=abs(math.log((crop.width/crop.height)/(w/h)))
            r['source_to_generated_bbox_aspect_log_error']=aspect_error
            if aspect_error>.25:warnings.append(r['id']+': silhouette aspect differs by more than 28%; see comparison')
        else:
            warnings.append(r['id']+': missing generation');continue
        if r['group']=='start_lights' and r['id']!='start_0':
            # All four native states share one housing. Composite only the UV
            # pixels that change illumination; retain the generated off housing.
            base_id='start_1' if r['id']=='start_2' else 'start_0'
            off=Image.open(ROOT/f'png/start_lights/{base_id}.png').convert('RGBA')
            original_off=Image.open(ROOT/f'references/start_lights/{base_id}.png').convert('RGBA')
            native_change=np.any(np.asarray(source)!=np.asarray(original_off),axis=2)
            mask=Image.fromarray(native_change.astype('uint8')*255).resize(image.size,Image.Resampling.LANCZOS)
            image=Image.composite(image,off,mask);image.putalpha(off.getchannel('A'))
            r['shared_housing']='start_0';r['lighting_base']=base_id
            r['lighting_mask']='Native RGBA difference versus lighting_base, uniformly scaled; only changed generated lit lenses composited. Red lens retained unchanged from state 1 to state 2.'
        image.save(target);reopened=Image.open(target);reopened.load()
        assert reopened.mode=='RGBA' and list(reopened.size)==r['target_size']
        r['png_sha256']=digest(target);r['status']='exported_empty' if source.getchannel('A').getbbox() is None else 'exported'
        r['alpha_extrema']=list(image.getchannel('A').getextrema())
        if r['group']=='signs':
            small=np.asarray(image.resize(tuple(r['native_size']),Image.Resampling.BOX));center=small[12:44,12:44]
            r['interior_alpha_hole_fraction']=float((center[:,:,3]<240).mean())
            rgb=center[:,:,:3].astype(float);grey=(rgb.max(axis=2)>40)&(rgb.max(axis=2)-rgb.min(axis=2)<20)&(rgb.max(axis=2)<180)
            r['interior_grey_fraction']=float(grey.mean())
            if r['interior_alpha_hole_fraction']>.01:warnings.append(r['id']+': interior alpha holes')
            if r['id'] in ['sign_00','sign_01','sign_09'] and r['interior_grey_fraction']>.02:warnings.append(r['id']+': grey patches in green face')
        board=Image.new('RGB',(1300,470),'#393941');draw=ImageDraw.Draw(board)
        for i,(im,label) in enumerate([(source,'ORIGINAL'),(image,'PNG HD')]):
            im=ImageOps.contain(im,(620,390),Image.Resampling.NEAREST if i==0 else Image.Resampling.LANCZOS)
            draw.text((10+i*650,10),label+' - '+r.get('display_name',r['id']),fill='white');board.paste(im,(10+i*650+(620-im.width)//2,50+(390-im.height)//2),im)
        comparison='previews/'+r['id']+'_comparison.png';board.save(ROOT/comparison);r['comparison']=comparison
        articles.append(f'<article><h2>{escape(r.get("display_name",r["id"]))}</h2><p>{escape(r["source"])} — {r["source_rect"]}</p><a href="{r["png"]}"><img src="{comparison}" loading="lazy"></a><p><a href="{r["png"]}">PNG HD</a> — {r["target_size"][0]} × {r["target_size"][1]}</p></article>');complete+=1
    fonts=json.loads((ROOT/'fonts/metrics.json').read_text(encoding='utf-8')) if (ROOT/'fonts/metrics.json').exists() else None
    font_html=''
    if fonts:
        for family in fonts['families']:
            font_html+=f'<article><h2>Police {family["family"]} : {escape(" ".join(family["font"]))}</h2><a href="previews/font_selected_{family["family"]}.png"><img src="previews/font_selected_{family["family"]}.png"></a><p><a href="fonts/png/{family["family"]}/">PNG par caractère</a> · <a href="fonts/metrics.json">Métriques</a></p></article>'
    html='<!doctype html><meta charset="utf-8"><title>Fun Tracks — logo et compléments HUD HD</title><style>body{background:#202027;color:#eee;font:16px system-ui;margin:30px}a{color:#9bd8ff}main{display:grid;grid-template-columns:repeat(auto-fit,minmax(500px,1fr));gap:20px}article{background:#303038;padding:15px;border-radius:12px}img{width:100%;height:auto}h2{font-size:18px}p{font-size:13px}</style><h1>Logo des menus et compléments HUD HD</h1><p>Originaux à gauche, PNG HD à droite. Générations ImageGen séparées, polices réelles rasterisées par caractère. Lot non installé dans le jeu. <a href="README.md">Analyse et utilisation</a></p><main>'+''.join(articles)+font_html+'</main>'
    (ROOT/'index.html').write_text(html,encoding='utf-8')
    manifest['completed_sprites']=complete;manifest['font_pngs']=fonts['glyph_pngs'] if fonts else 0
    (ROOT/'manifest.json').write_text(json.dumps(manifest,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
    report=dict(sprite_pngs=complete,expected_sprites=len(manifest['resources']),font_pngs=manifest['font_pngs'],warnings=warnings,
        source_canvas_geometry_preserved=True,nonuniform_stretch=False,integrated_in_game=False,
        limits='Packing and mask diagnostics do not certify identity of generative pictograms or animation continuity. Real-font replacements preserve TTF shapes, not the exact old drawing.')
    (ROOT/'quality_report.json').write_text(json.dumps(report,ensure_ascii=False,indent=2)+'\n',encoding='utf-8');print(json.dumps(report))

if __name__=='__main__':main()
