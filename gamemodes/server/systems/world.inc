// Tienda 24/7, combustible, teletransporte y vuelo
#define DIALOG_SHOP     (7100)
#define DIALOG_HELP     (7101)

new const Float:g_fShopPos[3] = {1833.8, -1842.6, 13.6};
new const Float:g_fGasPos[2][3] = {{1941.7, -1773.0, 13.4}, {1004.0, -937.5, 42.2}};
// objeto, precio
new const g_iShopItems[][2] = {{93, 40}, {94, 120}, {95, 60}, {53, 250}, {96, 10}, {97, 25}, {65, 15}, {49, 5}, {41, 20}, {66, 600}};

new Float:g_fMapMark[MAX_PLAYERS][3];
new g_iFlyTimer[MAX_PLAYERS];

stock World_Init()
{
	CreateDynamicPickup(1274, 1, g_fShopPos[0], g_fShopPos[1], g_fShopPos[2]);
	CreateDynamicMapIcon(g_fShopPos[0], g_fShopPos[1], g_fShopPos[2], 17, 0);
	for (new i; i < sizeof g_fGasPos; i++)
	{
		CreateDynamicMapIcon(g_fGasPos[i][0], g_fGasPos[i][1], g_fGasPos[i][2], 55, 0);
	}
}

stock Fuel_Tick()
{
	for (new i; i < MAX_PLAYERS; i++)
	{
		if (!IsPlayerConnected(i) || IsPlayerNPC(i) || GetPlayerState(i) != PLAYER_STATE_DRIVER) continue;
		new v = GetPlayerVehicleID(i), bool:engine, bool:a, bool:b, bool:c, bool:d, bool:e, bool:f;
		GetVehicleParamsEx(v, engine, a, b, c, d, e, f);
		if (_:engine != 1) continue;
		g_fFuelUsed[v] += 0.02 + Vehicle_Speed(v) * 0.0007;
		if (g_fFuelUsed[v] >= 100.0)
		{
			g_fFuelUsed[v] = 100.0;
			SetVehicleParamsEx(v, false, a, b, c, d, e, f);
			SendClientMessage(i, COLOR_ERROR, "Te quedaste sin combustible.");
		}
	}
}

CMD:cargar(playerid, params[])
{
	new bool:near = false;
	for (new i; i < sizeof g_fGasPos; i++) if (IsPlayerInRangeOfPoint(playerid, 14.0, g_fGasPos[i][0], g_fGasPos[i][1], g_fGasPos[i][2])) near = true;
	if (!near || GetPlayerState(playerid) != PLAYER_STATE_DRIVER) return SendClientMessage(playerid, COLOR_ERROR, "Ve con tu vehiculo a una gasolinera.");
	new v = GetPlayerVehicleID(playerid), cost = floatround(g_fFuelUsed[v] * 2.0, floatround_ceil);
	if (!cost) return SendClientMessage(playerid, COLOR_INFO, "El tanque ya esta lleno.");
	if (cost > GetPlayerMoney(playerid)) return SendClientMessageEx(playerid, COLOR_ERROR, "Llenar cuesta $%d.", cost);
	GiveCash(playerid, -cost);
	g_fFuelUsed[v] = 0.0;
	SendClientMessageEx(playerid, COLOR_OK, "Tanque lleno por $%d.", cost);
	return 1;
}

CMD:tienda(playerid, params[])
{
	if (!IsPlayerInRangeOfPoint(playerid, 4.0, g_fShopPos[0], g_fShopPos[1], g_fShopPos[2])) return SendClientMessage(playerid, COLOR_ERROR, "Tienes que estar en la tienda.");
	new list[512], row[64];
	for (new i; i < sizeof g_iShopItems; i++)
	{
		format(row, sizeof row, "%s\t$%d\n", g_rgeInventoryData[g_iShopItems[i][0]][g_szItemName], g_iShopItems[i][1]);
		strcat(list, row);
	}
	ShowPlayerDialog(playerid, DIALOG_SHOP, DIALOG_STYLE_TABLIST, "Tienda 24/7", list, "Comprar", "Salir");
	return 1;
}

