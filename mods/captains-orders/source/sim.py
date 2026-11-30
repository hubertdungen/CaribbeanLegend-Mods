#!/usr/bin/env python3
# Simulates the overlay patches against the base PROGRAM and the other mods that touch the same files.
# usage: sim.py <base game dir with PROGRAM and RESOURCE> <workshop content dir> <dl dir with bw_next etc>
import os, re, sys, itertools
H = os.path.dirname(os.path.abspath(__file__))
BASE, WS, DL = sys.argv[1:4]
EXTRA = sys.argv[4:]
OV = os.path.join(H, 'overlay_dl_captains_orders')

def lines(t): return t.replace('\r\n', '\n').split('\n')
def norm(l): return l.strip()

def hunks(p):
    raw = open(p, 'rb').read()
    t = raw.decode('utf-8', 'replace')
    errs = []
    if b'\r\r' in raw or re.search(rb'(?<!\r)\n', raw): errs.append('BAD EOL')
    L = lines(t); hs = []; i = 0
    while i < len(L):
        if L[i].strip() == '#find':
            j = next(k for k in range(i, len(L)) if L[k].strip() == '#replacewith')
            k = next(k for k in range(j, len(L)) if L[k].strip() == '#endreplace')
            hs.append((L[i+1:j], L[j+1:k])); i = k + 1
        else: i += 1
    nf = sum(1 for l in L if l.strip() == '#find'); ne = sum(1 for l in L if l.strip() == '#endreplace')
    if nf != ne: errs.append('#find %d != #endreplace %d' % (nf, ne))
    return hs, errs

def apply(L, p, tag, rep, mine):
    hs, errs = hunks(p); ok = True
    for e in errs:
        rep.append('%s: %s' % (tag, e)); ok = False
    for n, (f, r) in enumerate(hs):
        fn = [norm(x) for x in f]; m = len(fn)
        pos = [i for i in range(len(L) - m + 1) if [norm(x) for x in L[i:i+m]] == fn]
        if not pos:
            rep.append('%s hunk%d: NO MATCH (%s)' % (tag, n, fn[0][:60]))
            if mine and not fn[0].startswith('// DL_AFFAIRS') and 'StringFromKey("MainHero_dialog_51")' not in fn[0] and 'TalkSelf_StartWaitDisable' not in fn[0]:
                ok = False
            continue
        rn = [norm(x) for x in r]
        for q in range(1, len(rn) - m + 1):
            if rn[q:q+m] == fn:
                rep.append('%s hunk%d: anchor inside/at end of replacement' % (tag, n)); ok = False
        L = L[:pos[0]] + r + L[pos[0]+m:]
        rep.append('%s hunk%d: ok at line %d (matches %d) %s' % (tag, n, pos[0] + 1, len(pos), fn[0].strip()[:50]))
    return L, ok

def braces(t):
    t = re.sub(r'//[^\n]*', '', t); t = re.sub(r'/\*.*?\*/', '', t, flags=re.S); t = re.sub(r'"([^"\\\n]|\\.)*"', '""', t)
    return t.count('{') - t.count('}')

def find_ci(root, rel):
    cur = root
    for part in rel.split('/'):
        if not os.path.isdir(cur): return None
        m = [x for x in os.listdir(cur) if x.lower() == part.lower()]
        if not m: return None
        cur = os.path.join(cur, m[0])
    return cur

def others(rel):
    out = []
    for root in [WS, DL] + EXTRA:
        for d in sorted(os.listdir(root)):
            p = find_ci(os.path.join(root, d), rel + '.patch')
            if p and 'WhaleModLoader' not in p: out.append((d, p))
    # same patch content only once (bw_next == its Workshop copy)
    seen, res = set(), []
    for d, p in out:
        h = open(p, 'rb').read()
        if h in seen: continue
        seen.add(h); res.append((d, p))
    return res

