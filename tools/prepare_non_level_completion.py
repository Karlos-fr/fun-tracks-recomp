"""Extract the remaining non-level images listed by the generated coverage report."""
import os
from pathlib import Path
from collections import Counter
import json,hashlib,math,shutil
from PIL import Image,ImageDraw,ImageOps
REPO=Path(__file__).resolve().parents[1];GAME=Path(os.environ['FT_GAME_DIR']);OUT=REPO/'assets/non_level_completion_png'
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def main():
    for d in ['references','raw','png','prompts','previews']:(OUT/d).mkdir(parents=True,exist_ok=True)
    baseline=OUT/'coverage_before.md'
    if not baseline.exists():shutil.copy2(REPO/'docs/TEXTURE_PACK_COVERAGE.md',baseline)
    rows=[]
    for line in baseline.read_text(encoding='utf-8').splitlines():
        r=[v.strip() for v in line.split('|')[1:-1]]
        if len(r)!=6 or r[4]!='**manque**' or 'LEVELS/' in r[1].upper():continue
        rows.append(dict(group=r[0],source=r[1].strip('`'),title=r[2],piece=r[3]))
    items=[]
    for n,r in enumerate(rows):
        source=GAME/r['source'];data=source.read_bytes();r['source_sha256']=sha(source)
        if source.suffix.lower()=='.pic':
            rect=[int(v.strip()) for v in r.pop('piece').split(',')];x,y,w,h=rect
            pitch=int.from_bytes(data[6:8],'little');assert len(data)>=846+(y+h)*pitch
            indices=b''.join(data[846+(y+j)*pitch+x:846+(y+j)*pitch+x+w] for j in range(h))
            palette_path=GAME/('Baltazar/data/Menu.col' if 'Baltazar' in r['source'] else 'sys.col')
            palette=palette_path.read_bytes()[8:776]
            im=Image.frombytes('RGBA',(w,h),bytes(v for idx in indices for v in (*palette[idx*3:idx*3+3],0 if idx==0 else 255)))
            id=source.stem.lower()+'_'+'_'.join(map(str,rect));r.update(source_rect=rect,native_size=[w,h],palette=palette_path.relative_to(GAME).as_posix(),kind='interface')
        else:
            w=h=256;palette_path=GAME/'LEVELS/Canada/CANADA.COL';palette=palette_path.read_bytes()[8:776]
            indices=data[:65536].ljust(65536,b'\0');im=Image.frombytes('P',(256,256),indices);im.putpalette(palette);im=im.convert('RGBA')
            id='effect_'+source.stem.lower()+'_'+source.suffix[1:].lower();r.update(native_size=[256,256],page=0,kind='effect_atlas',palette=palette_path.relative_to(GAME).as_posix(),valid_native_rows=len(data)//256)
        r.update(id=id,reference=f'references/{id}.png',png=f'png/{id}.png',raw=f'raw/{id}.png',status='pending')
        r['target_size']=[w*max(8,math.ceil(1024/max(w,h))),h*max(8,math.ceil(1024/max(w,h)))]
        im.save(OUT/r['reference']);items.append(r)
    manifest=dict(scope='Only missing non-LEVELS coverage rows; no existing art replaced',resources=items,initial_missing=len(items),game=str(GAME))
    (OUT/'manifest.json').write_text(json.dumps(manifest,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
    for kind in ['interface','effect_atlas']:
        selected=[r for r in items if r['kind']==kind and (kind!='interface' or not r['group'].startswith('Tableau de bord'))]
        board=Image.new('RGB',(1600,math.ceil(len(selected)/5)*280),'#34343d');d=ImageDraw.Draw(board)
        for i,r in enumerate(selected):
            x=i%5*320;y=i//5*280;d.text((x+5,y+5),r['id'],fill='white');im=Image.open(OUT/r['reference']);im=ImageOps.contain(im,(305,235),Image.Resampling.NEAREST);board.paste(im,(x+5+(305-im.width)//2,y+30),im)
        board.save(OUT/'previews'/('original_'+kind+'.png'))
    print(json.dumps(dict(missing=len(items),groups=dict(Counter(r['kind'] for r in items)),out=str(OUT))))
if __name__=='__main__':main()
