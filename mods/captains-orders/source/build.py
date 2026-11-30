#!/usr/bin/env python3
# Builds overlay_dl_captains_orders/PROGRAM/*.patch from src/. CRLF once, ASCII only.
import os, sys
H = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(H, 'overlay_dl_captains_orders')

def rd(p):
    return open(os.path.join(H, 'src', p), encoding='ascii').read().replace('\r\n', '\n').rstrip('\n').split('\n')

def hunk(find, repl):
    return ['#find'] + find + ['#replacewith'] + repl + ['#endreplace']

def shared():
    # first two hunks of the shared DL Speak Aloud menu, verbatim from Grapple and Board
    L = open(os.path.join(H, 'src', 'shared_bw.patch'), 'rb').read().decode('ascii').replace('\r\n', '\n').split('\n')
    out, n = [], 0
    for l in L:
        out.append(l)
        if l == '#endreplace':
            n += 1
            if n == 2: return out
    raise SystemExit('shared hunks not found')

FN = rd('functions.c')
P = {
 'PROGRAM/scripts/CompanionTravel.c.patch':
   hunk(['void CompanionTravel_SetTraveller(ref _NPChar)'],
        FN + ['', 'void  CompanionTravel_SetTraveller(ref _NPChar)']),
 'PROGRAM/worldmap/worldmap_encgen.c.patch':
   hunk(['void Map_TraderSucces_quest(string sChar)'],
        ['void Map_TraderSucces_quest(string sChar)', '{',
         '\t// DungenLabs Captains\' Orders: our own captains end their voyage here.',
         '\tif (DL_CO_OnArrive(sChar)) return;',
         '\tDL_CO_TraderSucces0(sChar);', '}', '',
         'void DL_CO_TraderSucces0(string sChar)']),
 'PROGRAM/worldmap/worldmap_reload.c.patch':
   hunk(['\t\t\tif(CheckAttribute(&worldMap, encStringID) == 0) continue;'],
        ['\t\t\tif(CheckAttribute(&worldMap, encStringID) == 0) continue;',
         '\t\t\tDL_CO_MeetAtSea(encStringID); // DungenLabs Captains\' Orders: our captain is loaded as a friendly ship']),
 'PROGRAM/worldmap/worldmap_events.c.patch':
   hunk(['\t\t\t\t\tif(!wdmCreateMerchantShipXZByIndex(1.0, idx, &encID, stf(at.x1), stf(at.z1), stf(at.x2), stf(at.z2), sti(at.TimeOut)))'],
        ['\t\t\t\t\tif(!wdmCreateMerchantShipXZByIndex(DL_CO_Speed(at), idx, &encID, stf(at.x1), stf(at.z1), stf(at.x2), stf(at.z2), sti(at.TimeOut)))']) +
   hunk(['\t\t\t\t\tif(!wdmCreateMerchantShipByIndex(1.0, idx, &encID, at.beginlocator, at.endLocator, sti(at.TimeOut)))'],
        ['\t\t\t\t\tif(!wdmCreateMerchantShipByIndex(DL_CO_Speed(at), idx, &encID, at.beginlocator, at.endLocator, sti(at.TimeOut)))']) +
   hunk(['\tint eshipIndex = GetEventData();'],
        ['\tint eshipIndex = GetEventData();', '\tif (DL_CO_SkipEncounter(eshipIndex)) return; // DungenLabs Captains\' Orders: our follow ships never start an encounter']),
 'PROGRAM/dialogs/Officer_Common.c.patch':
   hunk(['\t\tcase "TargetDistance":'],
        ['\t\t// DungenLabs Captains\' Orders: boat talk with a captain who is away'] + rd('deck_nodes.c') + ['\t\tcase  "TargetDistance":']),
 'PROGRAM/worldmap/worldmap.c.patch':
   hunk(['\tSetMapQuestMarks();'],
        ['\tSetMapQuestMarks();', '\tDL_CO_MapOpen(); // DungenLabs Captains\' Orders: captains away are put where the calendar says']),
 'PROGRAM/scripts/food.c.patch':
   hunk(['\t\t\tStatistic_AddValue(PChar, "ShipMunity", 1);'],
        ['\t\t\tStatistic_AddValue(PChar, "ShipMunity", 1);', '\t\t\tif (DL_CO_Desert(rChar)) return; // DungenLabs Captains\' Orders: the deserter sails off and can be found']),
 'RESOURCE/INI/texts/english/QuestBook/QuestBook_New.txt.patch':
   hunk(['PDM_Cursed_Idol {Cursed Idol}'],
        ['PDM_Cursed_Idol {Cursed Idol}', "DL_CaptainsOrders {Captains' Orders}", 'DL_CaptainsOrders.1 {@<sText>}', 'DL_CO_Cap {Captain @<sName>}', 'DL_CO_Cap.1 {@<sText>}']),
 'PROGRAM/characters/LSC_Q2Utilite.c.patch':
   hunk(['void QuestActions()', '{', '\tref sld;', '\tint i;'],
        ['void QuestActions()', '{', '\tref sld;', '\tint i;',
         '\tDL_CO_DayUpdate(); // DungenLabs Captains\' Orders']),
 'PROGRAM/dialogs/MainHero_dialog.c.patch':
   shared() +
   hunk(['\t\t\t// DL_AFFAIRS_OPTIONS_SELF'],
        ['\t\t\t// DL_AFFAIRS_OPTIONS_SELF', '\t\t\tlink.l5 = DL_CO_T("dl_co_orders", "");', '\t\t\tlink.l5.go = "DL_Orders";']) +
   hunk(['\t\t// DL_AFFAIRS_NODES_SELF'],
        ['\t\t// DL_AFFAIRS_NODES_SELF'] + rd('nodes.c')),
}
RUQ = [l.rstrip('\n') for l in open(os.path.join(H, 'src', 'ru_anchor.txt'), encoding='utf-8')]
RUQ = RUQ[RUQ.index('#find') + 1:RUQ.index('#replacewith')]
for rel, L in P.items():
    p = os.path.join(OUT, rel)
    os.makedirs(os.path.dirname(p), exist_ok=True)
    data = ('\r\n'.join(L) + '\r\n').encode('ascii')
    open(p, 'wb').write(data)
    print(rel, len(L), 'lines')

