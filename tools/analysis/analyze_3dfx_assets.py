"""Relève les ressources TFX de l'installation et compare les atlas communs à leurs TEX.

Les images de travail sont écrites uniquement dans build/ : aucune donnée du jeu n'est livrée
avec le dépôt. Les TFX de circuit sont des compléments, pas des remplacements de tout le TEX.
"""
from __future__ import annotations
import argparse
import hashlib
import json
import re
from pathlib import Path
import pefile
from analyze_3dfx_render import EXPECTED_SHA256, ROOT


def analyze(game: Path, output: Path, preview: Path | None, track_preview: Path | None = None) -> dict:
    """Décrit les fichiers et, sur demande, affiche les atlas bruts avec la palette du Canada."""
    exe=next(p for p in game.iterdir() if p.name.lower()=='fun_3dfx.exe')
    raw=exe.read_bytes()
    if hashlib.sha256(raw).hexdigest()!=EXPECTED_SHA256:raise ValueError('Version inconnue')
    mapped=pefile.PE(data=raw).get_memory_mapped_image()
    names=[]
    for match in re.finditer(rb'[A-Za-z0-9_%\\/.-]+\.TFX',mapped,re.IGNORECASE):
        names.append({'address':f'{0x400000+match.start():08X}','text':match[0].decode()})
    slots=[]
    for index in range(8):
        address=0x4704B0+index*50
        name=mapped[address-0x400000:address-0x400000+50].split(b'\0')[0].decode()
        slots.append({'slot':index,'address':f'{address:08X}','path':name})
    referenced={slot['path'].replace('\\','/').lower() for slot in slots}
    records=[];common=[]
    for file in sorted(game.rglob('*')):
        if file.suffix.lower()!='.tfx':continue
        tex=next((p for p in file.parent.iterdir() if p.name.lower()==file.stem.lower()+'.tex'),None)
        tfx_bytes=file.read_bytes();tex_bytes=tex.read_bytes() if tex else b''
        is_common=file.parent.name.lower()=='general'
        record={'file':file.relative_to(game).as_posix(),'bytes':len(tfx_bytes),'sha256':hashlib.sha256(tfx_bytes).hexdigest(),
                'kind':'common_effect_atlas' if is_common else 'track_supplement',
                'referenced_in_common_loader':file.relative_to(game).as_posix().lower() in referenced,
                'tex_file':tex.relative_to(game).as_posix() if tex else None,'tex_bytes':len(tex_bytes),
                'unique_indices':len(set(tfx_bytes)),
                'same_offset_different_bytes':sum(a!=b for a,b in zip(tfx_bytes,tex_bytes)) if is_common else None,
                'comparison_limit':'Les positions et la palette des sprites doivent être recoupées avec leur chargeur.'}
        records.append(record)
        if is_common and file.relative_to(game).as_posix().lower() in referenced:common.append((file,tex,tfx_bytes,tex_bytes))
    result={'exe_sha256':EXPECTED_SHA256,'resource_name_strings':names,'common_loader_slots':slots,'assets':records,
            'limits':['Statistiques sur les octets bruts : elles ne prouvent pas seules un changement de dessin.',
                      'Les TFX de circuit ne sont pas comparés octet à octet aux grands atlas TEX.',
                      'Les images de travail utilisent la palette du Canada, pas toutes les palettes de course.']}
    output.parent.mkdir(parents=True,exist_ok=True)
    output.write_text(json.dumps(result,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
    if preview or track_preview:
        from PIL import Image,ImageDraw
    if preview:
        palette_file=next(p for p in game.rglob('*') if p.name.lower()=='canada.col')
        palette=palette_file.read_bytes()[8:776]
        canvas=Image.new('RGB',(len(common)*260,556),'#202020');draw=ImageDraw.Draw(canvas)
        for index,(tfx,tex,a,b) in enumerate(common):
            for row,blob in enumerate((b,a)):
                image=Image.frombytes('P',(256,256),blob[:65536].ljust(65536,b'\0'));image.putpalette(palette)
                x=index*260; y=22+row*276
                canvas.paste(image.convert('RGB'),(x,y))
                draw.text((x+2,y-17),f'{tfx.stem}: '+('TEX' if row==0 else 'TFX'),fill='white')
        preview.parent.mkdir(parents=True,exist_ok=True);canvas.save(preview)
    if track_preview:
        pages=[]
        for record in records:
            if record['kind']!='track_supplement':continue
            file=game/record['file']
            palette_file=next(p for p in file.parent.iterdir() if p.suffix.lower()=='.col')
            palette=palette_file.read_bytes()[8:776]
            blob=file.read_bytes()
            for page in range((len(blob)+65535)//65536):
                image=Image.frombytes('P',(256,256),blob[page*65536:(page+1)*65536].ljust(65536,b'\0'))
                image.putpalette(palette)
                pages.append((f'{file.stem} TFX {page+1}',image.convert('RGB')))
        canvas=Image.new('RGB',(3*260,((len(pages)+2)//3)*280),'#202020');draw=ImageDraw.Draw(canvas)
        for index,(label,image) in enumerate(pages):
            x=(index%3)*260;y=(index//3)*280
            draw.text((x,y+2),label,fill='white');canvas.paste(image,(x,y+22))
        track_preview.parent.mkdir(parents=True,exist_ok=True);canvas.save(track_preview)
    return result


def main():
    """Lit les chemins et écrit le manifeste, avec une planche de travail facultative."""
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--game',type=Path,required=True)
    parser.add_argument('--output',type=Path,default=ROOT/'docs/analysis/3dfx/assets.json')
    parser.add_argument('--preview',type=Path)
    parser.add_argument('--track-preview',type=Path)
    args=parser.parse_args();result=analyze(args.game,args.output,args.preview,args.track_preview)
    print('Ressources TFX:',len(result['assets']))
    for item in result['assets']:print(item['file'],item['bytes'],item['kind'],item['same_offset_different_bytes'])


if __name__=='__main__':main()
