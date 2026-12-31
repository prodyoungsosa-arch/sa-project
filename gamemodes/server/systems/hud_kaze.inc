// Datos extra del HUD: armadura, dinero, trabajo, arma, brujula y vehiculo.
// Llamar Hud_Kaze(playerid) ANTES de Hud_Update(playerid).

new g_szKazeInfo[MAX_PLAYERS][320];
new g_szKazeVeh[MAX_PLAYERS][128];

// nombres que usa la interfaz para las imagenes de armas
stock Hud_WeaponName(weapon, dest[], size)
{
	static const names[47][20] = {
		"", "MANOPLA", "GOLFCLUB", "NIGHTSTICK", "NAVAJA", "BATE", "", "PALO DE BILLAR", "", "",
		"", "", "", "", "", "", "GRANADA", "GRANADA DE HUMO", "MOLOTOV", "",
		"", "", "PISTOLA", "PISTOLA SILENCIADA", "PISTOLA PESADA", "ESCOPETA DE CORREDERA", "ESCOPETA RECORTADA", "ESCOPETA DE ASALTO", "MICRO SUBFUSIL", "SUBFUSIL",
		"RIFLE DE ASALTO", "CARABINA", "PISTOLA AUTOMATICA", "MOSQUETE", "RIFLE DE CAZA", "RPG", "HOMINGLAUNCHER", "", "MINIGUN", "STICKYBOMB",
		"", "", "EXTINTOR", "", "", "", "PARACAIDAS"
	};
	dest[0] = EOS;
	if (0 < weapon < sizeof names && names[weapon][0]) format(dest, size, "%s", names[weapon]);
}

stock Hud_VehicleType(model, dest[], size)
{
	dest[0] = EOS;
	switch (model)
	{
		case 417, 425, 447, 460, 469, 476, 487, 488, 497, 511, 512, 513, 519, 520, 548, 553, 563, 577, 592, 593: strcat(dest, "air", size);
		case 430, 446, 452, 453, 454, 472, 473, 484, 493, 595: strcat(dest, "boat", size);
		case 448, 461, 462, 463, 468, 471, 481, 509, 510, 521, 522, 523, 581, 586: strcat(dest, "bike", size);
		default: strcat(dest, "car", size);
	}
}

stock Hud_Kaze(playerid)
{
	if (!g_bHudReady[playerid]) return;
	// Hud_OnReady vacia g_szHudLast: interfaz recien cargada
	if (!g_szHudLast[playerid][0])
	{
		g_szKazeInfo[playerid][0] = EOS;
		g_szKazeVeh[playerid][0] = EOS;
		CEF_ToggleHudComponent(playerid, HUD_COMPONENT_HEALTH, false);
		CEF_ToggleHudComponent(playerid, HUD_COMPONENT_ARMOUR, false);
		CEF_ToggleHudComponent(playerid, HUD_COMPONENT_AMMO, false);
		CEF_ToggleHudComponent(playerid, HUD_COMPONENT_WEAPON, false);
		CEF_ToggleHudComponent(playerid, HUD_COMPONENT_MONEY, false);
	}
	if (!IsPlaying(playerid)) return;

	static json[320], weapon[48], name[32];
	new Float:armour, hour, minute, second, players;
	GetPlayerArmour(playerid, armour);
	gettime(hour, minute, second);
	for (new i; i < MAX_PLAYERS; i++)
		if (IsPlayerConnected(i) && !IsPlayerNPC(i)) players++;

	new w = _:GetPlayerWeapon(playerid), ammo = GetPlayerAmmo(playerid);
	Hud_WeaponName(w, name, sizeof name);
	if (name[0]) format(weapon, sizeof weapon, "[\"%s\",%d]", name, (w < 16 || w == 46) ? 0 : ammo);
	else strcat((weapon[0] = EOS, weapon), "0", sizeof weapon);

	format(json, sizeof json, "{\"ar\":%d,\"id\":%d,\"t\":\"%02d:%02d\",\"pl\":%d,\"max\":%d,\"cash\":%d,\"bank\":%d,\"job\":\"%s\",\"rank\":%d,\"duty\":%d,\"w\":%s}",
		floatround(armour), playerid, hour, minute, players, GetMaxPlayers(), GetPlayerMoney(playerid),
		CHAR_ACTIVE(playerid)[CHARACTER_iBank], g_szFactions[g_iFaction[playerid]], g_iRank[playerid], g_bDuty[playerid], weapon);
	if (strcmp(json, g_szKazeInfo[playerid]))
	{
		g_szKazeInfo[playerid][0] = EOS;
		strcat(g_szKazeInfo[playerid], json, sizeof g_szKazeInfo[]);
		CEF_EmitEvent(playerid, HUD_BROWSER_ID, "hud:extra", CEF_STR(json));
	}

	new Float:angle, car[64] = "0", v = GetPlayerVehicleID(playerid);
	if (v) GetVehicleZAngle(v, angle);
	else GetPlayerFacingAngle(playerid, angle);
	if (v && GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
	{
		new engine, lights, alarm, doors, bonnet, boot, objective, type[8];
		new Float:health;
		GetVehicleParamsEx(v, engine, lights, alarm, doors, bonnet, boot, objective);
		GetVehicleHealth(v, health);
		Hud_VehicleType(GetVehicleModel(v), type, sizeof type);
		format(car, sizeof car, "[%d,%d,%d,\"%s\",%d,%d]", floatround(Vehicle_Speed(v)), floatround(100.0 - g_fFuelUsed[v]),
			floatround(health / 10.0), type, lights == 1, doors == 1);
	}
	format(json, sizeof json, "{\"h\":%d,\"c\":%s}", (360 - floatround(angle)) % 360, car);
	if (strcmp(json, g_szKazeVeh[playerid]))
	{
		g_szKazeVeh[playerid][0] = EOS;
		strcat(g_szKazeVeh[playerid], json, sizeof g_szKazeVeh[]);
		CEF_EmitEvent(playerid, HUD_BROWSER_ID, "hud:vehicle", CEF_STR(json));
	}
}
