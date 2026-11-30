// DungenLabs Captains' Orders: companions leave the squadron and sail the world map
// as real ships with orders. Every day at sea they run real risks (weather, privateers,
// pirates) scaled by the waters, their ship and their skills; near the player on the map
// an attack becomes a visible fight he can join. Going to sea next to one of them loads
// him as a friendly ship; send a boat to talk and change his orders.
// State: chr.DLCO.* on the captain and pchar.DLCO.list, so saves keep everything.

// ---- tuning ---------------------------------------------------------------
#define DLCO_RISK_BASE      3      // incident chance per day at sea, percent, before modifiers
#define DLCO_RISK_HOSTILE   3      // per route end colony hostile to you
#define DLCO_RISK_PIRATE    2      // extra per route end colony that is a hostile pirate town
#define DLCO_RISK_WAR       1      // per nation at war with you
#define DLCO_RISK_STORM     2      // hurricane season, August to October
#define DLCO_RISK_HOLD      50     // percent of the risk while holding position at sea
#define DLCO_RISK_SCALE     100    // global multiplier, percent
#define DLCO_LOSS_PERMILLE  60     // chance of capture or sinking in a severe incident, per mille, before ship and luck
#define DLCO_DIVERT_HULL    35     // below this hull percent he diverts to the nearest friendly port
#define DLCO_REPAIR_DAYS    4      // days in port for repairs
#define DLCO_REPAIR_COST    18     // gold per hull percent and per ship rank (8 - class)
#define DLCO_NEAR           120.0  // map distance at which an attack becomes a visible fight
#define DLCO_FIGHT_DAYS     2      // how long a visible fight stays on the map
#define DLCO_HOLD_DAYS      30     // how long he holds position before going to the nearest port
#define DLCO_MAP_DAY        100.0  // map units sailed per day (vanilla CompanionTravel uses 100)
#define DLCO_MAX_AWAY       6      // captains away at once (orders and second squadron together)
#define DLCO_SUPPLY_DAYS    30     // days of food and rum a supply run buys
#define DLCO_LETTER_FEE     10     // percent the harbour master keeps on money sent to a captain far away
#define DLCO_SHARE          10     // percent of trade profit the captain keeps as his share
#define DLCO_AUTO_MIN_DAYS  12     // autonomy: restock when food or rum would last fewer days
#define DLCO_AUTO_ASK_DAYS  7      // autonomy: days between requests for money
#define DLCO_DESERT_FINE    50     // deserters: percent added to the wages they are owed
#define DLCO_DESERT_SELL    30     // deserters: from this day on they may sell the ship (chance per week below)
#define DLCO_DESERT_PIRATE  60     // ... or turn pirate
#define DLCO_DESERT_GONE    90     // ... or vanish for good
#define DLCO_DESERT_WEEKLY  25     // percent per week of each fate once its day is reached
#define DLCO_PATROL_FIND    35     // privateering: chance per day to sight a ship
#define DLCO_PRIZE          25     // privateering: base chance to take the ship as a prize (attack rule)
#define DLCO_TREASURE_FIND  4      // treasure: base chance per day, plus Luck / 10
#define DLCO_TREASURE_SHARE 25     // treasure: captain's share, percent
#define DLCO_DIPLO_DAY      300    // diplomacy: gold spent per day
#define DLCO_DIPLO_PEACE    8      // diplomacy: successful days needed to end a war
#define DLCO_RAID_BASE      25     // harbour raid: base success chance
#define DLCO_REMIT_DAYS     30     // a captain earning money sends you your share this often
#define DLCO_REMIT_TRADE    70     // your share of what he earns, percent, by kind of work
#define DLCO_REMIT_PRIZE    60
#define DLCO_REMIT_FEES     70
#define DLCO_REMIT_TREASURE 75
#define DLCO_REMIT_OTHER    60
#define DLCO_RESERVE        1500   // he keeps at least this much in his purse for wages and supplies
#define DLCO_FOLLOW_DAYS    30     // life of one follow ship on the map; renewed while he follows

// ---- small helpers -------------------------------------------------------
// Hostile to you: at war with you or your flag, or you have a price on your head there
// (vanilla "ReputationHostile" and worse: the bounty hunters' score).
bool DL_CO_Hostile(int iNat)
{
	if (iNat < 0) return false;
	if (iNat >= MAX_NATIONS) return false;
	if (GetNationRelation2MainCharacter(iNat) == RELATION_ENEMY) return true;
	if (GetNationRelation(sti(pchar.nation), iNat) == RELATION_ENEMY) return true;
	if (ChangeCharacterNationReputation(pchar, iNat, 0) < 0) return true;
	return false;
}

string DL_CO_Here()
{
	return GetCurrentTown();
}

string DL_CO_Name(string sCol)
{
	return XI_ConvertString("Colony" + sCol);
}

// Text by language: RESOURCE\INI\texts\<language>\mods\dl_captainsorders\common.ini, #1# #2# ... take the values.
string DL_CO_T(string sKey, string sArg1)
{
	return StrReplaceAll(XI_ConvertString(sKey), "#1#", sArg1);
}

string DL_CO_T2(string sKey, string sArg1, string sArg2)
{
	return StrReplaceAll(StrReplaceAll(XI_ConvertString(sKey), "#1#", sArg1), "#2#", sArg2);
}

string DL_CO_T3(string sKey, string sArg1, string sArg2, string sArg3)
{
	return StrReplaceAll(StrReplaceAll(StrReplaceAll(XI_ConvertString(sKey), "#1#", sArg1), "#2#", sArg2), "#3#", sArg3);
}

string DL_CO_T4(string sKey, string sArg1, string sArg2, string sArg3, string sArg4)
{
	return StrReplaceAll(StrReplaceAll(StrReplaceAll(StrReplaceAll(XI_ConvertString(sKey), "#1#", sArg1), "#2#", sArg2), "#3#", sArg3), "#4#", sArg4);
}

string DL_CO_T5(string sKey, string sArg1, string sArg2, string sArg3, string sArg4, string sArg5)
{
	return StrReplaceAll(StrReplaceAll(StrReplaceAll(StrReplaceAll(StrReplaceAll(XI_ConvertString(sKey), "#1#", sArg1), "#2#", sArg2), "#3#", sArg3), "#4#", sArg4), "#5#", sArg5);
}

string DL_CO_T6(string sKey, string sArg1, string sArg2, string sArg3, string sArg4, string sArg5, string sArg6)
{
	return StrReplaceAll(StrReplaceAll(StrReplaceAll(StrReplaceAll(StrReplaceAll(StrReplaceAll(XI_ConvertString(sKey), "#1#", sArg1), "#2#", sArg2), "#3#", sArg3), "#4#", sArg4), "#5#", sArg5), "#6#", sArg6);
}

string DL_CO_T7(string sKey, string sArg1, string sArg2, string sArg3, string sArg4, string sArg5, string sArg6, string sArg7)
{
	return StrReplaceAll(StrReplaceAll(StrReplaceAll(StrReplaceAll(StrReplaceAll(StrReplaceAll(StrReplaceAll(XI_ConvertString(sKey), "#1#", sArg1), "#2#", sArg2), "#3#", sArg3), "#4#", sArg4), "#5#", sArg5), "#6#", sArg6), "#7#", sArg7);
}

string DL_CO_Who(ref chr)
{
	return DL_CO_T2("dl_co_001", "" + GetFullName(chr), "" + chr.Ship.Name);
}

int DL_CO_Days(string sFrom, string sTo)
{
	int iDays = GetMaxDaysFromColony2Colony(sTo, sFrom);
	if (iDays < 1) iDays = 7;
	return iDays;
}

int DL_CO_AwayCount()
{
	aref ar;
	if (!CheckAttribute(pchar, "DLCO.list")) return 0;
	makearef(ar, pchar.DLCO.list);
	return GetAttributesNum(ar);
}

int DL_CO_Rnd(int a, int b)
{
	return a + rand(b - a);
}

// World map island key holding <colony>_town, or "" when the colony has no town on the map.
string DL_CO_MapIsland(string sCol)
{
	aref isls, isl;
	makearef(isls, worldMap.islands);
	int n = GetAttributesNum(isls);
	for (int i = 0; i < n; i++)
	{
		isl = GetAttributeN(isls, i);
		if (CheckAttribute(isl, sCol + "_town.position.x")) return GetAttributeName(isl);
	}
	return "";
}

// Town position into pchar.DLCO.tx/tz.
bool DL_CO_TownPos(string sCol)
{
	aref ap;
	string sIsl = DL_CO_MapIsland(sCol);
	string sKey = sCol + "_town";
	if (sIsl == "") return false;
	makearef(ap, worldMap.islands.(sIsl));
	pchar.DLCO.tx = stf(ap.(sKey).position.x);
	pchar.DLCO.tz = stf(ap.(sKey).position.z);
	return true;
}

// His map position into pchar.DLCO.px/pz: 1 = his ship on the map, 2 = the colony he is at or left, 0 = unknown.
int DL_CO_Pos(ref chr)
{
	string sEnc = wdmFindEncounterByCharacterID(chr.id);
	string sCol;
	int iLead;
	if (chr.DLCO.state == "escort")
	{
		iLead = GetCharacterIndex(chr.DLCO.leader2);
		if (iLead >= 0)
		{
			if (CheckAttribute(&characters[iLead], "DLCO.state")) return DL_CO_Pos(&characters[iLead]);
		}
	}
	if (sEnc != "")
	{
		if (CheckAttribute(&worldMap, "encounters." + sEnc + ".x"))
		{
			pchar.DLCO.px = stf(worldMap.encounters.(sEnc).x);
			pchar.DLCO.pz = stf(worldMap.encounters.(sEnc).z);
			return 1;
		}
	}
	sCol = chr.DLCO.from;
	if (chr.DLCO.state == "wait") sCol = chr.DLCO.to;
	if (chr.DLCO.state == "fix") sCol = chr.DLCO.to;
	if (DL_CO_TownPos(sCol))
	{
		pchar.DLCO.px = pchar.DLCO.tx;
		pchar.DLCO.pz = pchar.DLCO.tz;
		return 2;
	}
	return 0;
}

bool DL_CO_ColonyOk(int n, string sHere)
{
	string sId = colonies[n].id;
	if (sId == "") return false;
	if (sId == sHere) return false;
	if (sId == "Panama") return false;
	if (sId == "FortOrange") return false;
	if (sId == "Tenotchitlan") return false;
	if (sId == "LostShipsCity") return false;
	if (colonies[n].nation == "none") return false;
	if (DL_CO_Hostile(sti(colonies[n].nation))) return false;
	if (DL_CO_MapIsland(sId) == "") return false;
	return true;
}

// Nearest friendly colony to pchar.DLCO.px/pz.
string DL_CO_Nearest()
{
	string sBest = "";
	float fBest = 1000000.0;
	float fd;
	float px = stf(pchar.DLCO.px);
	float pz = stf(pchar.DLCO.pz);
	for (int n = 0; n < MAX_COLONIES; n++)
	{
		if (!DL_CO_ColonyOk(n, "")) continue;
		if (!DL_CO_TownPos(colonies[n].id)) continue;
		fd = GetDistance2D(px, pz, stf(pchar.DLCO.tx), stf(pchar.DLCO.tz));
		if (fd < fBest)
		{
			fBest = fd;
			sBest = colonies[n].id;
		}
	}
	return sBest;
}

// Logbook + message + trace, and the last three events kept for his report.
void DL_CO_Log(ref chr, string sMsg)
{
	string sText = DL_CO_Who(chr) + ": " + sMsg;
	if (CheckAttribute(chr, "DLCO.ev.e1")) chr.DLCO.ev.e2 = chr.DLCO.ev.e1;
	if (CheckAttribute(chr, "DLCO.ev.e0")) chr.DLCO.ev.e1 = chr.DLCO.ev.e0;
	chr.DLCO.ev.e0 = "" + GetDataDay() + "/" + GetDataMonth() + ": " + sMsg;
	AddQuestRecord("DL_CaptainsOrders", "1");
	AddQuestUserData("DL_CaptainsOrders", "sText", sText);
	DL_CO_CapLog(chr);
	Log_Info(sText);
	trace("DL ORDERS: log " + chr.id + ": " + sMsg);
}

int DL_CO_DaysLeft(ref chr)
{
	int iLeft = sti(chr.DLCO.days) - GetNpcQuestPastDayParam(chr, "DLCO.t");
	if (iLeft < 0) iLeft = 0;
	return iLeft;
}

// ---- risk model ----------------------------------------------------------
// 5..95: ship class, hull, crew, guns and the captain's sea skills.
int DL_CO_Strength(ref chr)
{
	int iCls = GetCharacterShipClass(chr);
	int iOpt = GetOptCrewQuantity(chr);
	int iCrew = GetCrewQuantity(chr);
	int iCrewPct = 100;
	if (iOpt > 0) iCrewPct = iCrew * 100 / iOpt;
	if (iCrewPct > 100) iCrewPct = 100;
	int iGuns = GetCannonQuantity(chr);
	if (iGuns > 40) iGuns = 40;
	int iSk = GetSummonSkillFromNameSimple(chr, SKILL_SAILING) + GetSummonSkillFromNameSimple(chr, SKILL_ACCURACY);
	iSk = iSk + GetSummonSkillFromNameSimple(chr, SKILL_CANNONS) + GetSummonSkillFromNameSimple(chr, SKILL_DEFENCE);
	int iStr = (7 - iCls) * 6 + makeint(GetHullPercent(chr)) / 5 + iCrewPct / 10 + iGuns / 4 + iSk / 20;
	if (CheckAttribute(chr, "DLCO.escorts")) iStr = iStr + sti(chr.DLCO.escorts) * 8;
	if (iStr < 5) iStr = 5;
	if (iStr > 95) iStr = 95;
	return iStr;
}

// Danger points for his route (percent per day before the strength factor).
int DL_CO_Danger(ref chr)
{
	int iD = DLCO_RISK_BASE;
	int i, iCol, iNat;
	string sCol;
	for (i = 0; i < 2; i++)
	{
		sCol = chr.DLCO.from;
		if (i == 1) sCol = chr.DLCO.to;
		iCol = FindColony(sCol);
		if (iCol < 0) continue;
		if (colonies[iCol].nation == "none") continue;
		iNat = sti(colonies[iCol].nation);
		if (DL_CO_Hostile(iNat))
		{
			iD = iD + DLCO_RISK_HOSTILE;
			if (iNat == PIRATE) iD = iD + DLCO_RISK_PIRATE;
		}
	}
	for (i = 0; i < MAX_NATIONS; i++)
	{
		if (DL_CO_Hostile(i)) iD = iD + DLCO_RISK_WAR;
	}
	if (GetDataMonth() >= 8)
	{
		if (GetDataMonth() <= 10) iD = iD + DLCO_RISK_STORM;
	}
	if (chr.DLCO.state == "mission")
	{
		if (chr.DLCO.mis == "patrol") iD = iD + 2;
		if (chr.DLCO.mis == "rdv") iD = iD + 3;
	}
	return iD;
}

// A nation hostile to you for the attackers, pirates when you are at peace with everyone.
int DL_CO_FoeNation()
{
	int iCnt = 0;
	int i;
	for (i = 0; i < MAX_NATIONS; i++)
	{
		if (DL_CO_Hostile(i)) iCnt++;
	}
	if (iCnt == 0) return PIRATE;
	int iPick = rand(iCnt - 1);
	for (i = 0; i < MAX_NATIONS; i++)
	{
		if (!DL_CO_Hostile(i)) continue;
		if (iPick == 0) return i;
		iPick--;
	}
	return PIRATE;
}

string DL_CO_FoeText(int iNat)
{
	if (iNat == PIRATE) return DL_CO_T("dl_co_002", "");
	return DL_CO_T("dl_co_003", "" + XI_ConvertString(Nations[iNat].Name));
}

void DL_CO_HullHit(ref chr, int iPct)
{
	int iMax = GetCharacterShipHP(chr);
	int iHP = sti(chr.Ship.HP) - iMax * iPct / 100;
	if (iHP < 1) iHP = 1;
	chr.Ship.HP = iHP;
}

void DL_CO_SailHit(ref chr, int iPct)
{
	float fMax = GetCharacterShipSP(chr);
	float fSP = fMax;
	if (CheckAttribute(chr, "Ship.SP")) fSP = stf(chr.Ship.SP);
	fSP = fSP - fMax * iPct / 100.0;
	if (fSP < 1.0) fSP = 1.0;
	chr.Ship.SP = fSP;
}

int DL_CO_CrewHit(ref chr, int iPct)
{
	int iCrew = GetCrewQuantity(chr);
	int iLost = iCrew * iPct / 100;
	if (iLost < 1) iLost = 1;
	if (iLost >= iCrew) iLost = iCrew - 1;
	if (iLost < 0) iLost = 0;
	chr.Ship.Crew.Quantity = iCrew - iLost;
	return iLost;
}

// Robbers take part of his biggest cargo stack; returns a text or "" when the hold is empty.
string DL_CO_CargoHit(ref chr)
{
	int iBest = -1;
	int iQty = 0;
	int g, q;
	for (g = 0; g < GOODS_QUANTITY; g++)
	{
		q = GetCargoGoods(chr, g);
		if (q > iQty)
		{
			iQty = q;
			iBest = g;
		}
	}
	if (iBest < 0) return "";
	q = iQty * DL_CO_Rnd(20, 50) / 100;
	if (q < 1) q = 1;
	RemoveCharacterGoodsSelf(chr, iBest, q);
	return DL_CO_T2("dl_co_004", "" + q, "" + XI_ConvertString(Goods[iBest].Name));
}

// Ship and captain lost. bCaptured: ship taken, captain freed later in a friendly port.
void DL_CO_Lose(ref chr, bool bCaptured)
{
	string sId = chr.id;
	string sPort;
	Map_ReleaseQuestEncounter(sId);
	chr.Ship.Type = SHIP_NOTUSED;
	if (bCaptured)
	{
		DL_CO_Pos(chr);
		sPort = DL_CO_Nearest();
		if (sPort == "") sPort = chr.DLCO.from;
		DL_CO_Log(chr, DL_CO_T("dl_co_005", "" + DL_CO_Name(sPort)));
		chr.DLCO.state = "wait";
		chr.DLCO.to = sPort;
		chr.DLCO.noship = true;
		SaveCurrentNpcQuestDateParam(chr, "DLCO.t");
		return;
	}
	DL_CO_Log(chr, DL_CO_T("dl_co_006", ""));
	DeleteAttribute(pchar, "DLCO.list.c" + chr.index);
	DeleteAttribute(chr, "DLCO");
	DeleteAttribute(chr, "mapEnc");
	chr.LifeDay = 0;
	SaveCurrentNpcQuestDateParam(chr, "LifeTimeCreate");
	LAi_SetCurHP(chr, 0.0);
	DL_CO_CapMark(chr);
	DL_CO_CapClose(chr, DL_CO_T("dl_co_007", ""));
	trace("DL ORDERS: lost " + sId);
}

// Sends him to the nearest friendly port for repairs, then on to his old destination.
void DL_CO_Divert(ref chr)
{
	if (CheckAttribute(chr, "DLCO.final")) return;
	DL_CO_Pos(chr);
	string sPort = DL_CO_Nearest();
	if (sPort == "") return;
	chr.DLCO.final = chr.DLCO.to;
	DL_CO_Log(chr, DL_CO_T2("dl_co_008", "" + makeint(GetHullPercent(chr)), "" + DL_CO_Name(sPort)));
	DL_CO_Route(chr, sPort);
}

// One incident: iSev 0..99+, bWeather = storm instead of an attack.
void DL_CO_Incident(ref chr, int iSev, bool bWeather, int iFoe)
{
	int iLost, iH, iS, iLoss;
	bool bCap = false;
	string sTxt;
	int iStr = DL_CO_Strength(chr);
	if (bWeather)
	{
		if (iSev < 50)
		{
			iS = DL_CO_Rnd(5, 15);
			DL_CO_SailHit(chr, iS);
			DL_CO_Log(chr, DL_CO_T("dl_co_009", "" + iS));
		}
		if (iSev >= 50)
		{
			if (iSev < 85)
			{
				iH = DL_CO_Rnd(5, 12);
				iS = DL_CO_Rnd(10, 20);
				DL_CO_HullHit(chr, iH);
				DL_CO_SailHit(chr, iS);
				iLost = DL_CO_CrewHit(chr, DL_CO_Rnd(2, 6));
				DL_CO_Log(chr, DL_CO_T3("dl_co_010", "" + iH, "" + iS, "" + iLost));
			}
		}
		if (iSev >= 85)
		{
			iH = DL_CO_Rnd(15, 35);
			DL_CO_HullHit(chr, iH);
			DL_CO_SailHit(chr, DL_CO_Rnd(20, 40));
			iLost = DL_CO_CrewHit(chr, DL_CO_Rnd(5, 15));
			DL_CO_Log(chr, DL_CO_T2("dl_co_011", "" + iH, "" + iLost));
			if (GetHullPercent(chr) < 4.0)
			{
				DL_CO_Lose(chr, false);
				return;
			}
		}
	}
	else
	{
		if (iSev < 40)
		{
			iH = DL_CO_Rnd(3, 8);
			DL_CO_HullHit(chr, iH);
			DL_CO_Log(chr, DL_CO_T2("dl_co_012", "" + DL_CO_FoeText(iFoe), "" + iH));
		}
		if (iSev >= 40)
		{
			if (iSev < 65)
			{
				iH = DL_CO_Rnd(6, 15);
				DL_CO_HullHit(chr, iH);
				iLost = DL_CO_CrewHit(chr, DL_CO_Rnd(5, 12));
				DL_CO_Log(chr, DL_CO_T3("dl_co_013", "" + DL_CO_FoeText(iFoe), "" + iH, "" + iLost));
			}
		}
		if (iSev >= 65)
		{
			if (iSev < 80)
			{
				sTxt = DL_CO_CargoHit(chr);
				iH = DL_CO_Rnd(5, 12);
				DL_CO_HullHit(chr, iH);
				if (sTxt != "") DL_CO_Log(chr, DL_CO_T3("dl_co_014", "" + DL_CO_FoeText(iFoe), "" + sTxt, "" + iH));
				else DL_CO_Log(chr, DL_CO_T2("dl_co_015", "" + DL_CO_FoeText(iFoe), "" + iH));
			}
		}
		if (iSev >= 80)
		{
			if (iSev < 92)
			{
				iH = DL_CO_Rnd(12, 30);
				DL_CO_HullHit(chr, iH);
				DL_CO_SailHit(chr, DL_CO_Rnd(10, 25));
				iLost = DL_CO_CrewHit(chr, DL_CO_Rnd(10, 25));
				DL_CO_Log(chr, DL_CO_T3("dl_co_016", "" + DL_CO_FoeText(iFoe), "" + iH, "" + iLost));
			}
		}
		if (iSev >= 92)
		{
			iH = DL_CO_Rnd(25, 45);
			DL_CO_HullHit(chr, iH);
			iLost = DL_CO_CrewHit(chr, DL_CO_Rnd(20, 35));
			DL_CO_Log(chr, DL_CO_T3("dl_co_017", "" + DL_CO_FoeText(iFoe), "" + iH, "" + iLost));
			iLoss = DLCO_LOSS_PERMILLE * (150 - iStr) / 100 - GetSummonSkillFromNameSimple(chr, SKILL_FORTUNE) / 4;
			if (rand(999) < iLoss)
			{
				if (rand(1) == 0) bCap = true;
				DL_CO_Lose(chr, bCap);
				return;
			}
		}
	}
	if (GetHullPercent(chr) < DLCO_DIVERT_HULL) DL_CO_Divert(chr);
}

// Daily roll for a captain at sea.
void DL_CO_Risk(ref chr)
{
	int iStr = DL_CO_Strength(chr);
	int iDanger = DL_CO_Danger(chr);
	int iPerMille = iDanger * 10 * (150 - iStr) / 100;
	iPerMille = iPerMille * DLCO_RISK_SCALE / 100;
	if (chr.DLCO.state == "hold") iPerMille = iPerMille * DLCO_RISK_HOLD / 100;
	int iRoll = rand(999);
	trace("DL ORDERS: risk " + chr.id + " state " + chr.DLCO.state + " danger " + iDanger + " strength " + iStr + " chance " + iPerMille + "/1000 roll " + iRoll);
	if (iRoll >= iPerMille) return;
	int iStormPts = 2;
	if (GetDataMonth() >= 8)
	{
		if (GetDataMonth() <= 10) iStormPts = iStormPts + DLCO_RISK_STORM * 2;
	}
	bool bWeather = false;
	if (rand(iDanger + iStormPts) < iStormPts) bWeather = true;
	int iSev = rand(99) + (60 - iStr) / 3 - GetSummonSkillFromNameSimple(chr, SKILL_FORTUNE) / 10;
	int iFoe = DL_CO_FoeNation();
	if (!bWeather)
	{
		if (iSev >= 40)
		{
			if (DL_CO_StartFight(chr, iFoe)) return;
		}
	}
	DL_CO_Incident(chr, iSev, bWeather, iFoe);
}

// ---- voyages -------------------------------------------------------------
float DL_CO_Speed(aref at)
{
	if (!CheckAttribute(at, "characterID")) return 1.0;
	int iChr = GetCharacterIndex(at.characterID);
	if (iChr < 0) return 1.0;
	if (!CheckAttribute(&characters[iChr], "DLCO.kspeed")) return 1.0;
	return stf(characters[iChr].DLCO.kspeed);
}

// New voyage to a colony, from his map position when the map knows it.
void DL_CO_Route(ref chr, string sTo)
{
	if (chr.DLCO.state == "escort") DL_CO_LeaveEscort(chr);
	string sId = chr.id;
	string sFrom = chr.DLCO.from;
	if (chr.DLCO.state == "wait") sFrom = chr.DLCO.to;
	if (chr.DLCO.state == "fix") sFrom = chr.DLCO.to;
	int iWhere = DL_CO_Pos(chr);
	int iDays = DL_CO_Days(sFrom, sTo);
	bool bXZ = false;
	float fd;
	if (iWhere == 1)
	{
		if (DL_CO_TownPos(sTo))
		{
			fd = GetDistance2D(stf(pchar.DLCO.px), stf(pchar.DLCO.pz), stf(pchar.DLCO.tx), stf(pchar.DLCO.tz));
			iDays = makeint(fd / DLCO_MAP_DAY) + 1;
			bXZ = true;
		}
	}
	DeleteAttribute(chr, "DLCO.kspeed");
	chr.DLCO.state = "sail";
	chr.DLCO.from = sFrom;
	chr.DLCO.to = sTo;
	chr.DLCO.days = iDays;
	SaveCurrentNpcQuestDateParam(chr, "DLCO.t");
	DeleteAttribute(chr, "DLCO.path");
	if (iWhere > 0)
	{
		if (DL_CO_TownPos(sTo))
		{
			chr.DLCO.path.sx = pchar.DLCO.px;
			chr.DLCO.path.sz = pchar.DLCO.pz;
			chr.DLCO.path.ex = pchar.DLCO.tx;
			chr.DLCO.path.ez = pchar.DLCO.tz;
		}
	}
	if (bXZ) Map_CreateTraderXZ(stf(pchar.DLCO.px), stf(pchar.DLCO.pz), stf(pchar.DLCO.tx), stf(pchar.DLCO.tz), sId, iDays + 5);
	else Map_CreateTrader(sFrom, sTo, sId, iDays + 5);
	trace("DL ORDERS: route " + sId + " from " + sFrom + " to " + sTo + ", " + iDays + " days, from map position " + bXZ);
}

