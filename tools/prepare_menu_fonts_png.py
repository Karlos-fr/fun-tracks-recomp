"""Extrait les six états des lettres de capsules et leurs références pour ImageGen."""
import os
from pathlib import Path
from collections import Counter
import hashlib,json,struct
import numpy as np
from PIL import Image,ImageDraw

ROOT=Path(__file__).resolve().parents[1]/'assets/menu_fonts_png'
GAME=Path(os.environ['FT_GAME_DIR'])
FONTS=['red_lite','red_dark','red_grey','bluelite','bluedark','bluegrey']
STATES={name:('grey' if 'grey' in name else 'dark' if 'dark' in name else 'bright') for name in FONTS}
FOREGROUND={181,206,207,208,209,210,229,*range(215,224),*range(230,240)}
ACCENTS={97:'Å',98:'Ä',99:'Ö',101:'Ó',102:'Ñ',103:'É',104:'Ü',105:'¿',106:'¡'}


def save_json(path,value):
    path.parent.mkdir(parents=True,exist_ok=True)
    path.write_text(json.dumps(value,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')


def main():
    if (ROOT/'manifest.json').exists():
        raise SystemExit('Inventaire existant : ne pas réinitialiser une production en cours.')
    palette_bytes=(GAME/'sys.col').read_bytes()[8:776]
    palette=np.frombuffer(palette_bytes,dtype=np.uint8).reshape(256,3)
    fonts={}; font_records=[]; mappings=[]
    for name in FONTS:
        path=GAME/'Baltazar/data'/(name+'.lft');data=path.read_bytes()
        assert data[:6]==b'LFT\0d\0'
        h=struct.unpack_from('<H',data,10)[0];glyphs={};metrics=[]
        for code in range(32,256):
            offset=struct.unpack_from('<i',data,12+4*(code-32))[0]
            w=struct.unpack_from('<h',data,1676+2*(code-32))[0]
            metrics.append(dict(code=code,offset=offset,width=w,height=h))
            if offset<0 or w<=0:continue
            end=2124+offset+w*h;assert end<=len(data)
            a=np.frombuffer(data[2124+offset:end],dtype=np.uint8).reshape(h,w)
            mask=np.isin(a,list(FOREGROUND))
            if not mask.any():continue
            rgba=np.concatenate([palette[a],(mask.astype(np.uint8)*255)[...,None]],axis=2)
            # Normaliser uniquement les RGB des pixels invisibles de la référence.
            rgba[~mask,:3]=0
            image=Image.fromarray(rgba);original=Image.fromarray(palette[a])
            folder=ROOT/'references/originals'/name;folder.mkdir(parents=True,exist_ok=True)
            original.save(folder/f'{code:04x}.png')
            glyphs[code]=dict(indices=a,image=image,width=w,height=h,
                rgba_sha256=hashlib.sha256(image.tobytes()).hexdigest())
            mappings.append(dict(font=name,source=path.relative_to(GAME).as_posix(),code=code,
                state=STATES[name],native_size=[w,h],master=f'{code:04x}',
                png=f'png/{STATES[name]}/{code:04x}.png',
                pack_path=f'Baltazar/data/{name}.lft/{code:04x}.png'))
        fonts[name]=glyphs
        font_records.append(dict(name=name,source=path.relative_to(GAME).as_posix(),
            sha256=hashlib.sha256(data).hexdigest(),height=h,drawable=len(glyphs),
            default_width=struct.unpack_from('<h',data,8)[0],metrics=metrics))
    codes=sorted(set().union(*(g.keys() for g in fonts.values())))
    side=max(max(max(g['width'],g['height']) for g in family.values()) for family in fonts.values())+2
    resources=[]
    for code in codes:
        origin='red_lite' if code in fonts['red_lite'] else 'bluedark'
        g=fonts[origin][code];w,h=g['width'],g['height']
        left,top=(side-w)//2,(side-h)//2
        canvas=Image.new('RGBA',(side,side));canvas.paste(g['image'],(left,top))
        ref=ROOT/'references/masters'/f'{code:04x}.png';ref.parent.mkdir(parents=True,exist_ok=True);canvas.save(ref)
        glyph=ROOT/'references/isolated'/f'{code:04x}.png';glyph.parent.mkdir(parents=True,exist_ok=True);g['image'].save(glyph)
        label={100:'~',123:'(',124:'vertical bar',125:')'}.get(code,ACCENTS.get(code,chr(code) if code<97 else f'custom_{code:04x}'))
        enlarged=ROOT/'references/enlarged'/f'{code:04x}.png';enlarged.parent.mkdir(parents=True,exist_ok=True)
        canvas.resize((1088,1088),Image.Resampling.NEAREST).save(enlarged)
        resources.append(dict(id=f'{code:04x}',code=code,label=label,source_font=origin,
            source=f'Baltazar/data/{origin}.lft',native_size=[w,h],canvas_size=[side,side],
            source_rect=[left,top,w,h],source_ink_bbox=list(g['image'].getbbox()),
            source_rgba_sha256=g['rgba_sha256'],reference=ref.relative_to(ROOT).as_posix(),
            generation_reference=enlarged.relative_to(ROOT).as_posix(),
            isolated_reference=glyph.relative_to(ROOT).as_posix(),
            raw=f'raw/{code:04x}.png',png=f'png/master/{code:04x}.png',scale=64,
            available_states=sorted({m['state'] for m in mappings if m['code']==code}),
            method='imagegen_builtin',status='pending_generation'))
    for folder in ['raw','prompts','png/master','png/bright','png/dark','png/grey','previews']:
        (ROOT/folder).mkdir(parents=True,exist_ok=True)
    comparisons=[]
    for name,family in fonts.items():
        common=sorted(fonts['red_lite'].keys()&family.keys());different=[]
        for code in common:
            a=fonts['red_lite'][code]['image'];b=family[code]['image']
            if a.size!=b.size or a.getchannel('A').tobytes()!=b.getchannel('A').tobytes():different.append(code)
        comparisons.append(dict(font=name,common_codes=len(common),native_foreground_mask_differences=different))
    for start in range(0,len(resources),16):
        board=Image.new('RGB',(960,1040),'#383840');draw=ImageDraw.Draw(board)
        for i,r in enumerate(resources[start:start+16]):
            x=(i%4)*240;y=(i//4)*260;draw.text((x+8,y+6),f"0x{r['id']}  {r['source_font']}",fill='white')
            im=Image.open(ROOT/r['reference']).resize((204,204),Image.Resampling.NEAREST)
            board.paste(im,(x+18,y+30),im)
        board.save(ROOT/'previews'/f'original_masters_{start//16:02d}.png')
    audit=dict(font_files=font_records,master_codes=len(codes),font_entries=len(mappings),
        palette_source='SYS.COL',palette_sha256=hashlib.sha256(palette_bytes).hexdigest(),
        foreground_palette_indices=sorted(FOREGROUND),native_mask_comparisons=comparisons,
        scope='Six capsule-menu font states; mini.LFT and small.LFT are distinct system fonts outside this shared family.',
        note='Same design family, not six pixel-identical bitmaps. Capsule background removed by original palette index groups; no tracing or vector generation.')
    save_json(ROOT/'inventory.json',audit)
    save_json(ROOT/'manifest.json',dict(version=1,method='One ImageGen master per native character, script recoloring authorized by user',
        integrated=False,resources=resources,font_mappings=mappings))
    print(json.dumps(dict(masters=len(resources),font_entries=len(mappings),canvas=side,
        native_font_files=len(FONTS),states=dict(Counter(m['state'] for m in mappings))),ensure_ascii=False))


if __name__=='__main__':main()
