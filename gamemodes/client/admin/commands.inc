// Comandos de staff. Niveles: 1 ayudante, 2 moderador, 3 admin, 4 dueno
#define ADMIN_LEVEL(%0) g_rgeAccountData[%0][ACCOUNT_iAdminLevel]
#define REQUIRE_ADMIN(%0) if (ADMIN_LEVEL(playerid) < (%0)) return SendClientMessage(playerid, COLOR_ERROR, "No tienes permiso.")
#define REQUIRE_TARGET(%0) if (!IsPlayerConnected(%0) || !IsPlaying(%0)) return SendClientMessage(playerid, COLOR_ERROR, "Jugador no disponible.")

new bool:g_bAdminVehicle[MAX_VEHICLES + 1];

forward Admin_Kick(playerid, accountid);
public Admin_Kick(playerid, accountid)
{
	if (IsPlayerConnected(playerid) && g_rgeAccountData[playerid][ACCOUNT_iId] == accountid) Kick(playerid);
}

stock Admin_Punish(playerid, target, const reason[], bool:ban)
{
	if (target != playerid && ADMIN_LEVEL(target) >= ADMIN_LEVEL(playerid)) return SendClientMessage(playerid, COLOR_ERROR, "No puedes sancionar a alguien de tu nivel o superior.");
	new str[145];
	format(str, sizeof str, "%s fue %s. Razon: %s", RP_Name(target), ban ? ("baneado") : ("expulsado"), reason);
	SendClientMessageToAll(COLOR_ADMIN, str);
	if (ban)
	{
		new query[128];
		mysql_format(g_hMySQL, query, sizeof query, "UPDATE `accounts` SET `banned` = 1 WHERE `id` = %d", g_rgeAccountData[target][ACCOUNT_iId]);
		mysql_tquery(g_hMySQL, query);
	}
	SetTimerEx("Admin_Kick", 500, false, "ii", target, g_rgeAccountData[target][ACCOUNT_iId]);
	return 1;
}

CMD:kick(playerid, params[])
{
	REQUIRE_ADMIN(2);
	new target, reason[64];
	if (sscanf(params, "us[64]", target, reason)) return SendClientMessage(playerid, COLOR_ERROR, "Uso: /kick [ID] [razon]");
	REQUIRE_TARGET(target);
	return Admin_Punish(playerid, target, reason, false);
}

CMD:ban(playerid, params[])
{
	REQUIRE_ADMIN(3);
	new target, reason[64];
	if (sscanf(params, "us[64]", target, reason)) return SendClientMessage(playerid, COLOR_ERROR, "Uso: /ban [ID] [razon]");
	REQUIRE_TARGET(target);
	return Admin_Punish(playerid, target, reason, true);
}

stock Admin_Teleport(who, to)
{
	new Float:x, Float:y, Float:z;
	GetPlayerPos(to, x, y, z);
	SetPlayerInterior(who, GetPlayerInterior(to));
	SetPlayerVirtualWorld(who, GetPlayerVirtualWorld(to));
	SetPlayerPos(who, x + 1.0, y, z);
}

CMD:ir(playerid, params[])
{
	REQUIRE_ADMIN(1);
	new target;
	if (sscanf(params, "u", target)) return SendClientMessage(playerid, COLOR_ERROR, "Uso: /ir [ID]");
	REQUIRE_TARGET(target);
	Admin_Teleport(playerid, target);
	return 1;
}

CMD:traer(playerid, params[])
{
	REQUIRE_ADMIN(2);
	new target;
	if (sscanf(params, "u", target)) return SendClientMessage(playerid, COLOR_ERROR, "Uso: /traer [ID]");
	REQUIRE_TARGET(target);
	Admin_Teleport(target, playerid);
	return 1;
}

CMD:curar(playerid, params[])
{
	REQUIRE_ADMIN(2);
	new target;
	if (sscanf(params, "u", target)) return SendClientMessage(playerid, COLOR_ERROR, "Uso: /curar [ID]");
	REQUIRE_TARGET(target);
	SetPlayerHealth(target, 100.0);
	SendClientMessage(target, COLOR_OK, "Un admin te ha curado.");
	return 1;
}

CMD:anuncio(playerid, params[])
{
	REQUIRE_ADMIN(2);
	if (!params[0]) return SendClientMessage(playerid, COLOR_ERROR, "Uso: /anuncio [texto]");
	new str[145];
	format(str, sizeof str, "[ANUNCIO] %s", params);
	SendClientMessageToAll(COLOR_ADMIN, str);
	return 1;
}

