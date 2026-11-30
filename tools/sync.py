#!/usr/bin/env python3
"""Refreshes mods/ and the README table from the live Workshop items.
usage: sync.py <steamapps/workshop/content/3549020> [original_mods_dir]
Only Harbour Accord needs original_mods_dir (the mods it merges): its hunks are kept when no line comes from them."""
import sys, os, re, json, shutil, urllib.request, urllib.parse
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC, ORIG = sys.argv[1], (sys.argv[2] if len(sys.argv) > 2 else sys.argv[1])
COLL = '3843534643'
WS = 'https://steamcommunity.com/sharedfiles/filedetails/?id='
# id, folder, wip, one line for the table
MODS = [
 ('3844908924', 'harbour-accord', 0, 'Makes the big freeplay mods work together on the current build.'),
 ('3844909623', 'broadside-crews', 0, 'Gun crews work the broadside that is fighting.'),
 ('3844910011', 'ammunition-by-role', 0, 'Pirates cripple and board, merchants run, navies sink.'),
 ('3844910380', 'storms-keep-moving', 0, 'Storms move on while you wait in port.'),
 ('3845047421', 'town-watch', 0, 'The garrison answers crimes in town, and a bribe can buy you two quiet hours.'),
 ('3845047814', 'flag-merchant', 0, 'Smugglers sell foreign colours.'),
 ('3845048103', 'steel-and-shot', 0, 'Blades and guns hurt everyone the same, no more spongy enemies.'),
 ('3845048519', 'street-brawls', 0, 'The odd street fight breaks out in town.'),
 ('3845048760', 'traders-credit', 0, 'A trader short of coin keeps the rest as credit for other goods.'),
 ('3845049453', 'shore-party', 0, 'Take up to three gunners from your crew ashore.'),
 ('3845259757', 'red-mode', 0, 'A hardcore switch that makes everyone mortal, quest characters included.'),
 ('3845313699', 'sky-above', 0, 'Look up at the sails and the sky from your ship.'),
 ('3845825424', 'grapple-and-board', 0, 'Real crews board in waves, with knock-outs and prisoners.'),
 ('3846409699', 'up-from-the-ranks', 0, 'Promote a sailor from your crew to officer or captain.'),
 ('3846478183', 'crew-weight-fix', 0, 'The hold always counts every man aboard.'),
 ('3846478885', 'realistic-weights', 1, 'Heavier men and guns, Crew Weight Fix included. Pick one of the two.'),
 ('3846479380', 'mixed-guns', 1, 'Bow and stern chasers with their own calibre.'),
 ('3846479974', 'captains-orders', 1, 'Send captains to trade and fight on the world map.'),
 ('3846947908', 'officers-in-battle', 1, 'Your officers steer and fire while you command.'),
 ('3847646725', 'voices-of-the-nations', 1, 'Towns greet you in their own language.'),
]
NOT_OURS = {'cannons.c.patch', 'items.h.patch', 'chestLogic.c.patch'}  # Cic17's change and the Bermuda musket tweak
MERGED = ['3818078368', '3723329252', '3806267321', '3811510833', '3781789104', '3740905475', '3841033559']

def md(t):
    """Steam BBCode -> Markdown"""
    t = t.replace('\r', '')
    t = re.sub(r'\[url=([^\]]+)\](.*?)\[/url\]', r'[\2](\1)', t, flags=re.S)
    t = re.sub(r'\[h1\](.*?)\[/h1\]', r'# \1\n', t); t = re.sub(r'\[h[23]\](.*?)\[/h[23]\]', r'\n## \1\n', t)
    t = re.sub(r'\[b\](.*?)\[/b\]', r'**\1**', t, flags=re.S); t = re.sub(r'\[i\](.*?)\[/i\]', r'*\1*', t, flags=re.S)
    t = re.sub(r'\[img\](.*?)\[/img\]', r'![](\1)', t); t = re.sub(r'\[/?code\]|\[/?quote\]', '', t)
    t = re.sub(r'\[/?(list|olist)\]', '\n', t); t = re.sub(r'\[\*\]\s*', '- ', t); t = re.sub(r'\[/\*\]', '', t)
    t = re.sub(r'\[hr\](\[/hr\])?', '\n---\n', t)
    return re.sub(r'\n{3,}', '\n\n', t).strip() + '\n'

