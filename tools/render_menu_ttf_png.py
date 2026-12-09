"""PNG du menu depuis une police Windows, géométrie TTF intacte et variantes natives."""
from pathlib import Path
import hashlib,json
import numpy as np
from PIL import Image,ImageDraw,ImageFont,ImageOps

ROOT=Path(__file__).resolve().parents[1]/'assets/menu_fonts_windows'
FONT_PATH=Path('C:/Windows/Fonts/LEELAWDB.TTF')
COLORS={'bright':(240,209,1),'dark':(168,135,7),'grey':(82,82,82)}
CAP_HEIGHT=960
OUTLINE=80


def masks(font,char):
    box=font.getbbox(char,anchor='ls',stroke_width=OUTLINE)
    size=(box[2]-box[0]+4,box[3]-box[1]+4)
    alpha=Image.new('L',size);face=Image.new('L',size)
    xy=(2-box[0],2-box[1])
    ImageDraw.Draw(alpha).text(xy,char,font=font,anchor='ls',fill=255,stroke_width=OUTLINE,stroke_fill=255)
    ImageDraw.Draw(face).text(xy,char,font=font,anchor='ls',fill=255)
    return alpha,face,box


def colored(alpha,face,color):
    a=np.asarray(alpha);f=np.asarray(face,dtype=np.float32)
    fraction=np.clip(f/np.maximum(a.astype(np.float32),1),0,1)
    rgba=np.zeros((*a.shape,4),dtype=np.uint8)
    rgba[:,:,:3]=np.rint(fraction[:,:,None]*np.array(color)).astype(np.uint8)
    rgba[:,:,3]=a
    return Image.fromarray(rgba)


def main():
    manifest=json.loads((ROOT.parent/'menu_fonts_png/manifest.json').read_text(encoding='utf-8'))
    probe=ImageFont.truetype(str(FONT_PATH),1000);b=probe.getbbox('H')
    font=ImageFont.truetype(str(FONT_PATH),round(1000*CAP_HEIGHT/(b[3]-b[1])))
    destination=ROOT/'leelawadee_bold';records=[];images={};count=0
    aliases={'W':('M','flip_vertical'),'0':('O','identity'),'\\':('/','flip_horizontal')}
    for r in manifest['resources']:
        char='|' if r['id']=='007c' else r['label']
        source,transform=aliases.get(char,(char,'identity'))
        alpha,face,box=masks(font,source)
        if transform=='flip_vertical':alpha=ImageOps.flip(alpha);face=ImageOps.flip(face)
        if transform=='flip_horizontal':alpha=ImageOps.mirror(alpha);face=ImageOps.mirror(face)
        files={}
        for state in r['available_states']:
            path=destination/'png'/state/(r['id']+'.png');path.parent.mkdir(parents=True,exist_ok=True)
            image=colored(alpha,face,COLORS[state]);image.save(path)
            assert image.getchannel('A').tobytes()==alpha.tobytes()
            files[state]=path.relative_to(destination).as_posix();images[(r['id'],state)]=image;count+=1
        records.append(dict(native_code=r['code'],id=r['id'],character=char,font_character=source,
            native_source_size=r['native_size'],transform=transform,png=files,
            size=list(alpha.size),advance_px=float(font.getlength(source)),bearing_bbox_px=list(box),
            baseline_from_top_px=2-box[1],alpha_sha256=hashlib.sha256(alpha.tobytes()).hexdigest()))
    assert len(records)==66 and count==196
    metadata=dict(status='font_replacement_proposal_not_activated',font=list(font.getname()),font_file=str(FONT_PATH),
        font_sha256=hashlib.sha256(FONT_PATH.read_bytes()).hexdigest(),font_size=font.size,
        cap_height_px=CAP_HEIGHT,outline_px=OUTLINE,per_glyph_stretch=False,
        native_relationships='W=M flipped vertically; 0=O; backslash=slash mirrored horizontally, each proven byte-identical in original cropped RGBA.',
        color_states=COLORS,alpha_identical_between_colors=True,masters=66,color_pngs=count,glyphs=records,
        integration='Natural font advances and bearings supplied. Not a drop-in LFT pack: do not stretch these PNGs into the former bitmap cells.')
    (destination/'metrics.json').write_text(json.dumps(metadata,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
    # Planche de contrôle : chaque PNG utilise la même réduction uniforme, aucun ajustement individuel.
    for start in range(0,len(records),16):
        board=Image.new('RGB',(1280,960),'#3c3c44');draw=ImageDraw.Draw(board)
        for i,r in enumerate(records[start:start+16]):
            x=(i%4)*320;y=(i//4)*240
            draw.text((x+10,y+8),'0x'+r['id']+' '+r['character'],fill='white')
            state='bright' if 'bright' in r['png'] else 'dark';im=images[(r['id'],state)]
            scale=.13;small=im.resize((round(im.width*scale),round(im.height*scale)),Image.Resampling.LANCZOS)
            board.paste(small,(x+30,y+30),small)
        board.save(destination/f'glyphs_{start//16:02d}.png')
    # Comparaison courte A/B/M/W, avec les variantes exactes de construction du bitmap original.
    caption=ImageFont.truetype('C:/Windows/Fonts/segoeui.ttf',22)
    title=ImageFont.truetype('C:/Windows/Fonts/segoeuib.ttf',24)
    board=Image.new('RGB',(1260,450),'#3c3c44');draw=ImageDraw.Draw(board)
    draw.text((20,30),'ORIGINAL',font=title,fill='white')
    draw.text((20,67),'Pixels du jeu agrandis',font=caption,fill='#ddd')
    draw.text((20,255),'Leelawadee Bold',font=title,fill='white')
    draw.text((20,292),'W = M retourne',font=caption,fill='#ddd')
    for i,char in enumerate('ABMW'):
        native=Image.open(ROOT.parent/'menu_fonts_png/references/isolated'/f'{ord(char):04x}.png').convert('RGBA')
        native=native.resize((native.width*11,165),Image.Resampling.NEAREST);board.paste(native,(350+i*215,25),native)
        im=images[(f'{ord(char):04x}','bright')];scale=132/CAP_HEIGHT
        small=im.resize((round(im.width*scale),round(im.height*scale)),Image.Resampling.LANCZOS)
        board.paste(small,(350+i*215,245),small)
    board.save(ROOT/'recommended_comparison.png')
    print(json.dumps(dict(font=font.getname(),masters=66,pngs=count,output=str(destination),alpha_identical=True,per_glyph_stretch=False)))


if __name__=='__main__':main()
