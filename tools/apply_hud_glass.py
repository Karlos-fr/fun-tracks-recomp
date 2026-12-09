"""Give HUD glass a real partial alpha; preserve bezels, ticks and printed motifs."""
from pathlib import Path
import hashlib,json,shutil
import numpy as np
from scipy import ndimage
from PIL import Image,ImageFilter,ImageDraw,ImageFont,ImageOps
ROOT=Path(__file__).resolve().parents[1]/'assets/hud_png'
IDS=['rpm_dial','turbo_frame','turbo_indicator_a','turbo_indicator_b']

def sha(path):return hashlib.sha256(path.read_bytes()).hexdigest()

def masks(image,id):
    a=np.asarray(image);rgb=a[:,:,:3].astype(float);maximum=rgb.max(axis=2);h,w=a.shape[:2];y,x=np.mgrid[:h,:w]
    opaque=a[:,:,3]>240
    protected=np.zeros((h,w),bool);extra={}
    if id=='rpm_dial':
        labels,n=ndimage.label(a[:,:,3]<16);choices=[]
        for k,sl in enumerate(ndimage.find_objects(labels),1):
            if sl is None:continue
            yy,xx=sl;cx=(xx.start+xx.stop)/2;cy=(yy.start+yy.stop)/2
            if xx.start==0 or yy.start==0 or xx.stop==w or yy.stop==h:continue
            if .30*w<cx<.52*w and .32*h<cy<.66*h and xx.stop-xx.start>.08*w and yy.stop-yy.start>.08*h:choices.append((int((labels[sl]==k).sum()),cx,cy))
        _,cx,cy=max(choices) if choices else (0,.414*w,.5*h)
        # The central cutout may connect to the transparent exterior in the
        # generated alpha. Use the measured original mounting position then.
        if not choices: cx,cy=.414*w,.5*h
        blue=(rgb[:,:,2]>rgb[:,:,0]*1.4)&(rgb[:,:,2]>100)&(y<cy)&opaque
        radii=np.sqrt((x-cx)**2+(y-cy)**2)
        radius=float(np.percentile(radii[blue],10)-h/130*.7) if blue.any() else h*.44
        face=radii<radius
        # The dark amber speed window is distinct from the silver/black bezel.
        warm=(rgb[:,:,0]>8)&(rgb[:,:,0]>rgb[:,:,2]*1.5)&(rgb[:,:,0]>rgb[:,:,1]*1.03)&(maximum<125)&(x>w*.53)&(y>h*.60)&opaque
        lab,n=ndimage.label(warm);component=np.zeros_like(warm)
        if n:
            counts=np.bincount(lab.ravel());counts[0]=0;component=lab==int(counts.argmax())
            component=ndimage.binary_fill_holes(ndimage.binary_closing(component,iterations=max(1,round(w/157))))
            yy,xx=np.where(component)
            if len(xx):
                pad=round(w/157*1.5);box=(max(0,int(xx.min())-pad),max(0,int(yy.min())-pad),min(w,int(xx.max())+pad+1),min(h,int(yy.max())+pad+1))
                face[box[1]:box[3],box[0]:box[2]]=False;extra['speed_window_box']=list(box)
        glass=face|component
        seed=(maximum>155)&opaque
        protected=np.asarray(Image.fromarray(seed.astype('uint8')*255).filter(ImageFilter.MaxFilter(max(3,round(w/157)*2+1))))>0
        extra.update(mount_center=[cx,cy],glass_radius=radius)
    elif id=='turbo_frame':
        # Inner capsule in normalized native coordinates. The generated outer
        # colored rim and its dark outline remain outside this glass shape.
        nx=x/w*45;ny=y/h*111;cx=22.5;radius=14.5
        glass=(nx>=8)&(nx<=37)&(ny>=8)&(ny<=103)
        glass&=((ny>=22.5)&(ny<=88.5))|((nx-cx)**2+(ny-22.5)**2<radius**2)|((nx-cx)**2+(ny-88.5)**2<radius**2)
        core=(x>w*.31)&(x<w*.69);dark=(maximum<6)&opaque
        ratio=np.sum(dark&core,axis=1)/max(1,int(core[0].sum()))
        lines=(ratio>.85)&(np.arange(h)>h*.15)&(np.arange(h)<h*.84)
        protected|=lines[:,None]&glass
        extra['opaque_divider_rows']=np.where(lines)[0].tolist()
    else:
        box=image.getchannel('A').getbbox();cx=(box[0]+box[2])/2;cy=(box[1]+box[3])/2;r=min(box[2]-box[0],box[3]-box[1])*.45
        glass=(x-cx)**2+(y-cy)**2<r*r
        if id=='turbo_indicator_b':
            printed=((rgb[:,:,0]>140)&(rgb[:,:,1]>95)&(rgb[:,:,2]<rgb[:,:,1]*.65))|((rgb.min(axis=2)>180))
            protected=np.asarray(Image.fromarray((printed&opaque).astype('uint8')*255).filter(ImageFilter.MaxFilter(33)))>0
        extra.update(center=[cx,cy],glass_radius=r)
    glass&=(a[:,:,3]>0)&~protected
    mask=Image.fromarray(glass.astype('uint8')*255).filter(ImageFilter.GaussianBlur(1.2))
    ma=np.array(mask);ma[protected]=0
    return Image.fromarray(ma),Image.fromarray(protected.astype('uint8')*255),extra

