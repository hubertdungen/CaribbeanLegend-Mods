// DungenLabs Officers in Battle: your navigator can fight the ship and your gunner can fire the guns.
// Settings in Speak Aloud > My own arrangements > My officers in battle.
// The navigator works by handing the flagship to the sea AI (Characters.MainCharacter = "0") with an
// attack task, the gunner by sending the same broadside order the fire key sends from the outside camera.
#define DL_OB_TICK_MS   1500    // how often the officers look around
#define DL_OB_RANGE     1500.0  // enemies further than this are left alone

// Text by language: RESOURCE\INI\texts\<language>\mods\dl_officersbattle\common.ini, #1# takes the value.
string DL_OBT_T(string sKey, string sArg)
{
	return StrReplaceAll(XI_ConvertString(sKey), "#1#", sArg);
}

bool dl_ob_helm = false;  // the navigator has the helm right now
bool dl_ob_taken = false; // you took the helm back, he leaves it to you until the next sea
bool dl_ob_ordered = false; // he follows an order you gave your own ship from the battle menu

int DL_OB_Officer(string sPost)
{
	if (!CheckAttribute(pchar, "Fellows.Passengers." + sPost)) return -1;
	int iOff = sti(pchar.Fellows.Passengers.(sPost));
	if (iOff < 0) return -1;
	if (iOff == nMainCharacterIndex) return -1;
	if (LAi_IsDead(&Characters[iOff])) return -1;
	return iOff;
}

bool DL_OB_On(string sKey)
{
	if (!CheckAttribute(pchar, "DLOB." + sKey)) return false;
	return sti(pchar.DLOB.(sKey)) == 1;
}

void DL_OB_Toggle(string sKey)
{
	if (DL_OB_On(sKey)) pchar.DLOB.(sKey) = 0;
	else pchar.DLOB.(sKey) = 1;
}

string DL_OB_Who(string sPost)
{
	int iOff = DL_OB_Officer(sPost);
	if (iOff < 0) return "";
	return GetFullName(&Characters[iOff]);
}

string DL_OB_Text()
{
	string s = DL_OBT_T("dl_obt_menu", "");
	string sNav = DL_OB_Who("navigator");
	string sGun = DL_OB_Who("cannoner");
	if (sNav == "") s = s + " " + DL_OBT_T("dl_obt_nonav", "");
	else
	{
		if (DL_OB_On("helm")) s = s + " " + DL_OBT_T("dl_obt_nav_fights", sNav);
		else s = s + " " + DL_OBT_T("dl_obt_nav_leaves", sNav);
	}
	if (sGun == "") s = s + " " + DL_OBT_T("dl_obt_nogun", "");
	else
	{
		if (DL_OB_On("guns")) s = s + " " + DL_OBT_T("dl_obt_gun_fires", sGun);
		else s = s + " " + DL_OBT_T("dl_obt_gun_waits", sGun);
	}
	s = s + " " + DL_OBT_T("dl_obt_note", "");
	return s;
}

void DL_OB_Fill(aref lnk)
{
	if (DL_OB_On("helm")) lnk.l1 = DL_OBT_T("dl_obt_l1a", "");
	else lnk.l1 = DL_OBT_T("dl_obt_l1b", "");
	lnk.l1.go = "DL_OB_Helm";
	if (DL_OB_On("guns")) lnk.l2 = DL_OBT_T("dl_obt_l2a", "");
	else lnk.l2 = DL_OBT_T("dl_obt_l2b", "");
	lnk.l2.go = "DL_OB_Guns";
	lnk.l3 = DL_OBT_T("dl_obt_all", "");
	lnk.l3.go = "DL_Affairs_Exit";
}

