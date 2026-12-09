"""Cadre les maîtres ImageGen selon les métriques natives et décline leurs couleurs."""
from pathlib import Path
from html import escape
import argparse,hashlib,json,os
import numpy as np
from PIL import Image,ImageDraw
from scipy import ndimage

ROOT=Path(__file__).resolve().parents[1]/'assets/menu_fonts_png'
PROFILE='native-ink-box-v1-luminance-tints-v1'
TINTS={'dark':np.array([168,135,7],dtype=np.float32),'grey':np.array([82,82,82],dtype=np.float32)}


def sha(path):return hashlib.sha256(path.read_bytes()).hexdigest()


def atomic_png(image,path):
    path.parent.mkdir(parents=True,exist_ok=True)
    temp=path.with_suffix('.tmp.png');image.save(temp);temp.replace(path)


def face(array):
    a=array.astype(np.float32)
    return (a[:,:,0]>100)&(a[:,:,1]>.58*a[:,:,0])&(a[:,:,2]<.25*a[:,:,0])&(a[:,:,3]>32)


def holes(image):
    if max(image.size)>256:
        scale=256/max(image.size)
        image=image.resize((round(image.width*scale),round(image.height*scale)),Image.Resampling.LANCZOS)
    m=face(np.asarray(image));labels,count=ndimage.label(~m)
    border=set(np.concatenate([labels[0],labels[-1],labels[:,0],labels[:,-1]]))
    found=[]
    for label in range(1,count+1):
        if label in border:continue
        positions=np.argwhere(labels==label);area=len(positions)
        if area<max(1,m.size*.0005):continue
        found.append(dict(area=area,center_y=float(positions[:,0].mean())/image.height))
    return sorted(found,key=lambda item:item['center_y'])


def iou(a,b):
    union=int(np.logical_or(a,b).sum())
    return float(np.logical_and(a,b).sum())/union if union else 1.0


def components(image):
    if max(image.size)>256:
        scale=256/max(image.size)
        image=image.resize((round(image.width*scale),round(image.height*scale)),Image.Resampling.LANCZOS)
    mask=np.asarray(image.getchannel('A'))>32
    labels,count=ndimage.label(mask)
    areas=np.bincount(labels.ravel())
    return int(sum(areas[i]>=max(1,mask.size*.0005) for i in range(1,count+1)))


