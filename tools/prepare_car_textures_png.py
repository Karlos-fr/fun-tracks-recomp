"""Décode les atlas automobiles sans changer leurs coordonnées UV."""
import os
from pathlib import Path
import hashlib,json
from PIL import Image,ImageDraw
from dump_textures import page_hash
ROOT=Path(__file__).resolve().parents[1]
GAME=Path(os.environ['FT_GAME_DIR'])
OUT=ROOT/'assets/cars_png'

def main():
    palette_path=GAME/'LEVELS/Canada/CANADA.COL'
    palette=palette_path.read_bytes()[8:776]
    primary=GAME/'CARS/Cars.tex'; menu=GAME/'Baltazar/data/Menucar.tex'
    assert primary.read_bytes()==menu.read_bytes(),'Les alias course/menu ont changé'
    manifest=json.loads((OUT/'manifest.json').read_text(encoding='utf-8'))
    manifest['resources']=[r for r in manifest['resources'] if not r['group'].startswith('textures/')]
    entries=[]
    for category,source,aliases in [('main',primary,['CARS/Cars.tex','Baltazar/data/Menucar.tex']),
                                    ('scene',GAME/'Baltazar/data/textures/Cars.tex',['Baltazar/data/textures/Cars.tex'])]:
        data=source.read_bytes(); assert len(data)==6*65536+64 and data[-64:]==bytes(64)
        refdir=OUT/'references/textures'/category; refdir.mkdir(parents=True,exist_ok=True)
        (OUT/'png/textures'/category).mkdir(parents=True,exist_ok=True)
        sheet=Image.new('RGB',(256*3,280*2),'#303038'); draw=ImageDraw.Draw(sheet)
        for page in range(6):
            pixels=data[page*65536:(page+1)*65536]
            im=Image.frombytes('P',(256,256),pixels); im.putpalette(palette); im=im.convert('RGB')
            ref=refdir/f'page_{page:02d}.png'; im.save(ref)
            item=dict(id=f'textures_{category}_page_{page:02d}',group='textures/'+category,title=f'Atlas {category} {page}',
                native_size=[256,256],requested_size=[1024,1024],page_index=page,source=source.relative_to(GAME).as_posix(),
                source_aliases=aliases,source_offset=page*65536,source_bytes=65536,
                source_sha256=hashlib.sha256(data).hexdigest(),page_sha256=hashlib.sha256(pixels).hexdigest(),
                texture_pack_hash=f'{page_hash(pixels):08x}',reference=ref.relative_to(OUT).as_posix(),
                png=f'png/textures/{category}/page_{page:02d}.png',palette=palette_path.relative_to(GAME).as_posix(),
                uv_layout='identity, original normalized UVs; no rotation, crop, island relocation or padding',
                method='imagegen_builtin',status='pending_generation')
            manifest['resources'].append(item)
            x=(page%3)*256; y=(page//3)*280; draw.text((x+6,y+5),f'{category} / page {page}',fill='white'); sheet.paste(im,(x,y+24))
            entries.append(dict(hash=item['texture_pack_hash'],source=item['source'],page=page,aliases=aliases,png=item['png']))
        sheet.save(OUT/'previews'/('original_textures_'+category+'.png'))
    manifest['texture_notes']=dict(unique_full_pages=12,shared_primary_sources=['CARS/Cars.tex','Baltazar/data/Menucar.tex'],
        padding='Les 64 octets finaux nuls de chaque TEX sont consignés mais ne constituent pas un atlas de voiture à restaurer.',
        byte_layout='Pages de 65536 octets à partir de l’offset 0 ; aucun en-tête de 64 octets.',
        runtime='Le chargeur existant utilise textures_hd/x4/<hash>.png en 1024 × 1024. Les sorties génératives doivent être contrôlées avant installation.')
    manifest['scope']='Fiches de sélection des voitures, variantes et atlas de textures des modèles 3D en course et dans les menus.'
    (OUT/'manifest.json').write_text(json.dumps(manifest,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
    (OUT/'texture_pack_mapping.json').write_text(json.dumps(entries,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
    print('12 atlas uniques ; textures course et voitures du menu partagées ; 35 images au total.')
if __name__=='__main__': main()