// Heave to where he is on the map (a near-still merchant) for DLCO_HOLD_DAYS.
bool DL_CO_Hold(ref chr)
{
	if (DL_CO_Pos(chr) != 1) return false;
	DL_CO_LeaveEscort(chr);
	float px = stf(pchar.DLCO.px);
	float pz = stf(pchar.DLCO.pz);
	chr.DLCO.kspeed = 0.001;
	chr.DLCO.state = "hold";
	chr.DLCO.days = DLCO_HOLD_DAYS;
	SaveCurrentNpcQuestDateParam(chr, "DLCO.t");
	Map_CreateTraderXZ(px, pz, px + 30.0, pz + 30.0, chr.id, DLCO_HOLD_DAYS);
	trace("DL ORDERS: hold " + chr.id + " at " + px + "," + pz);
	return true;
}

// Visible fight on the map when the player is close: his ship and an attacker as warring ships.
bool DL_CO_StartFight(ref chr, int iFoe)
{
	if (!IsEntity(&worldMap)) return false;
	if (chr.DLCO.state != "sail")
	{
		if (chr.DLCO.state != "follow") return false;
	}
	string sEnc = wdmFindEncounterByCharacterID(chr.id);
	if (sEnc == "") return false;
	if (!CheckAttribute(&worldMap, "encounters." + sEnc + ".x")) return false;
	float fx = stf(worldMap.encounters.(sEnc).x);
	float fz = stf(worldMap.encounters.(sEnc).z);
	if (GetDistance2D(fx, fz, stf(worldMap.playerShipX), stf(worldMap.playerShipZ)) > DLCO_NEAR) return false;
	int i1 = -1;
	int i2 = -1;
	if (!GenerateMapEncounter_Alone(chr.id, &i1))
	{
		ReleaseMapEncounters();
		return false;
	}
	if (!GenerateMapEncounter_War(worldMap.island, &i2, -1))
	{
		ReleaseMapEncounters();
		return false;
	}
	ref rFoe = GetMapEncounterRef(i2);
	rFoe.Nation = iFoe;
	rFoe.GroupName = "DLCOfoe" + chr.index;
	rFoe.Task = AITASK_ATTACK;
	rFoe.Task.Target = PLAYER_GROUP;
	rFoe.Type = "war";
	if (iFoe == PIRATE) rFoe.Type = "pirate";
	GenerateMapEncounter_SetMapShipModel(rFoe);
	string e1 = "";
	string e2 = "";
	if (!wdmCreateWarringShipsByIndex(i1, i2, &e1, &e2, DLCO_FIGHT_DAYS))
	{
		ReleaseMapEncounters();
		return false;
	}
	ReleaseMapEncounters();
	aref old;
	makearef(old, worldMap.encounters.(sEnc));
	wdmDropQuestEncounterOnMap(old);
	worldMap.deleteUpdate = "";
	worldMap.encounters.(e1).quest.event = "Map_TraderSucces";
	worldMap.encounters.(e1).quest.chrID = chr.id;
	pchar.worldmap.shipcounter = sti(pchar.worldmap.shipcounter) + 1;
	wdmApplyShipFX(e1);
	chr.DLCO.fx = fx;
	chr.DLCO.fz = fz;
	chr.DLCO.foe = iFoe;
	chr.DLCO.foegrp = "DLCOfoe" + chr.index + iFoe;
	chr.DLCO.state = "fight";
	SaveCurrentNpcQuestDateParam(chr, "DLCO.ft");
	DL_CO_Log(chr, DL_CO_T("dl_co_018", "" + DL_CO_FoeText(iFoe)));
	trace("DL ORDERS: fight " + chr.id + " vs nation " + iFoe + ", map ships " + e1 + "/" + e2);
	return true;
}

// The fight on the map is over (timeout, or you fought it at sea).
void DL_CO_FightEnd(ref chr)
{
	int iSev;
	if (CheckAttribute(chr, "DLCO.joined"))
	{
		DeleteAttribute(chr, "DLCO.joined");
		if (CheckAttribute(chr, "DLCO.deserter")) chr.DLCO.helped = true;
		DL_CO_Log(chr, DL_CO_T("dl_co_019", ""));
	}
	else
	{
		iSev = rand(99) + (60 - DL_CO_Strength(chr)) / 3 - GetSummonSkillFromNameSimple(chr, SKILL_FORTUNE) / 10 + 20;
		DL_CO_Incident(chr, iSev, false, sti(chr.DLCO.foe));
	}
	if (!CheckAttribute(chr, "DLCO.state")) return;
	if (chr.DLCO.state != "fight") return;
	if (CheckAttribute(chr, "DLCO.follow"))
	{
		DL_CO_StartFollowNow(chr);
		return;
	}
	chr.DLCO.state = "sail";
	if (DL_CO_TownPos(chr.DLCO.to))
	{
		chr.DLCO.days = makeint(GetDistance2D(stf(chr.DLCO.fx), stf(chr.DLCO.fz), stf(pchar.DLCO.tx), stf(pchar.DLCO.tz)) / DLCO_MAP_DAY) + 1;
		SaveCurrentNpcQuestDateParam(chr, "DLCO.t");
		Map_CreateTraderXZ(stf(chr.DLCO.fx), stf(chr.DLCO.fz), stf(pchar.DLCO.tx), stf(pchar.DLCO.tz), chr.id, sti(chr.DLCO.days) + 5);
	}
	trace("DL ORDERS: fight over for " + chr.id + ", back on course to " + chr.DLCO.to);
}

// Called from Map_TraderSucces_quest: arrival on the map, timeout off the map, failed creation, or fight over.
bool DL_CO_OnArrive(string sChar)
{
	int iChr = GetCharacterIndex(sChar);
	if (iChr < 0) return false;
	ref chr;
	chr = &characters[iChr];
	string sPort;
	if (!CheckAttribute(chr, "DLCO.state")) return false;
	if (chr.DLCO.state == "fight")
	{
		DL_CO_FightEnd(chr);
		return true;
	}
	if (chr.DLCO.state == "follow")
	{
		if (IsEntity(&worldMap)) DL_CO_StartFollowNow(chr);
		else
		{
			DL_CO_Pos(chr);
			sPort = DL_CO_Nearest();
			if (sPort != "") DL_CO_Route(chr, sPort);
		}
		return true;
	}
	if (chr.DLCO.state == "mission")
	{
		if (DL_CO_TownPos(chr.DLCO.to))
		{
			chr.DLCO.kspeed = 0.001;
			Map_CreateTraderXZ(stf(pchar.DLCO.tx) + 10.0, stf(pchar.DLCO.tz) + 10.0, stf(pchar.DLCO.tx) + 40.0, stf(pchar.DLCO.tz) + 40.0, chr.id, 365);
		}
		return true;
	}
	if (chr.DLCO.state == "escort") return true;
	if (chr.DLCO.state == "hold")
	{
		DL_CO_Pos(chr);
		sPort = DL_CO_Nearest();
		DL_CO_Log(chr, DL_CO_T2("dl_co_020", "" + chr.DLCO.days, "" + DL_CO_Name(sPort)));
		if (sPort != "") DL_CO_Route(chr, sPort);
		return true;
	}
	if (chr.DLCO.state != "sail") return true;
	int iPast = GetNpcQuestPastDayParam(chr, "DLCO.t");
	DeleteAttribute(chr, "DLCO.kspeed");
	SaveCurrentNpcQuestDateParam(chr, "DLCO.t");
	trace("DL ORDERS: arrive " + sChar + " at " + chr.DLCO.to + " after " + iPast + " of " + chr.DLCO.days + " days, world map open " + IsEntity(&worldMap));
	if (iPast < 1)
	{
		if (sti(chr.DLCO.days) > 1) trace("DL ORDERS: WARNING " + sChar + " arrived on day 0, the map ship was probably not created");
	}
	string sFinal;
	if (CheckAttribute(chr, "DLCO.supstop"))
	{
		DeleteAttribute(chr, "DLCO.supstop");
		chr.DLCO.state = "wait";
		DL_CO_AutoPort(chr, chr.DLCO.to);
		sFinal = chr.DLCO.final;
		DeleteAttribute(chr, "DLCO.final");
		if (sFinal != chr.DLCO.to)
		{
			DL_CO_Route(chr, sFinal);
			DL_CO_Log(chr, DL_CO_T("dl_co_021", "" + DL_CO_Name(sFinal)));
		}
		return true;
	}
	if (CheckAttribute(chr, "DLCO.final"))
	{
		chr.DLCO.state = "fix";
		DL_CO_Log(chr, DL_CO_T2("dl_co_022", "" + DL_CO_Name(chr.DLCO.to), "" + DLCO_REPAIR_DAYS));
		return true;
	}
	chr.DLCO.state = "wait";
	if (CheckAttribute(chr, "DLCO.deserter"))
	{
		chr.DLCO.dwait = DL_CO_Rnd(2, 6);
		DL_CO_Clue(chr, DL_CO_T("dl_co_023", "" + DL_CO_Name(chr.DLCO.to)), chr.DLCO.to);
		return true;
	}
	if (DL_CO_QCount(chr) > 0)
	{
		DL_CO_QRun(chr);
		return true;
	}
	DL_CO_Log(chr, DL_CO_T("dl_co_024", "" + DL_CO_Name(chr.DLCO.to)));
	return true;
}

// Repairs done: the yard bill is owed to him, then he sails on.
void DL_CO_RepairDone(ref chr)
{
	int iCost = (100 - makeint(GetHullPercent(chr))) * (8 - GetCharacterShipClass(chr)) * DLCO_REPAIR_COST;
	chr.Ship.HP = GetCharacterShipHP(chr);
	chr.Ship.SP = GetCharacterShipSP(chr);
	if (!CheckAttribute(chr, "DLCO.owed")) chr.DLCO.owed = 0;
	chr.DLCO.owed = sti(chr.DLCO.owed) + iCost;
	string sFinal = chr.DLCO.final;
	DeleteAttribute(chr, "DLCO.final");
	if (sFinal == chr.DLCO.to)
	{
		chr.DLCO.state = "wait";
		DL_CO_Log(chr, DL_CO_T2("dl_co_025", "" + DL_CO_Name(chr.DLCO.to), "" + iCost));
		return;
	}
	DL_CO_Log(chr, DL_CO_T3("dl_co_026", "" + DL_CO_Name(chr.DLCO.to), "" + iCost, "" + DL_CO_Name(sFinal)));
	DL_CO_Route(chr, sFinal);
}

// Daily (QuestActions): risks, calendar arrival off the map, repairs, fights off the map.
void DL_CO_DayUpdate()
{
	DL_CO_AutoSquadron();
	if (!CheckAttribute(pchar, "DLCO.list")) return;
	DL_CO_DayUpdate0();
	DL_CO_RefreshAll();
}

void DL_CO_DayUpdate0()
{
	aref ar;
	ref chr;
	string sId, sAttr;
	string sHere = DL_CO_Here();
	int iChr;
	makearef(ar, pchar.DLCO.list);
	int n = GetAttributesNum(ar);
	if (CheckAttribute(pchar, "DLCO.xfer")) DL_CO_XferEnd(""); // exchange screen left without the delay firing
	for (int i = n - 1; i >= 0; i--)
	{
		sAttr = GetAttributeName(GetAttributeN(ar, i));
		sId = GetAttributeValue(GetAttributeN(ar, i));
		iChr = GetCharacterIndex(sId);
		if (iChr < 0)
		{
			trace("DL ORDERS: " + sId + " is gone, dropped from the list");
			DeleteAttribute(ar, sAttr);
			continue;
		}
		chr = &characters[iChr];
		if (!CheckAttribute(chr, "DLCO.state"))
		{
			DeleteAttribute(ar, sAttr);
			continue;
		}
		if (IsCompanion(chr))
		{
			trace("DL ORDERS: " + sId + " is in your squadron again, dropped from the list");
			DL_CO_ClearAway(chr);
			DeleteAttribute(chr, "DLCO");
			DeleteAttribute(ar, sAttr);
			continue;
		}
		if (LAi_IsDead(chr))
		{
			trace("DL ORDERS: " + sId + " died, dropped from the list");
			DeleteAttribute(chr, "DLCO");
			DeleteAttribute(ar, sAttr);
			continue;
		}
		if (chr.DLCO.state == "withleader")
		{
			DL_CO_FollowerTick(chr);
			continue;
		}
		if (chr.DLCO.state == "escort")
		{
			DL_CO_Upkeep(chr);
			DL_CO_EscortTick(chr);
			continue;
		}
		if (chr.DLCO.state == "mission")
		{
			DL_CO_Upkeep(chr);
			if (!CheckAttribute(chr, "DLCO.state")) continue;
			DL_CO_Risk(chr);
			if (!CheckAttribute(chr, "DLCO.state")) continue;
			if (chr.DLCO.state == "mission") DL_CO_MisDay(chr);
			continue;
		}
		if (CheckAttribute(chr, "DLCO.deserter"))
		{
			if (DL_CO_DesertTick(chr, sHere)) continue;
			if (!CheckAttribute(chr, "DLCO.state")) continue;
		}
		DL_CO_Upkeep(chr);
		if (!CheckAttribute(chr, "DLCO.state")) continue;
		DL_CO_JobReport(chr);
		DL_CO_Remit(chr, false);
		DL_CO_AutoAway(chr);
		if (!CheckAttribute(chr, "DLCO.state")) continue;
		if (chr.DLCO.state == "wait")
		{
			if (DL_CO_QCount(chr) > 0)
			{
				DL_CO_QStart(chr);
				continue;
			}
		}
		if (chr.DLCO.state == "fix")
		{
			if (GetNpcQuestPastDayParam(chr, "DLCO.t") >= DLCO_REPAIR_DAYS) DL_CO_RepairDone(chr);
			continue;
		}
		DL_CO_LogiTick(chr, sHere);
		if (CheckAttribute(chr, "DLCO.follow"))
		{
			if (DL_CO_FollowTick(chr, sHere)) continue;
		}
		if (chr.DLCO.state == "follow")
		{
			DL_CO_Risk(chr);
			continue;
		}
		if (chr.DLCO.state == "fight")
		{
			if (!IsEntity(&worldMap))
			{
				if (GetNpcQuestPastDayParam(chr, "DLCO.ft") >= DLCO_FIGHT_DAYS)
				{
					Map_ReleaseQuestEncounter(sId);
					DL_CO_FightEnd(chr);
				}
			}
			continue;
		}
		if (chr.DLCO.state == "hold")
		{
			DL_CO_Risk(chr);
			continue;
		}
		if (chr.DLCO.state != "sail") continue;
		DL_CO_Risk(chr);
		if (!CheckAttribute(chr, "DLCO.state")) continue;
		if (chr.DLCO.state != "sail") continue;
		if (IsEntity(&worldMap)) continue;
		if (GetNpcQuestPastDayParam(chr, "DLCO.t") < sti(chr.DLCO.days)) continue;
		DL_CO_OnArrive(sId);
		Map_ReleaseQuestEncounter(sId);
	}
}

// ---- leaving and rejoining the squadron ---------------------------------
// While away he flies your flag, is friendly at sea, cannot be boarded and talks by boat.
void DL_CO_SetAway(ref chr)
{
	chr.DLCO.nat = chr.nation;
	chr.nation = pchar.nation;
	chr.DLCO.dfile = chr.Dialog.Filename;
	chr.DLCO.dnode = "hired";
	if (CheckAttribute(chr, "Dialog.CurrentNode")) chr.DLCO.dnode = chr.Dialog.CurrentNode;
	if (chr.Dialog.Filename != "Officer_Man.c")
	{
		if (chr.Dialog.Filename != "Officer_Girl.c")
		{
			if (chr.Dialog.Filename != "Officer_Mush.c")
			{
				chr.Dialog.Filename = "Officer_Man.c";
				if (chr.sex == "woman") chr.Dialog.Filename = "Officer_Girl.c";
			}
		}
	}
	chr.DeckDialogNode = "DL_CO_Deck";
	chr.AlwaysFriend = true;
	chr.DontCheckFlag = true;
	chr.Abordage.Enable = false;
}

void DL_CO_ClearAway(ref chr)
{
	if (CheckAttribute(chr, "DLCO.nat")) chr.nation = chr.DLCO.nat;
	if (CheckAttribute(chr, "DLCO.dfile"))
	{
		chr.Dialog.Filename = chr.DLCO.dfile;
		chr.Bak.Dialog.Filename = chr.DLCO.dfile; // the boat talk restores Bak when you leave his deck
	}
	if (CheckAttribute(chr, "DLCO.dnode"))
	{
		chr.Dialog.CurrentNode = chr.DLCO.dnode;
		chr.Bak.Dialog.CurrentNode = chr.DLCO.dnode;
	}
	DeleteAttribute(chr, "DeckDialogNode");
	DeleteAttribute(chr, "AlwaysFriend");
	DeleteAttribute(chr, "DontCheckFlag");
	DeleteAttribute(chr, "Abordage.Enable");
	DeleteAttribute(chr, "mapEnc");
}

void DL_CO_Send(ref chr, string sHere, string sTo)
{
	int cn = sti(chr.index);
	string sl = "c" + cn;
	RemoveCharacterCompanion(pchar, chr);
	DeleteAttribute(chr, "LifeDay"); // a phantom with LifeDay would be wiped by EmptyAllFantomCharacter, ship and all
	DeleteAttribute(chr, "DLCO");
	DL_CO_SetAway(chr);
	chr.DLCO.state = "wait";
	chr.DLCO.from = sHere;
	chr.DLCO.to = sHere;
	chr.mapEnc.type = "trade";
	chr.mapEnc.Name = DL_CO_T2("dl_co_027", "" + GetFullName(chr), "" + chr.Ship.Name);
	pchar.DLCO.list.(sl) = chr.id;
	DL_CO_Route(chr, sTo);
	trace("DL ORDERS: send " + chr.id + " (" + GetFullName(chr) + ", ship " + chr.Ship.Name + ") from " + sHere + " to " + sTo + ", " + chr.DLCO.days + " days, away now " + DL_CO_AwayCount() + ", map quest ships " + pchar.worldmap.shipcounter + ", strength " + DL_CO_Strength(chr) + ", danger " + DL_CO_Danger(chr));
	DL_CO_Log(chr, DL_CO_T3("dl_co_028", "" + DL_CO_Name(sHere), "" + DL_CO_Name(sTo), "" + chr.DLCO.days));
	DL_CO_SupplyWarn(chr);
}

// Warn when a captain leaves with too little food or rum for the trip, or no money for wages.
void DL_CO_SupplyWarn(ref chr)
{
	int iDays = 0;
	if (CheckAttribute(chr, "DLCO.days")) iDays = sti(chr.DLCO.days);
	int iFood = DL_CO_FoodDays(chr);
	if (iFood < iDays + 3)
	{
		DL_CO_Log(chr, DL_CO_T2("dl_co_029", "" + iFood, "" + iDays));
	}
	int iWages = GetSalaryForShip(chr) / 30 * (iDays + 3);
	if (DL_CO_Purse(chr) < iWages)
	{
		DL_CO_Log(chr, DL_CO_T("dl_co_030", "" + DL_CO_Purse(chr)));
	}
}

int DL_CO_Owed(ref chr)
{
	int iOwed = 0;
	if (CheckAttribute(chr, "DLCO.owed")) iOwed = sti(chr.DLCO.owed);
	if (CheckAttribute(chr, "DLCO.wages")) iOwed = iOwed + sti(chr.DLCO.wages);
	return iOwed;
}

int DL_CO_Purse(ref chr)
{
	if (!CheckAttribute(chr, "DLCOA.purse")) return 0;
	return sti(chr.DLCOA.purse);
}

// What you pay (positive) or get back (negative) when he rejoins: debts minus his purse.
int DL_CO_Settle(ref chr)
{
	if (DL_CO_AutoOn(chr)) return DL_CO_Owed(chr);
	return DL_CO_Owed(chr) - DL_CO_Purse(chr);
}

// "" when he can rejoin now, otherwise the reason.
string DL_CO_RejoinBlock(ref chr)
{
	if (CheckAttribute(chr, "DLCO.noship"))
	{
		if (GetPassengersQuantity(pchar) >= PASSENGERS_MAX) return DL_CO_T("dl_co_031", "");
		return "";
	}
	if (GetCompanionQuantity(pchar) >= COMPANION_MAX) return DL_CO_T("dl_co_032", "");
	if (sti(pchar.money) < DL_CO_Settle(chr)) return DL_CO_T("dl_co_033", "" + DL_CO_Settle(chr));
	return "";
}

// bAtSea: his ship is out there in the sea scene and joins your group.
bool DL_CO_Rejoin(ref chr, string sHow, bool bAtSea)
{
	string sId = chr.id;
	string sBlock = DL_CO_RejoinBlock(chr);
	int iOwed = DL_CO_Settle(chr);
	if (sBlock != "")
	{
		Log_Info(DL_CO_T2("dl_co_034", "" + DL_CO_Who(chr), "" + sBlock));
		trace("DL ORDERS: rejoin refused for " + sId + " (" + sHow + "): " + sBlock);
		return false;
	}
	AddMoneyToCharacter(pchar, 0 - iOwed);
	if (!DL_CO_AutoOn(chr)) chr.DLCOA.purse = 0;
	DL_CO_LeaveEscort(chr);
	bool bNoShip = CheckAttribute(chr, "DLCO.noship");
	DeleteAttribute(pchar, "DLCO.list.c" + chr.index);
	DL_CO_ClearAway(chr);
	DeleteAttribute(chr, "DLCO");
	Map_ReleaseQuestEncounter(sId);
	if (bNoShip)
	{
		AddPassenger(pchar, chr, false);
		Log_Info(DL_CO_T("dl_co_035", "" + GetFullName(chr)));
	}
	else
	{
		SetCompanionIndex(pchar, -1, sti(chr.index));
		if (bAtSea) Group_ChangeCharacter(PLAYER_GROUP, sId);
		Log_Info(DL_CO_T("dl_co_036", "" + DL_CO_Who(chr)));
	}
	DL_CO_CapMark(chr);
	DL_CO_CapClose(chr, DL_CO_T("dl_co_037", ""));
	if (iOwed > 0) Log_Info(DL_CO_T("dl_co_038", "" + iOwed));
	if (iOwed < 0) Log_Info(DL_CO_T("dl_co_039", "" + (0 - iOwed)));
	trace("DL ORDERS: rejoin " + sId + " (" + sHow + "), paid " + iOwed + ", companions now " + GetCompanionQuantity(pchar));
	return true;
}

// From WdmAddEncountersData: the player goes to sea next to one of our captains.
// He is loaded as a friendly ship of yours (not in the squadron); send a boat to talk.
void DL_CO_MeetAtSea(string sPath)
{
	aref ed;
	makearef(ed, worldMap.(sPath));
	if (!CheckAttribute(ed, "CharacterID")) return;
	int iChr = GetCharacterIndex(ed.CharacterID);
	if (iChr < 0) return;
	ref chr;
	chr = &characters[iChr];
	if (!CheckAttribute(chr, "DLCO.state")) return;
	if (CheckAttribute(chr, "DLCO.pirate"))
	{
		trace("DL ORDERS: met " + chr.id + ", the deserter turned pirate, at sea as an enemy");
		return;
	}
	chr.nation = pchar.nation;
	ed.Nation = pchar.nation;
	trace("DL ORDERS: met " + chr.id + " on the map while he was " + chr.DLCO.state + " to " + chr.DLCO.to + ", loaded at sea as a friendly ship");
	if (CheckAttribute(chr, "DLCO.pirate")) return;
	Log_Info(DL_CO_T("dl_co_040", "" + DL_CO_Who(chr)));
	if (CheckAttribute(chr, "DLCO.deserter")) DL_CO_DesertSurprise(chr);
	if (chr.DLCO.state == "fight")
	{
		chr.DLCO.joined = true;
		pchar.DLCO.seafight = chr.id;
		pchar.quest.DLCO_SeaFight.win_condition.l1 = "EnterToSea";
		pchar.quest.DLCO_SeaFight.function = "DL_CO_SeaFight";
	}
}

// Quest function: at sea, set his group on the attacker.
void DL_CO_SeaFight(string qName)
{
	if (!CheckAttribute(pchar, "DLCO.seafight")) return;
	int iChr = GetCharacterIndex(pchar.DLCO.seafight);
	DeleteAttribute(pchar, "DLCO.seafight");
	if (iChr < 0) return;
	ref chr;
	chr = &characters[iChr];
	if (!CheckAttribute(chr, "DLCO.foegrp")) return;
	Group_SetTaskAttack("Sea_" + chr.id, chr.DLCO.foegrp);
	Group_LockTask("Sea_" + chr.id);
	trace("DL ORDERS: sea fight, Sea_" + chr.id + " attacks " + chr.DLCO.foegrp);
}

// ---- reports and menus (Speak Aloud and boat talk) ----------------------
string DL_CO_StateText(ref chr)
{
	string s = chr.DLCO.state;
	if (CheckAttribute(chr, "DLCO.deserter")) return DL_CO_DesertState(chr);
	if (s == "withleader") return DL_CO_DesertState(chr);
	if (s == "sail")
	{
		if (CheckAttribute(chr, "DLCO.final")) return DL_CO_T2("dl_co_041", "" + DL_CO_Name(chr.DLCO.to), "" + DL_CO_DaysLeft(chr));
		return DL_CO_T2("dl_co_042", "" + DL_CO_Name(chr.DLCO.to), "" + DL_CO_DaysLeft(chr));
	}
	if (s == "wait")
	{
		if (CheckAttribute(chr, "DLCO.follow")) return DL_CO_T("dl_co_043", "" + DL_CO_Name(chr.DLCO.to));
		return DL_CO_T("dl_co_044", "" + DL_CO_Name(chr.DLCO.to));
	}
	if (s == "fix") return DL_CO_T("dl_co_045", "" + DL_CO_Name(chr.DLCO.to));
	if (s == "hold") return DL_CO_T("dl_co_046", "" + DL_CO_DaysLeft(chr));
	if (s == "fight") return DL_CO_T("dl_co_047", "" + DL_CO_FoeText(sti(chr.DLCO.foe)));
	if (s == "follow") return DL_CO_T("dl_co_048", "");
	if (s == "mission")
	{
		if (sti(chr.DLCO.days) == 0) return DL_CO_T2("dl_co_049", "" + DL_CO_MisName(chr.DLCO.mis), "" + DL_CO_Name(chr.DLCO.to));
		return DL_CO_T3("dl_co_050", "" + DL_CO_MisName(chr.DLCO.mis), "" + DL_CO_Name(chr.DLCO.to), "" + DL_CO_DaysLeft(chr));
	}
	if (s == "escort") return DL_CO_T("dl_co_051", "" + chr.DLCO.leadname);
	return s;
}

