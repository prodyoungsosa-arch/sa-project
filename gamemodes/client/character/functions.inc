#if defined _MODULE_CHARACTER_FUNCTIONS
	#endinput
#endif
#define _MODULE_CHARACTER_FUNCTIONS

stock Character_Reset(playerid)
{
	for (new i; i < CHARACTER_MAX_SLOTS; i++)
	{
		g_rgeCharacterData[playerid][i] = g_rgeCharacterDataEmpty;
		
	}
	
	g_rgiCharacterCount[playerid] = 0;
	g_rgiCharacterActive[playerid] = -1;
	g_rgbCharacterBusy[playerid] = false;
	g_rgbCharacterSpawnPending[playerid] = false;
	g_rgszCharacterDraftName[playerid][0] = EOS;
}

stock bool:Character_IsValidName(const szName[])
{
	new iLen = strlen(szName), iUnderscore = -1;
	if (!(CHARACTER_NAME_MIN <= iLen <= MAX_PLAYER_NAME)) return false;

	for (new i, c; i < iLen; i++)
	{
		c = szName[i];
		if (c == '_')
		{
			if (iUnderscore != -1) return false;
			iUnderscore = i;
		}
		else if (!('a' <= c <= 'z' || 'A' <= c <= 'Z')) return false;
	}
	return 2 <= iUnderscore <= iLen - 3;
}

stock Character_GetFreeSlot(playerid)
{
	for (new i; i < CHARACTER_MAX_SLOTS; i++)
	{
		if (!g_rgeCharacterData[playerid][i][CHARACTER_iId]) return i;
	}
	return -1;
}

stock Character_SlotFromListItem(playerid, iListItem)
{
	for (new i, iIndex; i < CHARACTER_MAX_SLOTS; i++)
	{
		if (!g_rgeCharacterData[playerid][i][CHARACTER_iId]) continue;
		if (iIndex++ == iListItem) return i;
	}
	return -1;
}

stock Character_ShowCreateName(playerid, const szError[] = "")
{
	new szBody[128];
	format(szBody, sizeof szBody, "%s%s", szError, CHARACTER_TEXT_NAME_BODY);
	ShowPlayerDialog(playerid, CHARACTER_DIALOG_NAME, DIALOG_STYLE_INPUT, CHARACTER_TEXT_NAME_TITLE, szBody, CHARACTER_TEXT_ACCEPT, CHARACTER_TEXT_CANCEL);
	return 1;
}

stock Character_ShowCreateGender(playerid)
{
	ShowPlayerDialog(playerid, CHARACTER_DIALOG_GENDER, DIALOG_STYLE_LIST, CHARACTER_TEXT_GENDER_TITLE, CHARACTER_TEXT_GENDER_LIST, CHARACTER_TEXT_ACCEPT, CHARACTER_TEXT_CANCEL);
	return 1;
}

stock Character_ShowMenu(playerid)
{
	if (!g_rgiCharacterCount[playerid]) return Character_ShowCreateName(playerid);

	new szList[CHARACTER_MAX_SLOTS * (MAX_PLAYER_NAME + 2) + 32];
	for (new i; i < CHARACTER_MAX_SLOTS; i++)
	{
		if (!g_rgeCharacterData[playerid][i][CHARACTER_iId]) continue;
		strcat(szList, g_rgeCharacterData[playerid][i][CHARACTER_szName], sizeof szList);
		strcat(szList, "\n", sizeof szList);
	}
	if (g_rgiCharacterCount[playerid] < CHARACTER_MAX_SLOTS) strcat(szList, CHARACTER_TEXT_SELECT_NEW, sizeof szList);

	ShowPlayerDialog(playerid, CHARACTER_DIALOG_SELECT, DIALOG_STYLE_LIST, CHARACTER_TEXT_SELECT_TITLE, szList, CHARACTER_TEXT_ACCEPT, CHARACTER_TEXT_CANCEL);
	return 1;
}

