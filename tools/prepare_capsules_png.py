"""Décode les références MenuBkg.dat pour les restaurations PNG ImageGen."""
import os
from pathlib import Path
import hashlib,json
from PIL import Image,ImageDraw
ROOT=Path(__file__).resolve().parents[1]
OUT=ROOT/'assets/menu_capsules_png'
GAME=Path(os.environ['FT_GAME_DIR'])

def main():
    inventory=json.loads((ROOT/'assets/hd_ui/inventory/capsules.json').read_text(encoding='utf-8'))
    data=(GAME/'menubkg.dat').read_bytes(); assert len(data)==37720
    palette=(GAME/'sys.col').read_bytes()[8:776]
    remap=dict([(193,245),(195,189),(196,190),(213,180),(214,187),(253,188),(192,189),(194,244)])
    for d in ['references/blocks/red','references/blocks/blue','references/assets/red','references/assets/blue','png/red','png/blue','prompts','previews']:
        (OUT/d).mkdir(parents=True,exist_ok=True)
    def decode(indices,w,h,color):
        pixels=bytes(v for i in indices for v in (*palette[(remap.get(i,i) if color=='blue' else i)*3:(remap.get(i,i) if color=='blue' else i)*3+3],0 if i==0 else 255))
        return Image.frombytes('RGBA',(w,h),pixels)
    block_records=[]; assets=[]
    for color in ['red','blue']:
        blocks={}
        for b in inventory['blocks']:
            w,h,offset=b['width'],b['height'],b['offset']
            indices=bytes(v for y in range(h-1,-1,-1) for v in data[offset+y*w:offset+(y+1)*w])
            image=decode(indices,w,h,color); blocks[b['id']]=image
            path=OUT/'references/blocks'/color/(b['id']+'.png'); image.save(path)
            block_records.append(dict(id=b['id'],color=color,source_offset=offset,size=[w,h],reference=path.relative_to(OUT).as_posix()))
        w=160; full=Image.new('RGBA',(w,38))
        # Emplacements exacts du moteur pour une région isolée de largeur logique 128.
        fill=decode(data[37696:37720],1,24,color)
        for x in range(16,w-16): full.paste(fill,(x,8))
        for name,x,y in [('top_left',0,0),('bottom_left',0,19),('top_right',w-16,0),('bottom_right',w-16,19)]:
            full.alpha_composite(blocks[name],(x,y))
        sources={'capsule':full,'end_left':full.crop((0,0,16,38)),'end_right':full.crop((w-16,0,w,38)),
                 'middle':full.crop((w//2-32,0,w//2+32,38))}
        for name,image in sources.items():
            path=OUT/'references/assets'/color/(name+'.png'); image.save(path)
            assets.append(dict(id=color+'_'+name,color=color,part=name,native_size=list(image.size),reference=path.relative_to(OUT).as_posix(),png=f'png/{color}/{name}.png',method='imagegen_builtin',status='pending_generation'))
        board=Image.new('RGB',(1100,7*140),'#303038'); draw=ImageDraw.Draw(board)
        for i,(name,image) in enumerate(blocks.items()):
            x=(i%10)*110; y=(i//10)*140
            draw.text((x+2,y+5),name,fill='white')
            scale=min(104/image.width,108/image.height)
            im=image.resize((round(image.width*scale),round(image.height*scale)),Image.Resampling.NEAREST)
            board.paste(im,(x+2,y+25),im)
        board.save(OUT/'previews'/('original_blocks_'+color+'.png'))
    # Doublons de demi-blocs, après suppression du RGB des pixels transparents.
    groups={}
    for r in block_records:
        im=Image.open(OUT/r['reference'])
        for half,box in [('upper',(0,0,im.width,10)),('lower',(0,10,im.width,19))]:
            part=im.crop(box); normalized=Image.new('RGBA',part.size); normalized.alpha_composite(part)
            key=(part.size,hashlib.sha256(normalized.tobytes()).hexdigest())
            groups.setdefault(key,[]).append(dict(color=r['color'],block=r['id'],half=half))
    duplicates=[v for v in groups.values() if len(v)>1]
    manifest=dict(version=1,source='MenuBkg.dat',source_sha256=hashlib.sha256(data).hexdigest(),storage_rows='bottom_to_top',
        split_rows=[10,9],block_inventory=block_records,shared_half_blocks=duplicates,resources=assets,
        integrated=False,note='Les blocs décalés sont des variantes de raccords ; les sources génératives réutilisables sont séparées de leur inventaire historique.')
    (OUT/'manifest.json').write_text(json.dumps(manifest,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
    print(f'{len(block_records)} références de blocs, {len(assets)} images à restaurer, {len(duplicates)} groupes de demi-blocs identiques.')
if __name__=='__main__': main()
