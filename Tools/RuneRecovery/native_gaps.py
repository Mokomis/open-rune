import collections, json, pathlib, re
from inventory import ROOT, OUT

source = ROOT.parent / 'SurrealEngine' / 'SurrealEngine'
registration = '\n'.join(p.read_text(errors='replace') for p in (source/'Native').glob('*.cpp'))
registered = {(c.lower(), f.lower()) for c,f in re.findall(r'RegisterVMNativeFunc_\w+\("(\w+)",\s*"(\w+)"', registration)}
native_pattern = re.compile(r'\b(?:native|intrinsic)\s*(?:\((\d+)\))?\s+(?:(?:final|latent|simulated|iterator|static)\s+)*function\s+(?:[\w<>]+\s+)?(\w+)\s*\(', re.I)
rows=[]
for package in ['Engine','RuneI']:
    for p in sorted((ROOT/'recovered-scripts'/package).glob('*.uc')):
        text=re.sub(r'/\*.*?\*/|//[^\n]*', '', p.read_text(errors='replace'), flags=re.S)
        for m in native_pattern.finditer(text):
            index, func = m.groups()
            rows.append(dict(package=package, cls=p.stem, function=func, native_index=int(index) if index else 0,
                             exact_registration_present=(p.stem.lower(),func.lower()) in registered))
(OUT/'native-declarations.json').write_text(json.dumps(rows,indent=2))
special=[r for r in rows if 600 <= r['native_index'] < 700]
for r in special: print(r)
print('Declaration counts',dict(collections.Counter(r['package'] for r in rows)))
manifest=json.loads((OUT/'recovered-script-manifest.json').read_text())
print('Extracted texts by package', dict(collections.Counter(r['package'] for r in manifest)))
print('Unique text hashes',len(set(r['sha256'] for r in manifest)))
print('600-699 declarations',len(special),'exact registrations present',sum(r['exact_registration_present'] for r in special))
