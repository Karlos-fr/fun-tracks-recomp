"""Audit and extract menu logo and the remaining on-screen race HUD sprites."""
import os
from pathlib import Path
import hashlib,json,struct
from PIL import Image,ImageDraw
ROOT=Path(__file__).resolve().parents[1]
GAME=Path(os.environ['FT_GAME_DIR'])
OUT=ROOT/'assets/hud_additions_png'

def main():
    palette=(GAME/'sys.col').read_bytes()[8:776]
    resources=[]
    def save(file,pitch,rect,id,group,handle=None):
        data=(GAME/file).read_bytes();x,y,w,h=rect
        indices=bytes(data[846+(y+j)*pitch+x+i] for j in range(h) for i in range(w))
        rgba=bytes(v for i in indices for v in (*palette[i*3:i*3+3],0 if i==0 else 255))
        image=Image.frombytes('RGBA',(w,h),rgba)
        ref=f'references/{group}/{id}.png';path=OUT/ref;path.parent.mkdir(parents=True,exist_ok=True);image.save(path)
        (OUT/f'png/{group}').mkdir(parents=True,exist_ok=True)
        resources.append(dict(id=id,group=group,source=file,pitch=pitch,source_rect=rect,native_size=[w,h],reference=ref,png=f'png/{group}/{id}.png',raw=f'raw/{id}.png',target_size=[w*8,h*8],handle=handle,source_sha256=hashlib.sha256(data).hexdigest(),status='pending'))
    for d in ['raw','prompts','previews','fonts/references','fonts/png']:(OUT/d).mkdir(parents=True,exist_ok=True)
    save('N_sysgfx.pic',256,[0,132,215,58],'fun_tracks_logo','menu')
    for i in range(16):save('H_signs.pic',256,[(i%4)*56,(i//4)*56,56,56],f'sign_{i:02d}','signs',33+i)
    for i in range(4):save('N_pangfx.pic',227,[123,139+33*i,104,33],f'start_{i}','start_lights',29+i)
    for i in range(12):save('N_pangfx.pic',227,[9+12*(i//4),139+17*(i%4),12,17],f'participant_{i:02d}','participants',97+i)
    for i in range(10):save('N_pangfx.pic',227,[83+24*(i%5),23*(i//5),24,23],f'driver_{i:02d}','drivers',87+i)
    save('N_pangfx.pic',227,[0,139,7,120],'pursuit_scale_n','pursuit',131)
    save('H_pan2.pic',256,[225,0,7,300],'pursuit_scale_h','pursuit',132)
    save('N_pangfx.pic',227,[9,207,17,12],'pursuit_leader','pursuit',133)
    save('N_sysgfx.pic',256,[0,190,153,50],'finish_banner','finish',109)
    for i,rect in enumerate([[153,0,89,84],[0,88,89,84],[89,88,89,84]]):save('N_sysg_2.pic',242,rect,f'finish_{i+1}','finish',110+i)
    save('N_sysgfx.pic',256,[204,0,28,25],'pause_icon','misc',130)
    # Compare to existing originals so nothing is needlessly regenerated.
    previous=json.loads((ROOT/'assets/hud_png/manifest.json').read_text(encoding='utf-8'))
    covered={(r.get('source','').lower(),tuple(r.get('source_rect',[]))) for r in previous['resources'] if r.get('group')=='sprites'}
    assert all((r['source'].lower(),tuple(r['source_rect'])) not in covered for r in resources)
    font_records=[]
    for family,filename in [('position','POS_H.LFT'),('speed','SPEED_H.LFT'),('time','YELLOW_H.LFT'),('mini','mini.LFT'),('small','small.LFT')]:
        file=GAME/'fonts'/filename;data=file.read_bytes();height=struct.unpack_from('<H',data,10)[0];glyphs=[]
        directory=OUT/'fonts/references'/family;directory.mkdir(exist_ok=True)
        for code in range(32,256):
            i=code-32;off=struct.unpack_from('<i',data,12+i*4)[0];w=struct.unpack_from('<h',data,1676+i*2)[0]
            if off<0 or w<=0:continue
            indices=data[2124+off:2124+off+w*height]
            if len(indices)!=w*height or not any(indices):continue
            im=Image.frombytes('RGBA',(w,height),bytes(v for idx in indices for v in (*palette[idx*3:idx*3+3],0 if idx==0 else 255)))
            path=directory/f'{code:04x}.png';im.save(path)
            glyphs.append(dict(code=code,character=chr(code),native_size=[w,height],reference=path.relative_to(OUT).as_posix()))
        font_records.append(dict(family=family,source=file.relative_to(GAME).as_posix(),source_sha256=hashlib.sha256(data).hexdigest(),height=height,glyphs=glyphs))
    manifest=dict(version=1,integrated=False,scale=8,resources=resources,fonts=font_records,
        previous_hud='../hud_png/manifest.json',scope='Menu title plus remaining HUD sprites referenced by render_race_hud_status and pause marker; world/car preview sprites and post-race trophy models are separate.')
    (OUT/'manifest.json').write_text(json.dumps(manifest,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
    for group in sorted({r['group'] for r in resources}):
        rows=[r for r in resources if r['group']==group];board=Image.new('RGB',(1000,((len(rows)+3)//4)*230),'#393941');draw=ImageDraw.Draw(board)
        for n,r in enumerate(rows):
            x=(n%4)*250;y=(n//4)*230;draw.text((x+5,y+5),r['id'],fill='white');im=Image.open(OUT/r['reference'])
            scale=min(230/im.width,190/im.height);im=im.resize((round(im.width*scale),round(im.height*scale)),Image.Resampling.NEAREST);board.paste(im,(x+5,y+30),im)
        board.save(OUT/f'previews/original_{group}.png')
    board=Image.new('RGB',(1500,5*170),'#393941');draw=ImageDraw.Draw(board)
    for n,f in enumerate(font_records):
        draw.text((5,n*170+5),f['family']+' '+str(f['height'])+'px',fill='white');x=5
        selected=[r for r in f['glyphs'] if r['character'] in '0123456789:/ABGMRW']
        for r in selected:
            im=Image.open(OUT/r['reference']);s=min(4,120/im.height);im=im.resize((round(im.width*s),round(im.height*s)),Image.Resampling.NEAREST)
            if x+im.width>1500:break
            board.paste(im,(x,n*170+35),im);x+=im.width+8
    board.save(OUT/'previews/original_fonts.png')
    print(json.dumps({'sprites':len(resources),'font_families':[(f['family'],len(f['glyphs'])) for f in font_records]}))
if __name__=='__main__':main()
