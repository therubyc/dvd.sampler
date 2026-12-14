from pathlib import Path
d=Path(__file__).resolve().parent
s=(d.parents[1]/'native/UI/index.html').read_text(encoding='utf8')
out=(d/'panel.html').read_text(encoding='utf8')+s[s.index('const kinds='):s.index('function createPad')]+s[s.index('const glyphs='):s.index('(()=>{',s.index('const specs='))]+(d/'play.js').read_text(encoding='utf8')+(d/'controls.js').read_text(encoding='utf8')
(d/'index.html').write_text(out,encoding='utf8')

