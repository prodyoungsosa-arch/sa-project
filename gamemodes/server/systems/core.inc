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
	new query[400];
	mysql_format(g_hMySQL, query, sizeof query, "UPDATE `characters` SET `job`=%d, `pay_minutes`=%d, `money`=%d, `bank`=%d, `injury`=%d, `hunger`=%d, `thirst`=%d, `faction`=%d, `faction_rank`=%d, `job_xp`=%d, `jail_secs`=%d, `wanted`=%d WHERE `id`=%d",
		g_iPlayerJob[playerid], g_iPayMinutes[playerid], GetPlayerMoney(playerid), CHAR_ACTIVE(playerid)[CHARACTER_iBank], g_iInjury[playerid], g_iHunger[playerid], g_iThirst[playerid],
		g_iFaction[playerid], g_iRank[playerid], g_iJobXP[playerid], g_iJail[playerid], g_iWanted[playerid], CHAR_ACTIVE(playerid)[CHARACTER_iId]);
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
	cache_get_value_name_int(0, "injury", g_iInjury[playerid]);
	cache_get_value_name_int(0, "hunger", g_iHunger[playerid]);
	cache_get_value_name_int(0, "thirst", g_iThirst[playerid]);
	cache_get_value_name_int(0, "faction", g_iFaction[playerid]);
	cache_get_value_name_int(0, "faction_rank", g_iRank[playerid]);
	cache_get_value_name_int(0, "job_xp", g_iJobXP[playerid]);
	cache_get_value_name_int(0, "jail_secs", g_iJail[playerid]);
	cache_get_value_name_int(0, "wanted", g_iWanted[playerid]);
	if (!(0 <= g_iFaction[playerid] <= 4)) g_iFaction[playerid] = 0;
	g_bDataLoaded[playerid] = true;
	Garage_Load(playerid);
	SetPlayerWantedLevel(playerid, g_iWanted[playerid]);
	// desconectarse no sirve para escapar de la carcel ni de las heridas
	if (g_iJail[playerid]) Jail_Apply(playerid);
	else if (g_iInjury[playerid] & INJ_DOWN) Health_SetDown(playerid);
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
	if (!g_bDataLoaded[playerid])
	{
		Inv_ApplyHand(playerid, INV_SLOT_RHAND);
		Inv_ApplyHand(playerid, INV_SLOT_LHAND);
		Inv_ApplyHand(playerid, INV_SLOT_BACK);
		new query[256];
		mysql_format(g_hMySQL, query, sizeof query, "SELECT * FROM `characters` WHERE `id` = %d", CHAR_ACTIVE(playerid)[CHARACTER_iId]);
		mysql_tquery(g_hMySQL, query, "Core_OnExtraLoaded", "ii", playerid, CHAR_ACTIVE(playerid)[CHARACTER_iId]);
		return;
	}
	if (g_iJail[playerid]) Jail_Apply(playerid);
	else if (g_iInjury[playerid] & INJ_DOWN) Health_SetDown(playerid);
	else
	{
		Inv_ApplyHand(playerid, INV_SLOT_RHAND);
		Inv_ApplyHand(playerid, INV_SLOT_LHAND);
		Inv_ApplyHand(playerid, INV_SLOT_BACK);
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
	if (!IsPlaying(playerid))
	{
		SendClientMessage(playerid, COLOR_ERROR, "Primero inicia sesion y entra con tu personaje.");
		return 0;
	}
	if (Dealer_IsBusy(playerid))
	{
		SendClientMessage(playerid, COLOR_ERROR, "Sal primero del concesionario.");
		return 0;
	}
	if ((g_iInjury[playerid] & INJ_DOWN) || g_bCuffed[playerid] || g_iJail[playerid])
	{
		static const allowed[][] = {"b", "me", "do", "s", "hospital", "reporte", "mp", "ayuda", "stats", "admins"};
		for (new i; i < sizeof allowed; i++) if (!strcmp(cmd, allowed[i], true)) return 1;
		SendClientMessage(playerid, COLOR_ERROR, "No puedes hacer eso ahora.");
		return 0;
	}
	return 1;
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
