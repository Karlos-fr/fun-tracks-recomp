"""Décode les fiches de choix des voitures et leurs variantes indisponibles."""
import os
from pathlib import Path
import hashlib,json
from PIL import Image,ImageDraw
ROOT=Path(__file__).resolve().parents[1]
GAME=Path(os.environ['FT_GAME_DIR'])/'Baltazar/data'
OUT=ROOT/'assets/cars_png'
NAMES=[('coop','Coop'),('banana','Banana'),('evac','Evac'),('enforcer','Enforcer'),('redneck','Redneck'),
       ('school_bus','School Bus'),('monster','Monster'),('bug','BUG'),('smoke','Smoke'),('vegas','Vegas'),('ignition','IGNITION')]

def main():
    palette=(GAME/'Menu.col').read_bytes()[8:776]
    for part in ['references/cards','references/unavailable','references/demo','png/cards','png/unavailable','png/demo','prompts','previews']:
        (OUT/part).mkdir(parents=True,exist_ok=True)
    def decode(indices,w,h):
        rgba=bytes(v for i in indices for v in (*palette[i*3:i*3+3],0 if i==0 else 255))
        return Image.frombytes('RGBA',(w,h),rgba)
    assets=[]
    for file,group in [('bilar.pic','cards'),('democar.pic','unavailable')]:
        payload=(GAME/file).read_bytes(); assert len(payload)==846+11*186*61
        sheet=Image.new('RGB',(186*4,115*3),'#303038'); draw=ImageDraw.Draw(sheet)
        for i,(name,title) in enumerate(NAMES):
            output_group='demo' if group=='unavailable' and i==3 else group
            offset=846+i*186*61; pixels=payload[offset:offset+186*61]
            im=decode(pixels,186,61)
            ref=OUT/'references'/output_group/(name+'.png'); im.save(ref)
            row=dict(id=output_group+'_'+name,car=name,title=title,index=i,group=output_group,native_size=[186,61],source=file,source_offset=offset,
                source_sha256=hashlib.sha256(payload).hexdigest(),reference=ref.relative_to(OUT).as_posix(),png=f'png/{output_group}/{name}.png',
                method='imagegen_builtin',status='pending_generation')
            if output_group in ['cards','demo']:
                stats=[]
                for stat,y0,y1 in [('ACC',10,15),('TURBO',21,26),('SPEED',32,37),('GRIP',42,47)]:
                    xs=[]
                    for y in range(y0,y1):
                        for x in range(62,114):
                            c=palette[pixels[y*186+x]*3:pixels[y*186+x]*3+3]
                            if 10<=c[0]<110 and c[1]>=110 and c[2]>=170: xs.append(x)
                    stats.append(dict(label=stat,source_y=[y0,y1],cyan_extent_x=[min(xs),max(xs)+1] if xs else None))
                row['bar_measurements']=stats
            else: row['normal_counterpart']='cards_'+name
            assets.append(row)
            x=(i%4)*186; y=(i//4)*115; draw.text((x+5,y+4),title,fill='white'); sheet.paste(im,(x,y+24),im)
        sheet.save(OUT/'previews'/('original_'+Path(file).stem+'.png'))
    file='Car_sel.pic'; payload=(GAME/file).read_bytes(); assert len(payload)==846+255*74
    ref=OUT/'references/selection_controls.png'; decode(payload[846:],255,74).save(ref)
    assets.append(dict(id='selection_controls',group='controls',title='Commandes du choix de voiture',native_size=[255,74],
        source=file,source_offset=846,source_sha256=hashlib.sha256(payload).hexdigest(),reference=ref.relative_to(OUT).as_posix(),
        png='png/selection_controls.png',method='imagegen_builtin',status='pending_generation'))
    same={}
    for r in assets:
        im=Image.open(OUT/r['reference']); key=(im.size,hashlib.sha256(im.tobytes()).hexdigest())
        same.setdefault(key,[]).append(r['id'])
    manifest=dict(version=1,scope='Fiches 2D de choix des voitures : 11 normales, 10 indisponibles, variante Enforcer de democar.pic et commandes de sélection.',
        palette='baltazar/data/Menu.col, bytes 8..775, index 0 transparent',resources=assets,duplicates=[v for v in same.values() if len(v)>1],integrated=False)
    (OUT/'manifest.json').write_text(json.dumps(manifest,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
    print(f'{len(assets)} références extraites ; {len(manifest["duplicates"])} groupes de doublons exacts.')
if __name__=='__main__': main()
