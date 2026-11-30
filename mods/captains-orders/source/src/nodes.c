		case "DL_Orders":
			DL_CO_FillMain(link);
			dialog.text = DL_CO_MainText();
		break;

		case "DL_Orders_Away":
			pchar.DLCO.ui.apage = 0;
			dialog.text = DL_CO_T("dl_co_369", "");
			DL_CO_FillAway(link);
		break;

		case "DL_Orders_AMore":
			pchar.DLCO.ui.apage = sti(pchar.DLCO.ui.apage) + 1;
			dialog.text = DL_CO_T("dl_co_369", "");
			DL_CO_FillAway(link);
		break;

		case "DL_Orders_SendList":
			dialog.text = DL_CO_T("dl_co_370", "");
			DL_CO_FillComp(link, "send");
		break;

		case "DL_Orders_FollowList":
			dialog.text = DL_CO_T("dl_co_371", "");
			DL_CO_FillComp(link, "follow");
		break;

		case "DL_Orders_AutoList":
			dialog.text = DL_CO_T("dl_co_372", "");
			DL_CO_FillComp(link, "auto");
		break;

		case "DL_Orders_Report":
			pchar.DLCO.ui.apage = 0;
			dialog.text = DL_CO_ReportAll();
			DL_CO_FillReport(link);
		break;

		case "DL_Orders_RMore":
			pchar.DLCO.ui.apage = sti(pchar.DLCO.ui.apage) + 1;
			dialog.text = DL_CO_T("dl_co_373", "");
			DL_CO_FillReport(link);
		break;

		case "DL_Orders_P1":
			DL_CO_Pick(1);
			dialog.text = pchar.DLCO.ui.msg;
			DL_CO_FillAfterPick(link);
		break;

		case "DL_Orders_P2":
			DL_CO_Pick(2);
			dialog.text = pchar.DLCO.ui.msg;
			DL_CO_FillAfterPick(link);
		break;

		case "DL_Orders_P3":
			DL_CO_Pick(3);
			dialog.text = pchar.DLCO.ui.msg;
			DL_CO_FillAfterPick(link);
		break;

		case "DL_Orders_P4":
			DL_CO_Pick(4);
			dialog.text = pchar.DLCO.ui.msg;
			DL_CO_FillAfterPick(link);
		break;

		case "DL_Orders_Dest":
			pchar.DLCO.ui.page = 0;
			dialog.text = DL_CO_DestText();
			DL_CO_FillDest(link, "DL_Orders_", "DL_Affairs");
		break;

		case "DL_Orders_More":
			pchar.DLCO.ui.page = sti(pchar.DLCO.ui.page) + 1;
			dialog.text = DL_CO_DestText();
			DL_CO_FillDest(link, "DL_Orders_", "DL_Affairs");
		break;

		case "DL_Orders_First":
			pchar.DLCO.ui.page = 0;
			dialog.text = DL_CO_DestText();
			DL_CO_FillDest(link, "DL_Orders_", "DL_Affairs");
		break;

		case "DL_Orders_D1":
			DL_CO_DestChosen(1);
			dialog.text = DL_CO_AfterDestText();
			DL_CO_FillAfterDest(link, "DL_Orders_", "DL_Affairs");
		break;

		case "DL_Orders_D2":
			DL_CO_DestChosen(2);
			dialog.text = DL_CO_AfterDestText();
			DL_CO_FillAfterDest(link, "DL_Orders_", "DL_Affairs");
		break;

		case "DL_Orders_D3":
			DL_CO_DestChosen(3);
			dialog.text = DL_CO_AfterDestText();
			DL_CO_FillAfterDest(link, "DL_Orders_", "DL_Affairs");
		break;

		case "DL_Orders_D4":
			DL_CO_DestChosen(4);
			dialog.text = DL_CO_AfterDestText();
			DL_CO_FillAfterDest(link, "DL_Orders_", "DL_Affairs");
		break;

		case "DL_Orders_DHere":
			DL_CO_WizCol(DL_CO_Here());
			dialog.text = DL_CO_AfterDestText();
			DL_CO_FillAfterDest(link, "DL_Orders_", "DL_Affairs");
		break;

		case "DL_Orders_Mis":
			dialog.text = DL_CO_MisText();
			DL_CO_FillMis(link, "DL_Orders_", "DL_Affairs");
		break;

		case "DL_Orders_WTrade":
			DL_CO_WizStart("trade1");
			dialog.text = DL_CO_DestText();
			DL_CO_FillDest(link, "DL_Orders_", "DL_Affairs");
		break;

		case "DL_Orders_WSelf":
			DL_CO_WizStart("self");
			dialog.text = DL_CO_DestText();
			DL_CO_FillDest(link, "DL_Orders_", "DL_Affairs");
		break;

		case "DL_Orders_WSquad":
			DL_CO_WizStart("squad");
			dialog.text = DL_CO_DestText();
			DL_CO_FillDest(link, "DL_Orders_", "DL_Affairs");
		break;

		case "DL_Orders_WFetch":
			pchar.DLCO.ui.page = 0;
			dialog.text = DL_CO_T("dl_co_374", "");
			DL_CO_FillGoods(link, "DL_Orders_", "DL_Affairs");
		break;

		case "DL_Orders_GMore":
			pchar.DLCO.ui.page = sti(pchar.DLCO.ui.page) + 1;
			dialog.text = DL_CO_T("dl_co_374", "");
			DL_CO_FillGoods(link, "DL_Orders_", "DL_Affairs");
		break;

		case "DL_Orders_G1":
			DL_CO_GoodChosen(1);
			dialog.text = DL_CO_DestText();
			DL_CO_FillDest(link, "DL_Orders_", "DL_Affairs");
		break;

		case "DL_Orders_G2":
			DL_CO_GoodChosen(2);
			dialog.text = DL_CO_DestText();
			DL_CO_FillDest(link, "DL_Orders_", "DL_Affairs");
		break;

		case "DL_Orders_G3":
			DL_CO_GoodChosen(3);
			dialog.text = DL_CO_DestText();
			DL_CO_FillDest(link, "DL_Orders_", "DL_Affairs");
		break;

		case "DL_Orders_G4":
			DL_CO_GoodChosen(4);
			dialog.text = DL_CO_DestText();
			DL_CO_FillDest(link, "DL_Orders_", "DL_Affairs");
		break;

		case "DL_Orders_Money":
			dialog.text = DL_CO_MoneyText(false);
			DL_CO_FillMoney(link, "DL_Orders_", "DL_Affairs", false);
		break;

		case "DL_Orders_M1":
			DL_CO_Give(1000, false);
			dialog.text = pchar.DLCO.ui.msg;
			link.l1 = DL_CO_T("dl_co_093", "");
			link.l1.go = "DL_Affairs";
		break;

		case "DL_Orders_M2":
			DL_CO_Give(5000, false);
			dialog.text = pchar.DLCO.ui.msg;
			link.l1 = DL_CO_T("dl_co_093", "");
			link.l1.go = "DL_Affairs";
		break;

		case "DL_Orders_M3":
			DL_CO_Give(20000, false);
			dialog.text = pchar.DLCO.ui.msg;
			link.l1 = DL_CO_T("dl_co_093", "");
			link.l1.go = "DL_Affairs";
		break;

		case "DL_Orders_MTake":
			DL_CO_TakePurse();
			dialog.text = pchar.DLCO.ui.msg;
			link.l1 = DL_CO_T("dl_co_093", "");
			link.l1.go = "DL_Affairs";
		break;

		case "DL_Orders_QClear":
			DL_CO_QClear(DL_CO_UiChr());
			pchar.DLCO.ui.msg = DL_CO_T("dl_co_375", "");
			dialog.text = pchar.DLCO.ui.msg;
			link.l1 = DL_CO_T("dl_co_093", "");
			link.l1.go = "DL_Affairs";
		break;

		case "DL_Orders_Auto":
			DL_CO_AutoToggle();
			dialog.text = pchar.DLCO.ui.msg;
			link.l1 = DL_CO_T("dl_co_093", "");
			link.l1.go = "DL_Affairs";
		break;

		case "DL_Orders_AutoCrew":
			DL_CO_AutoCrewToggle();
			dialog.text = pchar.DLCO.ui.msg;
			link.l1 = DL_CO_T("dl_co_093", "");
			link.l1.go = "DL_Affairs";
		break;

		case "DL_Orders_DPay":
			DL_CO_Recover(false, false);
			dialog.text = pchar.DLCO.ui.msg;
			link.l1 = DL_CO_T("dl_co_093", "");
			link.l1.go = "DL_Affairs";
		break;

		case "DL_Orders_DMutiny":
			DL_CO_Recover(true, false);
			dialog.text = pchar.DLCO.ui.msg;
			link.l1 = DL_CO_T("dl_co_093", "");
			link.l1.go = "DL_Affairs";
		break;

		case "DL_Orders_WPatrol":
			DL_CO_WizStart("patrol");
			dialog.text = DL_CO_DestText();
			DL_CO_FillDest(link, "DL_Orders_", "DL_Affairs");
		break;

		case "DL_Orders_WTreasure":
			DL_CO_WizStart("treasure");
			dialog.text = DL_CO_DestText();
			DL_CO_FillDest(link, "DL_Orders_", "DL_Affairs");
		break;

		case "DL_Orders_WDiplo":
			DL_CO_WizStart("diplo");
			dialog.text = DL_CO_DestText();
			DL_CO_FillDest(link, "DL_Orders_", "DL_Affairs");
		break;

		case "DL_Orders_WRaid":
			DL_CO_WizStart("raid");
			dialog.text = DL_CO_DestText();
			DL_CO_FillDest(link, "DL_Orders_", "DL_Affairs");
		break;

		case "DL_Orders_R0":
			DL_CO_RuleCycle(0);
			dialog.text = DL_CO_DaysText();
			DL_CO_FillDays(link, "DL_Orders_", "DL_Affairs");
		break;

		case "DL_Orders_R1":
			DL_CO_RuleCycle(1);
			dialog.text = DL_CO_DaysText();
			DL_CO_FillDays(link, "DL_Orders_", "DL_Affairs");
		break;

		case "DL_Orders_R2":
			DL_CO_RuleCycle(2);
			dialog.text = DL_CO_DaysText();
			DL_CO_FillDays(link, "DL_Orders_", "DL_Affairs");
		break;

		case "DL_Orders_R3":
			DL_CO_RuleCycle(3);
			dialog.text = DL_CO_DaysText();
			DL_CO_FillDays(link, "DL_Orders_", "DL_Affairs");
		break;

		case "DL_Orders_R4":
			DL_CO_RuleCycle(4);
			dialog.text = DL_CO_DaysText();
			DL_CO_FillDays(link, "DL_Orders_", "DL_Affairs");
		break;

		case "DL_Orders_Days10":
			DL_CO_DaysChosen(10);
			dialog.text = pchar.DLCO.ui.msg;
			link.l1 = DL_CO_T("dl_co_093", "");
			link.l1.go = "DL_Affairs";
		break;

		case "DL_Orders_Days20":
			DL_CO_DaysChosen(20);
			dialog.text = pchar.DLCO.ui.msg;
			link.l1 = DL_CO_T("dl_co_093", "");
			link.l1.go = "DL_Affairs";
		break;

		case "DL_Orders_Days30":
			DL_CO_DaysChosen(30);
			dialog.text = pchar.DLCO.ui.msg;
			link.l1 = DL_CO_T("dl_co_093", "");
			link.l1.go = "DL_Affairs";
		break;

		case "DL_Orders_RaidGo":
			DL_CO_RaidChosen(false);
			dialog.text = pchar.DLCO.ui.msg;
			link.l1 = DL_CO_T("dl_co_093", "");
			link.l1.go = "DL_Affairs";
		break;

		case "DL_Orders_RaidWait":
			DL_CO_RaidChosen(true);
			dialog.text = pchar.DLCO.ui.msg;
			link.l1 = DL_CO_T("dl_co_093", "");
			link.l1.go = "DL_Affairs";
		break;

		case "DL_Orders_WSearch":
			dialog.text = DL_CO_T("dl_co_376", "");
			DL_CO_FillSearch(link, "DL_Orders_", "DL_Affairs");
		break;

		case "DL_Orders_S1":
			DL_CO_SearchChosen(1);
			dialog.text = pchar.DLCO.ui.msg;
			link.l1 = DL_CO_T("dl_co_093", "");
			link.l1.go = "DL_Affairs";
		break;

		case "DL_Orders_S2":
			DL_CO_SearchChosen(2);
			dialog.text = pchar.DLCO.ui.msg;
			link.l1 = DL_CO_T("dl_co_093", "");
			link.l1.go = "DL_Affairs";
		break;

		case "DL_Orders_S3":
			DL_CO_SearchChosen(3);
			dialog.text = pchar.DLCO.ui.msg;
			link.l1 = DL_CO_T("dl_co_093", "");
			link.l1.go = "DL_Affairs";
		break;

		case "DL_Orders_S4":
			DL_CO_SearchChosen(4);
			dialog.text = pchar.DLCO.ui.msg;
			link.l1 = DL_CO_T("dl_co_093", "");
			link.l1.go = "DL_Affairs";
		break;

		case "DL_Orders_WEscort":
			dialog.text = DL_CO_T("dl_co_377", "");
			DL_CO_FillEscort(link, "DL_Orders_", "DL_Affairs");
		break;

		case "DL_Orders_E1":
			DL_CO_EscortChosen(1);
			dialog.text = pchar.DLCO.ui.msg;
			link.l1 = DL_CO_T("dl_co_093", "");
			link.l1.go = "DL_Affairs";
		break;

		case "DL_Orders_E2":
			DL_CO_EscortChosen(2);
			dialog.text = pchar.DLCO.ui.msg;
			link.l1 = DL_CO_T("dl_co_093", "");
			link.l1.go = "DL_Affairs";
		break;

		case "DL_Orders_E3":
			DL_CO_EscortChosen(3);
			dialog.text = pchar.DLCO.ui.msg;
			link.l1 = DL_CO_T("dl_co_093", "");
			link.l1.go = "DL_Affairs";
		break;

		case "DL_Orders_E4":
			DL_CO_EscortChosen(4);
			dialog.text = pchar.DLCO.ui.msg;
			link.l1 = DL_CO_T("dl_co_093", "");
			link.l1.go = "DL_Affairs";
		break;

		case "DL_Orders_MMis":
			dialog.text = DL_CO_T("dl_co_378", "");
			DL_CO_FillMissions(link, "DL_Orders_", "DL_Affairs");
		break;

		case "DL_Orders_MJob":
			dialog.text = DL_CO_T("dl_co_379", "");
			DL_CO_FillJobs(link, "DL_Orders_", "DL_Affairs");
		break;

		case "DL_Orders_WRoute":
			DL_CO_WizStart("route1");
			dialog.text = DL_CO_DestText();
			DL_CO_FillDest(link, "DL_Orders_", "DL_Affairs");
		break;

		case "DL_Orders_WBlock":
			DL_CO_WizStart("block");
			dialog.text = DL_CO_DestText();
			DL_CO_FillDest(link, "DL_Orders_", "DL_Affairs");
		break;

		case "DL_Orders_WConvoy":
			DL_CO_WizStart("convoy");
			dialog.text = DL_CO_DestText();
			DL_CO_FillDest(link, "DL_Orders_", "DL_Affairs");
		break;

		case "DL_Orders_WDefend":
			DL_CO_WizStart("defend");
			dialog.text = DL_CO_DestText();
			DL_CO_FillDest(link, "DL_Orders_", "DL_Affairs");
		break;

		case "DL_Orders_WVisit":
			DL_CO_WizStart("visit");
			dialog.text = DL_CO_DestText();
			DL_CO_FillDest(link, "DL_Orders_", "DL_Affairs");
		break;

		case "DL_Orders_WDeliver":
			DL_CO_WizStart("deliver");
			dialog.text = DL_CO_DestText();
			DL_CO_FillDest(link, "DL_Orders_", "DL_Affairs");
		break;

		case "DL_Orders_Days0":
			DL_CO_DaysChosen(0);
			dialog.text = pchar.DLCO.ui.msg;
			link.l1 = DL_CO_T("dl_co_093", "");
			link.l1.go = "DL_Affairs";
		break;

		case "DL_Orders_Steal":
			DL_CO_StealCycle();
			dialog.text = pchar.DLCO.ui.msg;
			link.l1 = DL_CO_T("dl_co_093", "");
			link.l1.go = "DL_Affairs";
		break;

		case "DL_Orders_Logi":
			DL_CO_OrderLogi(false);
			dialog.text = pchar.DLCO.ui.msg;
			link.l1 = DL_CO_T("dl_co_093", "");
			link.l1.go = "DL_Affairs";
		break;

		case "DL_Orders_Copy":
			dialog.text = DL_CO_T("dl_co_380", "");
			DL_CO_FillCopy(link, "DL_Orders_", "DL_Affairs");
		break;

		case "DL_Orders_C1":
			DL_CO_CopyTo(1);
			dialog.text = pchar.DLCO.ui.msg;
			link.l1 = DL_CO_T("dl_co_093", "");
			link.l1.go = "DL_Affairs";
		break;

		case "DL_Orders_C2":
			DL_CO_CopyTo(2);
			dialog.text = pchar.DLCO.ui.msg;
			link.l1 = DL_CO_T("dl_co_093", "");
			link.l1.go = "DL_Affairs";
		break;

		case "DL_Orders_C3":
			DL_CO_CopyTo(3);
			dialog.text = pchar.DLCO.ui.msg;
			link.l1 = DL_CO_T("dl_co_093", "");
			link.l1.go = "DL_Affairs";
		break;

		case "DL_Orders_C4":
			DL_CO_CopyTo(4);
			dialog.text = pchar.DLCO.ui.msg;
			link.l1 = DL_CO_T("dl_co_093", "");
			link.l1.go = "DL_Affairs";
		break;

		case "DL_Orders_Back":
			DL_CO_OrderBack();
			dialog.text = pchar.DLCO.ui.msg;
			link.l1 = DL_CO_T("dl_co_093", "");
			link.l1.go = "DL_Affairs";
		break;

		case "DL_Orders_Follow":
			DL_CO_OrderFollow(false);
			dialog.text = pchar.DLCO.ui.msg;
			link.l1 = DL_CO_T("dl_co_093", "");
			link.l1.go = "DL_Affairs";
		break;

		case "DL_Orders_Rejoin":
			DL_CO_OrderRejoin(false);
			dialog.text = pchar.DLCO.ui.msg;
			link.l1 = DL_CO_T("dl_co_093", "");
			link.l1.go = "DL_Affairs";
		break;

		case "DL_Orders_Xfer":
			NextDiag.CurrentNode = NextDiag.TempNode;
			DialogExit_Self();
			DL_CO_XferStart();
		break;