string DL_CO_Report(ref chr)
{
	string s = DL_CO_T("dl_co_052", "" + DL_CO_StateText(chr));
	if (CheckAttribute(chr, "DLCO.noship")) return s + " " + DL_CO_T("dl_co_053", "");
	s = s + " " + DL_CO_T4("dl_co_054", "" + makeint(GetHullPercent(chr)), "" + makeint(GetSailPercent(chr)), "" + GetCrewQuantity(chr), "" + GetOptCrewQuantity(chr));
	s = s + " " + DL_CO_T4("dl_co_055", "" + GetCargoGoods(chr, GOOD_FOOD), "" + GetCargoGoods(chr, GOOD_RUM), "" + GetCargoGoods(chr, GOOD_MEDICAMENT), "" + GetCharacterCrewMorale(chr));
	s = s + " " + DL_CO_T3("dl_co_056", "" + DL_CO_Purse(chr), "" + DL_CO_Earned(chr), "" + DL_CO_Remitted(chr));
	if (DL_CO_Owed(chr) > 0) s = s + " " + DL_CO_T("dl_co_057", "" + DL_CO_Owed(chr));
	if (CheckAttribute(chr, "DLCO.job")) s = s + " " + DL_CO_T("dl_co_058", "" + DL_CO_JobName(chr.DLCO.job));
	if (DL_CO_QCount(chr) > 0) s = s + " " + DL_CO_T("dl_co_059", "" + DL_CO_QText(chr));
	if (CheckAttribute(chr, "DLCO.ev.e0")) s = s + " " + DL_CO_T("dl_co_060", "" + chr.DLCO.ev.e0);
	if (CheckAttribute(chr, "DLCO.ev.e1")) s = s + " " + DL_CO_T("dl_co_061", "" + chr.DLCO.ev.e1);
	if (CheckAttribute(chr, "DLCO.ev.e2")) s = s + " " + DL_CO_T("dl_co_062", "" + chr.DLCO.ev.e2);
	return s;
}

string DL_CO_MainText()
{
	string s = DL_CO_T("dl_co_063", "");
	aref ar;
	ref chr;
	int i, n, iChr;
	if (DL_CO_Here() == "") s = s + " " + DL_CO_T("dl_co_064", "");
	if (CheckAttribute(pchar, "DLCO.list"))
	{
		makearef(ar, pchar.DLCO.list);
		n = GetAttributesNum(ar);
		for (i = 0; i < n; i++)
		{
			iChr = GetCharacterIndex(GetAttributeValue(GetAttributeN(ar, i)));
			if (iChr < 0) continue;
			chr = &characters[iChr];
			if (!CheckAttribute(chr, "DLCO.state")) continue;
			s = s + " " + DL_CO_Who(chr) + ": " + DL_CO_StateText(chr) + ".";
		}
	}
	if (DL_CO_AwayCount() == 0) s = s + " " + DL_CO_T("dl_co_065", "");
	return s + " " + DL_CO_T("dl_co_066", "");
}

void DL_CO_FillMain(aref lnk)
{
	string sHere = DL_CO_Here();
	DeleteAttribute(pchar, "DLCO.ui");
	pchar.DLCO.ui.apage = 0;
	lnk.l1 = DL_CO_T("dl_co_067", "");
	lnk.l1.go = "DL_Orders_Report";
	if (DL_CO_AwayCount() > 0)
	{
		lnk.l2 = DL_CO_T("dl_co_068", "");
		lnk.l2.go = "DL_Orders_Away";
	}
	if (sHere != "")
	{
		if (DL_CO_AwayCount() < DLCO_MAX_AWAY)
		{
			lnk.l3 = DL_CO_T("dl_co_069", "");
			lnk.l3.go = "DL_Orders_SendList";
			lnk.l4 = DL_CO_T("dl_co_070", "");
			lnk.l4.go = "DL_Orders_FollowList";
		}
	}
	if (GetCompanionQuantity(pchar) > 1)
	{
		lnk.l5 = DL_CO_T("dl_co_071", "");
		lnk.l5.go = "DL_Orders_AutoList";
	}
	lnk.l9 = DL_CO_T("dl_co_072", "");
	lnk.l9.go = "DL_Affairs";
}

// Captains away, four per page, on DL_Orders_P1..P4.
void DL_CO_FillAway(aref lnk)
{
	string sl;
	aref ar;
	ref chr;
	int i, n, iChr;
	int k = 0;
	int skip = sti(pchar.DLCO.ui.apage) * 4;
	int seen = 0;
	makearef(ar, pchar.DLCO.list);
	n = GetAttributesNum(ar);
	for (i = 0; i < n; i++)
	{
		iChr = GetCharacterIndex(GetAttributeValue(GetAttributeN(ar, i)));
		if (iChr < 0) continue;
		chr = &characters[iChr];
		if (!CheckAttribute(chr, "DLCO.state")) continue;
		seen++;
		if (seen <= skip) continue;
		if (k >= 4)
		{
			lnk.l5 = DL_CO_T("dl_co_073", "");
			lnk.l5.go = "DL_Orders_AMore";
			break;
		}
		k++;
		sl = "l" + k;
		lnk.(sl) = DL_CO_Who(chr) + ", " + DL_CO_StateText(chr) + ".";
		lnk.(sl).go = "DL_Orders_P" + k;
		pchar.DLCO.ui.(sl) = iChr;
		pchar.DLCO.ui.(sl).kind = "away";
	}
	lnk.l9 = DL_CO_T("dl_co_072", "");
	lnk.l9.go = "DL_Affairs";
}

// Companions who can leave the squadron, on DL_Orders_P1..P4. sKind: "send" or "follow".
void DL_CO_FillComp(aref lnk, string sKind)
{
	string sl;
	ref chr;
	int i, cn;
	int k = 0;
	for (i = 1; i < COMPANION_MAX; i++)
	{
		if (k >= 4) break;
		cn = GetCompanionIndex(pchar, i);
		if (cn < 0) continue;
		chr = &characters[cn];
		if (!GetRemovable(chr)) continue;
		k++;
		sl = "l" + k;
		lnk.(sl) = DL_CO_Who(chr) + ".";
		lnk.(sl).go = "DL_Orders_P" + k;
		pchar.DLCO.ui.(sl) = cn;
		pchar.DLCO.ui.(sl).kind = sKind;
	}
	if (k == 0)
	{
		lnk.l1 = DL_CO_T("dl_co_074", "");
		lnk.l1.go = "DL_Affairs";
	}
	lnk.l9 = DL_CO_T("dl_co_072", "");
	lnk.l9.go = "DL_Affairs";
}

ref DL_CO_UiChr()
{
	return &characters[sti(pchar.DLCO.ui.who)];
}

string DL_CO_DestText()
{
	if (!CheckAttribute(pchar, "DLCO.ui.who")) return DL_CO_T("dl_co_075", "");
	if (CheckAttribute(pchar, "DLCO.ui.wiz")) return DL_CO_WizText();
	return DL_CO_T("dl_co_076", "" + DL_CO_Who(DL_CO_UiChr()));
}

// Destinations four at a time on l1..l4 (nodes sPre+"D1".."D4"), l5 pages through the list.
void DL_CO_FillDest(aref lnk, string sPre, string sExit)
{
	string sHere = DL_CO_Here();
	string sl, sCol, sFrom;
	ref chr;
	int page = 0;
	if (CheckAttribute(pchar, "DLCO.ui.page")) page = sti(pchar.DLCO.ui.page);
	int skip = page * 4;
	int shown = 0;
	int total = 0;
	sFrom = sHere;
	if (pchar.DLCO.ui.kind == "away")
	{
		chr = DL_CO_UiChr();
		sFrom = chr.DLCO.to;
	}
	DeleteAttribute(pchar, "DLCO.ui.d");
	bool bAny = false;
	if (CheckAttribute(pchar, "DLCO.ui.anycol")) bAny = true;
	for (int n = 0; n < MAX_COLONIES; n++)
	{
		if (bAny)
		{
			if (!DL_CO_ColonyAny(n, sHere)) continue;
		}
		else
		{
			if (!DL_CO_ColonyOk(n, sHere)) continue;
		}
		total++;
		if (total <= skip) continue;
		if (shown >= 4) continue;
		shown++;
		sl = "l" + shown;
		sCol = colonies[n].id;
		lnk.(sl) = DL_CO_T4("dl_co_077", "" + DL_CO_Name(sCol), "" + DL_CO_NatTag(n), "" + DL_CO_Days(sFrom, sCol), "" + DL_CO_Name(sFrom));
		lnk.(sl).go = sPre + "D" + shown;
		pchar.DLCO.ui.d.(sl) = sCol;
	}
	if (total > skip + 4)
	{
		lnk.l5 = DL_CO_T("dl_co_078", "");
		lnk.l5.go = sPre + "More";
	}
	if (total <= skip + 4)
	{
		if (page > 0)
		{
			lnk.l5 = DL_CO_T("dl_co_079", "");
			lnk.l5.go = sPre + "First";
		}
	}
	if (CheckAttribute(pchar, "DLCO.ui.wiz"))
	{
		if (sHere != "")
		{
			lnk.l6 = DL_CO_T("dl_co_080", "" + DL_CO_Name(sHere));
			lnk.l6.go = sPre + "DHere";
		}
	}
	lnk.l9 = DL_CO_T("dl_co_072", "");
	lnk.l9.go = sExit;
}

// Orders for a captain already away. bAtSea: talking on his deck.
void DL_CO_FillOrders(aref lnk, string sPre, string sExit, bool bAtSea)
{
	ref chr = DL_CO_UiChr();
	string sHere = DL_CO_Here();
	string sBack;
	bool bCan = bAtSea;
	if (bAtSea)
	{
		lnk.l1 = DL_CO_T("dl_co_081", "");
		lnk.l1.go = sExit;
		DL_CO_Pos(chr);
		sBack = DL_CO_Nearest();
	}
	else
	{
		sBack = sHere;
	}
	pchar.DLCO.ui.back = sBack;
	if (CheckAttribute(chr, "DLCO.deserter"))
	{
		DL_CO_FillDesert(lnk, sPre, sExit, bAtSea);
		return;
	}
	if (!CheckAttribute(chr, "DLCO.noship"))
	{
		lnk.l2 = DL_CO_T("dl_co_082", "");
		lnk.l2.go = sPre + "Dest";
		if (sBack != "")
		{
			if (chr.DLCO.to != sBack)
			{
				lnk.l3 = DL_CO_T("dl_co_083", "" + DL_CO_Name(sBack));
				lnk.l3.go = sPre + "Back";
			}
		}
		if (bAtSea)
		{
			lnk.l4 = DL_CO_T("dl_co_084", "");
			lnk.l4.go = sPre + "Hold";
		}
		if (!CheckAttribute(chr, "DLCO.follow"))
		{
			lnk.l6 = DL_CO_T("dl_co_085", "");
			lnk.l6.go = sPre + "Follow";
		}
		lnk.l7 = DL_CO_T("dl_co_086", "" + DL_CO_QCount(chr));
		lnk.l7.go = sPre + "Mis";
	}
	if (chr.DLCO.state == "wait")
	{
		if (chr.DLCO.to == sHere) bCan = true;
	}
	if (bCan)
	{
		if (DL_CO_RejoinBlock(chr) == "")
		{
			lnk.l5 = DL_CO_T("dl_co_087", "");
			if (CheckAttribute(chr, "DLCO.noship")) lnk.l5 = DL_CO_T("dl_co_088", "");
			if (DL_CO_Settle(chr) > 0) lnk.l5 = DL_CO_T("dl_co_089", "" + DL_CO_Settle(chr));
			lnk.l5.go = sPre + "Rejoin";
		}
	}
	if (bCan)
	{
		if (DL_CO_XferOk(chr))
		{
			lnk.l8 = DL_CO_T("dl_co_402", "");
			lnk.l8.go = sPre + "Xfer";
		}
	}
	lnk.l9 = DL_CO_T("dl_co_090", "");
	lnk.l9.go = sExit;
}

string DL_CO_OrdersText(bool bAtSea)
{
	ref chr = DL_CO_UiChr();
	if (CheckAttribute(chr, "DLCO.deserter")) return DL_CO_DesertText(chr);
	if (chr.DLCO.state == "withleader") return DL_CO_DesertText(chr);
	string s = DL_CO_Report(chr);
	string sBlock = DL_CO_RejoinBlock(chr);
	if (bAtSea)
	{
		if (sBlock != "") s = s + " " + DL_CO_T("dl_co_091", "" + sBlock);
	}
	return s;
}

// Speak Aloud: chosen line k of the main list.
void DL_CO_Pick(int k)
{
	string sl = "l" + k;
	pchar.DLCO.ui.mode = "done";
	pchar.DLCO.ui.msg = DL_CO_T("dl_co_092", "");
	if (!CheckAttribute(pchar, "DLCO.ui." + sl + ".kind")) return;
	pchar.DLCO.ui.who = pchar.DLCO.ui.(sl);
	pchar.DLCO.ui.kind = pchar.DLCO.ui.(sl).kind;
	pchar.DLCO.ui.page = 0;
	if (pchar.DLCO.ui.kind == "send")
	{
		pchar.DLCO.ui.mode = "dest";
		pchar.DLCO.ui.msg = DL_CO_DestText();
		return;
	}
	if (pchar.DLCO.ui.kind == "follow")
	{
		DL_CO_SendFollow(DL_CO_UiChr(), DL_CO_Here());
		return;
	}
	if (pchar.DLCO.ui.kind == "auto")
	{
		pchar.DLCO.ui.mode = "auto";
		pchar.DLCO.ui.msg = DL_CO_AutoText(DL_CO_UiChr());
		return;
	}
	pchar.DLCO.ui.mode = "orders";
	pchar.DLCO.ui.msg = DL_CO_OrdersText(false);
}

void DL_CO_FillAfterPick(aref lnk)
{
	if (pchar.DLCO.ui.mode == "dest")
	{
		DL_CO_FillDest(lnk, "DL_Orders_", "DL_Affairs");
		return;
	}
	if (pchar.DLCO.ui.mode == "orders")
	{
		DL_CO_FillOrders(lnk, "DL_Orders_", "DL_Affairs", false);
		return;
	}
	if (pchar.DLCO.ui.mode == "auto")
	{
		DL_CO_FillAuto(lnk);
		return;
	}
	lnk.l1 = DL_CO_T("dl_co_093", "");
	lnk.l1.go = "DL_Affairs";
}

// Destination k chosen (send a companion, or re-route a captain who is away).
void DL_CO_DestChosen(int k)
{
	string sl = "l" + k;
	string sHere = DL_CO_Here();
	string sTo;
	int i, cn;
	bool bIn = false;
	ref chr;
	pchar.DLCO.ui.msg = DL_CO_T("dl_co_092", "");
	if (!CheckAttribute(pchar, "DLCO.ui.who")) return;
	if (!CheckAttribute(pchar, "DLCO.ui.d." + sl)) return;
	sTo = pchar.DLCO.ui.d.(sl);
	cn = sti(pchar.DLCO.ui.who);
	chr = &characters[cn];
	if (DL_CO_WizCol(sTo)) return;
	if (pchar.DLCO.ui.kind == "away")
	{
		if (!CheckAttribute(chr, "DLCO.state")) return;
		DL_CO_EndJob(chr);
		DeleteAttribute(chr, "DLCO.follow");
		DeleteAttribute(chr, "DLCO.final");
		DL_CO_Route(chr, sTo);
		DL_CO_Log(chr, DL_CO_T2("dl_co_094", "" + DL_CO_Name(sTo), "" + chr.DLCO.days));
		pchar.DLCO.ui.msg = DL_CO_T2("dl_co_095", "" + GetFullName(chr), "" + DL_CO_Name(sTo));
		return;
	}
	if (sHere == "") return;
	for (i = 1; i < COMPANION_MAX; i++)
	{
		if (GetCompanionIndex(pchar, i) == cn) bIn = true;
	}
	if (!bIn) return;
	if (GetCrewQuantity(chr) < 1)
	{
		pchar.DLCO.ui.msg = DL_CO_T("dl_co_096", "" + DL_CO_Who(chr));
		return;
	}
	if (GetHullPercent(chr) < 25.0)
	{
		pchar.DLCO.ui.msg = DL_CO_T("dl_co_097", "" + chr.Ship.Name);
		return;
	}
	DL_CO_Send(chr, sHere, sTo);
	pchar.DLCO.ui.msg = DL_CO_T3("dl_co_098", "" + GetFullName(chr), "" + DL_CO_Name(sTo), "" + chr.DLCO.days);
}

void DL_CO_OrderBack()
{
	DL_CO_EndJob(DL_CO_UiChr());
	ref chr = DL_CO_UiChr();
	string sBack = pchar.DLCO.ui.back;
	pchar.DLCO.ui.msg = DL_CO_T("dl_co_092", "");
	if (sBack == "") return;
	if (!CheckAttribute(chr, "DLCO.state")) return;
	DeleteAttribute(chr, "DLCO.follow");
	DeleteAttribute(chr, "DLCO.final");
	DL_CO_Route(chr, sBack);
	DL_CO_Log(chr, DL_CO_T2("dl_co_099", "" + DL_CO_Name(sBack), "" + chr.DLCO.days));
	pchar.DLCO.ui.msg = DL_CO_T2("dl_co_100", "" + GetFullName(chr), "" + DL_CO_Name(sBack));
}

void DL_CO_OrderHold()
{
	DL_CO_EndJob(DL_CO_UiChr());
	ref chr = DL_CO_UiChr();
	pchar.DLCO.ui.msg = DL_CO_T("dl_co_101", "");
	if (!DL_CO_Hold(chr)) return;
	DeleteAttribute(chr, "DLCO.follow");
	DeleteAttribute(chr, "DLCO.final");
	DL_CO_Log(chr, DL_CO_T("dl_co_102", "" + DLCO_HOLD_DAYS));
	pchar.DLCO.ui.msg = DL_CO_T("dl_co_103", "" + GetFullName(chr));
}

void DL_CO_OrderRejoin(bool bAtSea)
{
	ref chr = DL_CO_UiChr();
	string sName = GetFullName(chr);
	pchar.DLCO.ui.msg = DL_CO_T("dl_co_091", "" + DL_CO_RejoinBlock(chr));
	if (DL_CO_Rejoin(chr, "by order", bAtSea)) pchar.DLCO.ui.msg = DL_CO_T("dl_co_104", "" + sName);
}

// Boat talk on his deck: report and the same orders as Speak Aloud.
string DL_CO_DeckStart(ref chr)
{
	DeleteAttribute(pchar, "DLCO.ui");
	pchar.DLCO.ui.who = chr.index;
	pchar.DLCO.ui.kind = "away";
	pchar.DLCO.ui.page = 0;
	trace("DL ORDERS: boat talk with " + chr.id + ", state " + chr.DLCO.state);
	if (CheckAttribute(chr, "DLCO.deserter")) return DL_CO_DesertText(chr);
	DL_CO_Remit(chr, true);
	return DL_CO_T("dl_co_105", "" + DL_CO_OrdersText(true));
}

// ---- second squadron (stage 2) -------------------------------------------
// Follows you on the map as a friendly follow ship; when you dock he sails to that port.
void DL_CO_StartFollowNow(ref chr)
{
	chr.DLCO.follow = true;
	chr.DLCO.state = "follow";
	chr.DLCO.days = DLCO_FOLLOW_DAYS;
	SaveCurrentNpcQuestDateParam(chr, "DLCO.t");
	DeleteAttribute(chr, "DLCO.kspeed");
	Map_CreateWarrior("", chr.id, DLCO_FOLLOW_DAYS);
	trace("DL ORDERS: follow " + chr.id + " (map open " + IsEntity(&worldMap) + ")");
}

void DL_CO_SendFollow(ref chr, string sHere)
{
	int cn = sti(chr.index);
	string sl = "c" + cn;
	pchar.DLCO.ui.mode = "done";
	pchar.DLCO.ui.msg = DL_CO_T("dl_co_092", "");
	if (sHere == "") return;
	if (GetCrewQuantity(chr) < 1)
	{
		pchar.DLCO.ui.msg = DL_CO_T("dl_co_096", "" + DL_CO_Who(chr));
		return;
	}
	RemoveCharacterCompanion(pchar, chr);
	DeleteAttribute(chr, "LifeDay");
	DeleteAttribute(chr, "DLCO");
	DL_CO_SetAway(chr);
	chr.DLCO.state = "wait";
	chr.DLCO.follow = true;
	chr.DLCO.from = sHere;
	chr.DLCO.to = sHere;
	chr.DLCO.days = 0;
	SaveCurrentNpcQuestDateParam(chr, "DLCO.t");
	chr.mapEnc.type = "trade";
	chr.mapEnc.Name = DL_CO_T2("dl_co_027", "" + GetFullName(chr), "" + chr.Ship.Name);
	pchar.DLCO.list.(sl) = chr.id;
	DL_CO_Log(chr, DL_CO_T("dl_co_106", "" + DL_CO_Name(sHere)));
	trace("DL ORDERS: second squadron " + chr.id + " at " + sHere + ", away now " + DL_CO_AwayCount());
	pchar.DLCO.ui.msg = DL_CO_T("dl_co_107", "" + GetFullName(chr));
}

// Daily for second squadron captains. true = handled, skip the rest of the day update.
bool DL_CO_FollowTick(ref chr, string sHere)
{
	string s = chr.DLCO.state;
	if (s == "follow")
	{
		if (sHere == "") return false;
		DL_CO_Route(chr, sHere);
		chr.DLCO.follow = true;
		DL_CO_Log(chr, DL_CO_T2("dl_co_108", "" + DL_CO_Name(sHere), "" + chr.DLCO.days));
		return true;
	}
	if (s == "wait")
	{
		if (sHere != "")
		{
			if (chr.DLCO.to != sHere)
			{
				DL_CO_Route(chr, sHere);
				chr.DLCO.follow = true;
				DL_CO_Log(chr, DL_CO_T2("dl_co_109", "" + DL_CO_Name(sHere), "" + chr.DLCO.days));
			}
			return true;
		}
		if (!IsEntity(&worldMap)) return true;
		if (!DL_CO_TownPos(chr.DLCO.to)) return true;
		if (GetDistance2D(stf(pchar.DLCO.tx), stf(pchar.DLCO.tz), stf(worldMap.playerShipX), stf(worldMap.playerShipZ)) > DLCO_NEAR * 2.0) return true;
		DL_CO_StartFollowNow(chr);
		return true;
	}
	return false;
}

// From wdmEvent_ShipEncounter: a follow ship of ours caught up with you, no encounter screen.
bool DL_CO_SkipEncounter(int iIdx)
{
	if (!wdmSetCurrentShipData(iIdx)) return false;
	string sEnc = worldMap.encounter.id;
	if (sEnc == "") return false;
	if (!CheckAttribute(&worldMap, "encounters." + sEnc + ".quest.chrID")) return false;
	int iChr = GetCharacterIndex(worldMap.encounters.(sEnc).quest.chrID);
	if (iChr < 0) return false;
	if (!CheckAttribute(&characters[iChr], "DLCO.state")) return false;
	pchar.SkipEshipIndex = iIdx;
	return true;
}

void DL_CO_OrderFollow(bool bAtSea)
{
	DL_CO_EndJob(DL_CO_UiChr());
	ref chr = DL_CO_UiChr();
	string sHere = DL_CO_Here();
	pchar.DLCO.ui.msg = DL_CO_T("dl_co_092", "");
	if (!CheckAttribute(chr, "DLCO.state")) return;
	DeleteAttribute(chr, "DLCO.final");
	chr.DLCO.follow = true;
	if (bAtSea)
	{
		DL_CO_StartFollowNow(chr);
	}
	else
	{
		if (chr.DLCO.state == "wait")
		{
			if (chr.DLCO.to != sHere) DL_CO_Route(chr, sHere);
		}
		else
		{
			DL_CO_Route(chr, sHere);
		}
		chr.DLCO.follow = true;
	}
	DL_CO_Log(chr, DL_CO_T("dl_co_110", ""));
	pchar.DLCO.ui.msg = DL_CO_T("dl_co_111", "" + GetFullName(chr));
}

// ---- errands: trade and supply runs, money (stage 3) ------------------------
// Queue of steps chr.DLCO.q.s<head..tail-1>: col, act (tbuy, tsell, buy, supself, supsq, wait), good, dst.
int DL_CO_QCount(ref chr)
{
	if (!CheckAttribute(chr, "DLCO.q.tail")) return 0;
	return sti(chr.DLCO.q.tail) - sti(chr.DLCO.q.head);
}

void DL_CO_QAdd(ref chr, string sCol, string sAct, int iGood, string sDst)
{
	if (!CheckAttribute(chr, "DLCO.q.tail"))
	{
		chr.DLCO.q.head = 0;
		chr.DLCO.q.tail = 0;
	}
	string s = "s" + chr.DLCO.q.tail;
	chr.DLCO.q.(s).col = sCol;
	chr.DLCO.q.(s).act = sAct;
	chr.DLCO.q.(s).good = iGood;
	chr.DLCO.q.(s).dst = sDst;
	chr.DLCO.q.tail = sti(chr.DLCO.q.tail) + 1;
	trace("DL ORDERS: queue " + chr.id + " + " + sAct + " at " + sCol + " (good " + iGood + ", dst " + sDst + "), " + DL_CO_QCount(chr) + " queued");
}

string DL_CO_ActText(string sAct, int iGood, string sDst)
{
	if (sAct == "tbuy") return DL_CO_T("dl_co_112", "" + DL_CO_Name(sDst));
	if (sAct == "tsell") return DL_CO_T("dl_co_113", "");
	if (sAct == "buy") return DL_CO_T("dl_co_114", "" + XI_ConvertString(Goods[iGood].Name));
	if (sAct == "supself") return DL_CO_T("dl_co_115", "");
	if (sAct == "supsq") return DL_CO_T("dl_co_116", "");
	if (sAct == "wait") return DL_CO_T("dl_co_117", "");
	if (sAct == "mis")
	{
		if (iGood == 0) return DL_CO_T("dl_co_118", "" + DL_CO_MisName(sDst));
		return DL_CO_T2("dl_co_119", "" + DL_CO_MisName(sDst), "" + iGood);
	}
	if (sAct == "visit") return DL_CO_T("dl_co_120", "");
	if (sAct == "sellall") return DL_CO_T("dl_co_121", "");
	return sAct;
}

string DL_CO_QText(ref chr)
{
	string s = "";
	string q;
	for (int i = sti(chr.DLCO.q.head); i < sti(chr.DLCO.q.tail); i++)
	{
		q = "s" + i;
		if (s != "") s = s + DL_CO_T("dl_co_122", "") + " ";
		s = s + DL_CO_Name(chr.DLCO.q.(q).col) + ": " + DL_CO_ActText(chr.DLCO.q.(q).act, sti(chr.DLCO.q.(q).good), chr.DLCO.q.(q).dst);
	}
	return s;
}

void DL_CO_QClear(ref chr)
{
	DeleteAttribute(chr, "DLCO.q");
}

// Ends his job (and a job's mission in progress) before new orders.
void DL_CO_EndJob(ref chr)
{
	if (!CheckAttribute(chr, "DLCO.state")) return;
	if (CheckAttribute(chr, "DLCO.job")) DL_CO_JobReportNow(chr);
	DeleteAttribute(chr, "DLCO.job");
	DeleteAttribute(chr, "DLCO.mis");
	DeleteAttribute(chr, "DLCO.q");
	if (chr.DLCO.state == "mission") chr.DLCO.state = "wait";
}