ALL = True
for dp, dn, fs in os.walk(OV):
    for f in fs:
        if f.endswith('.ini'): continue
        mine = os.path.join(dp, f); rel = os.path.relpath(mine, OV)[:-len('.patch')].replace(os.sep, '/')
        base = find_ci(BASE, rel)
        if base is None and rel.startswith('RESOURCE/'):
            print('=== %s  skipped (text base file not in the base copy); hunks=%d' % (rel, len(hunks(mine)[0]))); continue
        t0 = open(base, 'rb').read().decode('utf-8', 'replace'); b0 = braces(t0)
        oth = others(rel)
        print('=== %s  (others: %s)' % (rel, ', '.join(d for d, _ in oth) or 'none'))
        combos = [[('MINE', mine)]]
        if oth:
            combos.append([('MINE', mine)] + oth)
            combos.append(oth + [('MINE', mine)])
        for order in combos:
            rep = []; L = lines(t0); ok = True
            for tag, p in order:
                L, o = apply(L, p, tag, rep, tag == 'MINE')
                if tag == 'MINE': ok &= o
            t = '\n'.join(L); b = braces(t)
            print('  ORDER', [d for d, _ in order], 'braces', b0, '->', b, 'OK' if ok and b == b0 else 'FAIL')
            for r in rep:
                if r.startswith('MINE') or 'NO MATCH' in r or 'anchor' in r: print('    ', r)
            ALL &= ok and b == b0

# case-insensitive name collisions: my new functions and locals vs everything global in base + other mods
src = open(os.path.join(H, 'src', 'functions.c')).read()
mine_funcs = set(re.findall(r'^\w+\s+(\w+)\s*\(', src, re.M)) | {'DL_CO_TraderSucces0'}
glob = {}
decl = re.compile(r'^(?:void|int|bool|float|string|ref|aref|object)\s+&?(\w+)\s*\(', re.M)
gvar = re.compile(r'^(?:int|bool|float|string|object|ref|aref)\s+(\w+)\s*(?:=|;|\[)', re.M)
dfn = re.compile(r'^\s*#define\s+(\w+)', re.M)
for root in [BASE, WS, DL]:
    for dp, dn, fs in os.walk(root):
        if 'WhaleModLoader' in dp: continue
        for f in fs:
            if not f.lower().endswith(('.c', '.h', '.patch')): continue
            t = open(os.path.join(dp, f), 'rb').read().decode('utf-8', 'replace')
            for rx, kind in ((decl, 'func'), (gvar, 'var'), (dfn, 'define')):
                for n in rx.findall(t): glob.setdefault(n.lower(), set()).add((n, kind, f))
bad = 0
for fn in sorted(mine_funcs):
    hits = glob.get(fn.lower(), set())
    if hits: print('COLLISION function', fn, sorted(hits)[:3]); bad += 1
# locals inside my functions vs global functions/defines (Storm resolves names without case)
locs = set()
for m in re.finditer(r'^\s+(?:int|bool|float|string|ref|aref)\s+([^;=()]+?)(?:=|;)', src, re.M):
    for v in m.group(1).split(','): locs.add(v.strip())
for m in re.finditer(r'\bfor \((?:int )?(\w+)', src): locs.add(m.group(1))
for m in re.finditer(r'^\w+\s+\w+\(([^)]*)\)', src, re.M):
    for a in m.group(1).split(','):
        if a.strip(): locs.add(a.split()[-1])
for v in sorted(locs):
    hits = [h for h in glob.get(v.lower(), set()) if h[1] in ('func', 'define')]
    if v.lower() in {x.lower() for x in mine_funcs}: hits.append((v, 'mine', ''))
    if hits: print('COLLISION local', v, sorted(hits)[:3]); bad += 1
# Storm limits
for i, l in enumerate(src.split('\n'), 1):
    if re.search(r'!\s*\w[^&|]*&&\s*\(', l) or re.search(r'=\s*\(.*&&.*\)\s*\|\|', l): print('STORM compound bool line', i, l.strip()); bad += 1
    if re.search(r'^\s*if\s*\(.*\)\s*if\s*\(', l): print('STORM nested if line', i, l.strip()); bad += 1
    if re.search(r'[(,]\s*-\s*[A-Za-z_]\w*\(', l): print('STORM unary minus line', i, l.strip()); bad += 1
    if re.search(r'[^\x00-\x7f]', l): print('NON-ASCII line', i); bad += 1
print('locals checked:', len(locs), 'functions:', len(mine_funcs), 'collisions/limits:', bad)
print('ALL OK' if ALL and bad == 0 else 'FAILED')