stock Shop_OnDialog(playerid, response, listitem)
{
	if (!response || !IsPlaying(playerid) || !(0 <= listitem < sizeof g_iShopItems)) return 1;
	if (!IsPlayerInRangeOfPoint(playerid, 5.0, g_fShopPos[0], g_fShopPos[1], g_fShopPos[2])) return 1;
	new item = g_iShopItems[listitem][0], price = g_iShopItems[listitem][1];
	if (price > GetPlayerMoney(playerid)) return SendClientMessage(playerid, COLOR_ERROR, "No te alcanza.");
	new slot = Inv_FreePocket(playerid);
	if (g_rgeInventoryData[item][g_iStorageType] != 1 || slot == -1) slot = Inv_FreeHand(playerid);
	if (slot == -1) return SendClientMessage(playerid, COLOR_ERROR, "No tienes lugar.");
	GiveCash(playerid, -price);
	Inv_SetSlot(playerid, slot, item, g_rgeInventoryData[item][g_iDefaultAmount]);
	Inv_AfterChange(playerid, slot);
	Core_SaveExtra(playerid);
	SendClientMessageEx(playerid, COLOR_OK, "Compraste %s.", g_rgeInventoryData[item][g_szItemName]);
	new empty[1];
	return pc_cmd_tienda(playerid, empty);
}

stock World_Teleport(playerid, Float:x, Float:y, Float:z)
{
	SetPlayerInterior(playerid, 0);
	SetPlayerVirtualWorld(playerid, 0);
	if (GetPlayerState(playerid) == PLAYER_STATE_DRIVER) SetVehiclePos(GetPlayerVehicleID(playerid), x, y, z + 2.0);
	else SetPlayerPosFindZ(playerid, x, y, z + 2.0);
}

stock World_OnMapClick(playerid, Float:x, Float:y, Float:z)
{
	g_fMapMark[playerid][0] = x;
	g_fMapMark[playerid][1] = y;
	g_fMapMark[playerid][2] = z;
	if (g_bAdminDuty[playerid] && IsPlaying(playerid)) World_Teleport(playerid, x, y, z);
}

CMD:tp(playerid, params[])
{
	if (g_rgeAccountData[playerid][ACCOUNT_iAdminLevel] < 2) return SendClientMessage(playerid, COLOR_ERROR, "No tienes permiso.");
	if (g_fMapMark[playerid][0] == 0.0 && g_fMapMark[playerid][1] == 0.0) return SendClientMessage(playerid, COLOR_ERROR, "Marca un punto en el mapa primero.");
	World_Teleport(playerid, g_fMapMark[playerid][0], g_fMapMark[playerid][1], g_fMapMark[playerid][2]);
	return 1;
}

CMD:aduty(playerid, params[])
{
	if (g_rgeAccountData[playerid][ACCOUNT_iAdminLevel] < 2) return SendClientMessage(playerid, COLOR_ERROR, "No tienes permiso.");
	g_bAdminDuty[playerid] = !g_bAdminDuty[playerid];
	SetPlayerHealth(playerid, 100.0);
	if (!g_bAdminDuty[playerid]) Fly_Stop(playerid);
	SendClientMessage(playerid, COLOR_ADMIN, g_bAdminDuty[playerid] ? ("Modo admin ON: clic en el mapa para ir, /volar.") : ("Modo admin OFF."));
	return 1;
}

stock Fly_Stop(playerid)
{
	if (!g_iFlyTimer[playerid]) return;
	KillTimer(g_iFlyTimer[playerid]);
	g_iFlyTimer[playerid] = 0;
}

forward Fly_Tick(playerid);
public Fly_Tick(playerid)
{
	new KEY:keys, KEY:updown, KEY:leftright, Float:x, Float:y, Float:z, Float:fx, Float:fy, Float:fz;
	GetPlayerKeys(playerid, keys, updown, leftright);
	GetPlayerPos(playerid, x, y, z);
	GetPlayerCameraFrontVector(playerid, fx, fy, fz);
	new Float:speed = (keys & KEY_SPRINT) ? 12.0 : 3.0;
	new ud = _:updown, lr = _:leftright;
	if (ud < 0) x += fx * speed, y += fy * speed, z += fz * speed;
	if (ud > 0) x -= fx * speed, y -= fy * speed, z -= fz * speed;
	if (lr < 0) x -= fy * speed, y += fx * speed;
	if (lr > 0) x += fy * speed, y -= fx * speed;
	if (keys & KEY_JUMP) z += speed;
	if (keys & KEY_CROUCH) z -= speed;
	SetPlayerPos(playerid, x, y, z);
	SetPlayerVelocity(playerid, 0.0, 0.0, 0.02);
}

CMD:volar(playerid, params[])
{
	if (!g_bAdminDuty[playerid]) return SendClientMessage(playerid, COLOR_ERROR, "Activa el modo admin con /aduty.");
	if (g_iFlyTimer[playerid]) { Fly_Stop(playerid); return SendClientMessage(playerid, COLOR_INFO, "Vuelo OFF."); }
	if (IsPlayerInAnyVehicle(playerid)) return 1;
	g_iFlyTimer[playerid] = SetTimerEx("Fly_Tick", 100, true, "i", playerid);
	SendClientMessage(playerid, COLOR_INFO, "Vuelo ON: WASD segun la camara, espacio sube, C baja, Sprint rapido.");
	return 1;
}