// Starts the head step if he is idle.
void DL_CO_QStart(ref chr)
{
	if (DL_CO_QCount(chr) < 1) return;
	string s = "s" + chr.DLCO.q.head;
	string sCol = chr.DLCO.q.(s).col;
	string st = chr.DLCO.state;
	if (st == "wait")
	{
		if (chr.DLCO.to == sCol)
		{
			DL_CO_QRun(chr);
			return;
		}
	}
	if (st == "sail") return;
	if (st == "fix") return;
	if (st == "fight") return;
	DeleteAttribute(chr, "DLCO.final");
	DL_CO_Route(chr, sCol);
	DL_CO_Log(chr, DL_CO_T2("dl_co_123", "" + DL_CO_Name(sCol), "" + DL_CO_ActText(chr.DLCO.q.(s).act, sti(chr.DLCO.q.(s).good), chr.DLCO.q.(s).dst)));
}

// In port at chr.DLCO.to: run every step there, then sail for the next one.
void DL_CO_QRun(ref chr)
{
	string s, sAct, sCol;
	int iGuard = 0;
	while (DL_CO_QCount(chr) > 0)
	{
		iGuard++;
		if (iGuard > 20) break;
		s = "s" + chr.DLCO.q.head;
		sCol = chr.DLCO.q.(s).col;
		if (sCol != chr.DLCO.to)
		{
			DL_CO_Route(chr, sCol);
			DL_CO_Log(chr, DL_CO_T3("dl_co_124", "" + DL_CO_Name(sCol), "" + DL_CO_ActText(chr.DLCO.q.(s).act, sti(chr.DLCO.q.(s).good), chr.DLCO.q.(s).dst), "" + chr.DLCO.days));
			return;
		}
		sAct = chr.DLCO.q.(s).act;
		chr.DLCO.state = "wait";
		DL_CO_Do(chr, sAct, sti(chr.DLCO.q.(s).good), chr.DLCO.q.(s).dst);
		DeleteAttribute(chr, "DLCO.q." + s);
		chr.DLCO.q.head = sti(chr.DLCO.q.head) + 1;
		if (chr.DLCO.state == "mission") break;
		if (sAct == "wait")
		{
			DL_CO_Log(chr, DL_CO_T("dl_co_125", "" + DL_CO_Name(chr.DLCO.to)));
			break;
		}
	}
	if (DL_CO_QCount(chr) < 1)
	{
		DL_CO_QClear(chr);
		if (CheckAttribute(chr, "DLCO.job"))
		{
			if (chr.DLCO.job == "route")
			{
				if (chr.DLCO.ra != chr.DLCO.rb)
				{
					DL_CO_RouteSteps(chr);
					chr.DLCO.state = "wait";
					DL_CO_QRun(chr);
					return;
				}
			}
		}
	}
	if (chr.DLCO.state != "mission") chr.DLCO.state = "wait";
}

ref DL_CO_StoreAt(string sCol)
{
	int iSt = FindStore(sCol);
	if (iSt < 0) iSt = 0;
	return &Stores[iSt];
}

// Buys up to iQty of a good (0 = as much as fits and he can pay). Returns what he bought.
int DL_CO_Buy(ref chr, string sCol, int iGood, int iQty)
{
	if (FindStore(sCol) < 0) return 0;
	ref st = DL_CO_StoreAt(sCol);
	if (!GetStoreGoodsUsed(st, iGood)) return 0;
	int iPrice = GetStoreGoodsPrice(st, iGood, PRICE_TYPE_BUY, chr, 1);
	int iUnits = sti(Goods[iGood].Units);
	if (iPrice < 1) return 0;
	int iFit = GetGoodQuantityByWeight(iGood, GetCargoFreeSpace(chr));
	int iAfford = DL_CO_Purse(chr) * iUnits / iPrice;
	int n = GetStoreGoodsQuantity(st, iGood);
	if (iQty > 0)
	{
		if (n > iQty) n = iQty;
	}
	if (n > iFit) n = iFit;
	if (n > iAfford) n = iAfford;
	if (n < 1) return 0;
	int iCost = iPrice * n / iUnits;
	AddCharacterGoods(chr, iGood, n);
	RemoveStoreGoods(st, iGood, n);
	st.money = sti(st.money) + iCost;
	chr.DLCOA.purse = DL_CO_Purse(chr) - iCost;
	string sCb = "cb" + iGood;
	if (!CheckAttribute(chr, "DLCO.cb." + sCb)) chr.DLCO.cb.(sCb) = 0;
	chr.DLCO.cb.(sCb) = sti(chr.DLCO.cb.(sCb)) + iCost;
	pchar.DLCO.lastcost = iCost;
	return n;
}

// Sells all of a good; returns the money made.
int DL_CO_Sell(ref chr, string sCol, int iGood)
{
	if (FindStore(sCol) < 0) return 0;
	ref st = DL_CO_StoreAt(sCol);
	int n = GetCargoGoods(chr, iGood);
	if (n < 1) return 0;
	int iPrice = GetStoreGoodsPrice(st, iGood, PRICE_TYPE_SELL, chr, 1);
	int iUnits = sti(Goods[iGood].Units);
	int iGain = iPrice * n / iUnits;
	if (iGain > sti(st.money))
	{
		n = sti(st.money) * iUnits / iPrice;
		iGain = iPrice * n / iUnits;
	}
	if (n < 1) return 0;
	RemoveCharacterGoodsSelf(chr, iGood, n);
	AddStoreGoods(st, iGood, n);
	st.money = sti(st.money) - iGain;
	chr.DLCOA.purse = DL_CO_Purse(chr) + iGain;
	return iGain;
}

// Best cargo to carry from sCol to sDst with his purse and hold: -1 when nothing pays.
int DL_CO_BestCargo(ref chr, string sCol, string sDst)
{
	if (FindStore(sCol) < 0) return -1;
	if (FindStore(sDst) < 0) return -1;
	ref a = DL_CO_StoreAt(sCol);
	ref b = DL_CO_StoreAt(sDst);
	int iBest = -1;
	int iBestGain = 0;
	int g, pa, pb, n, iUnits, iGain;
	for (g = 0; g < GOOD_CANNON_3; g++)
	{
		if (g == GOOD_SLAVES) continue;
		if (!GetStoreGoodsUsed(a, g)) continue;
		if (!GetStoreGoodsUsed(b, g)) continue;
		pa = GetStoreGoodsPrice(a, g, PRICE_TYPE_BUY, chr, 1);
		pb = GetStoreGoodsPrice(b, g, PRICE_TYPE_SELL, chr, 1);
		if (pa < 1) continue;
		if (pb <= pa) continue;
		iUnits = sti(Goods[g].Units);
		n = GetGoodQuantityByWeight(g, GetCargoFreeSpace(chr));
		if (n > GetStoreGoodsQuantity(a, g)) n = GetStoreGoodsQuantity(a, g);
		if (n > DL_CO_Purse(chr) * iUnits / pa) n = DL_CO_Purse(chr) * iUnits / pa;
		iGain = (pb - pa) * n / iUnits;
		if (iGain > iBestGain)
		{
			iBestGain = iGain;
			iBest = g;
		}
	}
	return iBest;
}

void DL_CO_Supply(ref chr, string sCol, bool bSquad)
{
	DL_CO_SupplyDays(chr, sCol, bSquad, DLCO_SUPPLY_DAYS);
}

void DL_CO_SupplyDays(ref chr, string sCol, bool bSquad, int iDays)
{
	int iCrew = GetCrewQuantity(chr);
	int i, cn;
	if (bSquad)
	{
		iCrew = 0;
		for (i = 0; i < COMPANION_MAX; i++)
		{
			cn = GetCompanionIndex(pchar, i);
			if (cn >= 0) iCrew = iCrew + GetCrewQuantity(&characters[cn]);
		}
	}
	int iFood = iCrew * iDays / 10 - GetCargoGoods(chr, GOOD_FOOD);
	int iRum = iCrew * iDays / 20 - GetCargoGoods(chr, GOOD_RUM);
	int iMeds = iCrew / 5 - GetCargoGoods(chr, GOOD_MEDICAMENT);
	int a = 0;
	int b = 0;
	int c = 0;
	int iSpent = DL_CO_Purse(chr);
	if (iFood > 0) a = DL_CO_Buy(chr, sCol, GOOD_FOOD, iFood);
	if (iRum > 0) b = DL_CO_Buy(chr, sCol, GOOD_RUM, iRum);
	if (iMeds > 0) c = DL_CO_Buy(chr, sCol, GOOD_MEDICAMENT, iMeds);
	iSpent = iSpent - DL_CO_Purse(chr);
	string sFor = DL_CO_T("dl_co_126", "");
	if (bSquad) sFor = DL_CO_T("dl_co_127", "");
	DL_CO_Log(chr, DL_CO_T7("dl_co_128", "" + sFor, "" + DL_CO_Name(sCol), "" + a, "" + b, "" + c, "" + iSpent, "" + DL_CO_Purse(chr)));
	if (a + b + c == 0) DL_CO_Log(chr, DL_CO_T("dl_co_129", "" + DL_CO_Name(sCol)));
}

void DL_CO_Do(ref chr, string sAct, int iGood, string sDst)
{
	string sCol = chr.DLCO.to;
	int n, iGain, iCost, iProfit, iShare;
	string sCb;
	trace("DL ORDERS: do " + chr.id + " " + sAct + " at " + sCol + ", purse " + DL_CO_Purse(chr));
	if (sAct == "tbuy")
	{
		n = DL_CO_BestCargo(chr, sCol, sDst);
		if (n < 0)
		{
			DL_CO_Log(chr, DL_CO_T3("dl_co_130", "" + DL_CO_Name(sCol), "" + DL_CO_Name(sDst), "" + DL_CO_Purse(chr)));
			return;
		}
		chr.DLCO.tgood = n;
		iGain = DL_CO_Buy(chr, sCol, n, 0);
		DL_CO_Log(chr, DL_CO_T5("dl_co_131", "" + iGain, "" + XI_ConvertString(Goods[n].Name), "" + DL_CO_Name(sCol), "" + pchar.DLCO.lastcost, "" + DL_CO_Name(sDst)));
		return;
	}
	if (sAct == "tsell")
	{
		if (!CheckAttribute(chr, "DLCO.tgood")) return;
		n = sti(chr.DLCO.tgood);
		sCb = "cb" + n;
		iCost = 0;
		if (CheckAttribute(chr, "DLCO.cb." + sCb)) iCost = sti(chr.DLCO.cb.(sCb));
		iGain = DL_CO_Sell(chr, sCol, n);
		iProfit = iGain - iCost;
		iShare = 0;
		if (iProfit > 0) iShare = iProfit * DLCO_SHARE / 100;
		chr.DLCOA.purse = DL_CO_Purse(chr) - iShare;
		DeleteAttribute(chr, "DLCO.cb." + sCb);
		DeleteAttribute(chr, "DLCO.tgood");
		if (CheckAttribute(chr, "DLCO.jobgain")) chr.DLCO.jobgain = sti(chr.DLCO.jobgain) + iProfit - iShare;
		if (iProfit > iShare) DL_CO_Earn(chr, iProfit - iShare, "trade");
		DL_CO_Log(chr, DL_CO_T6("dl_co_132", "" + XI_ConvertString(Goods[n].Name), "" + DL_CO_Name(sCol), "" + iGain, "" + iProfit, "" + iShare, "" + DL_CO_Purse(chr)));
		return;
	}
	if (sAct == "buy")
	{
		n = DL_CO_Buy(chr, sCol, iGood, 0);
		if (n < 1) DL_CO_Log(chr, DL_CO_T2("dl_co_133", "" + XI_ConvertString(Goods[iGood].Name), "" + DL_CO_Name(sCol)));
		else DL_CO_Log(chr, DL_CO_T4("dl_co_134", "" + n, "" + XI_ConvertString(Goods[iGood].Name), "" + DL_CO_Name(sCol), "" + pchar.DLCO.lastcost));
		return;
	}
	if (sAct == "supself")
	{
		DL_CO_Supply(chr, sCol, false);
		return;
	}
	if (sAct == "supsq")
	{
		DL_CO_Supply(chr, sCol, true);
		return;
	}
	if (sAct == "mis") DL_CO_MisStart(chr, sDst, iGood);
	if (sAct == "visit") DL_CO_Log(chr, DL_CO_T("dl_co_135", "" + DL_CO_Name(sCol)));
	if (sAct == "sellall") DL_CO_SellAll(chr, sCol);
}

// Daily upkeep while away: his crew eats, wages are paid from his purse or owed.
void DL_CO_Upkeep(ref chr)
{
	if (CheckAttribute(chr, "DLCO.noship")) return;
	string st = chr.DLCO.state;
	if (st != "wait")
	{
		if (st != "fix")
		{
			if (!bNoEatNoRats) DailyEatCrewUpdateForShip(chr, true);
		}
	}
	if (CheckAttribute(chr, "DLCO.deserter")) return;
	int iWage = GetSalaryForShip(chr) / 30;
	if (iWage < 1) iWage = 1;
	if (DL_CO_Purse(chr) >= iWage) chr.DLCOA.purse = DL_CO_Purse(chr) - iWage;
	else
	{
		if (!CheckAttribute(chr, "DLCO.wages")) chr.DLCO.wages = 0;
		chr.DLCO.wages = sti(chr.DLCO.wages) + iWage;
		if (sti(chr.DLCO.wages) > iWage * 15) AddCrewMorale(chr, -1);
		if (sti(chr.DLCO.wages) == iWage * 15) DL_CO_Log(chr, DL_CO_T("dl_co_136", "" + chr.DLCO.wages));
		if (sti(chr.DLCO.wages) > iWage * 30)
		{
			if (GetCharacterCrewMorale(chr) <= MORALE_MIN + 10)
			{
				if (!CheckAttribute(chr, "DLCO.deserter")) DL_CO_TurnDeserter(chr, "");
			}
		}
	}
}

// ---- errand menus -----------------------------------------------------------
void DL_CO_FillMis(aref lnk, string sPre, string sExit)
{
	ref chr = DL_CO_UiChr();
	DeleteAttribute(pchar, "DLCO.ui.wiz");
	lnk.l1 = DL_CO_T("dl_co_137", "");
	lnk.l1.go = sPre + "MMis";
	lnk.l2 = DL_CO_T("dl_co_138", "");
	lnk.l2.go = sPre + "MJob";
	lnk.l3 = DL_CO_T("dl_co_139", "");
	lnk.l3.go = sPre + "Money";
	if (DL_CO_QCount(chr) > 0)
	{
		lnk.l4 = DL_CO_T("dl_co_140", "");
		lnk.l4.go = sPre + "QClear";
		lnk.l5 = DL_CO_T("dl_co_141", "");
		lnk.l5.go = sPre + "Copy";
	}
	lnk.l6 = DL_CO_T("dl_co_142", "");
	lnk.l6.go = sPre + "WEscort";
	lnk.l7 = DL_CO_AutoLinkText(chr);
	lnk.l7.go = sPre + "Auto";
	if (DL_CO_AutoOn(chr))
	{
		lnk.l8 = DL_CO_AutoCrewLinkText(chr);
		lnk.l8.go = sPre + "AutoCrew";
	}
	lnk.l9 = DL_CO_T("dl_co_090", "");
	lnk.l9.go = sExit;
}

void DL_CO_FillMissions(aref lnk, string sPre, string sExit)
{
	DeleteAttribute(pchar, "DLCO.ui.wiz");
	lnk.l1 = DL_CO_T("dl_co_143", "");
	lnk.l1.go = sPre + "WRaid";
	lnk.l2 = DL_CO_T("dl_co_144", "");
	lnk.l2.go = sPre + "Dest";
	lnk.l3 = DL_CO_T("dl_co_145", "");
	lnk.l3.go = sPre + "WVisit";
	lnk.l4 = DL_CO_T("dl_co_146", "");
	lnk.l4.go = sPre + "WDeliver";
	lnk.l5 = DL_CO_T("dl_co_147", "");
	lnk.l5.go = sPre + "WTrade";
	lnk.l6 = DL_CO_T("dl_co_148", "");
	lnk.l6.go = sPre + "WSelf";
	lnk.l7 = DL_CO_T("dl_co_149", "");
	lnk.l7.go = sPre + "WSquad";
	lnk.l8 = DL_CO_T("dl_co_150", "");
	lnk.l8.go = sPre + "WFetch";
	lnk.l10 = DL_CO_T("dl_co_151", "");
	lnk.l10.go = sPre + "WSearch";
	lnk.l11 = DL_CO_T("dl_co_152", "");
	lnk.l11.go = sPre + "WDiplo";
	lnk.l12 = DL_CO_T("dl_co_153", "");
	lnk.l12.go = sPre + "WTreasure";
	lnk.l13 = DL_CO_T("dl_co_154", "");
	lnk.l13.go = sPre + "WEscort";
	lnk.l9 = DL_CO_T("dl_co_072", "");
	lnk.l9.go = sExit;
}

void DL_CO_FillJobs(aref lnk, string sPre, string sExit)
{
	ref chr = DL_CO_UiChr();
	DeleteAttribute(pchar, "DLCO.ui.wiz");
	lnk.l1 = DL_CO_T("dl_co_155", "");
	lnk.l1.go = sPre + "WRoute";
	lnk.l2 = DL_CO_T("dl_co_156", "");
	lnk.l2.go = sPre + "WPatrol";
	lnk.l3 = DL_CO_T("dl_co_157", "");
	lnk.l3.go = sPre + "WBlock";
	lnk.l4 = DL_CO_T("dl_co_158", "");
	lnk.l4.go = sPre + "WConvoy";
	lnk.l5 = DL_CO_T("dl_co_159", "");
	lnk.l5.go = sPre + "WDefend";
	lnk.l6 = DL_CO_T("dl_co_160", "");
	lnk.l6.go = sPre + "Logi";
	lnk.l7 = DL_CO_T("dl_co_161", "" + DL_CO_StealText(chr));
	lnk.l7.go = sPre + "Steal";
	lnk.l9 = DL_CO_T("dl_co_072", "");
	lnk.l9.go = sExit;
}

string DL_CO_MisText()
{
	ref chr = DL_CO_UiChr();
	string s = DL_CO_T3("dl_co_162", "" + DL_CO_Who(chr), "" + DL_CO_Purse(chr), "" + GetCargoFreeSpace(chr));
	if (DL_CO_QCount(chr) > 0) s = s + " " + DL_CO_T("dl_co_163", "" + DL_CO_QText(chr));
	return s + " " + DL_CO_T("dl_co_164", "");
}

string DL_CO_WizText()
{
	string w = pchar.DLCO.ui.wiz;
	if (w == "trade1") return DL_CO_T("dl_co_165", "");
	if (w == "trade2") return DL_CO_T("dl_co_166", "");
	if (w == "self") return DL_CO_T("dl_co_167", "");
	if (w == "squad") return DL_CO_T("dl_co_168", "");
	if (w == "fetch2") return DL_CO_T("dl_co_169", "" + XI_ConvertString(Goods[sti(pchar.DLCO.ui.good)].Name));
	if (w == "patrol") return DL_CO_T("dl_co_170", "");
	if (w == "block") return DL_CO_T("dl_co_171", "");
	if (w == "convoy") return DL_CO_T("dl_co_172", "");
	if (w == "defend") return DL_CO_T("dl_co_173", "");
	if (w == "visit") return DL_CO_T("dl_co_174", "");
	if (w == "deliver") return DL_CO_T("dl_co_175", "");
	if (w == "route1") return DL_CO_T("dl_co_176", "");
	if (w == "route2") return DL_CO_T("dl_co_177", "");
	if (w == "treasure") return DL_CO_T("dl_co_178", "");
	if (w == "diplo") return DL_CO_T("dl_co_179", "");
	if (w == "raid") return DL_CO_T("dl_co_180", "");
	return DL_CO_T("dl_co_075", "");
}

void DL_CO_WizStart(string sWiz)
{
	pchar.DLCO.ui.wiz = sWiz;
	pchar.DLCO.ui.page = 0;
	DeleteAttribute(pchar, "DLCO.ui.anycol");
	if (sWiz == "patrol") pchar.DLCO.ui.anycol = true;
	if (sWiz == "treasure") pchar.DLCO.ui.anycol = true;
	if (sWiz == "diplo") pchar.DLCO.ui.anycol = true;
	if (sWiz == "raid") pchar.DLCO.ui.anycol = true;
	if (sWiz == "block") pchar.DLCO.ui.anycol = true;
}

// A colony was picked inside an errand wizard. true = handled.
bool DL_CO_WizCol(string sCol)
{
	if (!CheckAttribute(pchar, "DLCO.ui.wiz")) return false;
	ref chr = DL_CO_UiChr();
	string w = pchar.DLCO.ui.wiz;
	string sBack = "";
	if (CheckAttribute(pchar, "DLCO.ui.back")) sBack = pchar.DLCO.ui.back;
	pchar.DLCO.ui.msg = DL_CO_T("dl_co_181", "");
	if (w == "trade1")
	{
		pchar.DLCO.ui.a = sCol;
		pchar.DLCO.ui.wiz = "trade2";
		pchar.DLCO.ui.page = 0;
		pchar.DLCO.ui.msg = "again";
		return true;
	}
	if (w == "trade2")
	{
		DL_CO_QAdd(chr, pchar.DLCO.ui.a, "tbuy", -1, sCol);
		DL_CO_QAdd(chr, sCol, "tsell", -1, "");
		pchar.DLCO.ui.msg = DL_CO_T3("dl_co_182", "" + GetFullName(chr), "" + DL_CO_Name(pchar.DLCO.ui.a), "" + DL_CO_Name(sCol));
	}
	if (w == "self")
	{
		DL_CO_QAdd(chr, sCol, "supself", -1, "");
		pchar.DLCO.ui.msg = DL_CO_T2("dl_co_183", "" + GetFullName(chr), "" + DL_CO_Name(sCol));
	}
	if (w == "squad")
	{
		DL_CO_QAdd(chr, sCol, "supsq", -1, "");
		if (sBack != "") DL_CO_QAdd(chr, sBack, "wait", -1, "");
		pchar.DLCO.ui.msg = DL_CO_T2("dl_co_184", "" + GetFullName(chr), "" + DL_CO_Name(sCol));
	}
	if (w == "patrol")
	{
		pchar.DLCO.ui.a = sCol;
		pchar.DLCO.ui.wiz = "days";
		pchar.DLCO.ui.mis = "patrol";
		pchar.DLCO.ui.msg = "rules";
		return true;
	}
	if (w == "block")
	{
		pchar.DLCO.ui.a = sCol;
		pchar.DLCO.ui.wiz = "days";
		pchar.DLCO.ui.mis = "block";
		pchar.DLCO.ui.msg = "rules";
		return true;
	}
	if (w == "convoy")
	{
		pchar.DLCO.ui.a = sCol;
		pchar.DLCO.ui.wiz = "days";
		pchar.DLCO.ui.mis = "convoy";
		pchar.DLCO.ui.msg = "days";
		return true;
	}
	if (w == "defend")
	{
		pchar.DLCO.ui.a = sCol;
		pchar.DLCO.ui.wiz = "days";
		pchar.DLCO.ui.mis = "defend";
		pchar.DLCO.ui.msg = "days";
		return true;
	}
	if (w == "route1")
	{
		pchar.DLCO.ui.a = sCol;
		pchar.DLCO.ui.wiz = "route2";
		pchar.DLCO.ui.page = 0;
		return true;
	}
	if (w == "route2")
	{
		DL_CO_EndJob(chr);
		chr.DLCO.job = "route";
		chr.DLCO.ra = pchar.DLCO.ui.a;
		chr.DLCO.rb = sCol;
		SaveCurrentNpcQuestDateParam(chr, "DLCO.jr");
		chr.DLCO.jobgain = 0;
		DL_CO_RouteSteps(chr);
		pchar.DLCO.ui.msg = DL_CO_T3("dl_co_185", "" + GetFullName(chr), "" + DL_CO_Name(pchar.DLCO.ui.a), "" + DL_CO_Name(sCol));
	}
	if (w == "visit")
	{
		DL_CO_QAdd(chr, sCol, "visit", -1, "");
		if (sBack != "") DL_CO_QAdd(chr, sBack, "wait", -1, "");
		pchar.DLCO.ui.msg = DL_CO_T2("dl_co_186", "" + GetFullName(chr), "" + DL_CO_Name(sCol));
	}
	if (w == "deliver")
	{
		DL_CO_QAdd(chr, sCol, "sellall", -1, "");
		pchar.DLCO.ui.msg = DL_CO_T2("dl_co_187", "" + GetFullName(chr), "" + DL_CO_Name(sCol));
	}
	if (w == "treasure")
	{
		pchar.DLCO.ui.a = sCol;
		pchar.DLCO.ui.wiz = "days";
		pchar.DLCO.ui.mis = "treasure";
		pchar.DLCO.ui.msg = "days";
		return true;
	}
	if (w == "diplo")
	{
		pchar.DLCO.ui.a = sCol;
		pchar.DLCO.ui.wiz = "days";
		pchar.DLCO.ui.mis = "diplo";
		pchar.DLCO.ui.msg = "days";
		return true;
	}
	if (w == "raid")
	{
		pchar.DLCO.ui.a = sCol;
		pchar.DLCO.ui.wiz = "raidhow";
		pchar.DLCO.ui.msg = "raidhow";
		return true;
	}
	if (w == "fetch2")
	{
		DL_CO_QAdd(chr, sCol, "buy", sti(pchar.DLCO.ui.good), "");
		if (sBack != "") DL_CO_QAdd(chr, sBack, "wait", -1, "");
		pchar.DLCO.ui.msg = DL_CO_T3("dl_co_188", "" + GetFullName(chr), "" + XI_ConvertString(Goods[sti(pchar.DLCO.ui.good)].Name), "" + DL_CO_Name(sCol));
	}
	DeleteAttribute(pchar, "DLCO.ui.wiz");
	DL_CO_QStart(chr);
	return true;
}

// Goods for "fetch", four per page on sPre+"G1".."G4".
void DL_CO_FillGoods(aref lnk, string sPre, string sExit)
{
	int page = sti(pchar.DLCO.ui.page);
	int skip = page * 4;
	int shown = 0;
	int total = 0;
	string sl;
	DeleteAttribute(pchar, "DLCO.ui.g");
	for (int g = 0; g < GOOD_CANNON_3; g++)
	{
		if (g == GOOD_SLAVES) continue;
		if (sti(Goods[g].Cost) < 1) continue;
		total++;
		if (total <= skip) continue;
		if (shown >= 4) continue;
		shown++;
		sl = "l" + shown;
		lnk.(sl) = XI_ConvertString(Goods[g].Name) + ".";
		lnk.(sl).go = sPre + "G" + shown;
		pchar.DLCO.ui.g.(sl) = g;
	}
	if (total > skip + 4)
	{
		lnk.l5 = DL_CO_T("dl_co_189", "");
		lnk.l5.go = sPre + "GMore";
	}
	lnk.l9 = DL_CO_T("dl_co_072", "");
	lnk.l9.go = sExit;
}

void DL_CO_GoodChosen(int k)
{
	string sl = "l" + k;
	pchar.DLCO.ui.good = pchar.DLCO.ui.g.(sl);
	DL_CO_WizStart("fetch2");
}

// Money: give 1000/5000/20000 or take his purse. Far away a letter of credit costs DLCO_LETTER_FEE.
bool DL_CO_Present(bool bAtSea)
{
	if (bAtSea) return true;
	ref chr = DL_CO_UiChr();
	if (!CheckAttribute(chr, "DLCO.state")) return true;
	if (chr.DLCO.state != "wait") return false;
	return chr.DLCO.to == DL_CO_Here();
}

