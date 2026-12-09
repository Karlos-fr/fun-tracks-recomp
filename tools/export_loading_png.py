"""Normalize ImageGen loading assets, mirror shared corners and build review artifacts."""
from pathlib import Path
import hashlib,json
from html import escape
from PIL import Image,ImageOps,ImageDraw
ROOT=Path(__file__).resolve().parents[1]/'assets/loading_png'

def digest(path):return hashlib.sha256(path.read_bytes()).hexdigest()

def main():
    manifest=json.loads((ROOT/'manifest.json').read_text(encoding='utf-8'))
    resources=manifest['resources'];by_id={r['id']:r for r in resources}
    master_path=by_id['corner_top_left']['raw']
    master=Image.open(ROOT/master_path).convert('RGBA')
    assert master.getchannel('A').getextrema()==(0,255)
    # The original's entire outermost top row and left column are opaque.
    # Pack a uniformly scaled generated curve inside those one-native-pixel
    # black edge bands, rather than leave the model's transparent edge gaps.
    original=Image.open(ROOT/by_id['corner_top_left']['reference'])
    assert original.getchannel('A').crop((0,0,20,1)).getextrema()==(255,255)
    assert original.getchannel('A').crop((0,0,1,20)).getextrema()==(255,255)
    master=ImageOps.expand(master.resize((152,152),Image.Resampling.LANCZOS),
                           border=(8,8,0,0),fill=(0,0,0,255))
    transforms={'corner_top_left':lambda x:x,'corner_top_right':ImageOps.mirror,
                'corner_bottom_left':ImageOps.flip,'corner_bottom_right':lambda x:ImageOps.flip(ImageOps.mirror(x))}
    articles=[]
    for r in resources:
        path=ROOT/r['png'];source=Image.open(ROOT/r['reference']).convert('RGBA')
        if r['id'] in transforms:
            transform=transforms[r['id']]
            assert transform(original).tobytes()==source.tobytes(),r['id']
            image=transform(master)
            r['raw']=master_path
            r['method']='ImageGen shared master; exact flip relationship proven in native RGBA'
            r['transform']={'corner_top_left':'identity','corner_top_right':'horizontal_flip','corner_bottom_left':'vertical_flip','corner_bottom_right':'both_flips'}[r['id']]
            r['technical_packing']={'generated_curve_size':[152,152],'opaque_black_outer_bands_top_left_px':8,
                                    'reason':'Match original fully opaque outermost top row and left column; generated curve scaled uniformly.'}
        else:
            raw=Image.open(ROOT/r['raw']);raw.load()
            if r['transparent']:
                assert raw.mode=='RGBA' and raw.getchannel('A').getextrema()==(0,255),r['id']
            # Uniform scale + subpixel center crop handles the model's 1586:992
            # rounding of the requested 8:5 canvas. Never stretch individual axes.
            image=ImageOps.fit(raw.convert('RGBA' if r['transparent'] else 'RGB'),tuple(r['target_size']),Image.Resampling.LANCZOS)
            r['method']='ImageGen built-in; uniform normalization and center crop'
            r['raw_size']=list(raw.size)
        image.save(path)
        assert image.size==tuple(r['target_size'])
        r.update(status='exported',png_sha256=digest(path),raw_sha256=digest(ROOT/r['raw']))
        if r['transparent']:
            a=image.getchannel('A');r['alpha_extrema']=list(a.getextrema())
            small=image.resize(source.size,Image.Resampling.BOX).getchannel('A')
            native_mask=[v>=128 for v in source.getchannel('A').get_flattened_data()]
            hd_mask=[v>=128 for v in small.get_flattened_data()]
            union=sum(a or b for a,b in zip(native_mask,hd_mask))
            r['native_alpha_iou']=sum(a and b for a,b in zip(native_mask,hd_mask))/union if union else 1
            assert r['native_alpha_iou']>=(.90 if r['id'].startswith('corner_') else .85),r['id']
        board=Image.new('RGB',(1300,465),'#3b3b43');draw=ImageDraw.Draw(board)
        for i,(im,label) in enumerate([(source,'ORIGINAL'),(image,'HD IMAGEGEN')]):
            scale=min(630/source.width,400/source.height)
            im=im.resize((round(source.width*scale),round(source.height*scale)),Image.Resampling.NEAREST if i==0 else Image.Resampling.LANCZOS)
            x=i*650+10;draw.text((x,10),label+' - '+r['id'],fill='white')
            board.paste(im,(x+(630-im.width)//2,45+(400-im.height)//2),im if im.mode=='RGBA' else None)
        comparison='previews/'+r['id']+'_comparison.png';board.save(ROOT/comparison);r['comparison']=comparison
        articles.append(f'<article><h2>{escape(r["id"])}</h2><p>{escape(r["source"])}, {r["source_rect"]}</p><a href="{r["png"]}"><img src="{comparison}" loading="lazy"></a><p>{r["target_size"][0]} × {r["target_size"][1]} — <a href="{r["png"]}">PNG HD</a> · <a href="{r["raw"]}">Brut ImageGen</a></p></article>')
    # Preserve shared fonts instead of regenerating the rejected distorted glyphs.
    font_root=ROOT.parent/'menu_fonts_windows/leelawadee_bold'
    assert (font_root/'metrics.json').exists()
    manifest['shared_fonts']={'original':['Baltazar/data/red_lite.lft','Baltazar/data/bluelite.lft'],
        'hd_metrics':'../menu_fonts_windows/leelawadee_bold/metrics.json',
        'hd_png_directory':'../menu_fonts_windows/leelawadee_bold/png/bright',
        'note':'Windows Leelawadee Bold replacement proposal already rendered per character. Yellow/black glyph geometry shared; capsule/background colors and progress split are separate. Natural TTF metrics require renderer support; not a drop-in bitmap LFT pack.'}
    capsule_root=ROOT.parent/'menu_capsules_png'
    capsules=json.loads((capsule_root/'manifest.json').read_text(encoding='utf-8'))
    manifest['shared_capsules']=[{'id':r['id'],'png':'../menu_capsules_png/'+r['png']} for r in capsules['resources']]
    assert all((ROOT/r['png']).exists() for r in manifest['shared_capsules'])
    manifest['completed_pngs']=len(resources);manifest['imagegen_masters']=9
    (ROOT/'manifest.json').write_text(json.dumps(manifest,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
    html='<!doctype html><meta charset="utf-8"><title>Fun Tracks — chargement HD</title><style>body{font:16px system-ui;background:#202027;color:#eee;margin:30px}a{color:#9bd8ff}main{display:grid;grid-template-columns:repeat(auto-fit,minmax(530px,1fr));gap:20px}article{background:#303038;padding:15px;border-radius:12px}img{width:100%;height:auto}p{font-size:13px}</style><h1>Chargement des circuits — PNG HD</h1><p>7 fonds, 1 emblème et 4 coins (un maître ImageGen retourné). Originaux à gauche, HD à droite. PNG livrés séparément, non installés dans le jeu. Les détails génératifs sont une interprétation de l’original.</p><p><a href="README.md">Analyse des fichiers et du rendu</a> · <a href="../menu_fonts_windows/leelawadee_bold/metrics.json">Police Windows commune aux menus</a></p><main>'+''.join(articles)+'</main>'
    (ROOT/'index.html').write_text(html,encoding='utf-8')
    report={'png_count':len(resources),'backgrounds':7,'shared_sprites':5,'imagegen_masters':9,'integrated_in_game':False,
            'checks':'All exports reopened, SHA256 recorded, dimensions and sprite alpha checked; native corner symmetry proven byte-identical.',
            'resources':[{k:r[k] for k in ['id','target_size','png_sha256']+(['native_alpha_iou'] if 'native_alpha_iou' in r else [])} for r in resources],
            'limits':'Generated artwork is not pixel-identical to the source. Composition inspected visually; loading animation and scaling still need in-game validation.'}
    (ROOT/'quality_report.json').write_text(json.dumps(report,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
    overview=Image.new('RGB',(1280,500),'#303038');draw=ImageDraw.Draw(overview)
    backgrounds=[by_id[id] for id in ['canada','usa','carib','brazil','austria','iceland','japan']]
    for n,r in enumerate(backgrounds):
        x=(n%4)*320;y=(n//4)*250
        draw.text((x+5,y+8),r['id'],fill='white')
        overview.paste(Image.open(ROOT/r['png']).resize((310,194),Image.Resampling.LANCZOS),(x+5,y+35))
    logo=Image.open(ROOT/by_id['emblem']['png']);logo.thumbnail((220,210),Image.Resampling.LANCZOS)
    overview.paste(logo,(995,280),logo);draw.text((965,258),'Embleme et coins HD',fill='white')
    overview.save(ROOT/'previews/hd_overview.png')
    for r in resources:
        im=Image.open(ROOT/r['png']);im.load();assert list(im.size)==r['target_size'];assert digest(ROOT/r['png'])==r['png_sha256']
    print(json.dumps(report))

if __name__=='__main__':main()
