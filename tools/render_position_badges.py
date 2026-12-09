"""Share one generated badge backplate and render six consistent TTF rank digits."""
import hashlib,json,shutil
import numpy as np
from PIL import Image,ImageDraw,ImageFont,ImageOps
from prepare_non_level_completion import OUT
from assemble_non_level_completion import generated_export,sha
FONT='C:/Windows/Fonts/seguibl.ttf'
def main():
    manifest=json.loads((OUT/'manifest.json').read_text(encoding='utf-8'));master=OUT/'raw/position_badge_blank.png';assert master.exists()
    for number,y in enumerate(range(80,201,24),1):
        id=f'n_sysgfx_227_{y}_29_24';r=next(r for r in manifest['resources'] if r['id']==id);path=OUT/r['png'];meta_path=OUT/'prompts'/(id+'.json')
        previous=OUT/'history/position_badges'/id/sha(path)[:12];previous.mkdir(parents=True,exist_ok=True)
        if not (previous/'previous.png').exists():shutil.copy2(path,previous/'previous.png');shutil.copy2(meta_path,previous/'previous_prompt.json')
        image,packing=generated_export(OUT/r['reference'],master,tuple(r['target_size']));w,h=image.size
        font=ImageFont.truetype(FONT,round(h*.84));stroke=round(h*.035);text=str(number)
        box=font.getbbox(text,anchor='ls',stroke_width=stroke);x=(w-(box[2]-box[0]))/2-box[0];yy=(h-(box[3]-box[1]))/2-box[1]
        face=Image.new('L',image.size);d=ImageDraw.Draw(image);d.text((x+stroke*.45,yy+stroke*.7),text,font=font,anchor='ls',fill='#312009',stroke_width=stroke+3)
        d.text((x,yy),text,font=font,anchor='ls',fill='#000000',stroke_width=stroke)
        ImageDraw.Draw(face).text((x,yy),text,font=font,anchor='ls',fill=255)
        t=np.linspace(0,1,h)[:,None,None];rgb=np.repeat(np.rint(np.array([255,241,30])*(1-t)+np.array([182,129,0])*t).astype('uint8'),w,axis=1)
        image.paste(Image.fromarray(rgb),(0,0),face);image.save(path)
        meta=json.loads(meta_path.read_text(encoding='utf-8'));meta.update(png_sha256=sha(path),status='selected_shared_badge_ttf_digit',generated_backplate='raw/position_badge_blank.png',backplate_sha256=sha(master),
            font_overlay=dict(file=FONT,sha256=hashlib.sha256(open(FONT,'rb').read()).hexdigest(),text=text,size=font.size,nonuniform_stretch=False),packing=packing)
        meta_path.write_text(json.dumps(meta,ensure_ascii=False,indent=2)+'\n',encoding='utf-8');r.update(png_sha256=sha(path),method='imagegen_shared_backplate_windows_ttf')
    (OUT/'manifest.json').write_text(json.dumps(manifest,ensure_ascii=False,indent=2)+'\n',encoding='utf-8');print('6 shared-frame Segoe UI Black rank badges saved')
if __name__=='__main__':main()