stock Character_Fill(playerid, iSlot, iId, const szName[], iGender)
{
	g_rgeCharacterData[playerid][iSlot] = g_rgeCharacterDataEmpty;
	g_rgeCharacterData[playerid][iSlot][CHARACTER_iId] = iId;
	strmid(g_rgeCharacterData[playerid][iSlot][CHARACTER_szName], szName, 0, strlen(szName), MAX_PLAYER_NAME + 1);
	g_rgeCharacterData[playerid][iSlot][CHARACTER_iGender] = iGender;
	g_rgeCharacterData[playerid][iSlot][CHARACTER_iSkin] = g_rgiCharacterDefaultSkin[iGender];
	g_rgeCharacterData[playerid][iSlot][CHARACTER_iMoney] = CHARACTER_DEFAULT_MONEY;
	g_rgeCharacterData[playerid][iSlot][CHARACTER_iBank] = CHARACTER_DEFAULT_BANK;
	g_rgeCharacterData[playerid][iSlot][CHARACTER_fHealth] = CHARACTER_DEFAULT_HEALTH;
	g_rgeCharacterData[playerid][iSlot][CHARACTER_fArmour] = CHARACTER_DEFAULT_ARMOUR;
	g_rgeCharacterData[playerid][iSlot][CHARACTER_fPosX] = g_rgfCharacterDefaultSpawn[CHARACTER_SPAWN_X];
	g_rgeCharacterData[playerid][iSlot][CHARACTER_fPosY] = g_rgfCharacterDefaultSpawn[CHARACTER_SPAWN_Y];
	g_rgeCharacterData[playerid][iSlot][CHARACTER_fPosZ] = g_rgfCharacterDefaultSpawn[CHARACTER_SPAWN_Z];
	g_rgeCharacterData[playerid][iSlot][CHARACTER_fAngle] = g_rgfCharacterDefaultSpawn[CHARACTER_SPAWN_ANGLE];
}

stock Character_Spawn(playerid, iSlot)
{
	new szCurrent[MAX_PLAYER_NAME + 1];
	GetPlayerName(playerid, szCurrent, sizeof szCurrent);
	if (strcmp(szCurrent, g_rgeCharacterData[playerid][iSlot][CHARACTER_szName]) && SetPlayerName(playerid, g_rgeCharacterData[playerid][iSlot][CHARACTER_szName]) != 1)
	{
		SendClientMessage(playerid, -1, CHARACTER_TEXT_NAME_IN_USE);
		return Character_ShowMenu(playerid);
	}

	g_rgiCharacterActive[playerid] = iSlot;
	g_rgbCharacterSpawnPending[playerid] = true;
	SetSpawnInfo(playerid, NO_TEAM, g_rgeCharacterData[playerid][iSlot][CHARACTER_iSkin],
		g_rgeCharacterData[playerid][iSlot][CHARACTER_fPosX], g_rgeCharacterData[playerid][iSlot][CHARACTER_fPosY],
		g_rgeCharacterData[playerid][iSlot][CHARACTER_fPosZ], g_rgeCharacterData[playerid][iSlot][CHARACTER_fAngle],
		WEAPON_FIST, 0, WEAPON_FIST, 0, WEAPON_FIST, 0);
	TogglePlayerSpectating(playerid, false);
	return 1;
}

stock Character_ApplySpawn(playerid)
{
	new iSlot = g_rgiCharacterActive[playerid];
	if (g_rgbCharacterSpawnPending[playerid])
	{
		g_rgbCharacterSpawnPending[playerid] = false;
		new Float:fHealth = g_rgeCharacterData[playerid][iSlot][CHARACTER_fHealth];
		ResetPlayerMoney(playerid);
		GivePlayerMoney(playerid, g_rgeCharacterData[playerid][iSlot][CHARACTER_iMoney]);
		SetPlayerHealth(playerid, fHealth > 0.0 ? fHealth : CHARACTER_DEFAULT_HEALTH);
		SetPlayerArmour(playerid, g_rgeCharacterData[playerid][iSlot][CHARACTER_fArmour]);
		SetPlayerInterior(playerid, g_rgeCharacterData[playerid][iSlot][CHARACTER_iInterior]);
		SetPlayerVirtualWorld(playerid, g_rgeCharacterData[playerid][iSlot][CHARACTER_iWorld]);
	}
	else SetPlayerHealth(playerid, CHARACTER_DEFAULT_HEALTH);

	SetCameraBehindPlayer(playerid);
	TogglePlayerControllable(playerid, true);
	ShowNotification(playerid, "Boulevard.es", "Bienvenido al servidor, disfruta tu estadia!", "success", 5000, "lc");
}