CMD:veh(playerid, params[])
{
	REQUIRE_ADMIN(3);
	new model, Float:x, Float:y, Float:z, Float:a;
	if (sscanf(params, "d", model) || model < 400 || model > 611) return SendClientMessage(playerid, COLOR_ERROR, "Uso: /veh [400-611]");
	GetPlayerPos(playerid, x, y, z);
	GetPlayerFacingAngle(playerid, a);
	new vehicleid = CreateVehicle(model, x, y, z, a, 1, 1, -1);
	if (vehicleid == INVALID_VEHICLE_ID) return SendClientMessage(playerid, COLOR_ERROR, "No se pudo crear.");
	g_bAdminVehicle[vehicleid] = true;
	LinkVehicleToInterior(vehicleid, GetPlayerInterior(playerid));
	SetVehicleVirtualWorld(vehicleid, GetPlayerVirtualWorld(playerid));
	PutPlayerInVehicle(playerid, vehicleid, 0);
	return 1;
}

CMD:dveh(playerid, params[])
{
	REQUIRE_ADMIN(3);
	new vehicleid = GetPlayerVehicleID(playerid);
	if (!vehicleid || !g_bAdminVehicle[vehicleid]) return SendClientMessage(playerid, COLOR_ERROR, "Sube a un vehiculo creado con /veh.");
	g_bAdminVehicle[vehicleid] = false;
	DestroyVehicle(vehicleid);
	return 1;
}

CMD:darskin(playerid, params[])
{
	REQUIRE_ADMIN(3);
	new target, skin;
	if (sscanf(params, "ud", target, skin) || skin < 0 || skin > 311) return SendClientMessage(playerid, COLOR_ERROR, "Uso: /darskin [ID] [0-311]");
	REQUIRE_TARGET(target);
	SetPlayerSkin(target, skin);
	CHAR_ACTIVE(target)[CHARACTER_iSkin] = skin;
	Character_Save(target);
	SendClientMessageEx(playerid, COLOR_OK, "Skin del ID %d: %d", target, skin);
	return 1;
}

CMD:dardinero(playerid, params[])
{
	REQUIRE_ADMIN(4);
	new target, amount;
	if (sscanf(params, "ud", target, amount) || amount == 0) return SendClientMessage(playerid, COLOR_ERROR, "Uso: /dardinero [ID] [cantidad]");
	REQUIRE_TARGET(target);
	GiveCash(target, amount);
	Core_SaveExtra(target);
	printf("[admin] %s dio $%d a %s", RP_Name(playerid), amount, RP_Name(target));
	SendClientMessageEx(playerid, COLOR_OK, "Diste $%d al ID %d.", amount, target);
	return 1;
}

CMD:darobjeto(playerid, params[])
{
	REQUIRE_ADMIN(4);
	new target, item, amount;
	if (sscanf(params, "udD(1)", target, item, amount) || item < 1 || item >= sizeof g_rgeInventoryData || amount < 1) return SendClientMessage(playerid, COLOR_ERROR, "Uso: /darobjeto [ID] [objeto] [cantidad]");
	REQUIRE_TARGET(target);
	if (CHAR_ACTIVE(target)[CHARACTER_iRightHand]) return SendClientMessage(playerid, COLOR_ERROR, "Tiene la mano derecha ocupada.");
	if (amount > g_rgeInventoryData[item][g_iMaxAmount]) amount = g_rgeInventoryData[item][g_iMaxAmount];
	Inv_SetSlot(target, INV_SLOT_RHAND, item, amount);
	Inv_AfterChange(target, INV_SLOT_RHAND);
	printf("[admin] %s dio objeto %d x%d a %s", RP_Name(playerid), item, amount, RP_Name(target));
	SendClientMessageEx(playerid, COLOR_OK, "Diste %s al ID %d.", g_rgeInventoryData[item][g_szItemName], target);
	return 1;
}

CMD:setadmin(playerid, params[])
{
	if (ADMIN_LEVEL(playerid) < 4 && !IsPlayerAdmin(playerid)) return SendClientMessage(playerid, COLOR_ERROR, "No tienes permiso.");
	new target, level;
	if (sscanf(params, "ud", target, level) || level < 0 || level > 4) return SendClientMessage(playerid, COLOR_ERROR, "Uso: /setadmin [ID] [0-4]");
	REQUIRE_TARGET(target);
	ADMIN_LEVEL(target) = level;
	new query[128];
	mysql_format(g_hMySQL, query, sizeof query, "UPDATE `accounts` SET `admin_level` = %d WHERE `id` = %d", level, g_rgeAccountData[target][ACCOUNT_iId]);
	mysql_tquery(g_hMySQL, query);
	SendClientMessageEx(playerid, COLOR_OK, "ID %d ahora es admin %d.", target, level);
	return 1;
}
