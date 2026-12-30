// Utilidades comunes, spawn, muerte y payday
#define COLOR_INFO      0x828BFDFF
#define COLOR_ERROR     0xE05555FF
#define COLOR_OK        0x5FD07AFF
#define COLOR_ME        0xC2A2DAFF
#define COLOR_ADMIN     0xF5B041FF

#define PAYDAY_MINUTES  (60)
#define PAYDAY_AMOUNT   (500)

new const Float:g_fBankPos[3] = {1462.3, -1011.4, 26.8}; // banco de Los Santos (exterior)

new g_iPlayerJob[MAX_PLAYERS];
new g_iPayMinutes[MAX_PLAYERS];
new bool:g_bDataLoaded[MAX_PLAYERS];

stock bool:IsPlaying(playerid)
{
	return Login_IsAuthenticated(playerid) && Inv_HasChar(playerid) && !g_rgbCharacterSpawnPending[playerid];
}

stock SetCash(playerid, amount)
{
	CHAR_ACTIVE(playerid)[CHARACTER_iMoney] = amount;
	ResetPlayerMoney(playerid);
	GivePlayerMoney(playerid, amount);
}

stock GiveCash(playerid, amount) SetCash(playerid, GetPlayerMoney(playerid) + amount);

stock SendNearby(playerid, Float:range, color, const text[])
{
	new Float:x, Float:y, Float:z;
	GetPlayerPos(playerid, x, y, z);
	new world = GetPlayerVirtualWorld(playerid), interior = GetPlayerInterior(playerid);
	for (new i; i < MAX_PLAYERS; i++)
	{
		if (!IsPlayerConnected(i) || !Login_IsAuthenticated(i)) continue;
		if (GetPlayerVirtualWorld(i) != world || GetPlayerInterior(i) != interior) continue;
		if (IsPlayerInRangeOfPoint(i, range, x, y, z)) SendClientMessage(i, color, text);
	}
}

stock Core_SaveExtra(playerid)
{
	if (!g_bDataLoaded[playerid] || !Inv_HasChar(playerid)) return;
	new query[160];
	mysql_format(g_hMySQL, query, sizeof query, "UPDATE `characters` SET `job` = %d, `pay_minutes` = %d, `money` = %d, `bank` = %d WHERE `id` = %d",
		g_iPlayerJob[playerid], g_iPayMinutes[playerid], GetPlayerMoney(playerid), CHAR_ACTIVE(playerid)[CHARACTER_iBank], CHAR_ACTIVE(playerid)[CHARACTER_iId]);
	mysql_tquery(g_hMySQL, query);
}

forward Core_OnExtraLoaded(playerid, iCharId);
public Core_OnExtraLoaded(playerid, iCharId)
{
	if (!IsPlayerConnected(playerid) || !Inv_HasChar(playerid) || CHAR_ACTIVE(playerid)[CHARACTER_iId] != iCharId) return 0;
	new rows;
	cache_get_row_count(rows);
	if (!rows) return 0;
	cache_get_value_name_int(0, "job", g_iPlayerJob[playerid]);
	cache_get_value_name_int(0, "pay_minutes", g_iPayMinutes[playerid]);
	g_bDataLoaded[playerid] = true;
	return 1;
}

stock Core_OnSpawn(playerid)
{
	if (!Inv_HasChar(playerid)) return;
	// rescate: si quedo guardado debajo del mapa, vuelve al spawn inicial
	new Float:x, Float:y, Float:z;
	GetPlayerPos(playerid, x, y, z);
	if (!GetPlayerInterior(playerid) && z < -5.0)
		SetPlayerPos(playerid, g_rgfCharSpawn[0], g_rgfCharSpawn[1], g_rgfCharSpawn[2]);
	// reaplica lo que se lleva en las manos (al entrar y al reaparecer)
	Inv_ApplyHand(playerid, INV_SLOT_RHAND);
	Inv_ApplyHand(playerid, INV_SLOT_LHAND);
	if (!g_bDataLoaded[playerid])
	{
		new query[128];
		mysql_format(g_hMySQL, query, sizeof query, "SELECT `job`, `pay_minutes` FROM `characters` WHERE `id` = %d", CHAR_ACTIVE(playerid)[CHARACTER_iId]);
		mysql_tquery(g_hMySQL, query, "Core_OnExtraLoaded", "ii", playerid, CHAR_ACTIVE(playerid)[CHARACTER_iId]);
	}
}

forward Core_OnMinute();
public Core_OnMinute()
{
	for (new i; i < MAX_PLAYERS; i++)
	{
		if (!IsPlayerConnected(i) || !IsPlaying(i) || !g_bDataLoaded[i]) continue;
		if (++g_iPayMinutes[i] >= PAYDAY_MINUTES)
		{
			g_iPayMinutes[i] = 0;
			CHAR_ACTIVE(i)[CHARACTER_iBank] += PAYDAY_AMOUNT;
			SendClientMessageEx(i, COLOR_OK, "Payday: recibiste $%d en tu cuenta bancaria.", PAYDAY_AMOUNT);
		}
		Core_SaveExtra(i);
	}
}

// bloquea todos los comandos hasta estar dentro del juego con un personaje
public OnPlayerCommandReceived(playerid, cmd[], params[], flags)
{
	if (IsPlaying(playerid)) return 1;
	SendClientMessage(playerid, COLOR_ERROR, "Primero inicia sesion y entra con tu personaje.");
	return 0;
}

// result -1 = el comando no existe
public OnPlayerCommandPerformed(playerid, cmd[], params[], result, flags)
{
	if (result == -1)
	{
		SendClientMessageEx(playerid, COLOR_ERROR, "El comando /%s no existe. Usa /ayuda.", cmd);
		return 0;
	}
	return 1;
}
