import hashlib, json, pathlib, re
from inventory import Reader, ROOT, OUT

manifest = []
for path in sorted((ROOT / 'System').glob('*.u')):
    table = json.loads((OUT / (path.name + '.json')).read_text())
    data = path.read_bytes()
    dest = ROOT / 'recovered-scripts' / path.stem
    for i, e in enumerate(table['exports']):
        if e['type'] != 'TextBuffer': continue
        r = Reader(data, e['offset'])
        # These shipped script text objects have no stack or serialized properties.
        assert not (int(e['flags'], 16) & 0x02000000)
        assert table['names'][r.index()] == 'None'
        pos, top = r.u32(), r.u32()
        n = r.index()
        assert 0 < n <= e['size'] and r.pos + n == e['offset'] + e['size']
        raw = r.read(n)
        assert raw[-1:] == b'\0'
        raw = raw[:-1]
        owner = table['exports'][e['outer'] - 1]['name'] if e['outer'] > 0 else f'text_{i}'
        assert re.fullmatch(r'[A-Za-z0-9_]+', owner)
        dest.mkdir(parents=True, exist_ok=True)
        target = dest / (owner + '.uc')
        assert not target.exists(), target
        target.write_bytes(raw)
        manifest.append(dict(package=path.name, export_index=i+1, owner=owner, offset=e['offset'],
                             object_size=e['size'], text_bytes=len(raw), sha256=hashlib.sha256(raw).hexdigest(),
                             path=str(target.relative_to(ROOT))))
(OUT/'recovered-script-manifest.json').write_text(json.dumps(manifest, indent=2))
print('Recovered original embedded script texts:', len(manifest))
