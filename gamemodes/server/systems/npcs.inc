// Peatones (NPC de open.mp) que caminan y se pueden asaltar
#include "server/systems/npc_paths.inc"

#define ROB_TIME        (6000)
#define ROB_COOLDOWN    (300000)

new const g_iPedSkins[] = {1, 2, 7, 9, 10, 12, 14, 15, 17, 19, 20, 21, 22, 23, 24, 25, 28, 29, 30, 40, 41, 46, 55, 56};

new g_iPedId[PED_COUNT];
new g_iPedPoint[PED_COUNT];
new g_iPedDir[PED_COUNT];
new g_iPedRobbedAt[PED_COUNT];
new g_iPedRobber[PED_COUNT];
new g_iRobbing[MAX_PLAYERS];    // indice del peaton + 1

stock Peds_Init()
{
	new name[MAX_PLAYER_NAME];
	for (new i; i < PED_COUNT; i++)
	{
		format(name, sizeof name, "Peaton_%02d", i + 1);
		g_iPedId[i] = NPC_Create(name);
		g_iPedDir[i] = 1;
		g_iPedRobber[i] = INVALID_PLAYER_ID;
		if (!NPC_IsValid(g_iPedId[i])) { printf("[npc] no se pudo crear %s (revisa max_players)", name); continue; }
		NPC_Spawn(g_iPedId[i]);
		NPC_SetPos(g_iPedId[i], g_fPedPath[i][0][0], g_fPedPath[i][0][1], g_fPedPath[i][0][2]);
		NPC_SetSkin(g_iPedId[i], g_iPedSkins[i % sizeof g_iPedSkins]);
		NPC_SetInvulnerable(g_iPedId[i], true);
	}
}

stock Peds_Exit()
{
	for (new i; i < PED_COUNT; i++) if (NPC_IsValid(g_iPedId[i])) NPC_Destroy(g_iPedId[i]);
}

stock Ped_Walk(i)
{
	if (g_iPedRobber[i] != INVALID_PLAYER_ID) return;
	new next = g_iPedPoint[i] + g_iPedDir[i];
	if (next < 0 || next >= g_iPedLen[i]) g_iPedDir[i] = -g_iPedDir[i], next = g_iPedPoint[i] + g_iPedDir[i];
	g_iPedPoint[i] = next;
	NPC_Move(g_iPedId[i], g_fPedPath[i][next][0], g_fPedPath[i][next][1], g_fPedPath[i][next][2], NPC_MOVE_TYPE_WALK);
}

// cada segundo: reanuda a los que quedaron quietos
stock Peds_Tick()
{
	for (new i; i < PED_COUNT; i++)
		if (NPC_IsValid(g_iPedId[i]) && !NPC_IsMoving(g_iPedId[i])) Ped_Walk(i);
}

stock Ped_Near(playerid, Float:range)
{
	new Float:x, Float:y, Float:z;
	for (new i; i < PED_COUNT; i++)
	{
		if (!NPC_IsValid(g_iPedId[i])) continue;
		NPC_GetPos(g_iPedId[i], x, y, z);
		if (IsPlayerInRangeOfPoint(playerid, range, x, y, z)) return i;
	}
	return -1;
}

stock Rob_Cancel(playerid)
{
	new i = g_iRobbing[playerid] - 1;
	g_iRobbing[playerid] = 0;
	if (i < 0) return;
	Ox_ProgressCancel(playerid);
	g_iPedRobber[i] = INVALID_PLAYER_ID;
	NPC_ClearAnimations(g_iPedId[i]);
}

forward Rob_Finish(playerid, i);
public Rob_Finish(playerid, i)
{
	if (g_iRobbing[playerid] != i + 1 || g_iPedRobber[i] != playerid) return 0;
	new bool:ok = IsPlayerConnected(playerid) && IsPlaying(playerid) && Ped_Near(playerid, 7.0) != -1 && !(g_iInjury[playerid] & INJ_DOWN) && !g_bCuffed[playerid];
	Rob_Cancel(playerid);
	if (!ok) return SendClientMessage(playerid, COLOR_ERROR, "La victima se escapo.");
	new cash = 30 + random(121);
	if (g_iFaction[playerid] == FAC_MAFIA || g_iFaction[playerid] == FAC_GANG) cash += cash / 2;
	GiveCash(playerid, cash);
	SendClientMessageEx(playerid, COLOR_OK, "Le robaste $%d.", cash);
	new slot = Inv_FreePocket(playerid);
	if (slot != -1 && random(100) < 25)
	{
		new const loot[] = {49, 96, 97, 93, 95};
		new item = loot[random(sizeof loot)];
		Inv_SetSlot(playerid, slot, item, 1);
		Inv_AfterChange(playerid, slot);
		SendClientMessageEx(playerid, COLOR_OK, "Ademas tenia: %s.", g_rgeInventoryData[item][g_szItemName]);
	}
	if (random(100) < 50)
	{
		if (g_iWanted[playerid] < 6) g_iWanted[playerid]++;
		SetPlayerWantedLevel(playerid, g_iWanted[playerid]);
		new str[128];
		format(str, sizeof str, "[911] Robo denunciado. Sospechoso: ID %d. Usa /buscados.", playerid);
		Faction_Send(FAC_POLICE, str, true);
		SendClientMessage(playerid, COLOR_ERROR, "La victima aviso a la policia.");
	}
	Core_SaveExtra(playerid);
	return 1;
}

CMD:robar(playerid, params[])
{
	if (g_iRobbing[playerid] || IsCop(playerid) || IsPlayerInAnyVehicle(playerid)) return SendClientMessage(playerid, COLOR_ERROR, "No puedes robar ahora.");
	new item, amount;
	Inv_GetSlot(playerid, INV_SLOT_RHAND, item, amount);
	if (!item || !(1 <= g_rgeInventoryData[item][g_iWeaponID] <= 34)) return SendClientMessage(playerid, COLOR_ERROR, "Necesitas un arma en la mano derecha.");
	new i = Ped_Near(playerid, 4.0);
	if (i == -1) return SendClientMessage(playerid, COLOR_ERROR, "No hay ningun peaton cerca.");
	if (g_iPedRobber[i] != INVALID_PLAYER_ID || (g_iPedRobbedAt[i] && GetTickCount() - g_iPedRobbedAt[i] < ROB_COOLDOWN))
		return SendClientMessage(playerid, COLOR_ERROR, "Esa persona ya no tiene nada.");
	g_iPedRobbedAt[i] = GetTickCount();
	g_iPedRobber[i] = playerid;
	g_iRobbing[playerid] = i + 1;
	NPC_StopMove(g_iPedId[i]);
	NPC_ApplyAnimation(g_iPedId[i], "PED", "handsup", 4.1, false, false, false, true, 0);
	Ox_Progress(playerid, "Asaltando... no te alejes", ROB_TIME);
	SetTimerEx("Rob_Finish", ROB_TIME, false, "ii", playerid, i);
	return 1;
}