int DL_OB_Nearest(float fMax)
{
	int i, iShip;
	int iBest = -1;
	float d;
	float fBest = fMax;
	ref rShip;
	for (i = 0; i < iNumShips; i++)
	{
		iShip = Ships[i];
		if (iShip < 0) continue;
		if (iShip == nMainCharacterIndex) continue;
		rShip = GetCharacter(iShip);
		if (LAi_IsDead(rShip)) continue;
		if (CheckAttribute(rShip, "surrendered")) continue;
		if (SeaAI_GetRelation(nMainCharacterIndex, iShip) != RELATION_ENEMY) continue;
		d = Ship_GetDistance2D(pchar, rShip);
		if (d < fBest)
		{
			fBest = d;
			iBest = iShip;
		}
	}
	return iBest;
}

void DL_OB_SeaStart()
{
	dl_ob_helm = false;
	dl_ob_taken = false;
	dl_ob_ordered = false;
	pchar.MainCharacter = "1";
	SetEventHandler("DL_OB_Tick", "DL_OB_Tick", 0);
	PostEvent("DL_OB_Tick", DL_OB_TICK_MS);
}

void DL_OB_SeaEnd()
{
	DL_OB_Release("");
	DelEventHandler("DL_OB_Tick", "DL_OB_Tick");
}

// The navigator takes the helm: the sea AI sails and fights the flagship.
void DL_OB_TakeOver(string sWhy)
{
	if (dl_ob_helm) return;
	dl_ob_helm = true;
	pchar.MainCharacter = "0";
	if (sWhy != "") Log_Info(sWhy);
	trace("DL OFFICERS: navigator takes the helm. " + sWhy);
}

// Give the flagship back to the player.
void DL_OB_Release(string sWhy)
{
	dl_ob_ordered = false;
	if (!dl_ob_helm) return;
	dl_ob_helm = false;
	pchar.MainCharacter = "1";
	pchar.SeaAI.Task = AITASK_NONE;
	DeleteAttribute(pchar, "SeaAI.Task.Target");
	SendMessage(&AISea, "llla", AI_MESSAGE_SHIP_SET_TASK, AITASK_NONE, SECONDARY_TASK, &Characters[nMainCharacterIndex]);
	SendMessage(&AISea, "llla", AI_MESSAGE_SHIP_SET_TASK, AITASK_NONE, PRIMARY_TASK, &Characters[nMainCharacterIndex]);
	if (sWhy != "") Log_Info(sWhy);
	trace("DL OFFICERS: helm back to the player. " + sWhy);
}

// Battle menu orders to your own ship, the same ones a companion takes, while a navigator can take the helm.
bool DL_OB_CanCommand()
{
	if (!bSeaActive) return false;
	if (!DL_OB_On("helm")) return false;
	if (DL_OB_Officer("navigator") < 0) return false;
	return true;
}

// From BI_LaunchCommand, before the order is carried out on your own ship.
void DL_OB_PreOrder(string sCmd)
{
	bool bOrder = false;
	switch (sCmd)
	{
		case "BI_Attack": bOrder = true; break;
		case "BI_Defend": bOrder = true; break;
		case "BI_SailAway": bOrder = true; break;
		case "BI_HeaveToDrift": bOrder = true; break;
		case "BI_SailTowards": bOrder = true; break;
	}
	if (!bOrder) return;
	if (!DL_OB_CanCommand()) return;
	if (sCmd == "BI_SailAway")
	{
		int iFrom = DL_OB_Nearest(DL_OB_RANGE * 2.0);
		if (iFrom >= 0) pchar.SeaAI.Task.Target = iFrom; // vanilla runs from this target, or from the flagship itself
	}
	dl_ob_taken = false;
	dl_ob_ordered = true;
	DL_OB_TakeOver(DL_OBT_T("dl_obt_carry", DL_OB_Who("navigator")));
	trace("DL OFFICERS: order " + sCmd + " to the flagship");
}

