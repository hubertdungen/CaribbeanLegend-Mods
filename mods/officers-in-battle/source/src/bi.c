// DL Officers in Battle: with a navigator who can take the helm, your own ship gets the companion battle orders.
void DL_OB_MainCommands()
{
	if (!DL_OB_CanCommand()) return;
	BattleInterface.Commands.SailTowards.enable = true;
	BattleInterface.Commands.SailAway.enable = true;
	BattleInterface.Commands.HeaveToDrift.enable = true;
	BattleInterface.Commands.Attack.enable = bAttack;
	BattleInterface.Commands.Defend.enable = bDefend;
}
