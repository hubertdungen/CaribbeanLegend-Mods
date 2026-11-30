"""Writes DL_Vozes_alias.ini + dialog.c.patch from the wavs already in the overlay (2026-11-29).
Each NPC keeps one voice (chr.DLV_voice) and says a different line each time (chr.DLV_last); the vanilla
"same game minute = no greeting" rule is skipped for our voices, so talking again always speaks.
Wavs are named <role>_<voice>_<line>.wav (as build_overlay.py + loud.py leave them).
usage: aliases.py <overlay_dl_vozes>"""
import sys, os, re, collections
OUT = sys.argv[1]
VOL = collections.defaultdict(lambda: 2.0, soldado=1.5, marinha=1.5)
snd = os.path.join(OUT, 'RESOURCE', 'Sounds', 'Voice', 'DL_Nations')
tab = collections.defaultdict(lambda: collections.defaultdict(list))  # (lang, role) -> voice -> [file]
for lang in sorted(os.listdir(snd)):
    for f in os.listdir(os.path.join(snd, lang)):
        m = re.match(r'(.+?)_(.+)_(\d+)\.wav$', f)
        tab[(lang, m[1])][m[2]].append((int(m[3]), f))
ini, nv, nl = [], {}, {}
for (lang, role), voices in sorted(tab.items()):
    a = f'DLV_{lang}_{role}'; nv[a] = len(voices)
    for v, voice in enumerate(sorted(voices), 1):
        files = sorted(voices[voice]); nl[(a, v)] = len(files)
        for l, (_, f) in enumerate(files, 1):
            ini += [f'[{a}_{v}_{l}]', 'minDistance = 0.45', 'maxDistance = 50.0', f'volume = {VOL[role]}',
                    f'name = VOICE\\DL_Nations\\{lang}\\{f}', '']
open(os.path.join(OUT, 'RESOURCE', 'INI', 'aliases', 'DL_Vozes_alias.ini'), 'w', newline='\r\n').write('\n'.join(ini) + '\n')

ROLE = [  # vanilla greeting -> role
    ('soldier_common', 'soldado'), ('soldier_arest', 'soldado'), ('Gr_Soldier', 'soldado'), ('Gr_Guard', 'soldado'),
    ('Gr_Soldier_tra', 'soldado'), ('Gr_Costal_Guards', 'soldado'), ('guardHouse', 'soldado'), ('Gr_prison', 'soldado'),
    ('Gr_Commander_off', 'marinha'), ('Gr_Commander_pir', 'marinha'), ('Gr_military', 'marinha'),
    ('tra_common', 'mercador'), ('Gr_Commander_tra', 'mercador'),
    ('cit_common', 'cidadao'), ('cit_quest', 'cidadao'), ('cit_complete', 'cidadao'), ('townman', 'cidadao'),
    ('noble_male', 'cidadao'), ('town_sailor', 'cidadao'), ('Gr_YoungMan', 'cidadao'), ('Gr_Fisher', 'cidadao'),
    ('worker', 'cidadao'), ('lighthouseman_1', 'cidadao'), ('lighthouseman_2', 'cidadao'), ('lighthouseman_3', 'cidadao'),
    ('lighthouseman_4', 'cidadao'), ('Gr_QuestMan', 'cidadao'),
    ('Gr_Woman_Citizen', 'cidada'), ('tra_woman_common', 'cidada'), ('noble_female', 'cidada'), ('Gr_Dama', 'cidada'), ('gipsy', 'cidada'),
    ('Gr_Tavern_Mate', 'taberna'), ('Gr_Officer', 'oficial'), ('Gr_questOfficer', 'oficial'),
    ('Gr_Smuggler Agent', 'contrabando'), ('Gr_Smuggler_OnShore', 'contrabando'), ('Gr_Hovernor', 'governador'),
    ('Gr_Barmen', 'taberneiro'), ('Gr_officiant', 'criada'), ('Gr_shipyarder', 'estaleiro'), ('Gr_shipyarderA', 'estaleiro'),
    ('Gr_bankeer', 'agiota'), ('Gr_Church', 'padre'), ('Gr_padre', 'padre'), ('monk', 'padre'), ('portmans', 'porto'),
    ('official', 'funcionario'), ('Gr_poorman', 'mendigo'), ('whore', 'rapariga'), ('hostess', 'madame')]