void DL_CO_FillMoney(aref lnk, string sPre, string sExit, bool bAtSea)
{
	ref chr = DL_CO_UiChr();
	if (sti(pchar.money) >= 1000)
	{
		lnk.l1 = DL_CO_T("dl_co_190", "");
		lnk.l1.go = sPre + "M1";
	}
	if (sti(pchar.money) >= 5000)
	{
		lnk.l2 = DL_CO_T("dl_co_191", "");
		lnk.l2.go = sPre + "M2";
	}
	if (sti(pchar.money) >= 20000)
	{
		lnk.l3 = DL_CO_T("dl_co_192", "");
		lnk.l3.go = sPre + "M3";
	}
	if (DL_CO_Present(bAtSea))
	{
		if (DL_CO_Purse(chr) > 0)
		{
			lnk.l4 = DL_CO_T("dl_co_193", "" + DL_CO_Purse(chr));
			lnk.l4.go = sPre + "MTake";
		}
	}
	lnk.l9 = DL_CO_T("dl_co_072", "");
	lnk.l9.go = sExit;
}

string DL_CO_MoneyText(bool bAtSea)
{
	ref chr = DL_CO_UiChr();
	string s = DL_CO_T2("dl_co_194", "" + DL_CO_Who(chr), "" + DL_CO_Purse(chr));
	if (!DL_CO_Present(bAtSea)) s = s + " " + DL_CO_T("dl_co_195", "" + DLCO_LETTER_FEE);
	return s;
}

void DL_CO_Give(int iSum, bool bAtSea)
{
	ref chr = DL_CO_UiChr();
	int iNet = iSum;
	pchar.DLCO.ui.msg = DL_CO_T("dl_co_196", "");
	if (sti(pchar.money) < iSum) return;
	if (!DL_CO_Present(bAtSea)) iNet = iSum - iSum * DLCO_LETTER_FEE / 100;
	AddMoneyToCharacter(pchar, 0 - iSum);
	chr.DLCOA.purse = DL_CO_Purse(chr) + iNet;
	DL_CO_Log(chr, DL_CO_T2("dl_co_197", "" + iNet, "" + DL_CO_Purse(chr)));
	pchar.DLCO.ui.msg = DL_CO_T("dl_co_198", "" + DL_CO_Purse(chr));
}

void DL_CO_TakePurse()
{
	ref chr = DL_CO_UiChr();
	int iSum = DL_CO_Purse(chr);
	AddMoneyToCharacter(pchar, iSum);
	chr.DLCOA.purse = 0;
	DL_CO_Log(chr, DL_CO_T("dl_co_199", "" + iSum));
	pchar.DLCO.ui.msg = DL_CO_T2("dl_co_200", "" + GetFullName(chr), "" + iSum);
}

// Copy the errand queue to another captain who is away, on sPre+"P1".."P4" style list.
void DL_CO_FillCopy(aref lnk, string sPre, string sExit)
{
	string sl;
	aref ar;
	ref chr;
	int i, n, iChr;
	int k = 0;
	int iMe = sti(pchar.DLCO.ui.who);
	makearef(ar, pchar.DLCO.list);
	n = GetAttributesNum(ar);
	for (i = 0; i < n; i++)
	{
		if (k >= 4) break;
		iChr = GetCharacterIndex(GetAttributeValue(GetAttributeN(ar, i)));
		if (iChr < 0) continue;
		if (iChr == iMe) continue;
		chr = &characters[iChr];
		if (CheckAttribute(chr, "DLCO.noship")) continue;
		k++;
		sl = "l" + k;
		lnk.(sl) = DL_CO_Who(chr) + ".";
		lnk.(sl).go = sPre + "C" + k;
		pchar.DLCO.ui.c.(sl) = iChr;
	}
	if (k == 0)
	{
		lnk.l1 = DL_CO_T("dl_co_201", "");
		lnk.l1.go = sExit;
	}
	lnk.l9 = DL_CO_T("dl_co_072", "");
	lnk.l9.go = sExit;
}

void DL_CO_CopyTo(int k)
{
	string sl = "l" + k;
	ref src = DL_CO_UiChr();
	ref chr;
	aref aFrom, aTo;
	pchar.DLCO.ui.msg = DL_CO_T("dl_co_092", "");
	if (!CheckAttribute(pchar, "DLCO.ui.c." + sl)) return;
	chr = &characters[sti(pchar.DLCO.ui.c.(sl))];
	if (!CheckAttribute(chr, "DLCO.state")) return;
	DeleteAttribute(chr, "DLCO.q");
	makearef(aFrom, src.DLCO.q);
	chr.DLCO.q = "";
	makearef(aTo, chr.DLCO.q);
	CopyAttributes(aTo, aFrom);
	DL_CO_Log(chr, DL_CO_T2("dl_co_202", "" + GetFullName(src), "" + DL_CO_QText(chr)));
	DL_CO_QStart(chr);
	pchar.DLCO.ui.msg = DL_CO_T("dl_co_203", "" + GetFullName(chr));
}

string DL_CO_AfterDestText()
{
	if (CheckAttribute(pchar, "DLCO.ui.wiz"))
	{
		if (pchar.DLCO.ui.wiz == "days") return DL_CO_DaysText();
		if (pchar.DLCO.ui.wiz == "raidhow") return DL_CO_T("dl_co_204", "" + DL_CO_Name(pchar.DLCO.ui.a));
		return DL_CO_DestText();
	}
	return pchar.DLCO.ui.msg;
}

void DL_CO_FillAfterDest(aref lnk, string sPre, string sExit)
{
	if (CheckAttribute(pchar, "DLCO.ui.wiz"))
	{
		if (pchar.DLCO.ui.wiz == "days")
		{
			DL_CO_FillDays(lnk, sPre, sExit);
			return;
		}
		if (pchar.DLCO.ui.wiz == "raidhow")
		{
			lnk.l1 = DL_CO_T("dl_co_205", "");
			lnk.l1.go = sPre + "RaidGo";
			lnk.l2 = DL_CO_T("dl_co_206", "");
			lnk.l2.go = sPre + "RaidWait";
			lnk.l9 = DL_CO_T("dl_co_072", "");
			lnk.l9.go = sExit;
			return;
		}
		DL_CO_FillDest(lnk, sPre, sExit);
		return;
	}
	lnk.l1 = DL_CO_T("dl_co_093", "");
	lnk.l1.go = sExit;
}

// ---- autonomy (stage 3b): a captain runs his own ship like a small business ----
bool DL_CO_AutoOn(ref chr)
{
	if (!CheckAttribute(chr, "DLCOA.on")) return false;
	return sti(chr.DLCOA.on) == 1;
}

bool DL_CO_AutoCrewOn(ref chr)
{
	if (!CheckAttribute(chr, "DLCOA.crew")) return false;
	return sti(chr.DLCOA.crew) == 1;
}

// 0..100: Commerce, Leadership, Sailing and Luck, nudged by loyalty and reputation.
int DL_CO_Quality(ref chr)
{
	int q = GetSummonSkillFromNameSimple(chr, SKILL_COMMERCE) + GetSummonSkillFromNameSimple(chr, SKILL_LEADERSHIP);
	q = q + GetSummonSkillFromNameSimple(chr, SKILL_SAILING) + GetSummonSkillFromNameSimple(chr, SKILL_FORTUNE);
	q = q / 4;
	if (CheckAttribute(chr, "loyality")) q = q + (sti(chr.loyality) - MAX_LOYALITY / 2);
	if (CheckAttribute(chr, "reputation"))
	{
		if (sti(chr.reputation) < 30) q = q - 10;
		if (sti(chr.reputation) > 70) q = q + 5;
	}
	if (q < 0) q = 0;
	if (q > 100) q = 100;
	return q;
}

string DL_CO_AutoLinkText(ref chr)
{
	if (DL_CO_AutoOn(chr)) return DL_CO_T("dl_co_207", "");
	return DL_CO_T("dl_co_208", "");
}

string DL_CO_AutoCrewLinkText(ref chr)
{
	if (DL_CO_AutoCrewOn(chr)) return DL_CO_T("dl_co_209", "");
	return DL_CO_T("dl_co_210", "");
}

string DL_CO_AutoText(ref chr)
{
	string s = DL_CO_T("dl_co_211", "" + DL_CO_Who(chr)) + " ";
	if (DL_CO_AutoOn(chr)) s = s + DL_CO_T("dl_co_212", "");
	else s = s + DL_CO_T("dl_co_213", "");
	s = s + DL_CO_T("dl_co_214", "") + " ";
	if (DL_CO_AutoCrewOn(chr)) s = s + DL_CO_T("dl_co_212", "");
	else s = s + DL_CO_T("dl_co_213", "");
	s = s + DL_CO_T5("dl_co_215", "" + DL_CO_Purse(chr), "" + DL_CO_FoodDays(chr), "" + makeint(GetHullPercent(chr)), "" + GetCrewQuantity(chr), "" + GetOptCrewQuantity(chr));
	if (DL_CO_AutoOn(chr)) s = s + " " + DL_CO_QualityText(chr);
	return s;
}

string DL_CO_QualityText(ref chr)
{
	int q = DL_CO_Quality(chr);
	if (q >= 70) return DL_CO_T("dl_co_216", "");
	if (q >= 45) return DL_CO_T("dl_co_217", "");
	if (q >= 25) return DL_CO_T("dl_co_218", "");
	return DL_CO_T("dl_co_219", "");
}

void DL_CO_FillAuto(aref lnk)
{
	ref chr = DL_CO_UiChr();
	lnk.l1 = DL_CO_AutoLinkText(chr);
	lnk.l1.go = "DL_Orders_Auto";
	if (DL_CO_AutoOn(chr))
	{
		lnk.l2 = DL_CO_AutoCrewLinkText(chr);
		lnk.l2.go = "DL_Orders_AutoCrew";
	}
	lnk.l3 = DL_CO_T("dl_co_139", "");
	lnk.l3.go = "DL_Orders_Money";
	lnk.l9 = DL_CO_T("dl_co_090", "");
	lnk.l9.go = "DL_Affairs";
}

void DL_CO_AutoToggle()
{
	ref chr = DL_CO_UiChr();
	if (DL_CO_AutoOn(chr))
	{
		chr.DLCOA.on = 0;
		if (!CheckAttribute(chr, "DLCO.state")) DL_CO_CapClose(chr, DL_CO_T("dl_co_220", ""));
		pchar.DLCO.ui.msg = DL_CO_T("dl_co_221", "" + GetFullName(chr));
		trace("DL ORDERS: autonomy off " + chr.id);
		return;
	}
	chr.DLCOA.on = 1;
	DL_CO_CapLog(chr);
	if (!CheckAttribute(chr, "DLCOA.bonus"))
	{
		chr.DLCOA.bonus = 1;
		if (CheckAttribute(chr, "loyality"))
		{
			chr.loyality = sti(chr.loyality) + 3;
			if (sti(chr.loyality) > MAX_LOYALITY) chr.loyality = MAX_LOYALITY;
		}
		AddCrewMorale(chr, 5);
	}
	pchar.DLCO.ui.msg = DL_CO_T2("dl_co_222", "" + GetFullName(chr), "" + DL_CO_QualityText(chr));
	trace("DL ORDERS: autonomy on " + chr.id + ", quality " + DL_CO_Quality(chr));
}

void DL_CO_AutoCrewToggle()
{
	ref chr = DL_CO_UiChr();
	if (DL_CO_AutoCrewOn(chr)) chr.DLCOA.crew = 0;
	else chr.DLCOA.crew = 1;
	pchar.DLCO.ui.msg = DL_CO_AutoText(chr);
}

int DL_CO_FoodDays(ref chr)
{
	int iCrew = GetCrewQuantity(chr);
	if (iCrew < 1) return 99;
	int a = GetCargoGoods(chr, GOOD_FOOD) * 10 / iCrew;
	int b = GetCargoGoods(chr, GOOD_RUM) * 20 / iCrew;
	if (b < a) a = b;
	return a;
}

// Price slip of a poor captain (positive) or the bargain of a good one (negative), percent.
int DL_CO_Slip(ref chr)
{
	int q = DL_CO_Quality(chr);
	if (q >= 70) return 0 - DL_CO_Rnd(3, 10);
	if (q >= 45) return 0;
	return DL_CO_Rnd(5, (60 - q) / 2 + 5);
}

// Ask the player for money, at most every DLCO_AUTO_ASK_DAYS.
void DL_CO_AskMoney(ref chr, int iNeed)
{
	if (CheckAttribute(chr, "DLCOA.ask"))
	{
		if (GetNpcQuestPastDayParam(chr, "DLCOA.ask") < DLCO_AUTO_ASK_DAYS) return;
	}
	SaveCurrentNpcQuestDateParam(chr, "DLCOA.ask");
	DL_CO_Log(chr, DL_CO_T("dl_co_223", "" + iNeed));
}

// No money: sell some cargo, or cut rations.
void DL_CO_Scrape(ref chr, string sCol)
{
	int iBest = -1;
	int iQty = 0;
	int g, q, iGain;
	for (g = 0; g < GOOD_CANNON_3; g++)
	{
		if (g == GOOD_FOOD) continue;
		if (g == GOOD_RUM) continue;
		if (g == GOOD_MEDICAMENT) continue;
		if (g <= GOOD_POWDER) continue;
		q = GetCargoGoods(chr, g);
		if (q > iQty)
		{
			iQty = q;
			iBest = g;
		}
	}
	if (iBest >= 0)
	{
		if (sCol != "")
		{
			iGain = DL_CO_Sell(chr, sCol, iBest);
			if (iGain > 0)
			{
				DL_CO_Log(chr, DL_CO_T3("dl_co_224", "" + XI_ConvertString(Goods[iBest].Name), "" + DL_CO_Name(sCol), "" + iGain));
				return;
			}
		}
	}
	AddCrewMorale(chr, -5);
	DL_CO_Log(chr, DL_CO_T("dl_co_225", "" + GetCharacterCrewMorale(chr)));
}

// Hire sailors from the colony's tavern pool up to a full crew. Poor captains take whoever is left.
void DL_CO_AutoHire(ref chr, string sCol)
{
	int iCol = FindColony(sCol);
	if (iCol < 0) return;
	ref rTown = &colonies[iCol];
	if (!CheckAttribute(rTown, "Ship.Crew.Quantity")) return;
	int iPool = sti(rTown.Ship.Crew.Quantity);
	int iCrew = GetCrewQuantity(chr);
	int iNeed = GetOptCrewQuantity(chr) - iCrew;
	if (iNeed < 1) return;
	if (iPool < 1)
	{
		trace("DL ORDERS: auto hire " + chr.id + " at " + sCol + ": tavern empty");
		return;
	}
	int iPrice = GetCrewPriceForTavern(sCol);
	iPrice = iPrice + iPrice * DL_CO_Slip(chr) / 100;
	if (iPrice < 1) iPrice = 1;
	int n = iNeed;
	if (n > iPool) n = iPool;
	if (n > DL_CO_Purse(chr) / iPrice) n = DL_CO_Purse(chr) / iPrice;
	if (n < 1)
	{
		DL_CO_AskMoney(chr, iNeed * iPrice);
		return;
	}
	int q = DL_CO_Quality(chr);
	float fExp = 0.0;
	float fMor = stf(rTown.Ship.Crew.Morale);
	string sWho = "";
	if (q < 40)
	{
		fExp = 15.0;
		fMor = fMor - 10.0;
		sWho = " " + DL_CO_T("dl_co_226", "");
	}
	aref arCC, arTC;
	makearef(arCC, chr.Ship.Crew);
	makearef(arTC, rTown.Ship.Crew);
	float fQty = stf(iCrew + n);
	arCC.Exp.Sailors = (stf(arCC.Exp.Sailors) * iCrew + (stf(arTC.Exp.Sailors) - fExp) * n) / fQty;
	arCC.Exp.Cannoners = (stf(arCC.Exp.Cannoners) * iCrew + (stf(arTC.Exp.Cannoners) - fExp) * n) / fQty;
	arCC.Exp.Soldiers = (stf(arCC.Exp.Soldiers) * iCrew + (stf(arTC.Exp.Soldiers) - fExp) * n) / fQty;
	arCC.Morale = (stf(arCC.Morale) * iCrew + fMor * n) / fQty;
	SetCrewQuantity(chr, iCrew + n);
	rTown.Ship.Crew.Quantity = iPool - n;
	chr.DLCOA.purse = DL_CO_Purse(chr) - n * iPrice;
	DL_CO_Log(chr, DL_CO_T4("dl_co_227", "" + n, "" + DL_CO_Name(sCol), "" + (n * iPrice), "" + sWho));
}

// In port: restock, repair, hire, with his skills deciding how well it goes.
void DL_CO_AutoPort(ref chr, string sCol)
{
	if (!DL_CO_AutoOn(chr)) return;
	if (CheckAttribute(chr, "DLCO.noship")) return;
	string sDay = "" + GetDataYear() + "_" + GetDataMonth() + "_" + GetDataDay();
	if (CheckAttribute(chr, "DLCOA.day"))
	{
		if (chr.DLCOA.day == sDay) return;
	}
	chr.DLCOA.day = sDay;
	int q = DL_CO_Quality(chr);
	int iStart = DL_CO_Purse(chr);
	int iSlip, iExtra, iCost, iSkim;
	int iDays = DLCO_SUPPLY_DAYS * (60 + q / 2) / 100;
	trace("DL ORDERS: auto port " + chr.id + " at " + sCol + ", quality " + q + ", purse " + iStart + ", food days " + DL_CO_FoodDays(chr));
	if (DL_CO_FoodDays(chr) < DLCO_AUTO_MIN_DAYS)
	{
		if (DL_CO_Purse(chr) < 50) DL_CO_AskMoney(chr, GetCrewQuantity(chr) * iDays / 2);
		DL_CO_SupplyDays(chr, sCol, false, iDays);
		if (DL_CO_FoodDays(chr) < DLCO_AUTO_MIN_DAYS / 2) DL_CO_Scrape(chr, sCol);
	}
	if (GetHullPercent(chr) < 90.0)
	{
		iCost = (100 - makeint(GetHullPercent(chr))) * (8 - GetCharacterShipClass(chr)) * DLCO_REPAIR_COST;
		iCost = iCost + iCost * DL_CO_Slip(chr) / 100;
		if (DL_CO_Purse(chr) >= iCost)
		{
			chr.DLCOA.purse = DL_CO_Purse(chr) - iCost;
			chr.Ship.HP = GetCharacterShipHP(chr);
			chr.Ship.SP = GetCharacterShipSP(chr);
			DL_CO_Log(chr, DL_CO_T2("dl_co_228", "" + DL_CO_Name(sCol), "" + iCost));
		}
		else DL_CO_AskMoney(chr, iCost - DL_CO_Purse(chr));
	}
	if (DL_CO_AutoCrewOn(chr)) DL_CO_AutoHire(chr, sCol);
	DL_CO_AutoGuns(chr, sCol);
	DL_CO_AutoRefit(chr, sCol, q);
	iCost = iStart - DL_CO_Purse(chr);
	if (iCost <= 0) return;
	iSlip = DL_CO_Slip(chr);
	iExtra = iCost * iSlip / 100;
	iSkim = 0;
	if (CheckAttribute(chr, "loyality"))
	{
		if (sti(chr.loyality) < MAX_LOYALITY / 3)
		{
			if (rand(99) < 40 - q / 2) iSkim = iCost * DL_CO_Rnd(5, 15) / 100;
		}
	}
	if (iExtra + iSkim > DL_CO_Purse(chr)) iExtra = DL_CO_Purse(chr) - iSkim;
	if (iExtra < 0 - iCost) iExtra = 0;
	chr.DLCOA.purse = DL_CO_Purse(chr) - iExtra - iSkim;
	if (iExtra > 0) DL_CO_Log(chr, DL_CO_T3("dl_co_229", "" + (iCost + iExtra), "" + DL_CO_Name(sCol), "" + iExtra));
	if (iExtra < 0) DL_CO_Log(chr, DL_CO_T3("dl_co_230", "" + (iCost + iExtra), "" + DL_CO_Name(sCol), "" + (0 - iExtra)));
	if (iExtra == 0) DL_CO_Log(chr, DL_CO_T2("dl_co_231", "" + iCost, "" + DL_CO_Name(sCol)));
	if (iSkim > 0) DL_CO_Log(chr, DL_CO_T("dl_co_232", "" + iSkim));
}

// ---- refit and exchange (stage 6) ----
int DL_CO_GunPrice(int iCannon)
{
	int idx = GetCannonGoodsIdxByType(iCannon);
	if (idx < 0) return 0;
	return sti(Goods[idx].Cost);
}

string DL_CO_BortName(int i)
{
	if (i == 0) return "lcannon";
	if (i == 1) return "rcannon";
	if (i == 2) return "fcannon";
	return "bcannon";
}

// Autonomy in port: guns lost in battle are bought back and mounted, spares in his hold first.
// With Mixed Guns chase pieces (Ship.Cannons.DLChase) only the broadsides are refilled.
void DL_CO_AutoGuns(ref chr, string sCol)
{
	int iType = GetCaracterShipCannonsType(chr);
	if (iType == CANNON_TYPE_NONECANNON) return;
	int idx = GetCannonGoodsIdxByType(iType);
	if (idx < 0) return;
	int iPrice = DL_CO_GunPrice(iType);
	if (iPrice <= 0) return;
	int iBorts = 4;
	if (CheckAttribute(chr, "Ship.Cannons.DLChase")) iBorts = 2;
	string sB;
	int i, iMiss, iSpare, iCan;
	int iBought = 0;
	for (i = 0; i < iBorts; i++)
	{
		sB = DL_CO_BortName(i);
		iMiss = GetBortCannonsMaxQty(chr, sB) - GetBortCannonsQty(chr, sB);
		if (iMiss <= 0) continue;
		iSpare = GetCargoGoods(chr, idx);
		if (iSpare < iMiss)
		{
			iCan = (DL_CO_Purse(chr) - DLCO_RESERVE) / iPrice;
			if (iCan < 0) iCan = 0;
			if (iCan > iMiss - iSpare) iCan = iMiss - iSpare;
			if (iCan > 0)
			{
				chr.DLCOA.purse = DL_CO_Purse(chr) - iCan * iPrice;
				SetCharacterGoods(chr, idx, iSpare + iCan);
				iBought = iBought + iCan;
			}
		}
		SetCannonsToBort(chr, sB, GetBortCannonsQty(chr, sB) + iMiss);
	}
	if (iBought > 0) DL_CO_Log(chr, DL_CO_T2("dl_co_400", "" + iBought, "" + DL_CO_Name(sCol)));
}

// Autonomy in port, captains away only: with a full purse and a good eye he moves his guns up one calibre
// of the same kind, as far as the ship allows. The old guns are sold for half their price.
void DL_CO_AutoRefit(ref chr, string sCol, int q)
{
	if (q < 40) return;
	if (IsCompanion(chr)) return;
	if (CheckAttribute(chr, "Ship.Cannons.DLChase")) return;
	int iType = GetCaracterShipCannonsType(chr);
	if (iType == CANNON_TYPE_NONECANNON) return;
	int iGuns = GetCannonsNum(chr);
	if (iGuns <= 0) return;
	if (iGuns < GetCannonsNumMax(chr)) return;
	string sKind = "cannon";
	if (GetCannonType(iType) == "Culverine") sKind = "culverine";
	int iMax = GetMaximumCaliber(chr);
	int iNew = CANNON_TYPE_NONECANNON;
	int c;
	for (c = GetCannonCaliber(iType) + 1; c <= iMax; c++)
	{
		iNew = GetCannonByTypeAndCaliber(sKind, c);
		if (iNew != CANNON_TYPE_NONECANNON) break;
	}
	if (iNew == CANNON_TYPE_NONECANNON) return;
	int iOldIdx = GetCannonGoodsIdxByType(iType);
	int iNewIdx = GetCannonGoodsIdxByType(iNew);
	if (iOldIdx < 0) return;
	if (iNewIdx < 0) return;
	int iCost = iGuns * DL_CO_GunPrice(iNew) - iGuns * DL_CO_GunPrice(iType) / 2;
	if (iCost <= 0) return;
	if (DL_CO_Purse(chr) < iCost + DLCO_RESERVE * 2) return;
	int iMore = (sti(Goods[iNewIdx].Weight) - sti(Goods[iOldIdx].Weight)) * iGuns;
	if (iMore > GetCargoFreeSpace(chr)) return;
	int q0 = GetBortCannonsQty(chr, "lcannon");
	int q1 = GetBortCannonsQty(chr, "rcannon");
	int q2 = GetBortCannonsQty(chr, "fcannon");
	int q3 = GetBortCannonsQty(chr, "bcannon");
	int i;
	for (i = 0; i < 4; i++)
	{
		SetCannonsToBort(chr, DL_CO_BortName(i), 0);
	}
	RemoveCharacterGoodsSelf(chr, iOldIdx, iGuns);
	chr.Ship.Cannons.Type = iNew;
	SetCharacterGoods(chr, iNewIdx, GetCargoGoods(chr, iNewIdx) + iGuns);
	SetCannonsToBort(chr, "lcannon", q0);
	SetCannonsToBort(chr, "rcannon", q1);
	SetCannonsToBort(chr, "fcannon", q2);
	SetCannonsToBort(chr, "bcannon", q3);
	chr.DLCOA.purse = DL_CO_Purse(chr) - iCost;
	trace("DL ORDERS: refit " + chr.id + " " + iType + " -> " + iNew + ", guns " + iGuns + ", cost " + iCost);
	DL_CO_Log(chr, DL_CO_T3("dl_co_401", "" + GetCannonCaliber(iNew), "" + DL_CO_Name(sCol), "" + iCost));
}

// Exchange with a captain who is away: while the transfer screen is open he counts as a companion,
// with his captaincy and ship locked, then everything goes back as it was.
bool DL_CO_XferOk(ref chr)
{
	if (CheckAttribute(chr, "DLCO.noship")) return false;
	if (CheckAttribute(chr, "DLCO.deserter")) return false;
	if (IsCompanion(chr)) return false;
	if (GetCompanionQuantity(pchar) >= COMPANION_MAX) return false;
	return true;
}

void DL_CO_XferSave(ref chr, string sAttr)
{
	if (CheckAttribute(chr, sAttr)) chr.DLCOX.(sAttr) = chr.(sAttr);
	else chr.DLCOX.(sAttr) = "-";
}

void DL_CO_XferBack(ref chr, string sAttr)
{
	if (!CheckAttribute(chr, "DLCOX." + sAttr)) return;
	if (chr.DLCOX.(sAttr) == "-") DeleteAttribute(chr, sAttr);
	else chr.(sAttr) = chr.DLCOX.(sAttr);
}

void DL_CO_XferStart()
{
	ref chr = DL_CO_UiChr();
	if (!DL_CO_XferOk(chr)) return;
	DeleteAttribute(chr, "DLCOX");
	DL_CO_XferSave(chr, "NonRemovable");
	DL_CO_XferSave(chr, "ShipRemovable");
	DL_CO_XferSave(chr, "nation");
	DL_CO_XferSave(chr, "prev_nation");
	DL_CO_XferSave(chr, "location");
	if (CheckAttribute(chr, "location.group")) chr.DLCOX.lgroup = chr.location.group;
	if (CheckAttribute(chr, "location.locator")) chr.DLCOX.lloc = chr.location.locator;
	chr.NonRemovable = true;
	chr.ShipRemovable = false;
	SetCompanionIndex(pchar, -1, sti(chr.index));
	pchar.DLCO.xfer = chr.index;
	trace("DL ORDERS: exchange with " + chr.id);
	DoQuestFunctionDelay("DL_CO_XferEnd", 0.5);
	LaunchTransferMain(pchar, chr, "Transfer");
}