// An attack or defend order ends when its target is gone.
bool DL_OB_OrderDone()
{
	if (!CheckAttribute(pchar, "SeaAI.Task")) return true;
	int iTask = sti(pchar.SeaAI.Task);
	if (iTask == AITASK_NONE) return true;
	if (iTask != AITASK_ATTACK)
	{
		if (iTask != AITASK_DEFEND) return false;
	}
	if (!CheckAttribute(pchar, "SeaAI.Task.Target")) return true;
	if (pchar.SeaAI.Task.Target == "") return true;
	int iT = sti(pchar.SeaAI.Task.Target);
	if (iT < 0) return true;
	if (LAi_IsDead(&Characters[iT])) return true;
	if (iTask == AITASK_ATTACK)
	{
		if (CheckAttribute(&Characters[iT], "surrendered")) return true;
		if (SeaAI_GetRelation(nMainCharacterIndex, iT) != RELATION_ENEMY) return true;
	}
	return false;
}

// From ProcessControls: helm or sail keys take the helm back, menus and saves get it back first.
void DL_OB_Control(string sName)
{
	if (!dl_ob_helm) return;
	switch (sName)
	{
		case "Ship_TurnLeft": DL_OB_TakeHelm(); break;
		case "Ship_TurnRight": DL_OB_TakeHelm(); break;
		case "Ship_SailUp": DL_OB_TakeHelm(); break;
		case "Ship_SailDown": DL_OB_TakeHelm(); break;
		case "FireCamera_Set": DL_OB_AimLater(); break;
		case "QuickSave": DL_OB_Release(""); break;
		case "MainMenu": DL_OB_Release(""); break;
		case "MainMenuDouble": DL_OB_Release(""); break;
		case "Interface": DL_OB_Release(""); break;
		case "CharacterShipMenu": DL_OB_Release(""); break;
		case "LogbookMenu": DL_OB_Release(""); break;
		case "ItemsMenu": DL_OB_Release(""); break;
		case "NationsMenu": DL_OB_Release(""); break;
		case "AlchemyKey": DL_OB_Release(""); break;
		case "Tele": DL_OB_Release(""); break;
	}
}

// Right click while the navigator steers: the ship is still his this frame and the aim camera would crash
// the engine (null fire camera). Give the helm back now and switch the camera a moment later.
void DL_OB_AimLater()
{
	dl_ob_taken = true;
	DL_OB_Release("");
	if (!bCanSwitchCameras) return;
	bCanSwitchCameras = false; // the vanilla switch in this same key press does nothing
	DelEventHandler("DL_OB_Aim", "DL_OB_Aim");
	SetEventHandler("DL_OB_Aim", "DL_OB_Aim", 0);
	PostEvent("DL_OB_Aim", 300);
}

void DL_OB_Aim()
{
	DelEventHandler("DL_OB_Aim", "DL_OB_Aim");
	bCanSwitchCameras = true;
	if (!bSeaActive) return;
	if (bAbordageStarted) return;
	SeaCameras_Switch("FireCamera_Set");
}

void DL_OB_TakeHelm()
{
	dl_ob_taken = true;
	DL_OB_Release(DL_OBT_T("dl_obt_back", ""));
}

