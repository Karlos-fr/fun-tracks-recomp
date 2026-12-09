"""Extrait uniquement les références originales du HUD pour ImageGen."""
import os
from pathlib import Path
import hashlib,json,re,struct
from PIL import Image
ROOT=Path(__file__).resolve().parents[1]
GAME=Path(os.environ['FT_GAME_DIR'])
OUT=ROOT/'assets/hud_png'

def main():
    palette=(GAME/'sys.col').read_bytes()[8:776]
    records=[]
    def save(indices,w,h,id,group,meta):
        rgba=bytes(v for i in indices for v in (*palette[i*3:i*3+3],0 if i==0 else 255))
        image=Image.frombytes('RGBA',(w,h),rgba)
        ref=OUT/'references'/group/(id+'.png'); ref.parent.mkdir(parents=True,exist_ok=True)
        image.save(ref)
        (OUT/'png'/group).mkdir(parents=True,exist_ok=True)
        (OUT/'prompts').mkdir(parents=True,exist_ok=True)
        records.append(dict(id=id,group=group,native_size=[w,h],reference=ref.relative_to(OUT).as_posix(),
            png=f'png/{group}/{id}.png',method='imagegen_builtin',status='pending_generation',**meta))
    source=(ROOT/'game/application/game_lifecycle_graphics.c').read_text(encoding='utf-8')
    block=source.split('FtImageRect g_race_panel_layout_h[36] = {',1)[1].split('};',1)[0]
    rects=[tuple(map(int,m)) for m in re.findall(r'\{\s*(\d+),\s*(\d+),\s*(\d+),\s*(\d+)\s*\}',block)]
    specs=[(i,r,'H_pan1.pic',n) for i,r,n in [(0,0,'total_time'),(1,1,'lap_time'),(2,2,'position_label'),(3,3,'rpm_dial'),(4,26,'needle_cap')]]
    specs += [(5+i,4+i,'H_pan2.pic',f'gear_{i}') for i in range(9)]
    specs += [(14+i,27+i,'H_pan1.pic',n) for i,n in enumerate(['turbo_frame','turbo_indicator_a','turbo_indicator_b'])]
    for handle,rect,file,name in specs:
        data=(GAME/file).read_bytes(); x,y,w,h=rects[rect]
        pixels=bytes(data[846+(y+j)*256+x+k] for j in range(h) for k in range(w))
        save(pixels,w,h,name,'sprites',dict(source=file,source_rect=[x,y,w,h],resource_handle=handle,source_sha256=hashlib.sha256(data).hexdigest()))
    for family in ['pos','speed','yellow']:
        file=GAME/'fonts'/(family.upper()+'_H.LFT'); data=file.read_bytes()
        h=struct.unpack_from('<H',data,10)[0]
        for code in range(32,256):
            i=code-32; offset=struct.unpack_from('<i',data,12+4*i)[0]; w=struct.unpack_from('<h',data,1676+2*i)[0]
            if offset<0 or w<=0: continue
            pixels=data[2124+offset:2124+offset+w*h]
            if not any(pixels): continue
            save(pixels,w,h,f'{family}_{code:04x}',f'fonts/{family}',dict(source=file.relative_to(GAME).as_posix(),code=code,character=chr(code),source_sha256=hashlib.sha256(data).hexdigest()))
    manifest=dict(version=2,method='PNG générés individuellement avec ImageGen depuis les originaux',integrated=False,resources=records)
    (OUT/'manifest.json').write_text(json.dumps(manifest,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
    print(f'{len(records)} références originales extraites.')
if __name__=='__main__': main()