void DL_CO_XferEnd(string qName)
{
	if (!CheckAttribute(pchar, "DLCO.xfer")) return;
	ref chr = &characters[sti(pchar.DLCO.xfer)];
	DeleteAttribute(pchar, "DLCO.xfer");
	RemoveCharacterCompanion(pchar, chr);
	DL_CO_XferBack(chr, "NonRemovable");
	DL_CO_XferBack(chr, "ShipRemovable");
	DL_CO_XferBack(chr, "nation");
	DL_CO_XferBack(chr, "prev_nation");
	DL_CO_XferBack(chr, "location");
	if (CheckAttribute(chr, "DLCOX.lgroup")) chr.location.group = chr.DLCOX.lgroup;
	if (CheckAttribute(chr, "DLCOX.lloc")) chr.location.locator = chr.DLCOX.lloc;
	DeleteAttribute(chr, "DLCOX");
	trace("DL ORDERS: exchange done with " + chr.id + ", crew " + GetCrewQuantity(chr));
	DL_CO_Log(chr, DL_CO_T("dl_co_403", ""));
}

// Away: in port he runs the port routine; at sea with food running out he stops at the nearest port.
void DL_CO_AutoAway(ref chr)
{
	if (!DL_CO_AutoOn(chr)) return;
	if (CheckAttribute(chr, "DLCO.deserter")) return;
	string st = chr.DLCO.state;
	if (st == "wait")
	{
		DL_CO_AutoPort(chr, chr.DLCO.to);
		return;
	}
	if (st == "fix")
	{
		DL_CO_AutoPort(chr, chr.DLCO.to);
		return;
	}
	if (st != "sail")
	{
		if (st != "hold")
		{
			if (st != "follow") return;
		}
	}
	if (DL_CO_FoodDays(chr) >= DLCO_AUTO_MIN_DAYS / 2) return;
	if (CheckAttribute(chr, "DLCO.final")) return;
	DL_CO_Pos(chr);
	string sPort = DL_CO_Nearest();
	if (sPort == "") return;
	if (sPort == chr.DLCO.to) return;
	chr.DLCO.final = chr.DLCO.to;
	if (st != "sail") chr.DLCO.final = sPort;
	chr.DLCO.supstop = true;
	DL_CO_Log(chr, DL_CO_T("dl_co_233", "" + DL_CO_Name(sPort)));
	DL_CO_Route(chr, sPort);
}

// In your squadron: each captain with autonomy restocks his own ship in the colony you are in.
void DL_CO_AutoSquadron()
{
	string sHere = DL_CO_Here();
	if (sHere == "") return;
	int cn;
	for (int i = 1; i < COMPANION_MAX; i++)
	{
		cn = GetCompanionIndex(pchar, i);
		if (cn < 0) continue;
		if (!DL_CO_AutoOn(&characters[cn])) continue;
		DL_CO_AutoPort(&characters[cn], sHere);
		DL_CO_CapLog(&characters[cn]);
	}
}

// ---- deserters (stage 4) -----------------------------------------------------
// food.c: a companion's crew mutinies (unpaid, unfed, disloyal). Instead of vanishing the
// ship sails the map as a sulking, non-hostile deserter you can find and buy back.
bool DL_CO_Desert(ref chr)
{
	if (CheckAttribute(chr, "PGGAi")) return false;
	if (!GetRemovable(chr)) return false;
	if (!IsCompanion(chr)) return false;
	string sFrom = DL_CO_Here();
	if (sFrom == "")
	{
		pchar.DLCO.px = worldMap.playerShipX;
		pchar.DLCO.pz = worldMap.playerShipZ;
		sFrom = DL_CO_Nearest();
	}
	if (sFrom == "") return false;
	int cn = sti(chr.index);
	string sl = "c" + cn;
	RemoveCharacterCompanion(pchar, chr);
	DeleteAttribute(chr, "LifeDay");
	DeleteAttribute(chr, "DLCO");
	DL_CO_SetAway(chr);
	chr.DLCO.state = "wait";
	chr.DLCO.from = sFrom;
	chr.DLCO.to = sFrom;
	chr.mapEnc.type = "trade";
	chr.mapEnc.Name = DL_CO_T2("dl_co_234", "" + GetFullName(chr), "" + chr.Ship.Name);
	pchar.DLCO.list.(sl) = chr.id;
	DL_CO_TurnDeserter(chr, sFrom);
	return true;
}

// sFrom "" = he is already away (unpaid crew of a captain on errands).
void DL_CO_TurnDeserter(ref chr, string sFrom)
{
	string sToday = "" + GetDataYear() + "_" + GetDataMonth() + "_" + GetDataDay();
	int iLead;
	int iDebt = GetSalaryForShip(chr);
	if (CheckAttribute(chr, "DLCO.wages")) iDebt = iDebt + sti(chr.DLCO.wages);
	iDebt = iDebt + iDebt * DLCO_DESERT_FINE / 100;
	if (iDebt < 500) iDebt = 500;
	DL_CO_QClear(chr);
	DeleteAttribute(chr, "DLCO.follow");
	DeleteAttribute(chr, "DLCO.final");
	chr.DLCO.deserter = true;
	chr.DLCO.debt = iDebt;
	chr.mapEnc.Name = DL_CO_T2("dl_co_234", "" + GetFullName(chr), "" + chr.Ship.Name);
	SaveCurrentNpcQuestDateParam(chr, "DLCO.dt");
	SaveCurrentNpcQuestDateParam(chr, "DLCO.wk");
	// ships that mutiny on the same day follow the first one
	if (CheckAttribute(pchar, "DLCO.dday"))
	{
		if (pchar.DLCO.dday == sToday)
		{
			iLead = GetCharacterIndex(pchar.DLCO.dleader);
			if (iLead >= 0)
			{
				if (CheckAttribute(&characters[iLead], "DLCO.deserter"))
				{
					if (sti(characters[iLead].index) != sti(chr.index))
					{
						Map_ReleaseQuestEncounter(chr.id);
						chr.DLCO.state = "withleader";
						chr.DLCO.leader = characters[iLead].id;
						DL_CO_Log(chr, DL_CO_T("dl_co_235", "" + GetFullName(&characters[iLead])));
						trace("DL ORDERS: deserter " + chr.id + " follows leader " + characters[iLead].id);
						return;
					}
				}
			}
		}
	}
	pchar.DLCO.dday = sToday;
	pchar.DLCO.dleader = chr.id;
	DL_CO_Pos(chr);
	string sTo = DL_CO_DesertPort(chr);
	if (sTo == "") sTo = chr.DLCO.to;
	DL_CO_Route(chr, sTo);
	DL_CO_Log(chr, DL_CO_T2("dl_co_236", "" + iDebt, "" + DL_CO_Name(sTo)));
	DL_CO_Clue(chr, DL_CO_T("dl_co_237", "" + DL_CO_Name(sTo)), sTo);
	if (sFrom != "") AddSimpleRumourCity(DL_CO_T2("dl_co_238", "" + chr.Ship.Name, "" + DL_CO_Name(sTo)), sFrom, 30, 3, "");
	trace("DL ORDERS: deserter " + chr.id + " debt " + iDebt + " to " + sTo);
}

// Somewhere he is not hostile: pirate havens first, else any friendly colony.
string DL_CO_DesertPort(ref chr)
{
	int iCnt = 0;
	int n;
	string sNot = chr.DLCO.to;
	for (n = 0; n < MAX_COLONIES; n++)
	{
		if (!DL_CO_ColonyOk(n, sNot)) continue;
		iCnt++;
	}
	if (iCnt == 0) return "";
	int iPick = rand(iCnt - 1);
	if (rand(99) < 50)
	{
		for (n = 0; n < MAX_COLONIES; n++)
		{
			if (!DL_CO_ColonyOk(n, sNot)) continue;
			if (colonies[n].nation == "none") continue;
			if (sti(colonies[n].nation) == PIRATE) return colonies[n].id;
		}
	}
	for (n = 0; n < MAX_COLONIES; n++)
	{
		if (!DL_CO_ColonyOk(n, sNot)) continue;
		if (iPick == 0) return colonies[n].id;
		iPick--;
	}
	return "";
}

// A clue: Logbook, rumour in that colony, map marker on it. Remembered as last seen.
void DL_CO_Clue(ref chr, string sWhat, string sCol)
{
	string sMark = "DLCO" + chr.index;
	if (CheckAttribute(chr, "DLCO.seen")) RemoveMapQuestMark(chr.DLCO.seen, sMark);
	chr.DLCO.seen = sCol;
	chr.DLCO.seentext = sWhat;
	chr.DLCO.seenday = "" + GetDataDay() + "/" + GetDataMonth();
	AddMapQuestMark_Minor(sCol, sMark, "");
	AddSimpleRumourCity(DL_CO_T3("dl_co_239", "" + chr.Ship.Name, "" + GetFullName(chr), "" + sWhat), sCol, 20, 3, "");
	AddQuestRecord("DL_CaptainsOrders", "1");
	AddQuestUserData("DL_CaptainsOrders", "sText", DL_CO_T3("dl_co_240", "" + GetFullName(chr), "" + chr.Ship.Name, "" + sWhat));
	trace("DL ORDERS: clue " + chr.id + " " + sWhat);
}

string DL_CO_DesertState(ref chr)
{
	ref ld;
	int iLead;
	if (chr.DLCO.state == "withleader")
	{
		iLead = GetCharacterIndex(chr.DLCO.leader);
		if (iLead < 0) return DL_CO_T("dl_co_241", "");
		ld = &characters[iLead];
		return DL_CO_T2("dl_co_242", "" + GetFullName(ld), "" + DL_CO_DesertState(ld));
	}
	if (CheckAttribute(chr, "DLCO.pirate")) return DL_CO_T2("dl_co_243", "" + chr.DLCO.seentext, "" + chr.DLCO.seenday);
	if (!CheckAttribute(chr, "DLCO.seen")) return DL_CO_T("dl_co_244", "");
	return DL_CO_T2("dl_co_245", "" + chr.DLCO.seentext, "" + chr.DLCO.seenday);
}

int DL_CO_Debt(ref chr)
{
	int d = 0;
	if (CheckAttribute(chr, "DLCO.debt")) d = sti(chr.DLCO.debt);
	if (CheckAttribute(chr, "DLCO.helped")) d = d / 2;
	return d;
}

string DL_CO_DesertText(ref chr)
{
	string s;
	if (chr.DLCO.state == "withleader") return DL_CO_T2("dl_co_246", "" + DL_CO_Who(chr), "" + DL_CO_DesertState(chr));
	s = DL_CO_T2("dl_co_247", "" + GetFullName(chr), "" + DL_CO_Debt(chr));
	if (CheckAttribute(chr, "DLCO.surprise"))
	{
		if (chr.DLCO.surprise == "cargo") s = s + " " + DL_CO_T("dl_co_248", "");
		if (chr.DLCO.surprise == "mutiny") s = s + " " + DL_CO_T("dl_co_249", "");
	}
	if (CheckAttribute(chr, "DLCO.helped")) s = s + " " + DL_CO_T("dl_co_250", "");
	int iFol = DL_CO_Followers(chr);
	if (iFol > 0) s = s + " " + DL_CO_T("dl_co_251", "" + iFol);
	return s;
}

int DL_CO_Followers(ref chr)
{
	aref ar;
	int n, i, iChr;
	int k = 0;
	if (!CheckAttribute(pchar, "DLCO.list")) return 0;
	makearef(ar, pchar.DLCO.list);
	n = GetAttributesNum(ar);
	for (i = 0; i < n; i++)
	{
		iChr = GetCharacterIndex(GetAttributeValue(GetAttributeN(ar, i)));
		if (iChr < 0) continue;
		if (!CheckAttribute(&characters[iChr], "DLCO.leader")) continue;
		if (characters[iChr].DLCO.leader == chr.id) k++;
	}
	return k;
}

void DL_CO_FillDesert(aref lnk, string sPre, string sExit, bool bAtSea)
{
	ref chr = DL_CO_UiChr();
	bool bHere = bAtSea;
	if (chr.DLCO.state == "wait")
	{
		if (chr.DLCO.to == DL_CO_Here()) bHere = true;
	}
	if (chr.DLCO.state == "withleader") bHere = false;
	if (CheckAttribute(chr, "DLCO.pirate")) bHere = false;
	if (bHere)
	{
		if (sti(pchar.money) >= DL_CO_Debt(chr))
		{
			lnk.l1 = DL_CO_T("dl_co_252", "" + DL_CO_Debt(chr));
			lnk.l1.go = sPre + "DPay";
		}
		if (CheckAttribute(chr, "DLCO.surprise"))
		{
			if (chr.DLCO.surprise == "mutiny")
			{
				lnk.l2 = DL_CO_T("dl_co_253", "");
				lnk.l2.go = sPre + "DMutiny";
			}
		}
	}
	lnk.l9 = DL_CO_T("dl_co_254", "");
	lnk.l9.go = sExit;
}

// Recover the deserter (and the ships that followed him). bFree: no debt (mutiny put down).
void DL_CO_Recover(bool bFree, bool bAtSea)
{
	ref chr = DL_CO_UiChr();
	ref f;
	aref ar;
	int i, n, iChr, iLost;
	int iDebt = DL_CO_Debt(chr);
	pchar.DLCO.ui.msg = DL_CO_T("dl_co_255", "");
	if (!CheckAttribute(chr, "DLCO.deserter")) return;
	if (bFree)
	{
		iDebt = 0;
		iLost = DL_CO_CrewHit(chr, DL_CO_Rnd(10, 25));
		chr.Ship.Crew.Morale = 50;
		DL_CO_Log(chr, DL_CO_T("dl_co_256", "" + iLost));
	}
	if (sti(pchar.money) < iDebt) return;
	AddMoneyToCharacter(pchar, 0 - iDebt);
	string sMark = "DLCO" + chr.index;
	if (CheckAttribute(chr, "DLCO.seen")) RemoveMapQuestMark(chr.DLCO.seen, sMark);
	if (CheckAttribute(chr, "loyality")) chr.loyality = MAX_LOYALITY / 2;
	if (GetCharacterCrewMorale(chr) < 40) chr.Ship.Crew.Morale = 40;
	string sId = chr.id;
	DL_CO_Pos(chr);
	string sPort = DL_CO_Nearest();
	// followers wait at the nearest friendly port as ordinary captains of yours
	makearef(ar, pchar.DLCO.list);
	n = GetAttributesNum(ar);
	for (i = n - 1; i >= 0; i--)
	{
		iChr = GetCharacterIndex(GetAttributeValue(GetAttributeN(ar, i)));
		if (iChr < 0) continue;
		f = &characters[iChr];
		if (!CheckAttribute(f, "DLCO.leader")) continue;
		if (f.DLCO.leader != sId) continue;
		DeleteAttribute(f, "DLCO.leader");
		DeleteAttribute(f, "DLCO.deserter");
		DeleteAttribute(f, "DLCO.wages");
		if (CheckAttribute(f, "loyality")) f.loyality = MAX_LOYALITY / 2;
		f.DLCO.state = "wait";
		f.DLCO.to = sPort;
		f.DLCO.from = sPort;
		f.mapEnc.Name = DL_CO_T2("dl_co_027", "" + GetFullName(f), "" + f.Ship.Name);
		DL_CO_Log(f, DL_CO_T("dl_co_257", "" + DL_CO_Name(sPort)));
	}
	DeleteAttribute(chr, "DLCO.deserter");
	DeleteAttribute(chr, "DLCO.debt");
	DeleteAttribute(chr, "DLCO.wages");
	DeleteAttribute(chr, "DLCO.owed");
	chr.mapEnc.Name = DL_CO_T2("dl_co_027", "" + GetFullName(chr), "" + chr.Ship.Name);
	DL_CO_Log(chr, DL_CO_T("dl_co_258", "" + iDebt));
	if (DL_CO_RejoinBlock(chr) == "")
	{
		DL_CO_Rejoin(chr, "deserter recovered", bAtSea);
		pchar.DLCO.ui.msg = DL_CO_T("dl_co_259", "" + GetFullName(chr));
		return;
	}
	if (sPort != "") DL_CO_Route(chr, sPort);
	pchar.DLCO.ui.msg = DL_CO_T2("dl_co_260", "" + GetFullName(chr), "" + DL_CO_Name(sPort));
}

// Meeting a deserter: what did he get up to? Rolled once.
void DL_CO_DesertSurprise(ref chr)
{
	if (CheckAttribute(chr, "DLCO.surprise")) return;
	int r = rand(99);
	int g, n;
	chr.DLCO.surprise = "none";
	if (r < 35)
	{
		chr.DLCO.surprise = "cargo";
		g = DL_CO_Rnd(GOOD_FOOD + 1, GOOD_CANNON_3 - 1);
		if (g == GOOD_SLAVES) g = GOOD_RUM;
		n = GetGoodQuantityByWeight(g, GetCargoFreeSpace(chr) / 3);
		if (n > 0) AddCharacterGoods(chr, g, n);
		DL_CO_Log(chr, DL_CO_T2("dl_co_261", "" + n, "" + XI_ConvertString(Goods[g].Name)));
	}
	if (r >= 35)
	{
		if (r < 50)
		{
			chr.DLCO.surprise = "mutiny";
			chr.Ship.Crew.Morale = MORALE_MIN;
		}
	}
	trace("DL ORDERS: deserter surprise " + chr.id + " = " + chr.DLCO.surprise);
}

// Lost for good: ship sold, or vanished. Followers go with him.
void DL_CO_Vanish(ref chr, string sWhy)
{
	string sId = chr.id;
	ref f;
	aref ar;
	int i, n, iChr;
	string sMark = "DLCO" + chr.index;
	if (CheckAttribute(chr, "DLCO.seen")) RemoveMapQuestMark(chr.DLCO.seen, sMark);
	DL_CO_Log(chr, sWhy);
	if (CheckAttribute(pchar, "DLCO.list"))
	{
		makearef(ar, pchar.DLCO.list);
		n = GetAttributesNum(ar);
		for (i = n - 1; i >= 0; i--)
		{
			iChr = GetCharacterIndex(GetAttributeValue(GetAttributeN(ar, i)));
			if (iChr < 0) continue;
			f = &characters[iChr];
			if (!CheckAttribute(f, "DLCO.leader")) continue;
			if (f.DLCO.leader != sId) continue;
			DL_CO_Gone(f);
		}
	}
	Map_ReleaseQuestEncounter(sId);
	DL_CO_Gone(chr);
}

void DL_CO_Gone(ref chr)
{
	DeleteAttribute(pchar, "DLCO.list.c" + chr.index);
	DL_CO_ClearAway(chr);
	DeleteAttribute(chr, "DLCO");
	DL_CO_CapMark(chr);
	DL_CO_CapClose(chr, DL_CO_T("dl_co_262", ""));
	chr.LifeDay = 0;
	SaveCurrentNpcQuestDateParam(chr, "LifeTimeCreate");
	chr.Ship.Type = SHIP_NOTUSED;
	trace("DL ORDERS: gone " + chr.id);
}

void DL_CO_FollowerTick(ref chr)
{
	int iLead = GetCharacterIndex(chr.DLCO.leader);
	if (iLead >= 0)
	{
		if (CheckAttribute(&characters[iLead], "DLCO.deserter")) return;
	}
	// leader recovered or gone without taking him along: he gives up and waits at a port
	DeleteAttribute(chr, "DLCO.leader");
	DL_CO_Pos(chr);
	chr.DLCO.state = "wait";
	chr.DLCO.to = DL_CO_Nearest();
	DL_CO_Log(chr, DL_CO_T2("dl_co_263", "" + DL_CO_Name(chr.DLCO.to), "" + DL_CO_Debt(chr)));
	DL_CO_Clue(chr, DL_CO_T("dl_co_023", "" + DL_CO_Name(chr.DLCO.to)), chr.DLCO.to);
}

// Daily for deserters. true = nothing else to do today.
bool DL_CO_DesertTick(ref chr, string sHere)
{
	int d = GetNpcQuestPastDayParam(chr, "DLCO.dt");
	string sTo;
	// his fate, rolled once a week after the thresholds
	if (GetNpcQuestPastDayParam(chr, "DLCO.wk") >= 7)
	{
		SaveCurrentNpcQuestDateParam(chr, "DLCO.wk");
		if (d >= DLCO_DESERT_GONE)
		{
			if (rand(99) < DLCO_DESERT_WEEKLY)
			{
				DL_CO_Vanish(chr, DL_CO_T("dl_co_264", ""));
				return true;
			}
		}
		if (d >= DLCO_DESERT_PIRATE)
		{
			if (!CheckAttribute(chr, "DLCO.pirate"))
			{
				if (rand(99) < DLCO_DESERT_WEEKLY)
				{
					chr.DLCO.pirate = true;
					chr.nation = PIRATE;
					DeleteAttribute(chr, "AlwaysFriend");
					DeleteAttribute(chr, "Abordage.Enable");
					DeleteAttribute(chr, "DeckDialogNode");
					chr.mapEnc.Name = DL_CO_T2("dl_co_265", "" + GetFullName(chr), "" + chr.Ship.Name);
					DL_CO_Log(chr, DL_CO_T("dl_co_266", ""));
					if (CheckAttribute(chr, "DLCO.seen")) DL_CO_Clue(chr, DL_CO_T("dl_co_267", "" + DL_CO_Name(chr.DLCO.seen)), chr.DLCO.seen);
					return true;
				}
			}
		}
		if (d >= DLCO_DESERT_SELL)
		{
			if (rand(99) < DLCO_DESERT_WEEKLY)
			{
				DL_CO_Vanish(chr, DL_CO_T("dl_co_268", "" + chr.Ship.Name));
				return true;
			}
		}
	}
	// port talk: the harbour master knows about ships that come and go
	if (sHere != "")
	{
		if (sHere == chr.DLCO.to)
		{
			if (chr.DLCO.state == "wait") DL_CO_TellOnce(chr, DL_CO_T("dl_co_269", "" + DL_CO_Name(sHere)));
			else DL_CO_TellOnce(chr, DL_CO_T("dl_co_270", "" + DL_CO_Name(sHere)));
		}
		if (sHere == chr.DLCO.from)
		{
			if (chr.DLCO.state == "sail") DL_CO_TellOnce(chr, DL_CO_T2("dl_co_271", "" + DL_CO_Name(sHere), "" + DL_CO_Name(chr.DLCO.to)));
		}
	}
	// near you on the map: perhaps he is in trouble
	if (IsEntity(&worldMap))
	{
		if (!CheckAttribute(chr, "DLCO.trouble"))
		{
			if (chr.DLCO.state == "sail")
			{
				if (DL_CO_Pos(chr) == 1)
				{
					if (GetDistance2D(stf(pchar.DLCO.px), stf(pchar.DLCO.pz), stf(worldMap.playerShipX), stf(worldMap.playerShipZ)) < DLCO_NEAR)
					{
						chr.DLCO.trouble = true;
						if (rand(99) < 30)
						{
							if (DL_CO_StartFight(chr, DL_CO_FoeNation())) return true;
						}
					}
				}
			}
		}
	}
	// in port a few days, then on to the next haven
	if (chr.DLCO.state == "wait")
	{
		if (!CheckAttribute(chr, "DLCO.dwait")) chr.DLCO.dwait = 3;
		if (GetNpcQuestPastDayParam(chr, "DLCO.t") >= sti(chr.DLCO.dwait))
		{
			sTo = DL_CO_DesertPort(chr);
			if (sTo != "")
			{
				DL_CO_Route(chr, sTo);
				DL_CO_Clue(chr, DL_CO_T2("dl_co_272", "" + DL_CO_Name(chr.DLCO.from), "" + DL_CO_Name(sTo)), chr.DLCO.from);
			}
		}
		return true;
	}
	return false;
}

void DL_CO_TellOnce(ref chr, string sWhat)
{
	string sKey = chr.DLCO.to + "_" + chr.DLCO.state;
	if (CheckAttribute(chr, "DLCO.told"))
	{
		if (chr.DLCO.told == sKey) return;
	}
	chr.DLCO.told = sKey;
	DL_CO_Log(chr, DL_CO_T("dl_co_273", "" + sWhat));
	if (chr.DLCO.state == "wait") DL_CO_Clue(chr, DL_CO_T("dl_co_023", "" + DL_CO_Name(chr.DLCO.to)), chr.DLCO.to);
}

// ---- missions (stage 5): privateering, prizes, treasure, diplomacy, raids, searches, escorts ----
bool DL_CO_ColonyAny(int n, string sHere)
{
	string sId = colonies[n].id;
	if (sId == "") return false;
	if (sId == sHere) return false;
	if (sId == "Panama") return false;
	if (sId == "Tenotchitlan") return false;
	if (sId == "LostShipsCity") return false;
	if (colonies[n].nation == "none") return false;
	if (DL_CO_MapIsland(sId) == "") return false;
	return true;
}

string DL_CO_NatTag(int n)
{
	if (colonies[n].nation == "none") return "";
	int iNat = sti(colonies[n].nation);
	if (DL_CO_Hostile(iNat)) return " " + DL_CO_T("dl_co_274", "" + XI_ConvertString(Nations[iNat].Name));
	return " (" + XI_ConvertString(Nations[iNat].Name) + ")";
}

string DL_CO_MisName(string sMis)
{
	if (sMis == "patrol") return DL_CO_T("dl_co_275", "");
	if (sMis == "treasure") return DL_CO_T("dl_co_276", "");
	if (sMis == "diplo") return DL_CO_T("dl_co_277", "");
	if (sMis == "rdv") return DL_CO_T("dl_co_278", "");
	if (sMis == "search") return DL_CO_T("dl_co_279", "");
	if (sMis == "block") return DL_CO_T("dl_co_280", "");
	if (sMis == "convoy") return DL_CO_T("dl_co_281", "");
	if (sMis == "defend") return DL_CO_T("dl_co_282", "");
	return sMis;
}

string DL_CO_NatName(int iNat)
{
	return XI_ConvertString(Nations[iNat].Name);
}

// 0 avoid, 1 attack, 2 spare (board for the cargo, let the ship go). Default: attack those at war with you.
int DL_CO_Rule(string sRoot, int iNat)
{
	string s = "n" + iNat;
	if (CheckAttribute(pchar, sRoot + "." + s)) return sti(pchar.(sRoot).(s));
	if (DL_CO_Hostile(iNat)) return 1;
	return 0;
}

int DL_CO_ChrRule(ref chr, int iNat)
{
	string s = "n" + iNat;
	if (CheckAttribute(chr, "DLCO.rule." + s)) return sti(chr.DLCO.rule.(s));
	if (DL_CO_Hostile(iNat)) return 1;
	return 0;
}

string DL_CO_RuleName(int r)
{
	if (r == 1) return DL_CO_T("dl_co_283", "");
	if (r == 2) return DL_CO_T("dl_co_284", "");
	return DL_CO_T("dl_co_285", "");
}