stock Character_Create(playerid, const szName[], iGender)
{
	new iSlot = Character_GetFreeSlot(playerid);
	if (iSlot == -1 || !(0 <= iGender < sizeof g_rgiCharacterDefaultSkin)) return Character_ShowMenu(playerid);

	new szQuery[DB_QUERY_SIZE];
	mysql_format(g_hMySQL, szQuery, sizeof szQuery,
		"INSERT IGNORE INTO `characters` (`account_id`, `slot`, `name`, `gender`, `skin`, `money`, `bank`, `health`, `armour`, `pos_x`, `pos_y`, `pos_z`, `angle`) \
		VALUES (%d, %d, '%e', %d, %d, %d, %d, %f, %f, %f, %f, %f, %f)",
		g_rgeAccountData[playerid][ACCOUNT_iId], iSlot, szName, iGender, g_rgiCharacterDefaultSkin[iGender],
		CHARACTER_DEFAULT_MONEY, CHARACTER_DEFAULT_BANK, CHARACTER_DEFAULT_HEALTH, CHARACTER_DEFAULT_ARMOUR,
		g_rgfCharacterDefaultSpawn[CHARACTER_SPAWN_X], g_rgfCharacterDefaultSpawn[CHARACTER_SPAWN_Y],
		g_rgfCharacterDefaultSpawn[CHARACTER_SPAWN_Z], g_rgfCharacterDefaultSpawn[CHARACTER_SPAWN_ANGLE]);

	g_rgbCharacterBusy[playerid] = true;
	mysql_tquery(g_hMySQL, szQuery, "Character_OnCreated", "iiisi", playerid, g_rgeAccountData[playerid][ACCOUNT_iId], iSlot, szName, iGender);
	return 1;
}

stock Character_Save(playerid)
{
	new iSlot = g_rgiCharacterActive[playerid];
	if (iSlot == -1 || g_rgbCharacterSpawnPending[playerid]) return;

	new Float:fX, Float:fY, Float:fZ, Float:fAngle, Float:fHealth, Float:fArmour, szQuery[DB_QUERY_SIZE];
	GetPlayerPos(playerid, fX, fY, fZ);
	GetPlayerFacingAngle(playerid, fAngle);
	GetPlayerHealth(playerid, fHealth);
	GetPlayerArmour(playerid, fArmour);

	mysql_format(g_hMySQL, szQuery, sizeof szQuery,
		"UPDATE `characters` SET `skin` = %d, `money` = %d, `bank` = %d, `health` = %f, `armour` = %f, `pos_x` = %f, `pos_y` = %f, `pos_z` = %f, `angle` = %f, `interior` = %d, `world` = %d, `last_played` = NOW() WHERE `id` = %d",
		g_rgeCharacterData[playerid][iSlot][CHARACTER_iSkin], GetPlayerMoney(playerid), g_rgeCharacterData[playerid][iSlot][CHARACTER_iBank],
		fHealth, fArmour, fX, fY, fZ, fAngle, GetPlayerInterior(playerid), GetPlayerVirtualWorld(playerid),
		g_rgeCharacterData[playerid][iSlot][CHARACTER_iId]);
	mysql_tquery(g_hMySQL, szQuery);
}


stock GetNameFormat(playerid)
{
	new szName[64];
	GetPlayerName(playerid, szName, sizeof szName);
	return szName;
}