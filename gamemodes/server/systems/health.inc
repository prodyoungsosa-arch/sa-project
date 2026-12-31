// Heridas, inconsciencia, hambre y sed
#define DOWN_WAIT       (60)
#define HOSPITAL_BILL   (200)

new g_iHealthTick;

stock Health_Msg(playerid, const text[]) SendClientMessage(playerid, COLOR_ERROR, text);

stock Health_SetDown(playerid)
{
	g_iInjury[playerid] |= INJ_DOWN;
	g_iDownTime[playerid] = DOWN_WAIT;
	SetPVarInt(playerid, "EstaCrack", 1);
	Inv_Close(playerid);
	Jobs_Stop(playerid);
	ResetPlayerWeapons(playerid);
	SetPlayerHealth(playerid, 30.0);
	ApplyAnimation(playerid, "CRACK", "crckidle2", 4.1, true, false, false, true, 0, SYNC_ALL);
	Health_Msg(playerid, "Estas inconsciente. Pide ayuda (/b) o espera 60 segundos y usa /hospital.");
}

stock Health_Revive(playerid)
{
	g_iInjury[playerid] &= ~INJ_DOWN;
	g_iDownTime[playerid] = 0;
	DeletePVar(playerid, "EstaCrack");
	ClearAnimations(playerid);
	Inv_ApplyHand(playerid, INV_SLOT_RHAND);
	Inv_ApplyHand(playerid, INV_SLOT_LHAND);
	if (g_bCuffed[playerid]) SetCuffed(playerid, true);
}

stock Health_Hospital(playerid)
{
	Health_Revive(playerid);
	g_iInjury[playerid] = 0;
	g_iHunger[playerid] = 20;
	g_iThirst[playerid] = 20;
	SetPlayerInterior(playerid, 0);
	SetPlayerVirtualWorld(playerid, 0);
	SetPlayerPos(playerid, 1172.0, -1323.3, 15.4);
	SetPlayerHealth(playerid, 100.0);
	new bill = CHAR_ACTIVE(playerid)[CHARACTER_iBank] < HOSPITAL_BILL ? CHAR_ACTIVE(playerid)[CHARACTER_iBank] : HOSPITAL_BILL;
	if (bill > 0) CHAR_ACTIVE(playerid)[CHARACTER_iBank] -= bill;
	SendClientMessageEx(playerid, COLOR_INFO, "Te dieron el alta. Factura: $%d.", bill > 0 ? bill : 0);
	Core_SaveExtra(playerid);
}

stock Health_OnDamage(playerid, Float:amount, WEAPON:weaponid, bodypart)
{
	if (!IsPlaying(playerid) || g_bAdminDuty[playerid] || (g_iInjury[playerid] & INJ_DOWN)) return;
	new w = _:weaponid;
	if (((4 <= w <= 9) || (22 <= w <= 38)) && !(g_iInjury[playerid] & INJ_BLEED) && random(100) < 60)
	{
		g_iInjury[playerid] |= INJ_BLEED;
		Health_Msg(playerid, "Estas sangrando. Usa una venda o un botiquin.");
	}
	new bool:fall = (w == 54 && amount >= 20.0);
	if (!(g_iInjury[playerid] & INJ_LEG) && (fall || ((bodypart == 7 || bodypart == 8) && (22 <= w <= 38) && random(100) < 50)))
	{
		g_iInjury[playerid] |= INJ_LEG;
		Health_Msg(playerid, "Te rompiste una pierna. Necesitas una ferula.");
	}
}

stock Health_OnKeys(playerid, KEY:newkeys)
{
	if (!(g_iInjury[playerid] & INJ_LEG) || g_iPainkiller[playerid] || GetPlayerState(playerid) != PLAYER_STATE_ONFOOT) return;
	if (newkeys & (KEY_JUMP | KEY_SPRINT)) ApplyAnimation(playerid, "PED", "FALL_collapse", 4.1, false, true, true, false, 0, SYNC_ALL);
}

// una vez por segundo
stock Health_Tick()
{
	g_iHealthTick++;
	for (new i; i < MAX_PLAYERS; i++)
	{
		if (!IsPlayerConnected(i) || IsPlayerNPC(i) || !IsPlaying(i) || !g_bDataLoaded[i]) continue;
		if (g_iPainkiller[i]) g_iPainkiller[i]--;
		if (g_iInjury[i] & INJ_DOWN)
		{
			if (g_iDownTime[i] && !--g_iDownTime[i]) SendClientMessage(i, COLOR_INFO, "Ya puedes usar /hospital.");
			if (GetPlayerAnimationIndex(i)) ApplyAnimation(i, "CRACK", "crckidle2", 4.1, true, false, false, true, 0, SYNC_ALL);
			continue;
		}
		if (g_bAdminDuty[i]) continue;
		if (!(g_iHealthTick % 60) && g_iHunger[i] < 100) g_iHunger[i]++;
		if (!(g_iHealthTick % 45) && g_iThirst[i] < 100) g_iThirst[i]++;

		new Float:health;
		GetPlayerHealth(i, health);
		new Float:loss = 0.0;
		if ((g_iInjury[i] & INJ_BLEED) && !(g_iHealthTick % 5)) loss += 2.0;
		if ((g_iHunger[i] >= 100 || g_iThirst[i] >= 100) && !(g_iHealthTick % 10)) loss += 2.0;
		if (loss == 0.0) continue;
		if (health - loss <= 5.0) Health_SetDown(i);
		else SetPlayerHealth(i, health - loss);
	}
}

CMD:hospital(playerid, params[])
{
	if (!(g_iInjury[playerid] & INJ_DOWN)) return SendClientMessage(playerid, COLOR_ERROR, "No estas inconsciente.");
	if (g_iDownTime[playerid]) return SendClientMessageEx(playerid, COLOR_ERROR, "Espera %d segundos.", g_iDownTime[playerid]);
	Health_Hospital(playerid);
	return 1;
}
