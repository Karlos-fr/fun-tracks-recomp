"""Rank actual Windows fonts and official DSEG TTFs against native HUD face masks."""
from pathlib import Path
import hashlib,json,math
import numpy as np
from PIL import Image,ImageDraw,ImageFont
ROOT=Path(__file__).resolve().parents[1]/'assets/hud_additions_png'

def face(path):
    im=np.asarray(Image.open(path).convert('RGBA'));rgb=im[:,:,:3].astype(float)
    mask=(im[:,:,3]>0)&((rgb[:,:,0]>95)&(rgb[:,:,1]>.50*rgb[:,:,0])&((rgb[:,:,2]<.70*rgb[:,:,0])|(rgb.min(axis=2)>120)))
    out=Image.fromarray(mask.astype('uint8')*255)
    return out.crop(out.getbbox()) if out.getbbox() else None

def ttf_mask(font,char):
    b=font.getbbox(char);im=Image.new('L',(max(1,b[2]-b[0]+8),max(1,b[3]-b[1]+8)))
    ImageDraw.Draw(im).text((4-b[0],4-b[1]),char,font=font,fill=255)
    return im.crop(im.getbbox()) if im.getbbox() else None

def main():
    m=json.loads((ROOT/'manifest.json').read_text(encoding='utf-8'))
    paths=list(Path('C:/Windows/Fonts').glob('*.ttf'))
    paths+=list((Path.home()/'AppData/Local/Microsoft/Windows/Fonts').glob('*.ttf'))
    paths+=list((ROOT/'fonts/reference_fonts').rglob('*.ttf'))
    reports={}
    for family in m['fonts']:
        sample='123456' if family['family']=='position' else '0123456789' if family['family'] in ['speed','time'] else 'ABEGMRW0123456789'
        refs={r['character']:face(ROOT/r['reference']) for r in family['glyphs'] if r['character'] in sample}
        refs={k:v for k,v in refs.items() if v is not None};scores=[]
        for path in paths:
            try:
                font=ImageFont.truetype(str(path),192);name,style=font.getname()
                candidates={c:ttf_mask(font,c) for c in refs}
                if any(v is None for v in candidates.values()):continue
                if len({v.tobytes() for v in candidates.values()})<len(refs)//2:continue
                ratios=[];per_char={}
                for char,ref in refs.items():
                    im=candidates[char];a=np.asarray(ref)>127;b=np.asarray(im.resize(ref.size,Image.Resampling.BOX))>127
                    union=np.logical_or(a,b).sum();per_char[char]=float(np.logical_and(a,b).sum()/union)
                    ratios.append((ref.width/ref.height)/(im.width/im.height))
                shape=float(np.mean(list(per_char.values())));factor=float(np.median(ratios));spread=float(np.std(np.log(ratios)))
                score=shape-.12*abs(math.log(factor))-.06*spread
                scores.append(dict(font=name,style=style,file=str(path),score=score,shape_iou=shape,
                    median_width_factor=factor,width_ratio_log_std=spread,per_character_iou=per_char,
                    sha256=hashlib.sha256(path.read_bytes()).hexdigest()))
            except (OSError,ValueError,ZeroDivisionError):continue
        scores.sort(key=lambda r:r['score'],reverse=True)
        reports[family['family']]=dict(source=family['source'],sample=sample,candidates=scores)
        # Natural-geometry comparison: one common cap-height scale, never fit each glyph.
        chosen=scores[:7];cap=70
        rendered_fonts=[]
        for r in chosen:
            probe=ImageFont.truetype(r['file'],192);h=ttf_mask(probe,'8').height
            rendered_fonts.append(ImageFont.truetype(r['file'],round(192*cap/h)))
        original_scale=cap/refs.get('8',refs.get('6',next(iter(refs.values())))).height
        width=max(1560,350+sum(round(next(g for g in family['glyphs'] if g['character']==c)['native_size'][0]*original_scale)+10 for c in refs),
                  *(350+sum(round(f.getlength(c))+12 for c in refs) for f in rendered_fonts))
        board=Image.new('RGB',(width,(len(chosen)+1)*150),'#393941');draw=ImageDraw.Draw(board)
        draw.text((10,8),family['family']+' ORIGINAL',fill='white');x=330
        for char in refs:
            g=next(g for g in family['glyphs'] if g['character']==char);im=Image.open(ROOT/g['reference'])
            scale=original_scale;im=im.resize((round(im.width*scale),round(im.height*scale)),Image.Resampling.NEAREST)
            board.paste(im,(x,25),im);x+=im.width+10
        for row,r in enumerate(chosen,1):
            y=row*150;draw.text((10,y+8),r['font']+' '+r['style'],fill='white');draw.text((10,y+30),f"score {r['score']:.3f}, width {r['median_width_factor']:.3f}",fill='#ccc')
            f=rendered_fonts[row-1];x=330
            for char in refs:
                b=f.getbbox(char);im=Image.new('RGBA',(b[2]-b[0]+4,b[3]-b[1]+4));ImageDraw.Draw(im).text((2-b[0],2-b[1]),char,font=f,fill='#f0d000')
                board.paste(im,(x,y+25),im);x+=round(f.getlength(char))+12
        board.save(ROOT/f'previews/font_comparison_{family["family"]}.png')
        print(json.dumps({'family':family['family'],'top5':[{k:r[k] for k in ['font','style','file','score']} for r in scores[:5]]}))
    report=dict(method='Face-mask IoU plus natural width penalty. Bbox normalization only for scoring; previews and final glyphs use uniform cap-height scales, no per-character stretch.',font_files_tested=len(paths),families=reports)
    (ROOT/'fonts/comparison.json').write_text(json.dumps(report,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')

if __name__=='__main__':main()
