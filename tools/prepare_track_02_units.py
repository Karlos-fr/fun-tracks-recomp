"""Extract Gold Rush tiles, exact band bounds, UV usage and 3dfx replacements."""
import os
from pathlib import Path
from collections import Counter
import hashlib,json,struct,shutil,math
import numpy as np
from PIL import Image,ImageDraw,ImageOps
REPO=Path(__file__).resolve().parents[1];GAME=Path(os.environ['FT_GAME_DIR']);OUT=REPO/'assets/tracks_png/02_gold_rush_units'
TFX_CELLS=[172,173,174,175,180,181,182,183,74,82,91,97,136,171]
def sha(path):return hashlib.sha256(path.read_bytes()).hexdigest()
def page_hash(data):
    value=2166136261
    for b in data:value=((value^b)*16777619)&0xffffffff
    return value
def pack_snapshot():return {p.relative_to(REPO/'packs').as_posix():sha(p) for p in sorted((REPO/'packs').rglob('*')) if p.is_file()}
def mesh_usage(source=GAME/'LEVELS/USA/USA.MSH'):
    data=source.read_bytes();offset=0;uses=Counter();cross=[];faces=0;meshes=0
    while offset<len(data):
        nv,nf=struct.unpack_from('<II',data,offset);start=offset+8+nv*12;assert 0<nv<10000 and 0<nf<10000 and start+nf*44<=len(data)
        for i in range(nf):
            f=struct.unpack_from('<11I',data,start+i*44);page=(f[10]>>16)&255
            if page>=16:continue
            us=[(f[j]&65535)/256 for j in [4,6,8]];vs=[(f[j]&65535)/256 for j in [5,7,9]]
            for u,v in zip(us,vs):uses[(page,int(v//64)*4+int(u//64))]+=1
            if max(us)-min(us)<.01 or max(vs)-min(vs)<.01:continue
            cells=[y*4+x for y in range(int(min(vs)//64),min(3,int((max(vs)-1e-5)//64))+1) for x in range(int(min(us)//64),min(3,int((max(us)-1e-5)//64))+1)]
            faces+=1
            if len(cells)>1:cross.append(dict(mesh_offset=offset,face=i,page=page,cells=cells))
        offset=start+nf*44;meshes+=1
    assert offset==len(data)
    return uses,dict(source=source.relative_to(GAME).as_posix(),sha256=sha(source),meshes=meshes,nondegenerate_uv_faces=faces,cross_cell_faces=cross)
def prepare(OUT, region, track_name, track_index, TFX_CELLS, previous_exports, *, transparent_index_zero=False):
    for d in ['references/units','references/atlases','references/materials','raw','png','prompts','previews','atlases/x16','validation']:(OUT/d).mkdir(parents=True,exist_ok=True)
    baseline=OUT/'validation/pack_before.json'
    if not baseline.exists():baseline.write_text(json.dumps(pack_snapshot(),indent=2)+'\n',encoding='utf-8')
    level=GAME/'LEVELS'/region
    source=level/f'{region}.TEX';palette_file=level/f'{region}.COL';supplement=level/f'{region}.TFX'
    data=source.read_bytes();palette=palette_file.read_bytes()[8:776];tfx=supplement.read_bytes()
    page_bytes=16*65536
    assert len(data)>=page_bytes and not any(data[page_bytes:])
    assert len(tfx)==math.ceil(len(TFX_CELLS)/4)*64*256
    data=data[:page_bytes]
    palette_zero=list(palette[:3])
    if transparent_index_zero:
        palette=bytes(3)+palette[3:]
    uses,uv=mesh_usage(level/f'{region}.MSH');seen={};resources=[];placements=[];pages=[]
    existing={}
    for old_root in previous_exports:
        old=json.loads((old_root/'manifest.json').read_text(encoding='utf-8'))
        existing.update({r['source_rgb_sha256']:old_root/r['png'] for r in old['resources'] if (old_root/r['png']).exists()})
    def register(page,variant,pixels):
        im=Image.frombytes('P',(256,256),pixels);im.putpalette(palette);im=im.convert('RGB');atlas_ref=f'references/atlases/{variant}_page_{page:02d}.png';im.save(OUT/atlas_ref)
        pages.append(dict(page=page,variant=variant,reference=atlas_ref,output=f'atlases/x16/{variant}_p{page:02d}.png',native_hash=f'{page_hash(pixels):08x}'))
        board=Image.new('RGB',(1280,4*260),'#35353d');d=ImageDraw.Draw(board)
        for c in range(16):
            x=c%4*64;y=c//4*64;tile=im.crop((x,y,x+64,y+64));a=np.asarray(tile);digest=hashlib.sha256(tile.tobytes()).hexdigest();id=f'{variant}_p{page:02d}_c{c:02d}'
            if digest not in seen:
                seen[digest]=id;ref=f'references/units/{id}.png';tile.save(OUT/ref)
                support=a.max(axis=2)>0;mask=Image.fromarray(support.astype('uint8')*255);bbox=mask.getbbox();bright=Image.fromarray((a.max(axis=2)>8).astype('uint8')*255).getbbox()
                full=bool(support.all());rect=bool(bbox and support.sum()==(bbox[2]-bbox[0])*(bbox[3]-bbox[1]));strip=bool(bbox and ((bbox[2]-bbox[0]==64 and bbox[3]-bbox[1]<=32) or (bbox[3]-bbox[1]==64 and bbox[2]-bbox[0]<=32)))
                row=dict(id=id,page=page,cell=c,variant=variant,reference=ref,context=atlas_ref,native_size=[64,64],native_rect=[x,y,64,64],source_rgb_sha256=digest,
                    raw=f'raw/{id}.png',png=f'png/{id}.png',requested_size=[1024,1024],bbox=list(bbox) if bbox else None,bright_bbox=list(bright) if bright else None,
                    full=full,rectangle=rect,strip=strip,strict_material=bool((a.max(axis=2)>8).all() or (strip and rect and (a[bbox[1]:bbox[3],bbox[0]:bbox[2]].max(axis=2)>8).all())),mesh_vertex_uses=uses[(page,c)],method='imagegen_builtin',status='pending')
                solid=bool((a==a[0,0]).all())
                if solid:row.update(method='exact_solid_colour',solid_colour=a[0,0].tolist())
                elif transparent_index_zero and strip and rect and (a[support]==a[support][0]).all():
                    row.update(method='exact_solid_colour',solid_colour=a[support][0].tolist(),solid_rect=list(bbox))
                elif digest in existing:row.update(method='reuse_exact_native_match',reused_master=existing[digest].relative_to(REPO).as_posix(),reused_master_sha256=sha(existing[digest]))
                if strip and row['method']=='imagegen_builtin':
                    b=tile.crop(bbox);horizontal=b.width>=b.height;logical=(72,max(24,b.height+8)) if horizontal else (max(24,b.width+8),72)
                    # All reference canvases remain within ImageGen's 3:1 ratio.
                    ox=(logical[0]-b.width)//2;oy=(logical[1]-b.height)//2
                    arr=np.pad(np.asarray(b),((oy,logical[1]-b.height-oy),(ox,logical[0]-b.width-ox),(0,0)),mode='edge');guide=Image.fromarray(arr)
                    mref=f'references/materials/{id}.png';guide.save(OUT/mref);row.update(generation_reference=mref,material_layout=dict(logical_canvas=list(logical),crop=[ox,oy,ox+b.width,oy+b.height],native_destination=list(bbox)))
                else:row['generation_reference']=ref
                resources.append(row)
            asset=seen[digest];placements.append(dict(page=page,variant=variant,cell=c,asset=asset,native_rect=[x,y,64,64],target_rect=[x*16,y*16,1024,1024]))
            bx=c%4*320;by=c//4*260;d.text((bx+5,by+5),asset,fill='white');board.paste(tile.resize((220,220),Image.Resampling.NEAREST),(bx+45,by+28))
        board.save(OUT/f'previews/original_{variant}_p{page:02d}.png')
    for page in range(16):register(page,'base',data[page*65536:(page+1)*65536])
    patched=bytearray(data)
    for k,cell in enumerate(TFX_CELLS):
        for y in range(64):
            src=(k//4*64+y)*256+k%4*64;dest=(cell//4*64+y)*256+cell%4*64;patched[dest:dest+64]=tfx[src:src+64]
    for page in range(16):
        after=bytes(patched[page*65536:(page+1)*65536])
        if after!=data[page*65536:(page+1)*65536]:register(page,'3dfx',after)
    manifest=dict(track_index=track_index,track_name=track_name,country=region,source=source.relative_to(GAME).as_posix(),source_sha256=sha(source),palette=palette_file.relative_to(GAME).as_posix(),palette_sha256=sha(palette_file),supplement=supplement.relative_to(GAME).as_posix(),supplement_sha256=sha(supplement),tfx_replacement_cells=TFX_CELLS,
        resources=resources,placements=placements,pages=pages,uv_analysis=uv,integrated=False,installation_prohibited=True,export_tile_size=1024,atlas_scale=16)
    if transparent_index_zero:
        manifest['void_palette_index']=0
        manifest['original_void_rgb']=palette_zero
    (OUT/'manifest.json').write_text(json.dumps(manifest,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
    tasks=[r for r in resources if r['method']=='imagegen_builtin'];(OUT/'generation_tasks.json').write_text(json.dumps(tasks,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
    overview=Image.new('RGB',(1536,math.ceil(len(pages)/4)*405),'#35353d');d=ImageDraw.Draw(overview)
    for i,p in enumerate(pages):
        x=i%4*384;y=i//4*405;d.text((x+5,y+5),p['variant']+f" p{p['page']:02d}",fill='white');overview.paste(Image.open(OUT/p['reference']).resize((375,375),Image.Resampling.NEAREST),(x+4,y+25))
    overview.save(OUT/'previews/original_inventory.png')
    print(json.dumps(dict(textures=len(resources),new_generations=len(tasks),methods=dict(Counter(r['method'] for r in resources)),strips=sum(r['strip'] for r in resources),pages=len(pages),crossing_faces=len(uv['cross_cell_faces']))))
def main():
    prepare(OUT, 'USA', 'Gold Rush', 1, TFX_CELLS, [OUT.parent/'01_moosejaw_falls_units'])

if __name__=='__main__':main()
