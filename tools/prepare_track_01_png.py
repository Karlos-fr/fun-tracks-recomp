"""Extrait les références du premier circuit : Moosejaw Falls / Canada."""
import os
from pathlib import Path
import argparse,hashlib,json
from PIL import Image,ImageDraw
from dump_textures import page_hash
ROOT=Path(__file__).resolve().parents[1]

def main():
    ap=argparse.ArgumentParser()
    ap.add_argument('--game-dir',type=Path,default=Path(os.environ.get('FT_GAME_DIR','.')))
    ap.add_argument('--output',type=Path,default=ROOT/'assets/tracks_png/01_moosejaw_falls')
    args=ap.parse_args(); game=args.game_dir; out=args.output
    for part in ['references/base','references/3dfx','png/base','png/3dfx','prompts','previews','previews/uv']:
        (out/part).mkdir(parents=True,exist_ok=True)
    source=game/'LEVELS/Canada/CANADA.TEX'; palette_path=game/'LEVELS/Canada/CANADA.COL'
    data=source.read_bytes(); assert len(data)==16*65536
    palette=palette_path.read_bytes()[8:776]; assert len(palette)==768
    records=[]; hashes={}
    def save_page(pixels,page,variant,provenance):
        im=Image.frombytes('P',(256,256),pixels); im.putpalette(palette); im=im.convert('RGB')
        ref=out/'references'/variant/f'page_{page:02d}.png'; im.save(ref)
        digest=hashlib.sha256(pixels).hexdigest()
        row=dict(id=f'{variant}_page_{page:02d}',variant=variant,page_index=page,native_size=[256,256],requested_size=[1024,1024],
            source_offset=page*65536,page_sha256=digest,texture_pack_hash=f'{page_hash(pixels):08x}',
            reference=ref.relative_to(out).as_posix(),png=f'png/{variant}/page_{page:02d}.png',
            palette=palette_path.relative_to(game).as_posix(),uv_layout='identity normalized coordinates, full page, no crop or repacking',
            method='imagegen_builtin',status='pending_generation',**provenance)
        if digest in hashes: row['alias_of']=hashes[digest]
        else: hashes[digest]=row['id']
        records.append(row)
    for page in range(16):
        save_page(data[page*65536:(page+1)*65536],page,'base',dict(source=source.relative_to(game).as_posix(),source_sha256=hashlib.sha256(data).hexdigest()))
    # Même copie de cases que game/renderer/tfx_atlases.c, option DÉCOR du 3dfx.
    tfx_path=game/'LEVELS/Canada/CANADA.TFX'; supplement=tfx_path.read_bytes(); assert len(supplement)==64*256
    patched=bytearray(data); cells=[85,86,87,88]
    for k,cell in enumerate(cells):
        for y in range(64):
            src=(k//4*64+y)*256+(k%4)*64
            dst=(cell//4*64+y)*256+(cell%4)*64
            patched[dst:dst+64]=supplement[src:src+64]
    changed=[]
    for page in range(16):
        before=data[page*65536:(page+1)*65536]; after=bytes(patched[page*65536:(page+1)*65536])
        if before!=after:
            changed.append(page)
            save_page(after,page,'3dfx',dict(source=source.relative_to(game).as_posix(),source_sha256=hashlib.sha256(data).hexdigest(),
                supplement=tfx_path.relative_to(game).as_posix(),supplement_sha256=hashlib.sha256(supplement).hexdigest(),replacement_cells=cells))
    assert changed==[5]
    board=Image.new('RGB',(4*256,4*280),'#303038'); draw=ImageDraw.Draw(board)
    for row in records:
        if row['variant']!='base': continue
        i=row['page_index']; x=(i%4)*256; y=(i//4)*280
        draw.text((x+5,y+5),f'Page {i:02d}',fill='white'); board.paste(Image.open(out/row['reference']),(x,y+24))
    board.save(out/'previews/original_inventory.png')
    manifest=dict(version=1,track_index=0,track_name='Moosejaw Falls',country='Canada',
        identification=['game/application/menu_text_tables.c : g_menu_track_display_names[0]',
                        'game/application/race_loading.c : FT_SELECTED_TRACK_INDEX == 0'],
        resources=records,integrated=False,
        exclusions={'Canada.pan':'table de combinaison de couleurs 256 × 256, pas une image de panorama',
                    'Canada.tab':'table de palette, pas une texture',
                    'Baltazar/data/textures/canada.tex':'atlas de la scène animée des menus, différent du circuit de course ; hors de ce lot'},
        shared_pages_3dfx=[i for i in range(16) if i not in changed])
    (out/'manifest.json').write_text(json.dumps(manifest,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
    mapping=[dict(hash=r['texture_pack_hash'],page=r['page_index'],variant=r['variant'],png=r['png'],source=r['source']) for r in records]
    (out/'texture_pack_mapping.json').write_text(json.dumps(mapping,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
    print(f'{len(records)} références ; {len(hashes)} pages uniques ; pages partagées avec 3dfx : 15')
if __name__=='__main__': main()