string DL_CO_DaysText()
{
	string s = DL_CO_T("dl_co_286", "");
	int i;
	if (DL_CO_UsesRules(pchar.DLCO.ui.mis))
	{
		s = DL_CO_T("dl_co_287", "");
		for (i = 0; i < MAX_NATIONS; i++) s = s + " " + DL_CO_NatName(i) + ": " + DL_CO_RuleName(DL_CO_Rule("DLCO.ui.rule", i)) + ".";
		s = s + " " + DL_CO_T("dl_co_288", "");
	}
	return s;
}

void DL_CO_FillDays(aref lnk, string sPre, string sExit)
{
	string sl;
	int i;
	if (DL_CO_UsesRules(pchar.DLCO.ui.mis))
	{
		for (i = 0; i < MAX_NATIONS; i++)
		{
			sl = "l" + (i + 1);
			lnk.(sl) = DL_CO_T2("dl_co_289", "" + DL_CO_NatName(i), "" + DL_CO_RuleName(DL_CO_Rule("DLCO.ui.rule", i)));
			lnk.(sl).go = sPre + "R" + i;
		}
	}
	lnk.l6 = DL_CO_T("dl_co_290", "");
	lnk.l6.go = sPre + "Days10";
	lnk.l7 = DL_CO_T("dl_co_291", "");
	lnk.l7.go = sPre + "Days20";
	lnk.l8 = DL_CO_T("dl_co_292", "");
	lnk.l8.go = sPre + "Days30";
	if (DL_CO_IsJob(pchar.DLCO.ui.mis))
	{
		lnk.l10 = DL_CO_T("dl_co_293", "");
		lnk.l10.go = sPre + "Days0";
	}
	lnk.l9 = DL_CO_T("dl_co_072", "");
	lnk.l9.go = sExit;
}

void DL_CO_RuleCycle(int iNat)
{
	string s = "n" + iNat;
	int r = DL_CO_Rule("DLCO.ui.rule", iNat) + 1;
	if (r > 2) r = 0;
	pchar.DLCO.ui.rule.(s) = r;
}

// Days chosen: queue the mission.
void DL_CO_DaysChosen(int iDays)
{
	ref chr = DL_CO_UiChr();
	string sCol = pchar.DLCO.ui.a;
	string sMis = pchar.DLCO.ui.mis;
	string s;
	int i;
	if (DL_CO_IsJob(sMis)) DL_CO_EndJob(chr);
	DL_CO_QAdd(chr, sCol, "mis", iDays, sMis);
	if (DL_CO_IsJob(sMis))
	{
		chr.DLCO.job = sMis;
		SaveCurrentNpcQuestDateParam(chr, "DLCO.jr");
		chr.DLCO.jobgain = 0;
	}
	if (DL_CO_UsesRules(sMis))
	{
		for (i = 0; i < MAX_NATIONS; i++)
		{
			s = "n" + i;
			chr.DLCO.rule.(s) = DL_CO_Rule("DLCO.ui.rule", i);
		}
	}
	DeleteAttribute(pchar, "DLCO.ui.wiz");
	DeleteAttribute(pchar, "DLCO.ui.rule");
	DL_CO_QStart(chr);
	string sLen = DL_CO_T("dl_co_294", "" + iDays);
	if (iDays == 0) sLen = DL_CO_T("dl_co_295", "");
	pchar.DLCO.ui.msg = DL_CO_T4("dl_co_296", "" + GetFullName(chr), "" + DL_CO_MisName(sMis), "" + DL_CO_Name(sCol), "" + sLen);
}

void DL_CO_RaidChosen(bool bWait)
{
	ref chr = DL_CO_UiChr();
	string sCol = pchar.DLCO.ui.a;
	if (bWait)
	{
		DL_CO_QAdd(chr, sCol, "mis", 20, "rdv");
		pchar.DLCO.ui.msg = DL_CO_T2("dl_co_297", "" + GetFullName(chr), "" + DL_CO_Name(sCol));
	}
	else
	{
		DL_CO_QAdd(chr, sCol, "mis", 1, "raid");
		pchar.DLCO.ui.msg = DL_CO_T2("dl_co_298", "" + GetFullName(chr), "" + DL_CO_Name(sCol));
	}
	DeleteAttribute(pchar, "DLCO.ui.wiz");
	DL_CO_QStart(chr);
}

// In the waters of chr.DLCO.to: hold position near the town for the mission's days.
void DL_CO_MisStart(ref chr, string sMis, int iDays)
{
	string sCol = chr.DLCO.to;
	float px, pz;
	chr.DLCO.mis = sMis;
	chr.DLCO.from = sCol;
	chr.DLCO.state = "mission";
	chr.DLCO.days = iDays;
	chr.DLCO.misgain = 0;
	chr.DLCO.misdone = 0;
	SaveCurrentNpcQuestDateParam(chr, "DLCO.t");
	if (sMis == "raid")
	{
		DL_CO_Raid(chr);
		chr.DLCO.state = "wait";
		return;
	}
	if (DL_CO_TownPos(sCol))
	{
		chr.DLCO.kspeed = 0.001;
		px = stf(pchar.DLCO.tx) + DL_CO_Rnd(-20, 20);
		pz = stf(pchar.DLCO.tz) + DL_CO_Rnd(-20, 20);
		if (iDays == 0) Map_CreateTraderXZ(px, pz, px + 30.0, pz + 30.0, chr.id, 365);
		else Map_CreateTraderXZ(px, pz, px + 30.0, pz + 30.0, chr.id, iDays + 2);
	}
	DL_CO_Log(chr, DL_CO_T3("dl_co_299", "" + DL_CO_MisName(sMis), "" + DL_CO_Name(sCol), "" + iDays));
}

void DL_CO_MisEnd(ref chr)
{
	if (CheckAttribute(chr, "DLCO.job"))
	{
		if (chr.DLCO.job == chr.DLCO.mis) DL_CO_JobReportNow(chr);
		if (chr.DLCO.job == chr.DLCO.mis) DeleteAttribute(chr, "DLCO.job");
	}
	string sMis = chr.DLCO.mis;
	DeleteAttribute(chr, "DLCO.kspeed");
	Map_ReleaseQuestEncounter(chr.id);
	chr.DLCO.state = "wait";
	DL_CO_Log(chr, DL_CO_T5("dl_co_300", "" + DL_CO_MisName(sMis), "" + DL_CO_Name(chr.DLCO.to), "" + chr.DLCO.misdone, "" + chr.DLCO.misgain, "" + DL_CO_Purse(chr)));
	DeleteAttribute(chr, "DLCO.mis");
}

void DL_CO_Gain(ref chr, int iGold)
{
	string sKind = "other";
	if (CheckAttribute(chr, "DLCO.mis"))
	{
		if (chr.DLCO.mis == "patrol") sKind = "prize";
		if (chr.DLCO.mis == "block") sKind = "prize";
		if (chr.DLCO.mis == "convoy") sKind = "fees";
		if (chr.DLCO.mis == "defend") sKind = "fees";
		if (chr.DLCO.mis == "treasure") sKind = "treasure";
	}
	DL_CO_Earn(chr, iGold, sKind);
	if (CheckAttribute(chr, "DLCO.job"))
	{
		if (!CheckAttribute(chr, "DLCO.jobgain")) chr.DLCO.jobgain = 0;
		chr.DLCO.jobgain = sti(chr.DLCO.jobgain) + iGold;
	}
	chr.DLCOA.purse = DL_CO_Purse(chr) + iGold;
	chr.DLCO.misgain = sti(chr.DLCO.misgain) + iGold;
	chr.DLCO.misdone = sti(chr.DLCO.misdone) + 1;
}

void DL_CO_MisDay(ref chr)
{
	string sMis = chr.DLCO.mis;
	if (sti(chr.DLCO.days) > 0)
	{
		if (GetNpcQuestPastDayParam(chr, "DLCO.t") >= sti(chr.DLCO.days))
		{
			if (sMis == "rdv") DL_CO_Log(chr, DL_CO_T("dl_co_301", "" + DL_CO_Name(chr.DLCO.to)));
			DL_CO_MisEnd(chr);
			return;
		}
	}
	if (sMis == "block") DL_CO_BlockDay(chr);
	if (sMis == "convoy") DL_CO_ConvoyDay(chr);
	if (sMis == "defend") DL_CO_DefendDay(chr);
	if (sMis == "patrol") DL_CO_PatrolDay(chr);
	if (sMis == "treasure") DL_CO_TreasureDay(chr);
	if (sMis == "diplo") DL_CO_DiploDay(chr);
	if (sMis == "search") DL_CO_SearchDay(chr);
}

// Privateering: a sail on the horizon, his rules for her nation decide.
void DL_CO_PatrolDay(ref chr)
{
	if (rand(99) >= DLCO_PATROL_FIND) return;
	int iCol = FindColony(chr.DLCO.to);
	int iNat = rand(MAX_NATIONS - 1);
	if (iCol >= 0)
	{
		if (colonies[iCol].nation != "none")
		{
			if (rand(1) == 0) iNat = sti(colonies[iCol].nation);
		}
	}
	int r = DL_CO_ChrRule(chr, iNat);
	string sWho = DL_CO_T("dl_co_302", "" + DL_CO_NatName(iNat));
	if (iNat == PIRATE) sWho = DL_CO_T("dl_co_303", "");
	trace("DL ORDERS: patrol " + chr.id + " sights " + sWho + ", rule " + r);
	if (r == 0) return;
	int iStr = DL_CO_Strength(chr);
	int iFoe = DL_CO_Rnd(15, 85);
	int iWin = 50 + (iStr - iFoe) / 2;
	if (iWin < 10) iWin = 10;
	if (iWin > 90) iWin = 90;
	int iGold, iShare, iPrize, n, g;
	if (rand(99) >= iWin)
	{
		if (rand(99) < 30)
		{
			DL_CO_Log(chr, DL_CO_T("dl_co_304", "" + sWho));
			return;
		}
		DL_CO_Log(chr, DL_CO_T("dl_co_305", "" + sWho));
		DL_CO_Incident(chr, DL_CO_Rnd(65, 99), false, iNat);
		return;
	}
	DL_CO_Incident(chr, DL_CO_Rnd(0, 50), false, iNat);
	if (!CheckAttribute(chr, "DLCO.state")) return;
	iGold = DL_CO_Rnd(300, 2500) * (8 - GetCharacterShipClass(chr)) / 3;
	g = DL_CO_Rnd(GOOD_FOOD + 1, GOOD_CANNON_3 - 1);
	if (g == GOOD_SLAVES) g = GOOD_SUGAR;
	n = GetGoodQuantityByWeight(g, GetCargoFreeSpace(chr) / 4);
	if (n > 0) AddCharacterGoods(chr, g, n);
	iShare = iGold * DLCO_SHARE / 100;
	DL_CO_Gain(chr, iGold - iShare);
	if (r == 2)
	{
		ChangeCharacterNationReputation(pchar, iNat, -1);
		DL_CO_Log(chr, DL_CO_T5("dl_co_306", "" + sWho, "" + iGold, "" + n, "" + XI_ConvertString(Goods[g].Name), "" + iShare));
		return;
	}
	ChangeCharacterNationReputation(pchar, iNat, -3);
	iPrize = DLCO_PRIZE + GetSummonSkillFromNameSimple(chr, SKILL_LEADERSHIP) / 5;
	if (!DL_CO_MayTake(chr, iNat)) iPrize = 0;
	if (rand(99) < iPrize)
	{
		iGold = DL_CO_Rnd(3000, 15000);
		iShare = iGold * DLCO_SHARE / 100;
		DL_CO_Gain(chr, iGold - iShare);
		DL_CO_Log(chr, DL_CO_T3("dl_co_307", "" + sWho, "" + iGold, "" + iShare));
		return;
	}
	DL_CO_Log(chr, DL_CO_T5("dl_co_308", "" + sWho, "" + iGold, "" + n, "" + XI_ConvertString(Goods[g].Name), "" + iShare));
}

void DL_CO_TreasureDay(ref chr)
{
	int iLost;
	int iChance = DLCO_TREASURE_FIND + GetSummonSkillFromNameSimple(chr, SKILL_FORTUNE) / 10;
	if (rand(99) >= iChance)
	{
		if (rand(99) < 3)
		{
			iLost = DL_CO_CrewHit(chr, DL_CO_Rnd(3, 8));
			DL_CO_Log(chr, DL_CO_T("dl_co_309", "" + iLost));
		}
		return;
	}
	int iGold = DL_CO_Rnd(2000, 12000) + GetSummonSkillFromNameSimple(chr, SKILL_FORTUNE) * 80;
	int iShare = iGold * DLCO_TREASURE_SHARE / 100;
	DL_CO_Gain(chr, iGold);
	chr.DLCO.mythshare = iGold - iShare;
	DL_CO_Log(chr, DL_CO_T4("dl_co_310", "" + iGold, "" + DL_CO_Name(chr.DLCO.to), "" + (iGold - iShare), "" + iShare));
	DL_CO_MisEnd(chr);
}

void DL_CO_DiploDay(ref chr)
{
	int iCol = FindColony(chr.DLCO.to);
	if (iCol < 0) return;
	if (colonies[iCol].nation == "none") return;
	int iNat = sti(colonies[iCol].nation);
	if (DL_CO_Purse(chr) < DLCO_DIPLO_DAY)
	{
		DL_CO_Log(chr, DL_CO_T("dl_co_311", "" + DL_CO_Name(chr.DLCO.to)));
		DL_CO_AskMoney(chr, DLCO_DIPLO_DAY * 5);
		DL_CO_MisEnd(chr);
		return;
	}
	chr.DLCOA.purse = DL_CO_Purse(chr) - DLCO_DIPLO_DAY;
	bool bWar = false;
	if (GetNationRelation2MainCharacter(iNat) == RELATION_ENEMY) bWar = true;
	if (bWar)
	{
		if (rand(99) < 5)
		{
			DL_CO_Log(chr, DL_CO_T("dl_co_312", "" + DL_CO_Name(chr.DLCO.to)));
			DL_CO_Lose(chr, true);
			return;
		}
	}
	if (rand(99) >= 30 + GetSummonSkillFromNameSimple(chr, SKILL_LEADERSHIP) / 3) return;
	ChangeCharacterNationReputation(pchar, iNat, 1);
	chr.DLCO.misdone = sti(chr.DLCO.misdone) + 1;
	DL_CO_Log(chr, DL_CO_T2("dl_co_313", "" + DL_CO_NatName(iNat), "" + DL_CO_Name(chr.DLCO.to)));
	if (bWar)
	{
		if (sti(chr.DLCO.misdone) >= DLCO_DIPLO_PEACE)
		{
			SetNationRelation2MainCharacter(iNat, RELATION_NEUTRAL);
			DL_CO_Log(chr, DL_CO_T("dl_co_314", "" + DL_CO_NatName(iNat)));
			DL_CO_MisEnd(chr);
		}
	}
}

// Harbour raid alone: one throw of the dice against the town's defences.
void DL_CO_Raid(ref chr)
{
	int iCol = FindColony(chr.DLCO.to);
	int iNat = PIRATE;
	if (iCol >= 0)
	{
		if (colonies[iCol].nation != "none") iNat = sti(colonies[iCol].nation);
	}
	int iGold, iShare;
	int iWin = DLCO_RAID_BASE + (DL_CO_Strength(chr) - 50) / 2;
	if (iWin < 5) iWin = 5;
	if (iWin > 60) iWin = 60;
	trace("DL ORDERS: raid " + chr.id + " on " + chr.DLCO.to + ", chance " + iWin);
	ChangeCharacterNationReputation(pchar, iNat, -5);
	if (rand(99) < iWin)
	{
		iGold = DL_CO_Rnd(5000, 30000);
		iShare = iGold * DLCO_SHARE / 100;
		DL_CO_Incident(chr, DL_CO_Rnd(30, 80), false, iNat);
		if (!CheckAttribute(chr, "DLCO.state")) return;
		DL_CO_Gain(chr, iGold - iShare);
		DL_CO_Log(chr, DL_CO_T3("dl_co_315", "" + DL_CO_Name(chr.DLCO.to), "" + iGold, "" + iShare));
		return;
	}
	DL_CO_Log(chr, DL_CO_T("dl_co_316", "" + DL_CO_Name(chr.DLCO.to)));
	DL_CO_Incident(chr, DL_CO_Rnd(80, 105), false, iNat);
}

// Search: sails to the deserter's last known port and asks around.
void DL_CO_FillSearch(aref lnk, string sPre, string sExit)
{
	string sl;
	aref ar;
	ref d;
	int i, n, iChr;
	int k = 0;
	makearef(ar, pchar.DLCO.list);
	n = GetAttributesNum(ar);
	for (i = 0; i < n; i++)
	{
		if (k >= 4) break;
		iChr = GetCharacterIndex(GetAttributeValue(GetAttributeN(ar, i)));
		if (iChr < 0) continue;
		d = &characters[iChr];
		if (!CheckAttribute(d, "DLCO.deserter")) continue;
		k++;
		sl = "l" + k;
		lnk.(sl) = GetFullName(d) + " ('" + d.Ship.Name + "'), " + DL_CO_DesertState(d) + ".";
		lnk.(sl).go = sPre + "S" + k;
		pchar.DLCO.ui.c.(sl) = iChr;
	}
	if (k == 0)
	{
		lnk.l1 = DL_CO_T("dl_co_317", "");
		lnk.l1.go = sExit;
	}
	lnk.l9 = DL_CO_T("dl_co_072", "");
	lnk.l9.go = sExit;
}

void DL_CO_SearchChosen(int k)
{
	string sl = "l" + k;
	ref chr = DL_CO_UiChr();
	ref d;
	pchar.DLCO.ui.msg = DL_CO_T("dl_co_255", "");
	if (!CheckAttribute(pchar, "DLCO.ui.c." + sl)) return;
	d = &characters[sti(pchar.DLCO.ui.c.(sl))];
	string sCol = d.DLCO.to;
	if (CheckAttribute(d, "DLCO.seen")) sCol = d.DLCO.seen;
	chr.DLCO.prey = d.id;
	DL_CO_QAdd(chr, sCol, "mis", 15, "search");
	DL_CO_QStart(chr);
	pchar.DLCO.ui.msg = DL_CO_T3("dl_co_318", "" + GetFullName(chr), "" + DL_CO_Name(sCol), "" + GetFullName(d));
}

void DL_CO_SearchDay(ref chr)
{
	if (!CheckAttribute(chr, "DLCO.prey")) return;
	int iD = GetCharacterIndex(chr.DLCO.prey);
	if (iD < 0) return;
	ref d;
	d = &characters[iD];
	if (!CheckAttribute(d, "DLCO.deserter"))
	{
		DL_CO_Log(chr, DL_CO_T("dl_co_319", "" + GetFullName(d)));
		DL_CO_MisEnd(chr);
		return;
	}
	if (rand(99) >= 25 + GetSummonSkillFromNameSimple(chr, SKILL_LEADERSHIP) / 4) return;
	DL_CO_Clue(d, DL_CO_DesertState(d), d.DLCO.to);
	DL_CO_Log(chr, DL_CO_T2("dl_co_320", "" + GetFullName(d), "" + DL_CO_DesertState(d)));
	if (rand(99) < GetSummonSkillFromNameSimple(chr, SKILL_LEADERSHIP) / 2)
	{
		d.DLCO.dwait = 30;
		DL_CO_Log(chr, DL_CO_T2("dl_co_321", "" + GetFullName(d), "" + DL_CO_Name(d.DLCO.to)));
	}
	DL_CO_MisEnd(chr);
}

// Sub-squadron: an escort sails with another of your captains, adding to his strength.
void DL_CO_FillEscort(aref lnk, string sPre, string sExit)
{
	string sl;
	aref ar;
	ref l;
	int i, n, iChr;
	int k = 0;
	int iMe = sti(pchar.DLCO.ui.who);
	makearef(ar, pchar.DLCO.list);
	n = GetAttributesNum(ar);
	for (i = 0; i < n; i++)
	{
		if (k >= 4) break;
		iChr = GetCharacterIndex(GetAttributeValue(GetAttributeN(ar, i)));
		if (iChr < 0) continue;
		if (iChr == iMe) continue;
		l = &characters[iChr];
		if (CheckAttribute(l, "DLCO.deserter")) continue;
		if (CheckAttribute(l, "DLCO.noship")) continue;
		if (l.DLCO.state == "escort") continue;
		k++;
		sl = "l" + k;
		lnk.(sl) = DL_CO_Who(l) + ", " + DL_CO_StateText(l) + ".";
		lnk.(sl).go = sPre + "E" + k;
		pchar.DLCO.ui.c.(sl) = iChr;
	}
	if (k == 0)
	{
		lnk.l1 = DL_CO_T("dl_co_322", "");
		lnk.l1.go = sExit;
	}
	lnk.l9 = DL_CO_T("dl_co_072", "");
	lnk.l9.go = sExit;
}

void DL_CO_EscortChosen(int k)
{
	string sl = "l" + k;
	ref chr = DL_CO_UiChr();
	ref l;
	pchar.DLCO.ui.msg = DL_CO_T("dl_co_255", "");
	if (!CheckAttribute(pchar, "DLCO.ui.c." + sl)) return;
	l = &characters[sti(pchar.DLCO.ui.c.(sl))];
	Map_ReleaseQuestEncounter(chr.id);
	DL_CO_QClear(chr);
	DeleteAttribute(chr, "DLCO.follow");
	DeleteAttribute(chr, "DLCO.final");
	chr.DLCO.state = "escort";
	chr.DLCO.leader2 = l.id;
	chr.DLCO.leadname = GetFullName(l);
	if (!CheckAttribute(l, "DLCO.escorts")) l.DLCO.escorts = 0;
	l.DLCO.escorts = sti(l.DLCO.escorts) + 1;
	DL_CO_Log(chr, DL_CO_T("dl_co_323", "" + GetFullName(l)));
	pchar.DLCO.ui.msg = DL_CO_T2("dl_co_324", "" + GetFullName(chr), "" + GetFullName(l));
}

void DL_CO_EscortTick(ref chr)
{
	int iLead = GetCharacterIndex(chr.DLCO.leader2);
	bool bOk = false;
	if (iLead >= 0)
	{
		if (CheckAttribute(&characters[iLead], "DLCO.state"))
		{
			if (!CheckAttribute(&characters[iLead], "DLCO.deserter")) bOk = true;
		}
	}
	if (bOk)
	{
		chr.DLCO.to = characters[iLead].DLCO.to;
		chr.DLCO.from = characters[iLead].DLCO.from;
		return;
	}
	// leader back with you, lost or deserted: he makes for the nearest friendly port
	DL_CO_Pos(chr);
	chr.DLCO.state = "wait";
	DeleteAttribute(chr, "DLCO.leader2");
	string sPort = DL_CO_Nearest();
	if (sPort == "") sPort = chr.DLCO.to;
	chr.DLCO.to = sPort;
	DL_CO_Route(chr, sPort);
	DL_CO_Log(chr, DL_CO_T("dl_co_325", "" + DL_CO_Name(sPort)));
}

void DL_CO_LeaveEscort(ref chr)
{
	if (chr.DLCO.state != "escort") return;
	int iLead = GetCharacterIndex(chr.DLCO.leader2);
	if (iLead >= 0)
	{
		if (CheckAttribute(&characters[iLead], "DLCO.escorts")) characters[iLead].DLCO.escorts = sti(characters[iLead].DLCO.escorts) - 1;
	}
	DeleteAttribute(chr, "DLCO.leader2");
	chr.DLCO.state = "wait";
}

// ---- reports: Speak Aloud overview, a Logbook page per captain, map marks ------------
string DL_CO_Brief(ref chr)
{
	string s = GetFullName(chr) + " ('" + chr.Ship.Name + "'): ";
	if (!CheckAttribute(chr, "DLCO.state"))
	{
		s = s + DL_CO_T("dl_co_326", "");
		if (DL_CO_AutoOn(chr)) s = s + DL_CO_T("dl_co_327", "");
		return s + DL_CO_T("dl_co_328", "" + DL_CO_Purse(chr));
	}
	s = s + DL_CO_StateText(chr);
	if (CheckAttribute(chr, "DLCO.job")) s = s + DL_CO_T("dl_co_329", "" + DL_CO_JobName(chr.DLCO.job));
	if (DL_CO_QCount(chr) > 0) s = s + DL_CO_T("dl_co_330", "" + DL_CO_QCount(chr));
	if (DL_CO_Purse(chr) > 0) s = s + DL_CO_T("dl_co_331", "" + DL_CO_Purse(chr));
	if (DL_CO_Remitted(chr) > 0) s = s + DL_CO_T("dl_co_332", "" + DL_CO_Remitted(chr));
	if (DL_CO_Owed(chr) > 0) s = s + DL_CO_T("dl_co_333", "" + DL_CO_Owed(chr));
	if (CheckAttribute(chr, "DLCO.deserter")) s = s + DL_CO_T("dl_co_334", "" + DL_CO_Debt(chr));
	s = s + ".";
	if (CheckAttribute(chr, "DLCO.ev.e0")) s = s + " " + DL_CO_T("dl_co_335", "" + chr.DLCO.ev.e0);
	return s;
}

// The captains the report covers: away, or in the squadron with autonomy. iN-th one (0 based), -1 when none.
int DL_CO_ReportNth(int iN)
{
	aref ar;
	int i, n, iChr, cn;
	int k = 0;
	if (CheckAttribute(pchar, "DLCO.list"))
	{
		makearef(ar, pchar.DLCO.list);
		n = GetAttributesNum(ar);
		for (i = 0; i < n; i++)
		{
			iChr = GetCharacterIndex(GetAttributeValue(GetAttributeN(ar, i)));
			if (iChr < 0) continue;
			if (!CheckAttribute(&characters[iChr], "DLCO.state")) continue;
			if (k == iN) return iChr;
			k++;
		}
	}
	for (i = 1; i < COMPANION_MAX; i++)
	{
		cn = GetCompanionIndex(pchar, i);
		if (cn < 0) continue;
		if (!DL_CO_AutoOn(&characters[cn])) continue;
		if (k == iN) return cn;
		k++;
	}
	return -1;
}

string DL_CO_ReportAll()
{
	string s = "";
	int i = 0;
	int c = DL_CO_ReportNth(0);
	while (c >= 0)
	{
		s = s + " " + DL_CO_Brief(&characters[c]);
		i++;
		if (i > 12) break;
		c = DL_CO_ReportNth(i);
	}
	if (s == "") return DL_CO_T("dl_co_336", "");
	return DL_CO_T("dl_co_337", "" + s);
}

void DL_CO_FillReport(aref lnk)
{
	string sl;
	int k, c;
	int skip = sti(pchar.DLCO.ui.apage) * 4;
	for (k = 1; k <= 4; k++)
	{
		c = DL_CO_ReportNth(skip + k - 1);
		if (c < 0) break;
		sl = "l" + k;
		lnk.(sl) = GetFullName(&characters[c]) + " ('" + characters[c].Ship.Name + "').";
		lnk.(sl).go = "DL_Orders_P" + k;
		pchar.DLCO.ui.(sl) = c;
		pchar.DLCO.ui.(sl).kind = "away";
		if (!CheckAttribute(&characters[c], "DLCO.state")) pchar.DLCO.ui.(sl).kind = "auto";
	}
	if (DL_CO_ReportNth(skip + 4) >= 0)
	{
		lnk.l5 = DL_CO_T("dl_co_073", "");
		lnk.l5.go = "DL_Orders_RMore";
	}
	lnk.l9 = DL_CO_T("dl_co_090", "");
	lnk.l9.go = "DL_Affairs";
}