def checker(size):
    w,h=size;y,x=np.mgrid[:h,:w];v=np.where(((x//32+y//32)%2)==0,48,76).astype('uint8')
    return Image.fromarray(np.stack([v,v,v,np.full_like(v,255)],axis=2))

def main():
    (ROOT/'references/glass_masks').mkdir(parents=True,exist_ok=True);records=[]
    board=Image.new('RGB',(1400,len(IDS)*540),'#393941');draw=ImageDraw.Draw(board)
    for row,id in enumerate(IDS):
        path=ROOT/'png/sprites'/(id+'.png');meta_path=ROOT/'prompts'/(id+'.json')
        # Rebuild from the archived opaque input so repeated runs are stable.
        previous_report=ROOT/'glass_translucency_report.json'
        prior={r['id']:r for r in json.loads(previous_report.read_text(encoding='utf-8'))['resources']} if previous_report.exists() else {}
        input_path=ROOT/prior[id]['previous_png'] if id in prior else path
        before=Image.open(input_path).convert('RGBA');old=np.array(before)
        pack_names={'rpm_dial':'0_72_157_130.png','turbo_indicator_a':'161_0_45_44.png','turbo_indicator_b':'161_44_45_44.png','turbo_frame':'161_88_45_111.png'}
        pack_previous=ROOT.parents[1]/'packs/fun-tracks-hd/H_pan1.pic'/pack_names[id]
        prior_selection=Image.open(pack_previous if pack_previous.exists() else path).convert('RGBA')
        snapshot=ROOT/'history/glass_reflections_20261104'/id/sha(path)[:12]
        if not snapshot.exists():
            snapshot.mkdir(parents=True);shutil.copy2(path,snapshot/'previous.png');shutil.copy2(meta_path,snapshot/'previous_prompt.json')
        history=input_path.parent if id in prior else ROOT/'history/glass_translucent_20261104'/id/sha(path)[:12]
        if not history.exists():
            history.mkdir(parents=True);shutil.copy2(path,history/'previous.png');shutil.copy2(meta_path,history/'previous_prompt.json')
        mask,protect,geometry=masks(before,id);m=np.asarray(mask).astype(float)/255;rgb=old[:,:,:3].astype(float);out=old.copy()
        # Generated reflection lighting is sampled only inside the existing
        # glass mask. Frame/print RGB and alpha are never taken from the edit.
        lighting_id='turbo_indicator_a' if id=='turbo_indicator_b' else id
        lighting_path=ROOT/'raw'/(lighting_id+'-gloss-v4.png')
        lighting=np.asarray(Image.open(lighting_path).convert('RGB').resize(before.size,Image.Resampling.LANCZOS)).astype(float)
        luminance=lighting@np.array([.2126,.7152,.0722])
        reflection=np.clip((luminance-28)/190,0,1)
        # Keep specular strips clear of opaque borders and printed marks.
        distance=ndimage.distance_transform_edt(np.asarray(mask)>250)
        reflection*=np.clip(distance/(min(before.size)*.018),0,1)
        base_luma=rgb@np.array([.2126,.7152,.0722])
        if id=='turbo_indicator_b':
            tint=rgb*.65+np.array([8,5,4])
        else:
            tint=np.stack([10+luminance*.12,13+luminance*.12,12+luminance*.11],axis=2)
        glass_rgb=tint*(1-reflection[:,:,None])+np.array([252,250,233])*reflection[:,:,None]
        out[:,:,:3]=np.rint(rgb*(1-m[:,:,None])+glass_rgb*m[:,:,None]).clip(0,255).astype('uint8')
        base=154 if id=='rpm_dial' else 148
        y,x=np.mgrid[:before.height,:before.width]
        edge=np.zeros(m.shape)
        if id.startswith('turbo_indicator'):
            cx,cy=geometry['center'];radius=geometry['glass_radius']
            rho=np.clip(np.sqrt((x-cx)**2+(y-cy)**2)/radius,0,1)
            edge=68*rho**3
        elif id=='turbo_frame':
            edge=24*np.clip(np.abs(x/before.width-.5)/.32,0,1)**3
        glass_alpha=np.clip(base+edge+reflection*88,base,246)
        out[:,:,3]=np.rint(old[:,:,3]*(1-m)+np.minimum(old[:,:,3],glass_alpha)*m).astype('uint8')
        image=Image.fromarray(out);image.save(path)
        maskpath=ROOT/f'references/glass_masks/{id}.png';protectpath=ROOT/f'references/glass_masks/{id}_opaque.png';mask.save(maskpath);protect.save(protectpath)
        interior=(np.asarray(mask)>250)&(old[:,:,3]>240);structure=np.asarray(protect)>0
        assert interior.any() and np.quantile(out[:,:,3][interior],.95)<=246,id
        assert np.sum((reflection>.35)&interior)>100,id+' : missing generated specular highlights'
        assert np.array_equal(out[:,:,3][structure],old[:,:,3][structure]),id
        assert np.all(out[:,:,3]<=old[:,:,3]),id
        meta=json.loads(meta_path.read_text(encoding='utf-8'));meta['glass_translucency']=dict(mask=maskpath.relative_to(ROOT).as_posix(),opaque_mask=protectpath.relative_to(ROOT).as_posix(),base_alpha=base,maximum_glass_alpha=246,geometry=geometry,
            generated_lighting=lighting_path.relative_to(ROOT).as_posix(),generated_lighting_sha256=sha(lighting_path),
            note='Only glass alpha/tint modified; frames, graduations and printed bright motifs retained. Original cutout alpha never increased.')
        meta_path.write_text(json.dumps(meta,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
        # Contrast proof: a colored needle/fill is drawn UNDER both versions.
        under=checker(image.size);u=ImageDraw.Draw(under)
        if id=='rpm_dial':
            cx,cy=geometry['mount_center'];r=geometry['glass_radius']
            u.line([(cx,cy),(cx-r*.85,cy-r*.2)],fill='#ff311c',width=max(4,round(image.width/157*3)))
            u.ellipse((cx-16,cy-16,cx+16,cy+16),fill='#ffaa00')
            if 'speed_window_box' in geometry:
                b=geometry['speed_window_box'];u.rectangle(b,fill='#079c59');f=ImageFont.truetype('C:/Windows/Fonts/seguibl.ttf',max(20,round((b[3]-b[1])*.65)));u.text((b[0]+8,b[1]),'086',font=f,fill='#ffe400')
        else:
            fill=Image.new('RGBA',image.size,(255,217,0,255));under=Image.composite(fill,under,mask)
        for col,im in enumerate([prior_selection,image]):
            shown=Image.alpha_composite(under,im);small=ImageOps.contain(shown,(670,470),Image.Resampling.LANCZOS)
            x0=col*700;y0=row*540;draw.text((x0+8,y0+8),id+(' AVANT' if col==0 else ' VERRE TEINTE + REFLETS'),fill='white');board.paste(small,(x0+8+(670-small.width)//2,y0+45),small)
        empty=Image.alpha_composite(checker(image.size),image);filled=Image.alpha_composite(under,image)
        diff=np.abs(np.asarray(empty).astype(float)-np.asarray(filled).astype(float))[:,:,:3].mean(axis=2)
        visible=float(diff[interior].mean());assert visible>4,(id,visible)
        records.append(dict(id=id,png=path.relative_to(ROOT).as_posix(),png_sha256=sha(path),size=list(image.size),mask=maskpath.relative_to(ROOT).as_posix(),mask_sha256=sha(maskpath),opaque_mask=protectpath.relative_to(ROOT).as_posix(),previous_png=(history/'previous.png').relative_to(ROOT).as_posix(),glass_alpha_p95=float(np.quantile(out[:,:,3][interior],.95)),underlay_visible_mean_rgb_delta=visible,opaque_structures_alpha_unchanged=True))
    board.save(ROOT/'previews/glass_underlay_comparison.png')
    (ROOT/'glass_translucency_report.json').write_text(json.dumps(dict(resources=records,integrated_in_game=False),ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
    print(json.dumps(records))
if __name__=='__main__':main()
