# 2026-11-27: OBSOLETO. nodes.c e deck_nodes.c foram convertidos à mão para chaves dl_co_ (tradução russa). Correr isto repõe o inglês fixo e desfaz a tradução.
# Generates nodes.c (Speak Aloud, MainHero_dialog.c) and deck_nodes.c (boat talk, Officer_Common.c).
def case(L, name, body):
    L.append('\t\tcase "%s":' % name); L.extend('\t\t\t' + b for b in body); L.append('\t\tbreak;'); L.append('')

def orders(pre, exitn, sea, lk):
    L = []
    s = 'true' if sea else 'false'
    done = ['dialog.text = pchar.DLCO.ui.msg;', '%s.l1 = "Good.";' % lk, '%s.l1.go = "%s";' % (lk, exitn)]
    case(L, pre + 'Dest', ['pchar.DLCO.ui.page = 0;', 'dialog.text = DL_CO_DestText();', 'DL_CO_FillDest(%s, "%s", "%s");' % (lk, pre, exitn)])
    case(L, pre + 'More', ['pchar.DLCO.ui.page = sti(pchar.DLCO.ui.page) + 1;', 'dialog.text = DL_CO_DestText();', 'DL_CO_FillDest(%s, "%s", "%s");' % (lk, pre, exitn)])
    case(L, pre + 'First', ['pchar.DLCO.ui.page = 0;', 'dialog.text = DL_CO_DestText();', 'DL_CO_FillDest(%s, "%s", "%s");' % (lk, pre, exitn)])
    after = ['dialog.text = DL_CO_AfterDestText();', 'DL_CO_FillAfterDest(%s, "%s", "%s");' % (lk, pre, exitn)]
    for k in range(1, 5):
        case(L, pre + 'D%d' % k, ['DL_CO_DestChosen(%d);' % k] + after)
    case(L, pre + 'DHere', ['DL_CO_WizCol(DL_CO_Here());'] + after)
    case(L, pre + 'Mis', ['dialog.text = DL_CO_MisText();', 'DL_CO_FillMis(%s, "%s", "%s");' % (lk, pre, exitn)])
    dest = ['dialog.text = DL_CO_DestText();', 'DL_CO_FillDest(%s, "%s", "%s");' % (lk, pre, exitn)]
    case(L, pre + 'WTrade', ['DL_CO_WizStart("trade1");'] + dest)
    case(L, pre + 'WSelf', ['DL_CO_WizStart("self");'] + dest)
    case(L, pre + 'WSquad', ['DL_CO_WizStart("squad");'] + dest)
    goods = ['dialog.text = "Which good should he fetch?";', 'DL_CO_FillGoods(%s, "%s", "%s");' % (lk, pre, exitn)]
    case(L, pre + 'WFetch', ['pchar.DLCO.ui.page = 0;'] + goods)
    case(L, pre + 'GMore', ['pchar.DLCO.ui.page = sti(pchar.DLCO.ui.page) + 1;'] + goods)
    for k in range(1, 5):
        case(L, pre + 'G%d' % k, ['DL_CO_GoodChosen(%d);' % k] + dest)
    case(L, pre + 'Money', ['dialog.text = DL_CO_MoneyText(%s);' % s, 'DL_CO_FillMoney(%s, "%s", "%s", %s);' % (lk, pre, exitn, s)])
    for k, sum_ in ((1, 1000), (2, 5000), (3, 20000)):
        case(L, pre + 'M%d' % k, ['DL_CO_Give(%d, %s);' % (sum_, s)] + done)
    case(L, pre + 'MTake', ['DL_CO_TakePurse();'] + done)
    case(L, pre + 'QClear', ['DL_CO_QClear(DL_CO_UiChr());', 'pchar.DLCO.ui.msg = "His queued errands are cancelled.";'] + done)
    case(L, pre + 'Auto', ['DL_CO_AutoToggle();'] + done)
    case(L, pre + 'AutoCrew', ['DL_CO_AutoCrewToggle();'] + done)
    case(L, pre + 'DPay', ['DL_CO_Recover(false, %s);' % s] + done)
    case(L, pre + 'DMutiny', ['DL_CO_Recover(true, %s);' % s] + done)
    case(L, pre + 'WPatrol', ['DL_CO_WizStart("patrol");'] + dest)
    case(L, pre + 'WTreasure', ['DL_CO_WizStart("treasure");'] + dest)
    case(L, pre + 'WDiplo', ['DL_CO_WizStart("diplo");'] + dest)
    case(L, pre + 'WRaid', ['DL_CO_WizStart("raid");'] + dest)
    days = ['dialog.text = DL_CO_DaysText();', 'DL_CO_FillDays(%s, "%s", "%s");' % (lk, pre, exitn)]
    for n in range(5):
        case(L, pre + 'R%d' % n, ['DL_CO_RuleCycle(%d);' % n] + days)
    for d in (10, 20, 30):
        case(L, pre + 'Days%d' % d, ['DL_CO_DaysChosen(%d);' % d] + done)
    case(L, pre + 'RaidGo', ['DL_CO_RaidChosen(false);'] + done)
    case(L, pre + 'RaidWait', ['DL_CO_RaidChosen(true);'] + done)
    case(L, pre + 'WSearch', ['dialog.text = "Which deserter should he look for?";', 'DL_CO_FillSearch(%s, "%s", "%s");' % (lk, pre, exitn)])
    for k in range(1, 5):
        case(L, pre + 'S%d' % k, ['DL_CO_SearchChosen(%d);' % k] + done)
    case(L, pre + 'WEscort', ['dialog.text = "Under which captain should he sail?";', 'DL_CO_FillEscort(%s, "%s", "%s");' % (lk, pre, exitn)])
    for k in range(1, 5):
        case(L, pre + 'E%d' % k, ['DL_CO_EscortChosen(%d);' % k] + done)
    case(L, pre + 'MMis', ['dialog.text = "Which mission? It ends when it is done, then he waits for new orders.";', 'DL_CO_FillMissions(%s, "%s", "%s");' % (lk, pre, exitn)])
    case(L, pre + 'MJob', ['dialog.text = "Which job? He keeps at it until I recall him, reports every week and shares what he earns. Ask other captains to sail with him for a sub-squadron.";', 'DL_CO_FillJobs(%s, "%s", "%s");' % (lk, pre, exitn)])
    for w, z in (('WRoute', 'route1'), ('WBlock', 'block'), ('WConvoy', 'convoy'), ('WDefend', 'defend'), ('WVisit', 'visit'), ('WDeliver', 'deliver')):
        case(L, pre + w, ['DL_CO_WizStart("%s");' % z] + dest)
    case(L, pre + 'Days0', ['DL_CO_DaysChosen(0);'] + done)
    case(L, pre + 'Steal', ['DL_CO_StealCycle();'] + done)
    case(L, pre + 'Logi', ['DL_CO_OrderLogi(%s);' % s] + done)
    case(L, pre + 'Copy', ['dialog.text = "Which captain should take the same errands?";', 'DL_CO_FillCopy(%s, "%s", "%s");' % (lk, pre, exitn)])
    for k in range(1, 5):
        case(L, pre + 'C%d' % k, ['DL_CO_CopyTo(%d);' % k] + done)
    case(L, pre + 'Back', ['DL_CO_OrderBack();'] + done)
    if sea:
        case(L, pre + 'Hold', ['DL_CO_OrderHold();'] + done)
    case(L, pre + 'Follow', ['DL_CO_OrderFollow(%s);' % s] + done)
    case(L, pre + 'Rejoin', ['DL_CO_OrderRejoin(%s);' % s] + done)
    return L