string DL_CO_CapStatus(ref chr)
{
	string s = DL_CO_T("dl_co_368", "" + GetQuestBookData()) + " ";
	if (CheckAttribute(chr, "DLCO.state"))
	{
		s = s + DL_CO_Report(chr);
	}
	else
	{
		s = s + DL_CO_T("dl_co_338", "");
		if (DL_CO_AutoOn(chr))
		{
			s = s + " " + DL_CO_T("dl_co_339", "");
			if (DL_CO_AutoCrewOn(chr)) s = s + " " + DL_CO_T("dl_co_340", "");
			s = s + ". " + DL_CO_QualityText(chr);
		}
		s = s + " " + DL_CO_T5("dl_co_341", "" + DL_CO_Purse(chr), "" + DL_CO_FoodDays(chr), "" + makeint(GetHullPercent(chr)), "" + GetCrewQuantity(chr), "" + GetOptCrewQuantity(chr));
	}
	return s;
}

// His own Logbook page: one entry rewritten in place, so it is always current.
void DL_CO_CapLog(ref chr)
{
	string sId = "DL_CO_Cap_" + chr.index;
	string s = DL_CO_CapStatus(chr);
	string sl;
	aref arT;
	int n;
	if (!CheckAttribute(pchar, "QuestInfo." + sId))
	{
		AddQuestRecordEx(sId, "DL_CO_Cap", "1");
		AddQuestUserData(sId, "sText", s);
		AddQuestUserDataForTitle(sId, "sName", DL_CO_T2("dl_co_342", "" + GetFullName(chr), "" + chr.Ship.Name));
		return;
	}
	if (CheckAttribute(pchar, "QuestInfo." + sId + ".Complete"))
	{
		if (sti(pchar.QuestInfo.(sId).Complete) != 0) ReOpenQuestHeader(sId);
	}
	if (!CheckAttribute(pchar, "QuestInfo." + sId + ".Text")) return;
	makearef(arT, pchar.QuestInfo.(sId).Text);
	n = GetAttributesNum(arT);
	if (n < 1) return;
	sl = "l" + (n - 1);
	pchar.QuestInfo.(sId).Text.(sl).UserData = "@<sText>" + s;
	AddQuestUserDataForTitle(sId, "sName", DL_CO_T2("dl_co_342", "" + GetFullName(chr), "" + chr.Ship.Name));
}

void DL_CO_CapClose(ref chr, string sWhy)
{
	string sId = "DL_CO_Cap_" + chr.index;
	string sl;
	aref arT;
	int n;
	if (!CheckAttribute(pchar, "QuestInfo." + sId)) return;
	// back in the squadron but still running his own ship: the page stays open
	if (DL_CO_AutoOn(chr))
	{
		if (IsCompanion(chr))
		{
			DL_CO_CapLog(chr);
			return;
		}
	}
	makearef(arT, pchar.QuestInfo.(sId).Text);
	n = GetAttributesNum(arT);
	if (n > 0)
	{
		sl = "l" + (n - 1);
		pchar.QuestInfo.(sId).Text.(sl).UserData = "@<sText>" + DL_CO_T2("dl_co_343", "" + GetQuestBookData(), "" + sWhy);
	}
	CloseQuestHeader(sId);
}

// A map mark on the colony he is heading for or waiting at (not for deserters, who have their clue mark).
void DL_CO_CapMark(ref chr)
{
	string sKey = "c" + chr.index;
	string sMark = "DLCOcap" + chr.index;
	string sCol = "";
	string st;
	if (CheckAttribute(chr, "DLCO.state"))
	{
		if (!CheckAttribute(chr, "DLCO.deserter"))
		{
			st = chr.DLCO.state;
			if (st == "sail") sCol = chr.DLCO.to;
			if (st == "wait") sCol = chr.DLCO.to;
			if (st == "fix") sCol = chr.DLCO.to;
			if (st == "mission") sCol = chr.DLCO.to;
		}
	}
	if (!CheckAttribute(chr, "DLCO.state")) AoP_RemoveMapMarkByCoords("DLCOship" + chr.index);
	if (CheckAttribute(pchar, "DLCO.mk." + sKey))
	{
		if (pchar.DLCO.mk.(sKey) == sCol) return;
		RemoveMapQuestMark(pchar.DLCO.mk.(sKey), sMark);
		DeleteAttribute(pchar, "DLCO.mk." + sKey);
	}
	if (sCol == "") return;
	AddMapQuestMark_Minor(sCol, sMark, "");
	pchar.DLCO.mk.(sKey) = sCol;
}

void DL_CO_RefreshAll()
{
	aref ar;
	int i, n, iChr;
	if (!CheckAttribute(pchar, "DLCO.list")) return;
	makearef(ar, pchar.DLCO.list);
	n = GetAttributesNum(ar);
	for (i = 0; i < n; i++)
	{
		iChr = GetCharacterIndex(GetAttributeValue(GetAttributeN(ar, i)));
		if (iChr < 0) continue;
		if (!CheckAttribute(&characters[iChr], "DLCO.state")) continue;
		DL_CO_CapMark(&characters[iChr]);
		DL_CO_ShipCheck(&characters[iChr], false);
		DL_CO_CapLog(&characters[iChr]);
	}
}

// ---- jobs (stage 6): ongoing work until recalled ----------------------------------
bool DL_CO_IsJob(string sMis)
{
	if (sMis == "patrol") return true;
	if (sMis == "block") return true;
	if (sMis == "convoy") return true;
	if (sMis == "defend") return true;
	return false;
}

bool DL_CO_UsesRules(string sMis)
{
	if (sMis == "patrol") return true;
	if (sMis == "block") return true;
	return false;
}

// Ship stealing: 0 never, 1 only from nations hostile to you (default), 2 from anyone.
int DL_CO_Steal(ref chr)
{
	if (!CheckAttribute(chr, "DLCOA.steal")) return 1;
	return sti(chr.DLCOA.steal);
}

string DL_CO_StealText(ref chr)
{
	int s = DL_CO_Steal(chr);
	if (s == 0) return DL_CO_T("dl_co_344", "");
	if (s == 2) return DL_CO_T("dl_co_345", "");
	return DL_CO_T("dl_co_346", "");
}

void DL_CO_StealCycle()
{
	ref chr = DL_CO_UiChr();
	int s = DL_CO_Steal(chr) + 1;
	if (s > 2) s = 0;
	chr.DLCOA.steal = s;
	pchar.DLCO.ui.msg = DL_CO_T2("dl_co_347", "" + GetFullName(chr), "" + DL_CO_StealText(chr));
}

bool DL_CO_MayTake(ref chr, int iNat)
{
	int s = DL_CO_Steal(chr);
	if (s == 0) return false;
	if (s == 2) return true;
	return DL_CO_Hostile(iNat);
}

string DL_CO_JobName(string sJob)
{
	if (sJob == "route") return DL_CO_T("dl_co_348", "");
	if (sJob == "logi") return DL_CO_T("dl_co_349", "");
	return DL_CO_MisName(sJob);
}

void DL_CO_JobReportNow(ref chr)
{
	if (!CheckAttribute(chr, "DLCO.job")) return;
	int iGain = 0;
	if (CheckAttribute(chr, "DLCO.jobgain")) iGain = sti(chr.DLCO.jobgain);
	DL_CO_Log(chr, DL_CO_T5("dl_co_350", "" + DL_CO_JobName(chr.DLCO.job), "" + iGain, "" + DL_CO_Purse(chr), "" + makeint(GetHullPercent(chr)), "" + GetCrewQuantity(chr)));
	chr.DLCO.jobgain = 0;
	SaveCurrentNpcQuestDateParam(chr, "DLCO.jr");
}

void DL_CO_JobReport(ref chr)
{
	if (!CheckAttribute(chr, "DLCO.job")) return;
	if (GetNpcQuestPastDayParam(chr, "DLCO.jr") < 7) return;
	DL_CO_JobReportNow(chr);
}

// Four steps there and back; the queue refills itself while the job lasts.
void DL_CO_RouteSteps(ref chr)
{
	string a = chr.DLCO.ra;
	string b = chr.DLCO.rb;
	DL_CO_QAdd(chr, a, "tbuy", -1, b);
	DL_CO_QAdd(chr, b, "tsell", -1, "");
	DL_CO_QAdd(chr, b, "tbuy", -1, a);
	DL_CO_QAdd(chr, a, "tsell", -1, "");
}

// One fight by the dice: true when he wins. Wins cost a little, losses a lot.
bool DL_CO_Duel(ref chr, int iNat, int iFoeMin, int iFoeMax)
{
	int iFoe = DL_CO_Rnd(iFoeMin, iFoeMax);
	int iWin = 50 + (DL_CO_Strength(chr) - iFoe) / 2;
	if (iWin < 10) iWin = 10;
	if (iWin > 90) iWin = 90;
	if (rand(99) < iWin)
	{
		DL_CO_Incident(chr, DL_CO_Rnd(0, 45), false, iNat);
		return true;
	}
	DL_CO_Incident(chr, DL_CO_Rnd(65, 99), false, iNat);
	return false;
}

int DL_CO_AreaNation(ref chr)
{
	int iCol = FindColony(chr.DLCO.to);
	int iNat = rand(MAX_NATIONS - 1);
	if (iCol >= 0)
	{
		if (colonies[iCol].nation != "none")
		{
			if (rand(99) < 60) iNat = sti(colonies[iCol].nation);
		}
	}
	return iNat;
}

// Blockade: sink what the rules say, no loot, a small bounty when the nation is hostile to you.
void DL_CO_BlockDay(ref chr)
{
	if (rand(99) >= DLCO_PATROL_FIND + 10) return;
	int iNat = DL_CO_AreaNation(chr);
	int r = DL_CO_ChrRule(chr, iNat);
	string sWho = DL_CO_T("dl_co_351", "" + DL_CO_NatName(iNat));
	int iGold;
	trace("DL ORDERS: blockade " + chr.id + " sights " + sWho + ", rule " + r);
	if (r == 0) return;
	if (r == 2)
	{
		ChangeCharacterNationReputation(pchar, iNat, -1);
		DL_CO_Log(chr, DL_CO_T2("dl_co_352", "" + sWho, "" + DL_CO_Name(chr.DLCO.to)));
		return;
	}
	if (!DL_CO_Duel(chr, iNat, 15, 80))
	{
		DL_CO_Log(chr, DL_CO_T2("dl_co_353", "" + sWho, "" + DL_CO_Name(chr.DLCO.to)));
		return;
	}
	if (!CheckAttribute(chr, "DLCO.state")) return;
	ChangeCharacterNationReputation(pchar, iNat, -4);
	iGold = 0;
	if (DL_CO_Hostile(iNat)) iGold = DL_CO_Rnd(200, 1200);
	if (iGold > 0) DL_CO_Gain(chr, iGold);
	chr.DLCO.misdone = sti(chr.DLCO.misdone) + 1;
	DL_CO_Log(chr, DL_CO_T3("dl_co_354", "" + sWho, "" + DL_CO_Name(chr.DLCO.to), "" + iGold));
}

// Convoy escort: merchants pay for protection; now and then raiders try their luck.
void DL_CO_ConvoyDay(ref chr)
{
	int iFee = DL_CO_Rnd(100, 500) * (8 - GetCharacterShipClass(chr)) / 4;
	int iNat;
	if (rand(99) < 15)
	{
		iNat = DL_CO_FoeNation();
		if (DL_CO_Duel(chr, iNat, 20, 85))
		{
			if (!CheckAttribute(chr, "DLCO.state")) return;
			iFee = iFee * 3;
			DL_CO_Gain(chr, iFee);
			DL_CO_Log(chr, DL_CO_T2("dl_co_355", "" + DL_CO_FoeText(iNat), "" + iFee));
			return;
		}
		DL_CO_Log(chr, DL_CO_T("dl_co_356", "" + DL_CO_FoeText(iNat)));
		return;
	}
	DL_CO_Gain(chr, iFee);
}

// Defending a colony: raiders turn up now and then; the governor pays and his nation remembers.
void DL_CO_DefendDay(ref chr)
{
	if (rand(99) >= 15) return;
	int iCol = FindColony(chr.DLCO.to);
	int iOwn = PIRATE;
	if (iCol >= 0)
	{
		if (colonies[iCol].nation != "none") iOwn = sti(colonies[iCol].nation);
	}
	int iNat = DL_CO_FoeNation();
	if (iNat == iOwn) iNat = PIRATE;
	int iGold;
	if (DL_CO_Duel(chr, iNat, 20, 85))
	{
		if (!CheckAttribute(chr, "DLCO.state")) return;
		iGold = DL_CO_Rnd(800, 4000);
		DL_CO_Gain(chr, iGold);
		ChangeCharacterNationReputation(pchar, iOwn, 1);
		DL_CO_Log(chr, DL_CO_T3("dl_co_357", "" + DL_CO_FoeText(iNat), "" + DL_CO_Name(chr.DLCO.to), "" + iGold));
		return;
	}
	DL_CO_Log(chr, DL_CO_T2("dl_co_358", "" + DL_CO_FoeText(iNat), "" + DL_CO_Name(chr.DLCO.to)));
}

// Deliver: sells everything in the hold except his own supplies and ammunition.
void DL_CO_SellAll(ref chr, string sCol)
{
	int g, iGain;
	int iTotal = 0;
	for (g = GOOD_POWDER + 1; g < GOOD_CANNON_3; g++)
	{
		if (g == GOOD_FOOD) continue;
		if (g == GOOD_RUM) continue;
		if (g == GOOD_MEDICAMENT) continue;
		if (g == GOOD_SAILCLOTH) continue;
		if (g == GOOD_PLANKS) continue;
		if (GetCargoGoods(chr, g) < 1) continue;
		iGain = DL_CO_Sell(chr, sCol, g);
		iTotal = iTotal + iGain;
	}
	DL_CO_Log(chr, DL_CO_T3("dl_co_359", "" + DL_CO_Name(sCol), "" + iTotal, "" + DL_CO_Purse(chr)));
}

// Fleet logistics: follows the squadron and keeps it stocked from his own hold and purse.
void DL_CO_OrderLogi(bool bAtSea)
{
	ref chr = DL_CO_UiChr();
	DL_CO_OrderFollow(bAtSea);
	chr.DLCO.job = "logi";
	chr.DLCO.jobgain = 0;
	SaveCurrentNpcQuestDateParam(chr, "DLCO.jr");
	pchar.DLCO.ui.msg = DL_CO_T("dl_co_360", "" + GetFullName(chr));
	trace("DL ORDERS: logistics job " + chr.id);
}

int DL_CO_SquadCrew()
{
	int iCrew = 0;
	int cn;
	for (int i = 0; i < COMPANION_MAX; i++)
	{
		cn = GetCompanionIndex(pchar, i);
		if (cn >= 0) iCrew = iCrew + GetCrewQuantity(&characters[cn]);
	}
	return iCrew;
}

// What the squadron should carry of a good for DLCO_SUPPLY_DAYS (and a fighting stock of ammunition and stores).
int DL_CO_SquadTarget(int g)
{
	int iCrew = DL_CO_SquadCrew();
	if (g == GOOD_FOOD) return iCrew * DLCO_SUPPLY_DAYS / 10;
	if (g == GOOD_RUM) return iCrew * DLCO_SUPPLY_DAYS / 20;
	if (g == GOOD_MEDICAMENT) return iCrew / 5;
	if (g == GOOD_POWDER) return iCrew;
	if (g == GOOD_BALLS) return iCrew;
	if (g == GOOD_PLANKS) return iCrew / 4;
	if (g == GOOD_SAILCLOTH) return iCrew / 4;
	return 0;
}

int DL_CO_LogiGood(int i)
{
	if (i == 0) return GOOD_FOOD;
	if (i == 1) return GOOD_RUM;
	if (i == 2) return GOOD_MEDICAMENT;
	if (i == 3) return GOOD_POWDER;
	if (i == 4) return GOOD_BALLS;
	if (i == 5) return GOOD_PLANKS;
	return GOOD_SAILCLOTH;
}

void DL_CO_LogiTick(ref chr, string sHere)
{
	if (!CheckAttribute(chr, "DLCO.job")) return;
	if (chr.DLCO.job != "logi") return;
	if (chr.DLCO.state != "wait") return;
	string sCol = chr.DLCO.to;
	string sDay = "" + GetDataYear() + "_" + GetDataMonth() + "_" + GetDataDay();
	if (CheckAttribute(chr, "DLCO.logiday"))
	{
		if (chr.DLCO.logiday == sDay) return;
	}
	chr.DLCO.logiday = sDay;
	int i, g, iNeed, n, iSpent;
	string sGave = "";
	string sBought = "";
	// hand over what the squadron lacks, when you are in his port
	if (sHere == sCol)
	{
		for (i = 0; i < 7; i++)
		{
			g = DL_CO_LogiGood(i);
			iNeed = DL_CO_SquadTarget(g) - GetSquadronGoods(pchar, g);
			n = GetCargoGoods(chr, g);
			if (n > iNeed) n = iNeed;
			if (n < 1) continue;
			RemoveCharacterGoodsSelf(chr, g, n);
			AddCharacterGoods(pchar, g, n);
			sGave = sGave + " " + n + " " + XI_ConvertString(Goods[g].Name);
		}
		if (sGave != "") DL_CO_Log(chr, DL_CO_T2("dl_co_361", "" + DL_CO_Name(sCol), "" + sGave));
	}
	// restock his own hold for the next time
	iSpent = DL_CO_Purse(chr);
	for (i = 0; i < 7; i++)
	{
		g = DL_CO_LogiGood(i);
		iNeed = DL_CO_SquadTarget(g) - GetCargoGoods(chr, g);
		if (iNeed < 1) continue;
		n = DL_CO_Buy(chr, sCol, g, iNeed);
		if (n > 0) sBought = sBought + " " + n + " " + XI_ConvertString(Goods[g].Name);
	}
	iSpent = iSpent - DL_CO_Purse(chr);
	if (sBought != "") DL_CO_Log(chr, DL_CO_T3("dl_co_362", "" + DL_CO_Name(sCol), "" + sBought, "" + iSpent));
	if (DL_CO_Purse(chr) < 500) DL_CO_AskMoney(chr, 3000);
}

// ---- micro-economy: earnings and remittances ------------------------------------
void DL_CO_Earn(ref chr, int iGold, string sKind)
{
	if (iGold <= 0) return;
	string s = "e_" + sKind;
	if (!CheckAttribute(chr, "DLCOA.earn." + s)) chr.DLCOA.earn.(s) = 0;
	chr.DLCOA.earn.(s) = sti(chr.DLCOA.earn.(s)) + iGold;
	if (!CheckAttribute(chr, "DLCOA.rt.control_year")) SaveCurrentNpcQuestDateParam(chr, "DLCOA.rt");
}

int DL_CO_Earned(ref chr)
{
	aref ar;
	int i, n;
	int iSum = 0;
	if (!CheckAttribute(chr, "DLCOA.earn")) return 0;
	makearef(ar, chr.DLCOA.earn);
	n = GetAttributesNum(ar);
	for (i = 0; i < n; i++) iSum = iSum + sti(GetAttributeValue(GetAttributeN(ar, i)));
	return iSum;
}

int DL_CO_Remitted(ref chr)
{
	if (!CheckAttribute(chr, "DLCOA.remitted")) return 0;
	return sti(chr.DLCOA.remitted);
}

int DL_CO_ShareOf(string sKind)
{
	if (sKind == "e_trade") return DLCO_REMIT_TRADE;
	if (sKind == "e_prize") return DLCO_REMIT_PRIZE;
	if (sKind == "e_fees") return DLCO_REMIT_FEES;
	if (sKind == "e_treasure") return DLCO_REMIT_TREASURE;
	return DLCO_REMIT_OTHER;
}

// Your share of his earnings: monthly by letter of credit, or at once when you meet him (bInPerson).
// A poor or disloyal captain sends less, and may keep a slice for himself.
void DL_CO_Remit(ref chr, bool bInPerson)
{
	if (CheckAttribute(chr, "DLCO.deserter")) return;
	int iEarned = DL_CO_Earned(chr);
	if (iEarned <= 0) return;
	if (!bInPerson)
	{
		if (GetNpcQuestPastDayParam(chr, "DLCOA.rt") < DLCO_REMIT_DAYS) return;
	}
	aref ar;
	int i, n;
	int iDue = 0;
	makearef(ar, chr.DLCOA.earn);
	n = GetAttributesNum(ar);
	for (i = 0; i < n; i++) iDue = iDue + sti(GetAttributeValue(GetAttributeN(ar, i))) * DL_CO_ShareOf(GetAttributeName(GetAttributeN(ar, i))) / 100;
	int q = DL_CO_Quality(chr);
	int iCut = 0;
	if (q < 45) iCut = (45 - q) / 2;
	int iSkim = 0;
	if (CheckAttribute(chr, "loyality"))
	{
		if (sti(chr.loyality) < MAX_LOYALITY / 3)
		{
			if (rand(99) < 50) iSkim = DL_CO_Rnd(10, 25);
		}
	}
	int iPay = iDue - iDue * (iCut + iSkim) / 100;
	int iSpare = DL_CO_Purse(chr) - DLCO_RESERVE;
	if (iPay > iSpare) iPay = iSpare;
	if (iPay <= 0)
	{
		if (!bInPerson) SaveCurrentNpcQuestDateParam(chr, "DLCOA.rt");
		trace("DL ORDERS: remit " + chr.id + ": nothing to spare (purse " + DL_CO_Purse(chr) + ", due " + iDue + ")");
		return;
	}
	int iFee = 0;
	if (!bInPerson) iFee = iPay * DLCO_LETTER_FEE / 100;
	chr.DLCOA.purse = DL_CO_Purse(chr) - iPay;
	AddMoneyToCharacter(pchar, iPay - iFee);
	chr.DLCOA.remitted = DL_CO_Remitted(chr) + iPay - iFee;
	DeleteAttribute(chr, "DLCOA.earn");
	SaveCurrentNpcQuestDateParam(chr, "DLCOA.rt");
	string sHow = DL_CO_T("dl_co_363", "" + iFee);
	if (bInPerson) sHow = DL_CO_T("dl_co_364", "");
	string sNote = "";
	if (iSkim > 0) sNote = " " + DL_CO_T("dl_co_365", "" + iDue);
	if (iSkim == 0)
	{
		if (iCut > 0) sNote = " " + DL_CO_T("dl_co_366", "" + iDue);
	}
	DL_CO_Log(chr, DL_CO_T4("dl_co_367", "" + (iPay - iFee), "" + sHow, "" + iEarned, "" + sNote));
	trace("DL ORDERS: remit " + chr.id + " earned " + iEarned + " due " + iDue + " cut " + iCut + " skim " + iSkim + " paid " + iPay + " fee " + iFee);
}

// ---- map ship: always there, where the calendar says ------------------------------
bool DL_CO_Queued(string sId)
{
	aref encs, at;
	int i, n;
	makearef(encs, worldMap.addQuestEncounters);
	n = GetAttributesNum(encs);
	for (i = 0; i < n; i++)
	{
		at = GetAttributeN(encs, i);
		if (!CheckAttribute(at, "characterID")) continue;
		if (at.characterID == sId) return true;
	}
	return false;
}

// Where the calendar puts him on his straight path, into pchar.DLCO.px/pz.
bool DL_CO_CalcPos(ref chr)
{
	if (!CheckAttribute(chr, "DLCO.path.ex")) return false;
	float fDays = stf(chr.DLCO.days);
	if (fDays < 1.0) fDays = 1.0;
	float f = GetNpcQuestPastDayParam(chr, "DLCO.t") / fDays;
	if (f > 0.95) f = 0.95;
	if (f < 0.0) f = 0.0;
	float sx = stf(chr.DLCO.path.sx);
	float sz = stf(chr.DLCO.path.sz);
	pchar.DLCO.px = sx + (stf(chr.DLCO.path.ex) - sx) * f;
	pchar.DLCO.pz = sz + (stf(chr.DLCO.path.ez) - sz) * f;
	return true;
}

// bLong: the map was closed long enough for the calendar to move him on.
void DL_CO_ShipCheck(ref chr, bool bLong)
{
	string sId = chr.id;
	string sMark = "DLCOship" + chr.index;
	if (!CheckAttribute(chr, "DLCO.state")) return;
	string st = chr.DLCO.state;
	if (CheckAttribute(chr, "DLCO.pirate")) return;
	string sEnc = wdmFindEncounterByCharacterID(sId);
	bool bQueued = DL_CO_Queued(sId);
	bool bPlace = false;
	if (st == "sail")
	{
		if (bLong) bPlace = true;
		if (sEnc == "")
		{
			if (!bQueued) bPlace = true;
		}
	}
	if (bPlace)
	{
		if (DL_CO_CalcPos(chr))
		{
			Map_CreateTraderXZ(stf(pchar.DLCO.px), stf(pchar.DLCO.pz), stf(chr.DLCO.path.ex), stf(chr.DLCO.path.ez), sId, DL_CO_DaysLeft(chr) + 5);
			trace("DL ORDERS: map ship " + sId + " placed at " + pchar.DLCO.px + "," + pchar.DLCO.pz + " (day " + GetNpcQuestPastDayParam(chr, "DLCO.t") + " of " + chr.DLCO.days + ", old encounter '" + sEnc + "', long " + bLong + ")");
			AoP_AddMapMarkByCoords(sMark, stf(pchar.DLCO.px), stf(pchar.DLCO.pz));
			return;
		}
		trace("DL ORDERS: map ship " + sId + " has no path to place it on");
	}
	if (sEnc != "")
	{
		if (CheckAttribute(&worldMap, "encounters." + sEnc + ".x"))
		{
			AoP_AddMapMarkByCoords(sMark, stf(worldMap.encounters.(sEnc).x), stf(worldMap.encounters.(sEnc).z));
			if (IsEntity(&worldMap)) trace("DL ORDERS: map ship " + sId + " is encounter " + sEnc + " at " + worldMap.encounters.(sEnc).x + "," + worldMap.encounters.(sEnc).z + ", state " + st);
			return;
		}
	}
	if (bQueued)
	{
		trace("DL ORDERS: map ship " + sId + " queued, appears when the map loads, state " + st);
		return;
	}
	if (st == "sail") trace("DL ORDERS: WARNING map ship " + sId + " missing, state " + st);
	AoP_RemoveMapMarkByCoords(sMark);
}

// wdmCreateWorldMap, before the queued map ships are created.
void DL_CO_MapOpen()
{
	if (!CheckAttribute(pchar, "DLCO.list")) return;
	int iH = GetQuestPastTimeParam("WordMapEncounters_DailyUpdate");
	bool bLong = false;
	if (iH >= 12) bLong = true;
	trace("DL ORDERS: map open, " + iH + " hours since you left it, " + DL_CO_AwayCount() + " captains away");
	aref ar;
	int i, n, iChr;
	makearef(ar, pchar.DLCO.list);
	n = GetAttributesNum(ar);
	for (i = 0; i < n; i++)
	{
		iChr = GetCharacterIndex(GetAttributeValue(GetAttributeN(ar, i)));
		if (iChr < 0) continue;
		DL_CO_ShipCheck(&characters[iChr], bLong);
	}
}

