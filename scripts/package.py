"""Package the complete unfrozen device; write checksums for the shipped files."""
from pathlib import Path
import hashlib,zipfile
ROOT=Path(__file__).resolve().parents[1];dist=ROOT/'dist';dist.mkdir(exist_ok=True)
files=sorted(p for p in (ROOT/'device').iterdir() if p.is_file())
assert {'Machine DNA v0.2.amxd','ui.html','dna-core.js','dna-max.js','dna-controller.js','dna-live-adapter.js'}.issubset({p.name for p in files})
with zipfile.ZipFile(dist/'Machine-DNA-v0.2.zip','w',zipfile.ZIP_DEFLATED) as z:
 for p in files:z.write(p,'Machine-DNA-v0.2/'+p.name)
 z.write(ROOT/'README.md','Machine-DNA-v0.2/README.md')
 z.writestr('Machine-DNA-v0.2/SHA256SUMS.txt','\n'.join(hashlib.sha256(p.read_bytes()).hexdigest()+'  '+p.name for p in files)+'\n')
with zipfile.ZipFile(dist/'Machine-DNA-v0.2.zip') as z:assert z.testzip() is None
(dist/'SHA256SUMS.txt').write_text('\n'.join(hashlib.sha256(p.read_bytes()).hexdigest()+'  '+p.name for p in [dist/'Machine-DNA-v0.2.zip'])+'\n',encoding='utf8')
print('Verified ZIP:',dist/'Machine-DNA-v0.2.zip')
