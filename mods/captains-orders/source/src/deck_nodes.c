		case "DL_CO_Deck":
			if (!CheckAttribute(NPChar, "DLCO.state"))
			{
				dialog.text = DL_CO_T("dl_co_381", "");
				Link.l1 = "...";
				Link.l1.go = "exit";
				break;
			}
			dialog.text = DL_CO_DeckStart(NPChar);
			DL_CO_FillOrders(Link, "DL_CO_Deck_", "exit", true);
		break;

		case "DL_CO_Deck_Dest":
			pchar.DLCO.ui.page = 0;
			dialog.text = DL_CO_DestText();
			DL_CO_FillDest(Link, "DL_CO_Deck_", "exit");
		break;

		case "DL_CO_Deck_More":
			pchar.DLCO.ui.page = sti(pchar.DLCO.ui.page) + 1;
			dialog.text = DL_CO_DestText();
			DL_CO_FillDest(Link, "DL_CO_Deck_", "exit");
		break;

		case "DL_CO_Deck_First":
			pchar.DLCO.ui.page = 0;
			dialog.text = DL_CO_DestText();
			DL_CO_FillDest(Link, "DL_CO_Deck_", "exit");
		break;

		case "DL_CO_Deck_D1":
			DL_CO_DestChosen(1);
			dialog.text = DL_CO_AfterDestText();
			DL_CO_FillAfterDest(Link, "DL_CO_Deck_", "exit");
		break;

		case "DL_CO_Deck_D2":
			DL_CO_DestChosen(2);
			dialog.text = DL_CO_AfterDestText();
			DL_CO_FillAfterDest(Link, "DL_CO_Deck_", "exit");
		break;

		case "DL_CO_Deck_D3":
			DL_CO_DestChosen(3);
			dialog.text = DL_CO_AfterDestText();
			DL_CO_FillAfterDest(Link, "DL_CO_Deck_", "exit");
		break;

		case "DL_CO_Deck_D4":
			DL_CO_DestChosen(4);
			dialog.text = DL_CO_AfterDestText();
			DL_CO_FillAfterDest(Link, "DL_CO_Deck_", "exit");
		break;

		case "DL_CO_Deck_DHere":
			DL_CO_WizCol(DL_CO_Here());
			dialog.text = DL_CO_AfterDestText();
			DL_CO_FillAfterDest(Link, "DL_CO_Deck_", "exit");
		break;

		case "DL_CO_Deck_Mis":
			dialog.text = DL_CO_MisText();
			DL_CO_FillMis(Link, "DL_CO_Deck_", "exit");
		break;

		case "DL_CO_Deck_WTrade":
			DL_CO_WizStart("trade1");
			dialog.text = DL_CO_DestText();
			DL_CO_FillDest(Link, "DL_CO_Deck_", "exit");
		break;

		case "DL_CO_Deck_WSelf":
			DL_CO_WizStart("self");
			dialog.text = DL_CO_DestText();
			DL_CO_FillDest(Link, "DL_CO_Deck_", "exit");
		break;

		case "DL_CO_Deck_WSquad":
			DL_CO_WizStart("squad");
			dialog.text = DL_CO_DestText();
			DL_CO_FillDest(Link, "DL_CO_Deck_", "exit");
		break;

		case "DL_CO_Deck_WFetch":
			pchar.DLCO.ui.page = 0;
			dialog.text = DL_CO_T("dl_co_374", "");
			DL_CO_FillGoods(Link, "DL_CO_Deck_", "exit");
		break;

		case "DL_CO_Deck_GMore":
			pchar.DLCO.ui.page = sti(pchar.DLCO.ui.page) + 1;
			dialog.text = DL_CO_T("dl_co_374", "");
			DL_CO_FillGoods(Link, "DL_CO_Deck_", "exit");
		break;

		case "DL_CO_Deck_G1":
			DL_CO_GoodChosen(1);
			dialog.text = DL_CO_DestText();
			DL_CO_FillDest(Link, "DL_CO_Deck_", "exit");
		break;

		case "DL_CO_Deck_G2":
			DL_CO_GoodChosen(2);
			dialog.text = DL_CO_DestText();
			DL_CO_FillDest(Link, "DL_CO_Deck_", "exit");
		break;

		case "DL_CO_Deck_G3":
			DL_CO_GoodChosen(3);
			dialog.text = DL_CO_DestText();
			DL_CO_FillDest(Link, "DL_CO_Deck_", "exit");
		break;

		case "DL_CO_Deck_G4":
			DL_CO_GoodChosen(4);
			dialog.text = DL_CO_DestText();
			DL_CO_FillDest(Link, "DL_CO_Deck_", "exit");
		break;

		case "DL_CO_Deck_Money":
			dialog.text = DL_CO_MoneyText(true);
			DL_CO_FillMoney(Link, "DL_CO_Deck_", "exit", true);
		break;

		case "DL_CO_Deck_M1":
			DL_CO_Give(1000, true);
			dialog.text = pchar.DLCO.ui.msg;
			Link.l1 = DL_CO_T("dl_co_093", "");
			Link.l1.go = "exit";
		break;

		case "DL_CO_Deck_M2":
			DL_CO_Give(5000, true);
			dialog.text = pchar.DLCO.ui.msg;
			Link.l1 = DL_CO_T("dl_co_093", "");
			Link.l1.go = "exit";
		break;

		case "DL_CO_Deck_M3":
			DL_CO_Give(20000, true);
			dialog.text = pchar.DLCO.ui.msg;
			Link.l1 = DL_CO_T("dl_co_093", "");
			Link.l1.go = "exit";
		break;

		case "DL_CO_Deck_MTake":
			DL_CO_TakePurse();
			dialog.text = pchar.DLCO.ui.msg;
			Link.l1 = DL_CO_T("dl_co_093", "");
			Link.l1.go = "exit";
		break;

		case "DL_CO_Deck_QClear":
			DL_CO_QClear(DL_CO_UiChr());
			pchar.DLCO.ui.msg = DL_CO_T("dl_co_375", "");
			dialog.text = pchar.DLCO.ui.msg;
			Link.l1 = DL_CO_T("dl_co_093", "");
			Link.l1.go = "exit";
		break;

		case "DL_CO_Deck_Auto":
			DL_CO_AutoToggle();
			dialog.text = pchar.DLCO.ui.msg;
			Link.l1 = DL_CO_T("dl_co_093", "");
			Link.l1.go = "exit";
		break;

		case "DL_CO_Deck_AutoCrew":
			DL_CO_AutoCrewToggle();
			dialog.text = pchar.DLCO.ui.msg;
			Link.l1 = DL_CO_T("dl_co_093", "");
			Link.l1.go = "exit";
		break;

		case "DL_CO_Deck_DPay":
			DL_CO_Recover(false, true);
			dialog.text = pchar.DLCO.ui.msg;
			Link.l1 = DL_CO_T("dl_co_093", "");
			Link.l1.go = "exit";
		break;

		case "DL_CO_Deck_DMutiny":
			DL_CO_Recover(true, true);
			dialog.text = pchar.DLCO.ui.msg;
			Link.l1 = DL_CO_T("dl_co_093", "");
			Link.l1.go = "exit";
		break;

		case "DL_CO_Deck_WPatrol":
			DL_CO_WizStart("patrol");
			dialog.text = DL_CO_DestText();
			DL_CO_FillDest(Link, "DL_CO_Deck_", "exit");
		break;

		case "DL_CO_Deck_WTreasure":
			DL_CO_WizStart("treasure");
			dialog.text = DL_CO_DestText();
			DL_CO_FillDest(Link, "DL_CO_Deck_", "exit");
		break;

		case "DL_CO_Deck_WDiplo":
			DL_CO_WizStart("diplo");
			dialog.text = DL_CO_DestText();
			DL_CO_FillDest(Link, "DL_CO_Deck_", "exit");
		break;

		case "DL_CO_Deck_WRaid":
			DL_CO_WizStart("raid");
			dialog.text = DL_CO_DestText();
			DL_CO_FillDest(Link, "DL_CO_Deck_", "exit");
		break;

		case "DL_CO_Deck_R0":
			DL_CO_RuleCycle(0);
			dialog.text = DL_CO_DaysText();
			DL_CO_FillDays(Link, "DL_CO_Deck_", "exit");
		break;

		case "DL_CO_Deck_R1":
			DL_CO_RuleCycle(1);
			dialog.text = DL_CO_DaysText();
			DL_CO_FillDays(Link, "DL_CO_Deck_", "exit");
		break;

		case "DL_CO_Deck_R2":
			DL_CO_RuleCycle(2);
			dialog.text = DL_CO_DaysText();
			DL_CO_FillDays(Link, "DL_CO_Deck_", "exit");
		break;

		case "DL_CO_Deck_R3":
			DL_CO_RuleCycle(3);
			dialog.text = DL_CO_DaysText();
			DL_CO_FillDays(Link, "DL_CO_Deck_", "exit");
		break;

		case "DL_CO_Deck_R4":
			DL_CO_RuleCycle(4);
			dialog.text = DL_CO_DaysText();
			DL_CO_FillDays(Link, "DL_CO_Deck_", "exit");
		break;

		case "DL_CO_Deck_Days10":
			DL_CO_DaysChosen(10);
			dialog.text = pchar.DLCO.ui.msg;
			Link.l1 = DL_CO_T("dl_co_093", "");
			Link.l1.go = "exit";
		break;

		case "DL_CO_Deck_Days20":
			DL_CO_DaysChosen(20);
			dialog.text = pchar.DLCO.ui.msg;
			Link.l1 = DL_CO_T("dl_co_093", "");
			Link.l1.go = "exit";
		break;

		case "DL_CO_Deck_Days30":
			DL_CO_DaysChosen(30);
			dialog.text = pchar.DLCO.ui.msg;
			Link.l1 = DL_CO_T("dl_co_093", "");
			Link.l1.go = "exit";
		break;

		case "DL_CO_Deck_RaidGo":
			DL_CO_RaidChosen(false);
			dialog.text = pchar.DLCO.ui.msg;
			Link.l1 = DL_CO_T("dl_co_093", "");
			Link.l1.go = "exit";
		break;

		case "DL_CO_Deck_RaidWait":
			DL_CO_RaidChosen(true);
			dialog.text = pchar.DLCO.ui.msg;
			Link.l1 = DL_CO_T("dl_co_093", "");
			Link.l1.go = "exit";
		break;

		case "DL_CO_Deck_WSearch":
			dialog.text = DL_CO_T("dl_co_376", "");
			DL_CO_FillSearch(Link, "DL_CO_Deck_", "exit");
		break;

		case "DL_CO_Deck_S1":
			DL_CO_SearchChosen(1);
			dialog.text = pchar.DLCO.ui.msg;
			Link.l1 = DL_CO_T("dl_co_093", "");
			Link.l1.go = "exit";
		break;

		case "DL_CO_Deck_S2":
			DL_CO_SearchChosen(2);
			dialog.text = pchar.DLCO.ui.msg;
			Link.l1 = DL_CO_T("dl_co_093", "");
			Link.l1.go = "exit";
		break;

		case "DL_CO_Deck_S3":
			DL_CO_SearchChosen(3);
			dialog.text = pchar.DLCO.ui.msg;
			Link.l1 = DL_CO_T("dl_co_093", "");
			Link.l1.go = "exit";
		break;

		case "DL_CO_Deck_S4":
			DL_CO_SearchChosen(4);
			dialog.text = pchar.DLCO.ui.msg;
			Link.l1 = DL_CO_T("dl_co_093", "");
			Link.l1.go = "exit";
		break;

		case "DL_CO_Deck_WEscort":
			dialog.text = DL_CO_T("dl_co_377", "");
			DL_CO_FillEscort(Link, "DL_CO_Deck_", "exit");
		break;

		case "DL_CO_Deck_E1":
			DL_CO_EscortChosen(1);
			dialog.text = pchar.DLCO.ui.msg;
			Link.l1 = DL_CO_T("dl_co_093", "");
			Link.l1.go = "exit";
		break;

		case "DL_CO_Deck_E2":
			DL_CO_EscortChosen(2);
			dialog.text = pchar.DLCO.ui.msg;
			Link.l1 = DL_CO_T("dl_co_093", "");
			Link.l1.go = "exit";
		break;

		case "DL_CO_Deck_E3":
			DL_CO_EscortChosen(3);
			dialog.text = pchar.DLCO.ui.msg;
			Link.l1 = DL_CO_T("dl_co_093", "");
			Link.l1.go = "exit";
		break;

		case "DL_CO_Deck_E4":
			DL_CO_EscortChosen(4);
			dialog.text = pchar.DLCO.ui.msg;
			Link.l1 = DL_CO_T("dl_co_093", "");
			Link.l1.go = "exit";
		break;

		case "DL_CO_Deck_MMis":
			dialog.text = DL_CO_T("dl_co_378", "");
			DL_CO_FillMissions(Link, "DL_CO_Deck_", "exit");
		break;

		case "DL_CO_Deck_MJob":
			dialog.text = DL_CO_T("dl_co_379", "");
			DL_CO_FillJobs(Link, "DL_CO_Deck_", "exit");
		break;

		case "DL_CO_Deck_WRoute":
			DL_CO_WizStart("route1");
			dialog.text = DL_CO_DestText();
			DL_CO_FillDest(Link, "DL_CO_Deck_", "exit");
		break;

		case "DL_CO_Deck_WBlock":
			DL_CO_WizStart("block");
			dialog.text = DL_CO_DestText();
			DL_CO_FillDest(Link, "DL_CO_Deck_", "exit");
		break;

		case "DL_CO_Deck_WConvoy":
			DL_CO_WizStart("convoy");
			dialog.text = DL_CO_DestText();
			DL_CO_FillDest(Link, "DL_CO_Deck_", "exit");
		break;

		case "DL_CO_Deck_WDefend":
			DL_CO_WizStart("defend");
			dialog.text = DL_CO_DestText();
			DL_CO_FillDest(Link, "DL_CO_Deck_", "exit");
		break;

		case "DL_CO_Deck_WVisit":
			DL_CO_WizStart("visit");
			dialog.text = DL_CO_DestText();
			DL_CO_FillDest(Link, "DL_CO_Deck_", "exit");
		break;

		case "DL_CO_Deck_WDeliver":
			DL_CO_WizStart("deliver");
			dialog.text = DL_CO_DestText();
			DL_CO_FillDest(Link, "DL_CO_Deck_", "exit");
		break;

		case "DL_CO_Deck_Days0":
			DL_CO_DaysChosen(0);
			dialog.text = pchar.DLCO.ui.msg;
			Link.l1 = DL_CO_T("dl_co_093", "");
			Link.l1.go = "exit";
		break;

		case "DL_CO_Deck_Steal":
			DL_CO_StealCycle();
			dialog.text = pchar.DLCO.ui.msg;
			Link.l1 = DL_CO_T("dl_co_093", "");
			Link.l1.go = "exit";
		break;

		case "DL_CO_Deck_Logi":
			DL_CO_OrderLogi(true);
			dialog.text = pchar.DLCO.ui.msg;
			Link.l1 = DL_CO_T("dl_co_093", "");
			Link.l1.go = "exit";
		break;

		case "DL_CO_Deck_Copy":
			dialog.text = DL_CO_T("dl_co_380", "");
			DL_CO_FillCopy(Link, "DL_CO_Deck_", "exit");
		break;

		case "DL_CO_Deck_C1":
			DL_CO_CopyTo(1);
			dialog.text = pchar.DLCO.ui.msg;
			Link.l1 = DL_CO_T("dl_co_093", "");
			Link.l1.go = "exit";
		break;

		case "DL_CO_Deck_C2":
			DL_CO_CopyTo(2);
			dialog.text = pchar.DLCO.ui.msg;
			Link.l1 = DL_CO_T("dl_co_093", "");
			Link.l1.go = "exit";
		break;

		case "DL_CO_Deck_C3":
			DL_CO_CopyTo(3);
			dialog.text = pchar.DLCO.ui.msg;
			Link.l1 = DL_CO_T("dl_co_093", "");
			Link.l1.go = "exit";
		break;

		case "DL_CO_Deck_C4":
			DL_CO_CopyTo(4);
			dialog.text = pchar.DLCO.ui.msg;
			Link.l1 = DL_CO_T("dl_co_093", "");
			Link.l1.go = "exit";
		break;

		case "DL_CO_Deck_Back":
			DL_CO_OrderBack();
			dialog.text = pchar.DLCO.ui.msg;
			Link.l1 = DL_CO_T("dl_co_093", "");
			Link.l1.go = "exit";
		break;

		case "DL_CO_Deck_Hold":
			DL_CO_OrderHold();
			dialog.text = pchar.DLCO.ui.msg;
			Link.l1 = DL_CO_T("dl_co_093", "");
			Link.l1.go = "exit";
		break;

		case "DL_CO_Deck_Follow":
			DL_CO_OrderFollow(true);
			dialog.text = pchar.DLCO.ui.msg;
			Link.l1 = DL_CO_T("dl_co_093", "");
			Link.l1.go = "exit";
		break;

		case "DL_CO_Deck_Rejoin":
			DL_CO_OrderRejoin(true);
			dialog.text = pchar.DLCO.ui.msg;
			Link.l1 = DL_CO_T("dl_co_093", "");
			Link.l1.go = "exit";
		break;

		case "DL_CO_Deck_Xfer":
			Diag.CurrentNode = Diag.TempNode;
			DialogExit();
			DL_CO_XferStart();
		break;
