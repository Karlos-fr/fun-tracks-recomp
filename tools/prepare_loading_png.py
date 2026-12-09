"""Extract track loading backgrounds and shared overlays from original PIC files."""
import os
from pathlib import Path
import hashlib,json,struct
from PIL import Image,ImageDraw
ROOT=Path(__file__).resolve().parents[1]
GAME=Path(os.environ['FT_GAME_DIR'])
OUT=ROOT/'assets/loading_png'

def main():
    for d in ['references/backgrounds','references/sprites','references/fonts','png/backgrounds','png/sprites','raw','prompts','previews']:
        (OUT/d).mkdir(parents=True,exist_ok=True)
    resources=[]
    def save(data,file,rect,id,group,transparent):
        x,y,w,h=rect
        palette_file=Path(file).with_suffix('.COL') if group=='backgrounds' else Path('sys.col')
        palette=(GAME/palette_file).read_bytes()[8:776]
        indices=bytes(data[846+(y+j)*(320 if group=='backgrounds' else 256)+x+k] for j in range(h) for k in range(w))
        rgba=bytes(v for i in indices for v in (*palette[i*3:i*3+3],0 if transparent and i==0 else 255))
        im=Image.frombytes('RGBA',(w,h),rgba)
        ref=f'references/{group}/{id}.png';im.save(OUT/ref)
        resources.append(dict(id=id,source=file,palette=palette_file.as_posix(),source_sha256=hashlib.sha256(data).hexdigest(),source_rect=rect,native_size=[w,h],reference=ref,png=f'png/{group}/{id}.png',raw=f'raw/{id}.png',transparent=transparent,scale=8,target_size=[w*8,h*8],status='pending'))
    for file in sorted((GAME/'LEVELS').glob('*/*.PIC')):
        data=file.read_bytes();assert len(data)==64846
        save(data,file.relative_to(GAME).as_posix(),[0,0,320,200],file.stem.lower(),'backgrounds',False)
    data=(GAME/'N_sysgfx.pic').read_bytes()
    for n,name in enumerate(['corner_top_left','corner_top_right','corner_bottom_left','corner_bottom_right']):
        save(data,'N_sysgfx.pic',[236,n*20,20,20],name,'sprites',True)
    save(data,'N_sysgfx.pic',[153,190,61,58],'emblem','sprites',True)
    board=Image.new('RGB',(1280,3*450),'#33333b');draw=ImageDraw.Draw(board)
    for n,r in enumerate(resources):
        x=(n%4)*320;y=(n//4)*450
        draw.text((x+5,y+5),r['id'],fill='white')
        im=Image.open(OUT/r['reference']);im.thumbnail((310,400))
        if r['transparent']: im=im.resize((im.width*4,im.height*4),Image.Resampling.NEAREST)
        board.paste(im,(x+5,y+35),im)
    board.save(OUT/'previews/original_inventory.png')
    manifest=dict(version=1,integrated=False,resources=resources,
        evidence=['game/application/race_loading.c:ft_app_draw_track_loading_screen','game/application/race_loading.c:ft_app_update_loading_progress','game/application/game_lifecycle_graphics.c:loading sprite creation'],
        text=dict(fonts=['Baltazar/data/red_lite.lft','Baltazar/data/bluelite.lft'],track_names='FT_TEXT_TRACK_MOOSEJAW_FALLS through FT_TEXT_TRACK_TOKYO_BULLET',loading='FT_TEXT_LOADING',progress='Moving split between two colored renderings of localized loading text; no separate progress-bar bitmap.'))
    (OUT/'manifest.json').write_text(json.dumps(manifest,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
    print(json.dumps({'resources':len(resources),'out':str(OUT)}))
if __name__=='__main__':main()