S = []
case(S, 'DL_Orders', ['DL_CO_FillMain(link);', 'dialog.text = DL_CO_MainText();'])
case(S, 'DL_Orders_Away', ['pchar.DLCO.ui.apage = 0;', 'dialog.text = "Which captain?";', 'DL_CO_FillAway(link);'])
case(S, 'DL_Orders_AMore', ['pchar.DLCO.ui.apage = sti(pchar.DLCO.ui.apage) + 1;', 'dialog.text = "Which captain?";', 'DL_CO_FillAway(link);'])
case(S, 'DL_Orders_SendList', ['dialog.text = "Which captain should sail to another colony and wait for me there?";', 'DL_CO_FillComp(link, "send");'])
case(S, 'DL_Orders_FollowList', ['dialog.text = "Which captain should leave the squadron and follow me at a distance? He keeps his ship and crew, does not count in the squadron and puts in wherever I dock.";', 'DL_CO_FillComp(link, "follow");'])
case(S, 'DL_Orders_AutoList', ['dialog.text = "Which captain? With autonomy on he buys food, rum and medicine, repairs and (if allowed) hires sailors in port from his own purse, well or badly depending on his skills and loyalty. Being trusted lifts his loyalty and his crew.";', 'DL_CO_FillComp(link, "auto");'])
case(S, 'DL_Orders_Report', ['pchar.DLCO.ui.apage = 0;', 'dialog.text = DL_CO_ReportAll();', 'DL_CO_FillReport(link);'])
case(S, 'DL_Orders_RMore', ['pchar.DLCO.ui.apage = sti(pchar.DLCO.ui.apage) + 1;', 'dialog.text = "Whose full report do I want?";', 'DL_CO_FillReport(link);'])
for k in range(1, 5):
    case(S, 'DL_Orders_P%d' % k, ['DL_CO_Pick(%d);' % k, 'dialog.text = pchar.DLCO.ui.msg;', 'DL_CO_FillAfterPick(link);'])
S += orders('DL_Orders_', 'DL_Affairs_Exit', False, 'link')
open('nodes.c', 'w').write('\n'.join(S) + '\n')

D = []
D += ['\t\tcase "DL_CO_Deck":', '\t\t\tif (!CheckAttribute(NPChar, "DLCO.state"))', '\t\t\t{', '\t\t\t\tdialog.text = "Captain.";',
      '\t\t\t\tLink.l1 = "...";', '\t\t\t\tLink.l1.go = "exit";', '\t\t\t\tbreak;', '\t\t\t}',
      '\t\t\tdialog.text = DL_CO_DeckStart(NPChar);', '\t\t\tDL_CO_FillOrders(Link, "DL_CO_Deck_", "exit", true);', '\t\tbreak;', '']
D += orders('DL_CO_Deck_', 'exit', True, 'Link')
open('deck_nodes.c', 'w').write('\n'.join(D) + '\n')
