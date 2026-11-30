"""Simulate overlay_dl_vozes/PROGRAM/dialog.c.patch on the game's dialog.c, then the other mods' dialog.c patches.
Rules of the game's patcher: whole-line #find (indentation ignored), anchor only as the 1st replacement line, replacement never
ending with the #find text, CRLF only, one #endreplace per #find; plus Storm syntax traps. args: dialog.c ours.patch [other.patch ...]"""
import sys, re
def L(t): return t.replace('\r\n', '\n').split('\n')
def hunks(p):
    raw = open(p, 'rb').read(); e = []
    if b'\r\r' in raw or re.search(rb'(?<!\r)\n', raw): e.append('BAD EOL')
    t = L(raw.decode('utf-8', 'replace')); hs, i = [], 0
    if sum(x.strip() == '#find' for x in t) != sum(x.strip() == '#endreplace' for x in t): e.append('#find != #endreplace')
    while i < len(t):
        if t[i].strip() == '#find':
            j = t.index('#replacewith', i); k = t.index('#endreplace', j); hs.append((t[i+1:j], t[j+1:k])); i = k + 1
        else: i += 1
    return hs, e
def apply(base, p, strict):
    hs, errs = hunks(p); bad = list(errs) if strict else []  # other mods: EOL not ours to judge
    for n, (f, r) in enumerate(hs):
        fn = [x.strip() for x in f]; m = len(fn)
        pos = [i for i in range(len(base) - m + 1) if [x.strip() for x in base[i:i+m]] == fn]
        if len(pos) != 1: bad.append(f'hunk{n}: {len(pos)} matches'); continue
        rn = [x.strip() for x in r]
        if strict:
            if any(rn[i:i+m] == fn for i in range(1, len(rn) - m + 1)): bad.append(f'hunk{n}: anchor not only at line 1')
            if rn[-m:] == fn and len(rn) > m: bad.append(f'hunk{n}: replacement ends with #find')
            body = '\n'.join(r)
            if body.count('{') != body.count('}'): bad.append(f'hunk{n}: braces')
            if re.search(r'\bbool\s+\w+\s*=\s*\(.*(&&|\|\|)', body): bad.append(f'hunk{n}: compound bool assignment')
            if re.search(r'[(,]\s*-\s*[A-Za-z_]+\(', body): bad.append(f'hunk{n}: unary minus on call')
            if re.search(r'\bif\s*\(.*\)\s*if\s*\(', body): bad.append(f'hunk{n}: if (a) if (b)')
            names = re.findall(r'^\s*(?:string|int|float|bool|ref|aref|void)\s+(\w+)', body, re.M)
            low = [x.lower() for x in names]
            dup = {x for x in low if low.count(x) > 1}
            if dup: bad.append(f'hunk{n}: case-insensitive duplicate names {dup}')
        base = base[:pos[0]] + r + base[pos[0]+m:]
    return base, bad
base = L(open(sys.argv[1], encoding='utf-8', errors='replace').read()); ok = True
for i, p in enumerate(sys.argv[2:]):
    base, bad = apply(base, p, i == 0)
    print(p, 'OK' if not bad else bad); ok &= not bad
print('DL_Vozes_Alias defined', sum('string DL_Vozes_Alias(' in x for x in base), 'times; used', sum('DL_Vozes_Alias(CharacterRef)' in x for x in base))
sys.exit(0 if ok else 1)