def api(path, f):
    return json.load(urllib.request.urlopen('https://api.steampowered.com/ISteamRemoteStorage/' + path + '/v1/', urllib.parse.urlencode(f).encode(), 60))['response']

def ours_only(txt, third):
    out = []
    for h in re.findall(r'#find\n.*?#endreplace', txt, re.S):
        find, rep = h[len('#find\n'):].split('#replacewith\n', 1)
        base = {l.strip() for l in find.split('\n')}
        new = [l.strip() for l in rep.split('\n') if l.strip() not in base and len(l.strip()) > 12]
        # the CSP template hunks quote that mod at length, so they stay on the Workshop only
        if new and not any(l in third for l in new) and 'SUP_TRADEARMOUR|' not in h and 'BUTTON_UNIVERSAL_TEMPLATE"' not in h: out.append(h)
    return '\n'.join(out) + '\n' if out else ''

def harbour(src, dst):
    third = set()
    for o in MERGED:
        assert os.path.isdir(os.path.join(ORIG, o)), 'missing original ' + o
        for p, _, fs in os.walk(os.path.join(ORIG, o)):
            for x in fs:
                if x.rsplit('.', 1)[-1] in ('c', 'h', 'patch', 'inc', 'ini', 'txt'):
                    third |= {l.strip() for l in open(os.path.join(p, x), encoding='latin1') if len(l.strip()) > 12}
    for p, _, fs in os.walk(os.path.join(src, 'PROGRAM')):
        for x in fs:
            if not x.endswith('.patch') or x in NOT_OURS: continue
            t = ours_only(open(os.path.join(p, x), encoding='latin1', newline='').read().replace('\r', ''), third)
            if not re.search(r'DL|Harbour Accord', t): continue
            q = os.path.join(dst, os.path.relpath(p, src)); os.makedirs(q, exist_ok=True)
            open(os.path.join(q, x), 'w', encoding='latin1', newline='\n').write(t)

def main():
    f = {'itemcount': len(MODS)}; f.update({f'publishedfileids[{i}]': m[0] for i, m in enumerate(MODS)})
    info = {d['publishedfileid']: d for d in api('GetPublishedFileDetails', f)['publishedfiledetails']}
    rows = []
    for id_, slug, wip, line in MODS:
        d = info[id_]; dst = os.path.join(ROOT, 'mods', slug); mod = os.path.join(dst, 'patches' if slug == 'harbour-accord' else 'mod')
        if os.path.isdir(mod): shutil.rmtree(mod)
        os.makedirs(dst, exist_ok=True)
        if slug == 'harbour-accord': harbour(os.path.join(SRC, id_), mod)
        else: shutil.copytree(os.path.join(SRC, id_), mod, ignore=shutil.ignore_patterns('*.wav'), copy_function=shutil.copyfile)
        img = urllib.request.urlopen(d['preview_url'], timeout=60).read()
        open(os.path.join(dst, 'preview.jpg'), 'wb').write(img)
        note = ''
        if slug == 'harbour-accord': note = '\n> `patches/` holds only the hunks written by DL Forge. They are here to read and are not a working mod on their own. The full pack also carries mods by other authors, so it stays on the Workshop.\n'
        if slug == 'voices-of-the-nations': note = '\n> `mod/` has the scripts and the alias table. The audio (about 420 MB) comes with the Workshop item. Lines, credits and build scripts are in `source/`.\n'
        body = re.sub(r'^# .*\n+', '', md(d['description']))
        body = re.sub(r'<(?=\w)', '&lt;', body)
        open(os.path.join(dst, 'README.md'), 'w', newline='\n').write(
            f"# {d['title']}{' (WIP)' if wip else ''}\n\n![preview](preview.jpg)\n\n**[Subscribe on the Steam Workshop]({WS}{id_})** · [Collection]({WS}{COLL}) · [All mods](../../README.md)\n{note}\n{body}")
        rows.append(f"| [{d['title']}](mods/{slug}) | {line}{' **WIP**' if wip else ''} | [Subscribe]({WS}{id_}) |")
    p = os.path.join(ROOT, 'README.md'); t = open(p).read()
    t = re.sub(r'(<!-- mods -->\n).*?(<!-- /mods -->)', lambda m: m[1] + '| Mod | What it does | Workshop |\n|---|---|---|\n' + '\n'.join(rows) + '\n' + m[2], t, flags=re.S)
    open(p, 'w', newline='\n').write(t)
main()
