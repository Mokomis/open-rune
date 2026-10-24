import collections, hashlib, json, pathlib, struct, os
import pefile

ROOT = pathlib.Path(os.environ.get('RUNE_GAME_ROOT', pathlib.Path(__file__).parent)).resolve()
OUT = pathlib.Path(os.environ.get('RUNE_ANALYSIS_DIR', ROOT / 'analysis')).resolve()
OUT.mkdir(parents=True, exist_ok=True)

class Reader:
    def __init__(self, data, pos=0): self.data, self.pos = data, pos
    def read(self, n):
        b = self.data[self.pos:self.pos+n]
        if len(b) != n: raise ValueError('truncated package')
        self.pos += n
        return b
    def u32(self): return struct.unpack('<I', self.read(4))[0]
    def i32(self): return struct.unpack('<i', self.read(4))[0]
    def index(self):
        first = self.read(1)[0]
        value, shift, more = first & 63, 6, first & 64
        for i in range(4):
            if not more: break
            b = self.read(1)[0]
            value |= (b & (31 if i == 3 else 127)) << shift
            shift += 7
            more = b & 128
        return -value if first & 128 else value
    def string(self):
        n = self.index()
        if abs(n) > 100000: raise ValueError('invalid string length')
        return self.read(abs(n) * (2 if n < 0 else 1)).decode('utf-16le' if n < 0 else 'latin1').rstrip('\0')

def package(path):
    data = path.read_bytes()
    sig, version, licensee, flags, nc, no, ec, eo, ic, io = struct.unpack_from('<IHHIIIIIII', data)
    assert sig == 0x9e2a83c1
    r = Reader(data, no)
    names = []
    for _ in range(nc): names.append(r.string()); r.u32()
    imports, exports = [], []
    r.pos = io
    for _ in range(ic):
        cp, cn, outer, name = r.index(), r.index(), r.i32(), r.index()
        imports.append(dict(class_package=names[cp], type=names[cn], outer=outer, name=names[name]))
    r.pos = eo
    for _ in range(ec):
        cls, base, outer, name, objflags, size = r.index(), r.index(), r.i32(), r.index(), r.u32(), r.index()
        offset = r.index() if size else -1
        if size: assert 0 <= offset <= offset + size <= len(data)
        exports.append(dict(class_ref=cls, base_ref=base, outer=outer, name=names[name], flags=hex(objflags), size=size, offset=offset))
    def refname(ref):
        return exports[ref-1]['name'] if ref > 0 else imports[-ref-1]['name'] if ref < 0 else 'Class'
    for item in exports:
        item['type'] = refname(item['class_ref'])
        item['base'] = refname(item['base_ref']) if item['base_ref'] else None
    return dict(file=path.name, sha256=hashlib.sha256(data).hexdigest(), version=version, licensee=licensee,
                names=names, imports=imports, exports=exports,
                types=dict(collections.Counter(e['type'] for e in exports)))

pe_inventory = []
for name in ['Rune.exe', 'Core.dll', 'Engine.dll', 'RuneI.dll', 'Render.dll']:
    path = ROOT / 'System' / name
    p = pefile.PE(str(path))
    exports = [dict(name=s.name.decode('ascii', 'replace') if s.name else None,
                    ordinal=s.ordinal, address=hex(p.OPTIONAL_HEADER.ImageBase+s.address))
               for s in getattr(getattr(p, 'DIRECTORY_ENTRY_EXPORT', None), 'symbols', [])]
    imports = {d.dll.decode(): [s.name.decode('ascii', 'replace') if s.name else f'ordinal:{s.ordinal}' for s in d.imports]
               for d in getattr(p, 'DIRECTORY_ENTRY_IMPORT', [])}
    pe_inventory.append(dict(file=name, sha256=hashlib.sha256(path.read_bytes()).hexdigest(),
                             machine=hex(p.FILE_HEADER.Machine), exports=exports, imports=imports))
(OUT/'pe-inventory.json').write_text(json.dumps(pe_inventory, indent=2))
packages=[]
for path in sorted((ROOT/'System').glob('*.u')):
    result=package(path)
    (OUT/(path.name+'.json')).write_text(json.dumps(result, indent=2))
    packages.append({k:result[k] for k in ['file','sha256','version','licensee','types']})
(OUT/'package-summary.json').write_text(json.dumps(packages, indent=2))
for p in pe_inventory:
    print(p['file'], 'exports:',len(p['exports']), 'dependencies:', ', '.join(p['imports']))
for p in packages:
    if p['file'] in ['Engine.u','RuneI.u','Core.u']:
        print(p['file'], 'version:',p['version'], 'licensee:',p['licensee'], p['types'])

for path in sorted((ROOT / "Meshes").glob("*.ums")):
    (OUT / (path.name + ".json")).write_text(json.dumps(package(path), indent=2))