roles = {r for _, r in tab}
assert all(r in roles for _, r in ROLE), set(r for _, r in ROLE) - roles
FUNC = '''
// DL Vozes das Nacoes: greeting in the speaker's language (France, Spain, Holland, Portugal if nation 5 exists)
string DL_Vozes_Role(ref chr)
{
	if (!CheckAttribute(chr, "greeting")) return "";
	if (!CheckAttribute(chr, "nation")) return "";
	string dlv_g = chr.greeting;
	int dlv_n = sti(chr.nation);
	string dlv_lang = "";
	if (dlv_n == FRANCE) dlv_lang = "fr";
	if (dlv_n == SPAIN) dlv_lang = "es";
	if (dlv_n == HOLLAND) dlv_lang = "nl";
	if (dlv_n == 5)
	{
		if (MAX_NATIONS > 5) dlv_lang = "pt";
	}
	if (dlv_lang == "") return "";
	string dlv_r = "";
''' + ''.join(f'\tif (dlv_g == "{g}") dlv_r = "{r}";\n' for g, r in ROLE) + '''	if (findsubstr(dlv_g, "_gov_", 0) != -1) dlv_r = "governador";
	if (dlv_r == "")
	{
		Trace("DL Vozes: no voice for greeting " + dlv_g + " (" + chr.id + ", nation " + dlv_n + ")");
		return "";
	}
	if (CheckAttribute(chr, "sex"))
	{
		if (chr.sex == "woman")
		{
			if (dlv_r == "cidadao") dlv_r = "cidada";
			if (dlv_r == "mercador") dlv_r = "cidada";
		}
	}
	return "DLV_" + dlv_lang + "_" + dlv_r;
}

// replaces the vanilla "only once per game minute" check: our voices always answer
bool DL_Vozes_Again(ref chr)
{
	if (DL_Vozes_Role(chr) != "") return true;
	if (sti(chr.greeting.minute) != sti(Environment.date.min)) return true;
	return false;
}

int DL_Vozes_Voices(string dlv_a)
{
''' + ''.join(f'\tif (dlv_a == "{a}") return {k};\n' for a, k in sorted(nv.items())) + '''	return 1;
}

int DL_Vozes_Lines(string dlv_a, int dlv_v)
{
''' + ''.join(f'\tif (dlv_a == "{a}")\n\t{{\n\t\tif (dlv_v == {v}) return {k};\n\t}}\n' for (a, v), k in sorted(nl.items()) if k != 6) + '''	return 6;
}

string DL_Vozes_Alias(ref chr)
{
	string dlv_a = DL_Vozes_Role(chr);
	string dlv_g0 = chr.greeting;
	if (dlv_a == "") return dlv_g0;
	int dlv_nv = DL_Vozes_Voices(dlv_a);
	int dlv_v = 0;
	if (CheckAttribute(chr, "DLV_voice")) dlv_v = sti(chr.DLV_voice);
	if (dlv_v < 1) dlv_v = rand(dlv_nv - 1) + 1;
	if (dlv_v > dlv_nv) dlv_v = rand(dlv_nv - 1) + 1;
	chr.DLV_voice = dlv_v;
	int dlv_nl = DL_Vozes_Lines(dlv_a, dlv_v);
	int dlv_l = rand(dlv_nl - 1) + 1;
	if (CheckAttribute(chr, "DLV_last"))
	{
		if (dlv_l == sti(chr.DLV_last)) dlv_l = dlv_l + 1;
	}
	if (dlv_l > dlv_nl) dlv_l = 1;
	chr.DLV_last = dlv_l;
	string dlv_out = dlv_a + "_" + dlv_v + "_" + dlv_l;
	Trace("DL Vozes: " + chr.id + " greeting " + dlv_g0 + " -> " + dlv_out);
	return dlv_out;
}
'''
PATCH = '''#find
				if (sti(CharacterRef.greeting.minute) != sti(Environment.date.min))
#replacewith
				if (DL_Vozes_Again(CharacterRef)) // DL Vozes: our voices answer every time
#endreplace
#find
void DialogPlayGreeting()
{
	dialogWaitGreetingSound++;
	if(dialogWaitGreetingSound < 10) return;
	dialogWaitGreetingSound = 0;
	DelEventHandler("frame", "DialogPlayGreeting");
	//Dialog.greeting = LanguageGetLanguage() + " " + CharacterRef.greeting;
	Dialog.greeting = CharacterRef.greeting;
	CharacterRef.greeting.minute = GetMinute();
	//Dialog.greeting = "Gr_Barmen";
}
#replacewith
void DialogPlayGreeting()
{
	dialogWaitGreetingSound++;
	if(dialogWaitGreetingSound < 10) return;
	dialogWaitGreetingSound = 0;
	DelEventHandler("frame", "DialogPlayGreeting");
	//Dialog.greeting = LanguageGetLanguage() + " " + CharacterRef.greeting;
	Dialog.greeting = DL_Vozes_Alias(CharacterRef);
	CharacterRef.greeting.minute = GetMinute();
	//Dialog.greeting = "Gr_Barmen";
}
''' + FUNC + '''#endreplace
'''
PATCH.encode('ascii')
open(os.path.join(OUT, 'PROGRAM', 'dialog.c.patch'), 'w', newline='\r\n').write(PATCH)
print(len(ini) // 6, 'aliases,', len(nv), 'roles')
