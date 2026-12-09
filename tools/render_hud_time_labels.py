"""Recompose HUD labels with natural Segoe UI Black geometry on native x16 cells."""
from pathlib import Path
import hashlib,json,shutil
import numpy as np
from PIL import Image,ImageDraw,ImageFont,ImageChops
ROOT=Path(__file__).resolve().parents[1]/'assets/hud_png'
FONT=Path('C:/Windows/Fonts/seguibl.ttf')
SPECS={'total_time':('TOTAL TIME',(2576,384)),'lap_time':('LAP TIME',(2064,384))}
OUTLINE=32;SHADOW=32

def main():
    def fits(size):
        f=ImageFont.truetype(str(FONT),size)
        return all((lambda b:b[2]-b[0]+SHADOW<=sz[0] and b[3]-b[1]+SHADOW<=sz[1])(f.getbbox(text,anchor='ls',stroke_width=OUTLINE)) for text,sz in SPECS.values())
    lo,hi=1,1000
    while lo<hi:
        mid=(lo+hi+1)//2
        if fits(mid):lo=mid
        else:hi=mid-1
    font=ImageFont.truetype(str(FONT),lo);records=[];board=Image.new('RGB',(1500,1280),'#393941');d=ImageDraw.Draw(board)
    for row,(id,(text,size)) in enumerate(SPECS.items()):
        target=ROOT/'png/sprites'/(id+'.png');provenance=ROOT/'prompts'/(id+'.json')
        old=Image.open(target).convert('RGBA');digest=hashlib.sha256(target.read_bytes()).hexdigest();history=ROOT/'history/labels_native_ratio_20261104'/id/digest[:12]
        if not history.exists():
            history.mkdir(parents=True);shutil.copy2(target,history/'previous.png');shutil.copy2(provenance,history/'previous_prompt.json')
        box=font.getbbox(text,anchor='ls',stroke_width=OUTLINE);used=(box[2]-box[0]+SHADOW,box[3]-box[1]+SHADOW)
        xy=(-box[0],-box[1]+(size[1]-used[1])//2)
        face=Image.new('L',size);outer=Image.new('L',size)
        ImageDraw.Draw(face).text(xy,text,font=font,anchor='ls',fill=255)
        ImageDraw.Draw(outer).text(xy,text,font=font,anchor='ls',fill=255,stroke_width=OUTLINE,stroke_fill=255)
        image=Image.new('RGBA',size);shade=Image.new('L',size);shade.paste(outer,(SHADOW,SHADOW))
        image.paste((43,25,9,255),(0,0),shade);image.paste((0,0,0,255),(0,0),outer)
        y=np.linspace(0,1,size[1])[:,None,None];rgb=np.repeat(np.rint(np.array([255,232,5])*(1-y)+np.array([190,140,0])*y).astype('uint8'),size[0],axis=1)
        image.paste(Image.fromarray(rgb),(0,0),face)
        shifted=Image.new('L',size);shifted.paste(face,(8,8));highlight=ImageChops.subtract(face,shifted)
        image.paste((255,245,100,255),(0,0),highlight);image.save(target)
        meta=dict(id=id,tool='Pillow FreeType (Windows TTF)',reference=f'references/sprites/{id}.png',png=f'png/sprites/{id}.png',
            text=text,font=list(font.getname()),font_file=str(FONT),font_sha256=hashlib.sha256(FONT.read_bytes()).hexdigest(),font_size=lo,
            canvas=list(size),native_scale=16,common_font_size_for_both_labels=True,nonuniform_stretch=False,
            outline=OUTLINE,shadow=SHADOW,occupied_size=list(used),status='selected_native_ratio_ttf_label')
        provenance.write_text(json.dumps(meta,ensure_ascii=False,indent=2)+'\n',encoding='utf-8');records.append(meta)
        original=Image.open(ROOT/meta['reference']).convert('RGBA')
        for col,(im,label) in enumerate([(original,'ORIGINAL'),(image,'PNG CORRIGE')]):
            im=im.resize((round(im.width*1450/im.width),round(im.height*1450/im.width)),Image.Resampling.NEAREST if col==0 else Image.Resampling.LANCZOS)
            y0=(row*2+col)*320;d.text((10,y0+5),id+' - '+label,fill='white');board.paste(im,(10,y0+35),im)
    board.save(ROOT/'previews/time_labels_native_ratio.png')
    (ROOT/'time_labels_report.json').write_text(json.dumps(dict(labels=records,integrated_in_game=False),ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
    print(json.dumps({'font':font.getname(),'common_size':lo,'labels':[(id,sz) for id,(_,sz) in SPECS.items()]}))
if __name__=='__main__':main()
