"""Update only the four glass textures in the existing local HD pack."""
from pathlib import Path
import hashlib,json,shutil
from PIL import Image
REPO=Path(__file__).resolve().parents[1];ROOT=REPO/'assets/hud_png'
MAPPING={'rpm_dial':'0_72_157_130.png','turbo_indicator_a':'161_0_45_44.png','turbo_indicator_b':'161_44_45_44.png','turbo_frame':'161_88_45_111.png'}
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def main():
    checks=json.loads((ROOT/'glass_labels_verification.json').read_text(encoding='utf-8'));assert checks['glass_layers_verified']==4
    report={r['id']:r for r in json.loads((ROOT/'glass_translucency_report.json').read_text(encoding='utf-8'))['resources']}
    rows=[]
    for id,name in MAPPING.items():
        source=ROOT/'png/sprites'/(id+'.png');target=REPO/'packs/fun-tracks-hd/H_pan1.pic'/name
        assert sha(source)==report[id]['png_sha256']
        assert Image.open(source).size==Image.open(target).size
        history=ROOT/'history/pack_before_glass_v4'/name/sha(target)[:12];history.mkdir(parents=True,exist_ok=True)
        backup=history/'previous.png'
        if not backup.exists():shutil.copy2(target,backup)
        shutil.copy2(source,target);assert sha(source)==sha(target)
        rows.append(dict(id=id,pack_path=target.relative_to(REPO).as_posix(),sha256=sha(target),previous_png=backup.relative_to(ROOT).as_posix()))
    result=dict(installed_in_local_pack=True,tested_in_game=False,committed=False,pushed=False,resources=rows)
    (ROOT/'pack_glass_v4_installation.json').write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8');print(json.dumps(result))
if __name__=='__main__':main()
