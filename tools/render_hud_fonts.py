"""Render separate HD glyph PNGs from selected real fonts; retain natural outlines."""
from pathlib import Path
import hashlib,json
import numpy as np
from PIL import Image,ImageDraw,ImageFont,ImageChops
from compare_hud_fonts import face as native_face
ROOT=Path(__file__).resolve().parents[1]/'assets/hud_additions_png'
CAP=960
CHOICES={'position':'C:/Windows/Fonts/seguibl.ttf','time':'C:/Windows/Fonts/seguibl.ttf',
         'mini':'C:/Windows/Fonts/malgunbd.ttf','small':'C:/Windows/Fonts/ariblk.ttf',
         'speed':str(ROOT/'fonts/reference_fonts/DSEG/DSEG7Classic-Bold.ttf')}
ACCENTS={'a':'Å','b':'Ä','c':'Ö','d':'~','e':'Ó','f':'Ñ','g':'É','h':'Ü','i':'¿'}

def glyph_character(family,char):
    if family not in ['mini','small']:return char
    if char in ACCENTS:return ACCENTS[char]
    # Native font slots use visual symbols rather than these ASCII meanings.
    return {'%':'^','&':'’',"'":'‘','*':'×','(':'[' if family=='mini' else '{',')':']' if family=='mini' else '}'}.get(char,char)

def styled(font,char,family):
    outline=0 if family=='speed' else 64
    shadow=0 if family=='speed' else 36
    box=font.getbbox(char,anchor='ls',stroke_width=outline)
    size=(box[2]-box[0]+shadow+8,box[3]-box[1]+shadow+8);xy=(4-box[0],4-box[1])
    face=Image.new('L',size);outer=Image.new('L',size)
    ImageDraw.Draw(face).text(xy,char,font=font,anchor='ls',fill=255)
    ImageDraw.Draw(outer).text(xy,char,font=font,anchor='ls',fill=255,stroke_width=outline,stroke_fill=255)
    out=Image.new('RGBA',size)
    if shadow:
        shifted=Image.new('L',size);shifted.paste(outer,(shadow,shadow))
        out.paste((43,25,9,255),(0,0),shifted)
    out.paste((0,0,0,255),(0,0),outer)
    y0=max(0,4-box[1]-CAP);levels=np.clip((np.arange(size[1])-y0)/CAP,0,1)
    top=np.array((255,255,245) if family=='time' else (255,235,35));bottom=np.array((143,143,143) if family=='time' else (198,145,0))
    rgb=np.repeat(np.rint(top[None,:]*(1-levels[:,None])+bottom[None,:]*levels[:,None]).astype('uint8')[:,None,:],size[0],axis=1)
    colored=Image.fromarray(rgb);out.paste(colored,(0,0),face)
    # Highlight/shade inside the TTF face; does not modify its silhouette.
    if family in ['position','time']:
        shifted=Image.new('L',size);shifted.paste(face,(16,16));highlight=ImageChops.subtract(face,shifted)
        shifted=Image.new('L',size);shifted.paste(face,(-16,-16));shade=ImageChops.subtract(face,shifted)
        out.paste((255,255,225,255) if family=='position' else (255,255,255,255),(0,0),highlight)
        out.paste((146,101,0,255) if family=='position' else (105,105,105,255),(0,0),shade)
    return out,box,xy,face

def main():
    m=json.loads((ROOT/'manifest.json').read_text(encoding='utf-8'));rank=json.loads((ROOT/'fonts/comparison.json').read_text(encoding='utf-8'));families=[];total=0
    for source in m['fonts']:
        family=source['family'];path=Path(CHOICES[family]);probe=ImageFont.truetype(str(path),1000);b=probe.getbbox('8');font=ImageFont.truetype(str(path),round(1000*CAP/(b[3]-b[1])))
        destination=ROOT/'fonts/png'/family;destination.mkdir(parents=True,exist_ok=True);glyphs=[]
        for native in source['glyphs']:
            char=glyph_character(family,native['character']);im,box,xy,face=styled(font,char,family)
            target=destination/f'{native["code"]:04x}.png';im.save(target)
            glyphs.append(dict(native_code=native['code'],native_character=native['character'],font_character=char,
                reference=native['reference'],png=target.relative_to(ROOT).as_posix(),size=list(im.size),
                advance_px=float(font.getlength(char)),bearing_bbox_px=list(box),baseline_from_top_px=xy[1],
                face_alpha_sha256=hashlib.sha256(face.tobytes()).hexdigest(),png_sha256=hashlib.sha256(target.read_bytes()).hexdigest()))
            total+=1
        selected=next(r for r in rank['families'][family]['candidates'] if Path(r['file']).resolve()==path.resolve())
        families.append(dict(family=family,font=list(font.getname()),font_file=str(path),font_sha256=hashlib.sha256(path.read_bytes()).hexdigest(),
            source=source['source'],font_size=font.size,cap_height=CAP,selection_score=selected['score'],shape_iou=selected['shape_iou'],
            per_character_stretch=False,space_advance_px=float(font.getlength(' ')),native_slot_mapping='Accents and visual punctuation explicitly mapped; lowercase legacy slots are not lowercase Latin letters.',glyphs=glyphs))
        sample=[g for g in glyphs if g['native_character'] in ('/123456' if family=='position' else '0123456789:' if family in ['time','speed'] else 'ABGMRWabcghi')]
        probe_glyph=next(g for g in glyphs if g['native_character']==('6' if family=='position' else '8'))
        face_height=native_face(ROOT/probe_glyph['reference']).height*150/source['height']
        pairs=[]
        for g in sample:
            original=Image.open(ROOT/g['reference']);s=150/source['height'];original=original.resize((round(original.width*s),150),Image.Resampling.NEAREST)
            hd=Image.open(ROOT/g['png']);s=face_height/CAP;hd=hd.resize((round(hd.width*s),round(hd.height*s)),Image.Resampling.LANCZOS)
            pairs.append((original,hd))
        width=max(1600,20+sum(max(a.width,b.width)+12 for a,b in pairs));height=max(470,280+max(b.height for a,b in pairs))
        board=Image.new('RGB',(width,height),'#393941');draw=ImageDraw.Draw(board)
        draw.text((10,8),family+' ORIGINAL',fill='white');draw.text((10,225),' / '.join(font.getname())+' - PNG HD',fill='white')
        x=10
        for original,hd in pairs:
            board.paste(original,(x,40),original);board.paste(hd,(x,265),hd)
            x+=max(original.width,hd.width)+12
        board.save(ROOT/f'previews/font_selected_{family}.png')
    report=dict(status='font_replacements_not_installed',families=families,glyph_pngs=total,
        method='Real TTF rasterization, one PNG per native character slot, gradients/outline added without changing TTF geometry. No ImageGen glyphs.',
        integration='Natural advances and bearings supplied. Do not stretch PNGs into old LFT cells; requires metric-aware rendering.',
        external_font={'name':'DSEG7 Classic Bold','source':'https://github.com/keshikan/DSEG','license':'SIL OFL 1.1; bundled in fonts/reference_fonts/DSEG'})
    (ROOT/'fonts/metrics.json').write_text(json.dumps(report,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
    for f in families:
        for g in f['glyphs']:
            im=Image.open(ROOT/g['png']);im.load();assert im.mode=='RGBA' and list(im.size)==g['size'] and im.getchannel('A').getextrema()==(0,255)
    print(json.dumps({'families':[(f['family'],f['font']) for f in families],'glyph_pngs':total,'per_character_stretch':False}))
if __name__=='__main__':main()