# every function called by the mod must exist in the base game or the mod
src2 = ''.join(open(os.path.join(H, 'src', f)).read() for f in ('functions.c', 'nodes.c', 'deck_nodes.c'))
s2 = re.sub(r'"([^"\\\n]|\\.)*"', '""', src2); s2 = re.sub(r'//[^\n]*', '', s2)
called = set(re.findall(r'\b([A-Za-z_]\w*)\s*\(', s2))
known = set(re.findall(r'^\w+\s+&?(\w+)\s*\(', src2, re.M)) | {k for k, v in glob.items() for x in v if x[1] == 'func' for k in [x[0]]}
known |= {'if', 'for', 'while', 'switch', 'return', 'sti', 'stf', 'makeint', 'makefloat', 'rand', 'frnd', 'CheckAttribute', 'DeleteAttribute', 'makearef', 'makeref', 'GetAttributesNum', 'GetAttributeN', 'GetAttributeName', 'GetAttributeValue', 'trace', 'IsEntity', 'SendMessage', 'Event', 'PostEvent', 'CopyAttributes', 'XI_ConvertString', 'StrReplaceAll', 'GetGoodQuantityByWeight'}
miss = sorted(c for c in called if c not in known)
print('undefined calls:', miss if miss else 'none')
if miss: print('FAILED')

# identifiers that equal a Storm keyword without case (iF == if) break the parser: "Invalid Expression"
KW = {'if', 'for', 'while', 'else', 'return', 'int', 'ref', 'aref', 'string', 'bool', 'float', 'object', 'switch', 'case', 'break', 'continue', 'true', 'false', 'void', 'default', 'do', 'goto', 'extern', 'define', 'include', 'makeref', 'makearef', 'and', 'or', 'not'}
s3 = re.sub(r'"([^"\\\n]|\\.)*"', '""', re.sub(r'//[^\n]*', '', src2))
bad_kw = sorted({w for w in re.findall(r'\b[A-Za-z_]\w*\b', s3) if w.lower() in KW and w != w.lower()})
print('keyword-case clashes:', bad_kw if bad_kw else 'none')
if bad_kw: print('FAILED')

# text keys: every key used in code exists in all 8 ini files and every ini key is used; same key set per language
import glob
LANGS = ['english', 'russian', 'chinese', 'french', 'german', 'polish', 'portuguese', 'spanish']
used = set(re.findall(r'"(dl_co_\w+)"', ''.join(open(os.path.join(OV, d, f), encoding='ascii').read() for d, f in [(os.path.relpath(dp, OV), f) for dp, dn, fs in os.walk(OV) for f in fs if f.endswith('.patch') and 'texts' not in dp])))
ok = True
for lg in LANGS:
    p = os.path.join(OV, 'RESOURCE/INI/texts', lg, 'mods/dl_captainsorders/common.ini')
    if not os.path.exists(p): print('MISSING ini', lg); ok = False; continue
    raw = open(p, 'rb').read()
    if raw.startswith(b'\xef\xbb\xbf') or re.search(rb'(?<!\r)\n', raw): print('BAD BOM/EOL', lg); ok = False
    ks = re.findall(r'^string = (\w+),"[^"\n]+"\r?$', raw.decode('utf-8'), re.M)
    n = len(raw.decode('utf-8').split('\r\n')) - 2
    if set(ks) != used or len(ks) != len(set(ks)) or n != len(ks): print('KEY MISMATCH', lg, len(ks), len(used), 'missing', sorted(used - set(ks))[:5], 'unused', sorted(set(ks) - used)[:5]); ok = False
    if lg == 'russian':
        en = {k: v for k, v in re.findall(r'^string = (\w+),"(.*)"\r?$', open(os.path.join(OV, 'RESOURCE/INI/texts/english/mods/dl_captainsorders/common.ini'), encoding='utf-8').read(), re.M)}
        for k, v in re.findall(r'^string = (\w+),"(.*)"\r?$', raw.decode('utf-8'), re.M):
            if sorted(re.findall(r'#\d#', v)) != sorted(re.findall(r'#\d#', en[k])): print('PLACEHOLDER mismatch', k); ok = False
            if not re.search(r'[\u0400-\u04ff]', v): print('NO CYRILLIC', k, v); ok = False
print('keys used in code:', len(used), 'languages ok' if ok else 'TEXT FAILED')
if not ok: print('FAILED')