# Russian Logbook titles (same anchor as the other DL mods that patch the Russian QuestBook_New.txt)
rq = ['#find'] + RUQ + ['#replacewith'] + RUQ + ['', '',
      'DL_CaptainsOrders {\u041f\u0440\u0438\u043a\u0430\u0437\u044b \u043a\u0430\u043f\u0438\u0442\u0430\u043d\u0430\u043c}', 'DL_CaptainsOrders.1 {@<sText>}',
      'DL_CO_Cap {\u041a\u0430\u043f\u0438\u0442\u0430\u043d @<sName>}', 'DL_CO_Cap.1 {@<sText>}', '#endreplace']
p = os.path.join(OUT, 'RESOURCE/INI/texts/russian/QuestBook/QuestBook_New.txt.patch')
os.makedirs(os.path.dirname(p), exist_ok=True)
open(p, 'wb').write(('\n'.join(rq) + '\n').encode('utf-8'))
print('russian QuestBook patch')

# per-language text: english + 6 copies in English, russian translated; UTF-8 without BOM, CRLF
rows = [l.rstrip('\n').split('\t') for l in open(os.path.join(H, 'src', 'texts.tsv'), encoding='utf-8')]
for lang in ('english', 'russian', 'chinese', 'french', 'german', 'polish', 'portuguese', 'spanish'):
    out = ["; DungenLabs Captains' Orders (%s)" % lang]
    for k, en, ru in rows:
        v = ru if lang == 'russian' else en
        assert '"' not in v, k
        out.append('string = %s,"%s"' % (k, v))
    p = os.path.join(OUT, 'RESOURCE/INI/texts/%s/mods/dl_captainsorders/common.ini' % lang)
    os.makedirs(os.path.dirname(p), exist_ok=True)
    open(p, 'wb').write(('\r\n'.join(out) + '\r\n').encode('utf-8'))
print('keys', len(rows))