void DL_OB_Tick()
{
	if (!bSeaActive) return;
	PostEvent("DL_OB_Tick", DL_OB_TICK_MS);
	if (dl_ob_holdcool > 0) dl_ob_holdcool--;
	bool bBusy = false;
	if (bAbordageStarted) bBusy = true;
	if (dialogRun) bBusy = true;
	if (sti(InterfaceStates.Launched)) bBusy = true;
	if (LAi_IsDead(pchar)) bBusy = true;
	if (bBusy)
	{
		DL_OB_Release("");
		return;
	}
	if (dl_ob_ordered)
	{
		if (!DL_OB_OrderDone()) return; // he keeps to your order, at the helm the sea AI fires as well
		dl_ob_ordered = false;
		trace("DL OFFICERS: order done");
	}
	int iEnemy = DL_OB_Nearest(DL_OB_RANGE);
	if (iEnemy < 0)
	{
		if (dl_ob_helm) DL_OB_Release(DL_OBT_T("dl_obt_noenemy", ""));
		return;
	}
	bool bHelm = DL_OB_On("helm");
	if (dl_ob_taken) bHelm = false;
	if (DL_OB_Officer("navigator") < 0) bHelm = false;
	if (SeaCameras.Camera == SEA_CAMERA_FIRE) bHelm = false; // you are aiming: the helm stays yours
	if (bHelm)
	{
		DL_OB_TakeOver(DL_OBT_T("dl_obt_takes", DL_OB_Who("navigator")));
		bool bNew = true;
		if (CheckAttribute(pchar, "SeaAI.Task.Target"))
		{
			if (pchar.SeaAI.Task.Target != "")
			{
				if (sti(pchar.SeaAI.Task.Target) == iEnemy) bNew = false;
			}
		}
		if (bNew)
		{
			Ship_SetTaskAttack(PRIMARY_TASK, nMainCharacterIndex, iEnemy);
			trace("DL OFFICERS: attack " + Characters[iEnemy].id + " at " + makeint(Ship_GetDistance2D(pchar, &Characters[iEnemy])));
		}
		return; // at the helm the sea AI fires the guns as well
	}
	if (dl_ob_helm) DL_OB_Release("");
	if (!DL_OB_On("guns")) return;
	if (DL_OB_Officer("cannoner") < 0) return;
	if (!SeaCameras_isCameraOutside()) return; // you are aiming yourself
	SendMessage(&AISea, "lal", AI_MESSAGE_CANNON_FIRE, &Characters[nMainCharacterIndex], 1);
}

// From Cannon_FireCannon: a ball from the flagship would cross a friendly or neutral ship.
// While your officers handle the guns that gun holds its ball (the shot is lost, nobody of ours is hit).
#define DL_OB_SAFE_WIDTH 30.0   // metres either side of the line of fire
int dl_ob_holdcool = 0;          // ticks before the next "holding fire" message

bool DL_OB_HoldFire(aref chr, float fX, float fZ, float fDir, float fMax)
{
	if (sti(chr.index) != nMainCharacterIndex) return false;
	bool bOfficers = dl_ob_helm;
	if (DL_OB_On("guns"))
	{
		if (DL_OB_Officer("cannoner") >= 0) bOfficers = true;
	}
	if (!bOfficers) return false;
	float dx = sin(fDir);
	float dz = cos(fDir);
	float vx, vz, fAlong, fSide;
	int i, iShip;
	ref rShip;
	for (i = 0; i < iNumShips; i++)
	{
		iShip = Ships[i];
		if (iShip < 0) continue;
		if (iShip == nMainCharacterIndex) continue;
		rShip = GetCharacter(iShip);
		if (LAi_IsDead(rShip)) continue;
		if (SeaAI_GetRelation(nMainCharacterIndex, iShip) == RELATION_ENEMY) continue;
		if (!CheckAttribute(rShip, "Ship.Pos.x")) continue;
		vx = stf(rShip.Ship.Pos.x) - fX;
		vz = stf(rShip.Ship.Pos.z) - fZ;
		fAlong = vx * dx + vz * dz;
		if (fAlong < 0.0) continue;
		if (fAlong > fMax + 40.0) continue;
		fSide = vx * dz - vz * dx;
		if (fSide < 0.0) fSide = 0.0 - fSide;
		if (fSide > DL_OB_SAFE_WIDTH) continue;
		if (dl_ob_holdcool <= 0)
		{
			dl_ob_holdcool = 8;
			Log_Info(DL_OBT_T("dl_obt_hold", rShip.Ship.Name));
			trace("DL OFFICERS: hold fire, " + rShip.id + " in the line at " + makeint(fAlong) + " m");
		}
		return true;
	}
	return false;
}
