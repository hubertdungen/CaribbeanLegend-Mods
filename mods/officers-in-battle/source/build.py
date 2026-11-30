#!/usr/bin/env python3
# Builds overlay_dl_officers_battle/PROGRAM/*.patch from src/. CRLF once, ASCII only.
import os
H = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(H, 'overlay_dl_officers_battle')

def rd(p):
    return open(os.path.join(H, 'src', p), encoding='ascii').read().replace('\r\n', '\n').rstrip('\n').split('\n')

def hunk(find, repl):
    return ['#find'] + find + ['#replacewith'] + repl + ['#endreplace']

FN = rd('functions.c')
P = {
 'PROGRAM/sea_ai/sea.c.patch':
   hunk(['\tbSeaActive = true;'],
        ['\tbSeaActive = true;', '\tDL_OB_SeaStart(); // DL Officers in Battle'])
 + hunk(['void DeleteSeaEnvironment()', '{'],
        FN + ['', 'void  DeleteSeaEnvironment()', '{', '\tDL_OB_SeaEnd(); // DL Officers in Battle: the flagship goes back to you before the sea unloads']),
 'PROGRAM/battle_interface/BattleInterface.c.patch':
   hunk(['\t\tBattleInterface.Commands.PearlSweeps.enable\t\t= NH_CanPearlSweeps(); // CSP (mod)', '        BattleInterface.Commands.SailTowards.enable\t\t= false;'],
        ['\t\tBattleInterface.Commands.PearlSweeps.enable\t\t= NH_CanPearlSweeps(); // CSP (mod)', '        BattleInterface.Commands.SailTowards.enable\t\t= false;', '\t\tDL_OB_MainCommands(); // DL Officers in Battle: companion orders for your own ship'])
 + hunk(['\tstring alternativeCommand;'],
        ['\tstring alternativeCommand;', '\tif (charIdx == nMainCharacterIndex) DL_OB_PreOrder(commandName); // DL Officers in Battle'])
 + hunk(['void BI_InitializeCommands()'],
        rd('bi.c') + ['', 'void  BI_InitializeCommands()']),
 'PROGRAM/sea_ai/AICannon.c.patch':
   hunk(['\tBall_AddBall(aCharacter, fX, fY, fZ, fSpeedV0, fFireDirection, fFireHeightAngle, fCannonDirAng, fMaxFireDistance, bMode, bort);'],
        ['\tif (DL_OB_HoldFire(aCharacter, fX, fZ, fFireDirection, fMaxFireDistance)) return; // DL Officers in Battle: never through a friendly ship',
         '\tBall_AddBall(aCharacter, fX, fY, fZ, fSpeedV0, fFireDirection, fFireHeightAngle, fCannonDirAng, fMaxFireDistance,  bMode, bort);']),
 'RESOURCE/INI/dialog.ini.patch':
   hunk(['maxlinkslines\t= 5'], ['maxlinkslines\t= 8', '; DL: room for the shared My own arrangements menu']),
 'PROGRAM/seadogs.c.patch':
   hunk(['\tstring itemID, ControlName = GetEventData();'],
        ['\tstring itemID, ControlName = GetEventData();', '\tDL_OB_Control(ControlName); // DL Officers in Battle']),
 'PROGRAM/dialogs/MainHero_dialog.c.patch':
   rd('shared_menu.patch')
 + hunk(['\t\t\t// DL_AFFAIRS_OPTIONS_SELF'],
        ['\t\t\t// DL_AFFAIRS_OPTIONS_SELF', '\t\t\tlink.l6 = DL_OBT_T("dl_obt_menu", "");', '\t\t\tlink.l6.go = "DL_OB";'])
 + hunk(['\t\t// DL_AFFAIRS_NODES_SELF'],
        ['\t\t// DL_AFFAIRS_NODES_SELF',
         '\t\tcase "DL_OB":', '\t\t\tdialog.text = DL_OB_Text();', '\t\t\tDL_OB_Fill(link);', '\t\tbreak;', '',
         '\t\tcase "DL_OB_Helm":', '\t\t\tDL_OB_Toggle("helm");', '\t\t\tdialog.text = DL_OB_Text();', '\t\t\tDL_OB_Fill(link);', '\t\tbreak;', '',
         '\t\tcase "DL_OB_Guns":', '\t\t\tDL_OB_Toggle("guns");', '\t\t\tdialog.text = DL_OB_Text();', '\t\t\tDL_OB_Fill(link);', '\t\tbreak;', '']),
}
import re
TXT = [l.split('|') for l in open(os.path.join(H, 'src', 'texts.txt'), encoding='utf-8').read().split('\n') if l.strip()]
for lang in ['english', 'russian', 'chinese', 'french', 'german', 'polish', 'portuguese', 'spanish']:
    d = os.path.join(OUT, 'RESOURCE', 'INI', 'texts', lang, 'mods', 'dl_officersbattle')
    os.makedirs(d, exist_ok=True)
    o = '; DungenLabs Officers in Battle (%s)\r\n' % lang + ''.join('string = dl_obt_%s,"%s"\r\n' % (a, c if lang == 'russian' else b) for a, b, c in TXT)
    open(os.path.join(d, 'common.ini'), 'wb').write(o.encode('utf-8'))
for rel, L in P.items():
    p = os.path.join(OUT, rel)
    os.makedirs(os.path.dirname(p), exist_ok=True)
    t = '\r\n'.join(L) + '\r\n'
    t.encode('ascii')
    open(p, 'w', newline='').write(t)
    print(rel, len(L), 'lines')