def main():
    parser=argparse.ArgumentParser();parser.add_argument('--root',type=Path,default=ROOT)
    root=parser.parse_args().root
    manifest=json.loads((root/'manifest.json').read_text(encoding='utf-8'))
    if manifest.get('production_status')=='rejected_by_user':
        raise SystemExit('Lot ImageGen rejeté : utiliser la proposition TTF dans assets/menu_fonts_windows/.')
    completed={};alerts=[];flagged=[];variant_paths={}
    for r in manifest['resources']:
        raw=root/r['raw'];provenance=root/'prompts'/(r['id']+'.json')
        if not raw.exists() or not provenance.exists():continue
        meta=json.loads(provenance.read_text(encoding='utf-8'))
        assert meta['tool']=='image_gen.imagegen (outil intégré)',r['id']
        original=Image.open(raw);original.load();im=original.convert('RGBA')
        alpha=im.getchannel('A');box=alpha.point(lambda v:255 if v>32 else 0).getbbox()
        if original.format!='PNG' or min(im.size)<1024 or not box or alpha.getextrema()[0]!=0:
            alerts.append(r['id']+' : PNG HD transparent attendu');continue
        w,h=r['native_size'];scale=r['scale'];left,top,right,bottom=r['source_ink_bbox']
        expected=((right-left)*scale,(bottom-top)*scale)
        raw_hash=sha(raw);previous=r.get('checks',{});target=root/r['png']
        if (not target.exists() or previous.get('raw_sha256')!=raw_hash or previous.get('profile')!=PROFILE):
            # Le dessin reste génératif ; seuls le cadrage et les métriques de cellule sont normalisés.
            crop=im.crop(box).resize(expected,Image.Resampling.LANCZOS)
            output=Image.new('RGBA',(w*scale,h*scale));output.paste(crop,(left*scale,top*scale))
            a=np.asarray(output).copy();a[a[:,:,3]==0,:3]=0
            atomic_png(Image.fromarray(a),target)
        master=Image.open(target).convert('RGBA');a=np.asarray(master)
        master_hash=sha(target)
        for state in r['available_states']:
            variant=root/'png'/state/(r['id']+'.png')
            if (not variant.exists() or previous.get('master_sha256')!=master_hash or previous.get('profile')!=PROFILE):
                colors=a.copy()
                if state!='bright' and r['id']!='007c':
                    lum=np.dot(a[:,:,:3].astype(np.float32),np.array([.2126,.7152,.0722],dtype=np.float32))
                    base=.2126*240+.7152*209+.0722
                    colors[:,:,:3]=np.clip(np.rint(lum[:,:,None]/base*TINTS[state]),0,255).astype(np.uint8)
                    colors[colors[:,:,3]==0,:3]=0
                atomic_png(Image.fromarray(colors),variant)
            colored=Image.open(variant).convert('RGBA')
            assert colored.size==master.size and colored.getchannel('A').tobytes()==master.getchannel('A').tobytes(),r['id']
            variant_paths[(r['id'],state)]=variant
        native=Image.open(root/r['isolated_reference']).convert('RGBA')
        small=master.resize(native.size,Image.Resampling.BOX)
        n=np.asarray(native);s=np.asarray(small)
        alpha_iou=iou(n[:,:,3]>127,s[:,:,3]>127);face_iou=iou(face(n),face(s))
        native_holes=holes(native);hd_holes=holes(master)
        native_components=components(native);hd_components=components(master)
        source_ratio=native_holes[0]['area']/native_holes[1]['area'] if len(native_holes)==2 else None
        hd_ratio=hd_holes[0]['area']/hd_holes[1]['area'] if len(hd_holes)==2 else None
        aspect=((right-left)/(bottom-top))/((box[2]-box[0])/(box[3]-box[1]))
        reasons=[]
        if not .7<aspect<1.3:reasons.append('rapport largeur/hauteur brut éloigné de la source')
        if alpha_iou<.65:reasons.append('recouvrement de silhouette faible')
        if hd_components>native_components+(1 if 97<=r['code']<=104 else 0):
            reasons.append('éléments détachés supplémentaires')
        if r['id'] in ('0042','0038') and (source_ratio is None or hd_ratio is None or abs(source_ratio-hd_ratio)>.10):
            reasons.append('contreformes haute/basse à comparer')
        if reasons:flagged.append(dict(id=r['id'],reasons=reasons))
        r['status']='generated_exported'
        r['checks']=dict(profile=PROFILE,raw_size=list(im.size),raw_ink_bbox=list(box),
            raw_sha256=raw_hash,master_sha256=master_hash,export_size=list(master.size),
            native_ink_bbox=[left,top,right,bottom],aspect_correction=aspect,
            alpha_iou_native=alpha_iou,face_iou_native=face_iou,
            native_face_holes=native_holes,generated_face_holes=hd_holes,
            native_components=native_components,generated_components=hd_components,
            native_upper_lower_counter_ratio=source_ratio,generated_upper_lower_counter_ratio=hd_ratio,
            color_variants_share_identical_alpha=True,
            visual_review=previous.get('visual_review') if previous.get('master_sha256')==master_hash else 'comparison required')
        # Deux calques de diagnostic : silhouette alpha, puis face jaune (cyan natif, magenta HD).
        panels=[]
        for nm,sm in [(n[:,:,3]>127,s[:,:,3]>127),(face(n),face(s))]:
            rgb=np.zeros((h,w,3),dtype=np.uint8);rgb[:,:,0]=sm*255;rgb[:,:,1]=nm*255;rgb[:,:,2]=np.logical_or(nm,sm)*255
            panels.append(Image.fromarray(rgb).resize((w*16,h*16),Image.Resampling.NEAREST))
        overlay=Image.new('RGB',(w*32,h*16));overlay.paste(panels[0],(0,0));overlay.paste(panels[1],(w*16,0))
        atomic_png(overlay,root/'previews/overlays'/(r['id']+'.png'))
        completed[r['id']]=r
    aliases=0
    for entry in manifest['font_mappings']:
        source=variant_paths.get((entry['master'],entry['state']))
        if source is None:continue
        destination=root/'pack'/entry['pack_path'];destination.parent.mkdir(parents=True,exist_ok=True)
        assert destination.resolve().is_relative_to(root.resolve())
        if not destination.exists() or not destination.samefile(source):
            if destination.exists():destination.unlink()
            os.link(source,destination)
        entry['png_sha256']=sha(source);entry['pack_png']='pack/'+entry['pack_path'];aliases+=1
    for start in range(0,len(manifest['resources']),16):
        board=Image.new('RGB',(1280,960),'#383840');draw=ImageDraw.Draw(board)
        for i,r in enumerate(manifest['resources'][start:start+16]):
            x=(i%4)*320;y=(i//4)*240;draw.text((x+8,y+7),'0x'+r['id']+'  '+r['label'],fill='white')
            ref=Image.open(root/r['reference']).convert('RGBA').resize((140,140),Image.Resampling.NEAREST)
            board.paste(ref,(x+8,y+35),ref)
            if r['id'] in completed:
                side=r['canvas_size'][0]*r['scale'];canvas=Image.new('RGBA',(side,side))
                left,top,_,_=r['source_rect'];m=Image.open(root/r['png']).convert('RGBA')
                canvas.paste(m,(left*r['scale'],top*r['scale']))
                hd=canvas.resize((140,140),Image.Resampling.LANCZOS);board.paste(hd,(x+170,y+35),hd)
            draw.text((x+8,y+190),'Original',fill='#ddd');draw.text((x+170,y+190),'Maitre ImageGen',fill='#ddd')
        atomic_png(board,root/'previews'/f'comparison_{start//16:02d}.png')
    articles=[]
    for r in manifest['resources']:
        figures=f'<figure><img class="native" src="{r["reference"]}"><figcaption>Original</figcaption></figure>'
        if r['id'] in completed:
            figures+=f'<figure><a href="{r["raw"]}"><img src="{r["png"]}"></a><figcaption>Maître — brut au clic</figcaption></figure>'
            for state in r['available_states']:
                figures+=f'<figure><img src="png/{state}/{r["id"]}.png"><figcaption>{state}</figcaption></figure>'
        articles.append(f'<article><h2>0x{r["id"]} — {escape(r["label"])}</h2><div>{figures}</div></article>')
    style='body{background:#25252c;color:#eee;font:16px system-ui;margin:28px}article{background:#383840;padding:16px;margin:16px 0}h2{font-size:17px}article div{display:flex;gap:16px;flex-wrap:wrap}figure{margin:0;width:150px}img{width:150px;height:180px;object-fit:contain;background:repeating-conic-gradient(#777 0% 25%,#999 0% 50%) 50%/20px 20px}.native{image-rendering:pixelated}figcaption{font-size:12px;text-align:center}'
    html='<!doctype html><meta charset="utf-8"><title>Polices de capsules HD</title><style>'+style+'</style><h1>Polices de capsules — PNG par caractère</h1><p>'+str(len(completed))+'/66 maîtres ImageGen, '+str(len(variant_paths))+'/196 PNG de couleur, '+str(aliases)+'/391 chemins de polices. Les couleurs partagent exactement le même alpha. Pack préparé dans ce dépôt, non activé dans le jeu.</p>'+''.join(articles)
    (root/'index.html').write_text(html,encoding='utf-8')
    report=dict(completed_masters=len(completed),expected_masters=66,color_pngs=len(variant_paths),expected_color_pngs=196,
        pack_entries=aliases,expected_pack_entries=391,alerts=alerts,flagged_glyphs=flagged,
        recoloring='script, user-authorized; alpha byte-identical between states',
        registration='generated ink fitted to native ink bbox and placed in original advance cell; raw unchanged',integrated=False)
    manifest['completed_masters']=len(completed);manifest['color_pngs']=len(variant_paths);manifest['pack_entries']=aliases
    (root/'manifest.json').write_text(json.dumps(manifest,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
    (root/'quality_report.json').write_text(json.dumps(report,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
    print(json.dumps(report,ensure_ascii=True))


if __name__=='__main__':main()
