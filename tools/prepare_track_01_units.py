"""Textures unitaires natives et placement UV du Canada ; aucune génération HD."""
import os
from pathlib import Path
import collections,hashlib,json,struct
from PIL import Image,ImageDraw
from dump_textures import page_hash
ROOT=Path(__file__).resolve().parents[1]
OUT=ROOT/'assets/tracks_png/01_moosejaw_falls_units'
GAME=Path(os.environ['FT_GAME_DIR'])

def mesh_usage():
    data=(GAME/'LEVELS/Canada/CANADA.MSH').read_bytes(); offset=0; used=collections.Counter(); meshes=0; checked=0; crossing=[]
    while offset<len(data):
        nv,nf=struct.unpack_from('<II',data,offset); start=offset+8+nv*12
        assert 0<nv<10000 and 0<nf<10000 and start+nf*44<=len(data)
        for i in range(nf):
            f=struct.unpack_from('<11I',data,start+i*44); page=(f[10]>>16)&255
            if page>=16: continue
            us=[(f[j]&65535)/256 for j in [4,6,8]]; vs=[(f[j]&65535)/256 for j in [5,7,9]]
            for u,v in zip(us,vs): used[(page,int(v//64)*4+int(u//64))]+=1
            if max(us)-min(us)<.01 or max(vs)-min(vs)<.01: continue
            cells=[y*4+x for y in range(int(min(vs)//64),min(3,int((max(vs)-1e-5)//64))+1)
                   for x in range(int(min(us)//64),min(3,int((max(us)-1e-5)//64))+1)]
            checked+=1
            if len(cells)>1: crossing.append(dict(mesh_offset=offset,face=i,page=page,cells=cells))
        offset=start+nf*44; meshes+=1
    assert offset==len(data)
    return used,dict(source='LEVELS/Canada/CANADA.MSH',meshes=meshes,nondegenerate_uv_faces=checked,cross_cell_faces=crossing,
                     uv_units_per_texel=256,mesh_sha256=hashlib.sha256(data).hexdigest())

def main():
    for p in ['references/units','references/atlases','raw','png','prompts','previews','atlases/x16']:
        (OUT/p).mkdir(parents=True,exist_ok=True)
    used,uv=mesh_usage(); assert not uv['cross_cell_faces']
    source=GAME/'LEVELS/Canada/CANADA.TEX'; data=source.read_bytes(); palette=(GAME/'LEVELS/Canada/CANADA.COL').read_bytes()[8:776]
    assert len(data)==16*65536
    patched=bytearray(data); tfx=(GAME/'LEVELS/Canada/CANADA.TFX').read_bytes()
    for k,cell in enumerate([85,86,87,88]):
        for y in range(64):
            src=y*256+k*64; dst=(cell//4*64+y)*256+(cell%4)*64
            patched[dst:dst+64]=tfx[src:src+64]
    resources=[]; placements=[]; pages=[]; seen={}
    def register(page,variant,raw):
        atlas=Image.frombytes('P',(256,256),raw); atlas.putpalette(palette); atlas=atlas.convert('RGB')
        atlas_path=OUT/'references/atlases'/f'{variant}_page_{page:02d}.png'; atlas.save(atlas_path)
        page_record=dict(page=page,variant=variant,hash=f'{page_hash(raw):08x}',reference=atlas_path.relative_to(OUT).as_posix(),
                         output=f'atlases/x16/{page_hash(raw):08x}.png',size=[4096,4096])
        pages.append(page_record)
        board=Image.new('RGB',(4*260,4*160),'#303038'); draw=ImageDraw.Draw(board)
        for c in range(16):
            x=(c%4)*64; y=(c//4)*64; im=atlas.crop((x,y,x+64,y+64))
            digest=hashlib.sha256(im.tobytes()).hexdigest()
            name=f'{variant}_p{page:02d}_c{c:02d}'
            if digest in seen: asset=seen[digest]
            else:
                asset=name; seen[digest]=asset; ref=OUT/'references/units'/(asset+'.png'); im.save(ref)
                resources.append(dict(id=asset,page=page,cell=c,variant=variant,native_size=[64,64],native_rect=[x,y,64,64],
                    reference=ref.relative_to(OUT).as_posix(),context=atlas_path.relative_to(OUT).as_posix(),source_rgb_sha256=digest,
                    raw=f'raw/{asset}.png',png=f'png/{asset}.png',requested_size=[1024,1024],
                    mesh_vertex_uses=used[(page,c)],method='imagegen_builtin',status='pending_generation'))
            placements.append(dict(page=page,variant=variant,cell=c,asset=asset,native_rect=[x,y,64,64],
                target_rect=[x*16,y*16,1024,1024],uv_transform='identity normalized UVs'))
            bx=(c%4)*260;by=(c//4)*160;draw.text((bx+5,by+5),asset,fill='white');board.paste(im.resize((128,128),Image.Resampling.NEAREST),(bx+5,by+25))
        board.save(OUT/'previews'/f'original_{variant}_p{page:02d}.png')
    for page in range(16): register(page,'base',data[page*65536:(page+1)*65536])
    register(5,'3dfx',bytes(patched[5*65536:6*65536]))
    manifest=dict(version=1,track='Moosejaw Falls / Canada',resources=resources,placements=placements,pages=pages,
        uv_analysis=uv,source='LEVELS/Canada/CANADA.TEX',source_sha256=hashlib.sha256(data).hexdigest(),
        native_tile_size=64,export_tile_size=1024,atlas_scale=16,atlas_size=4096,
        integrated=False,runtime_note='Le moteur existant lit x2/x4 ; x16 nécessite une adaptation distincte avec un budget mémoire GPU adapté.')
    (OUT/'manifest.json').write_text(json.dumps(manifest,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
    print(json.dumps(dict(unique_textures=len(resources),placements=len(placements),atlas_pages=len(pages),uv_faces=uv['nondegenerate_uv_faces'],crossing=len(uv['cross_cell_faces'])),ensure_ascii=False))
if __name__=='__main__': main()
