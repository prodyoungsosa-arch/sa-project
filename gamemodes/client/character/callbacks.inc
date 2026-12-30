#if defined _MODULE_CHARACTER_CALLBACKS
	#endinput
#endif
#define _MODULE_CHARACTER_CALLBACKS

stock Character_OnDialog(playerid, dialogid, response, listitem, const szInput[])
{
	if (!Login_IsAuthenticated(playerid) || g_rgiCharacterActive[playerid] != -1 || g_rgbCharacterBusy[playerid]) return 1;

	switch (dialogid)
	{
		case CHARACTER_DIALOG_SELECT:
		{
			if (!response) return Character_ShowMenu(playerid);

			new iSlot = Character_SlotFromListItem(playerid, listitem);
			if (iSlot == -1) return Character_ShowCreateName(playerid);
			return Character_Spawn(playerid, iSlot);
		}
		case CHARACTER_DIALOG_NAME:
		{
			if (!response) return Character_ShowMenu(playerid);
			if (!Character_IsValidName(szInput)) return Character_ShowCreateName(playerid, CHARACTER_TEXT_NAME_INVALID);

			strmid(g_rgszCharacterDraftName[playerid], szInput, 0, strlen(szInput), MAX_PLAYER_NAME + 1);
			return Character_ShowCreateGender(playerid);
		}
		case CHARACTER_DIALOG_GENDER:
		{
			if (!response) return Character_ShowCreateName(playerid);
			return Character_Create(playerid, g_rgszCharacterDraftName[playerid], listitem);
		}
	}
	return 1;
}

public Character_OnLoaded(playerid, iAccountId)
{
	Inv_OnCharacterLoaded(playerid);
	if (!IsPlayerConnected(playerid) || g_rgeAccountData[playerid][ACCOUNT_iId] != iAccountId) return 0;

	Character_Reset(playerid);

	new iRows;
	cache_get_row_count(iRows);
	for (new i, iSlot; i < iRows; i++)
	{
		cache_get_value_name_int(i, "slot", iSlot);
		if (!(0 <= iSlot < CHARACTER_MAX_SLOTS)) continue;

		cache_get_value_name_int(i, "id", g_rgeCharacterData[playerid][iSlot][CHARACTER_iId]);
		cache_get_value_name(i, "name", g_rgeCharacterData[playerid][iSlot][CHARACTER_szName], MAX_PLAYER_NAME + 1);
		cache_get_value_name_int(i, "gender", g_rgeCharacterData[playerid][iSlot][CHARACTER_iGender]);
		cache_get_value_name_int(i, "skin", g_rgeCharacterData[playerid][iSlot][CHARACTER_iSkin]);
		cache_get_value_name_int(i, "money", g_rgeCharacterData[playerid][iSlot][CHARACTER_iMoney]);
		cache_get_value_name_int(i, "bank", g_rgeCharacterData[playerid][iSlot][CHARACTER_iBank]);
		cache_get_value_name_float(i, "health", g_rgeCharacterData[playerid][iSlot][CHARACTER_fHealth]);
		cache_get_value_name_float(i, "armour", g_rgeCharacterData[playerid][iSlot][CHARACTER_fArmour]);
		cache_get_value_name_float(i, "pos_x", g_rgeCharacterData[playerid][iSlot][CHARACTER_fPosX]);
		cache_get_value_name_float(i, "pos_y", g_rgeCharacterData[playerid][iSlot][CHARACTER_fPosY]);
		cache_get_value_name_float(i, "pos_z", g_rgeCharacterData[playerid][iSlot][CHARACTER_fPosZ]);
		cache_get_value_name_float(i, "angle", g_rgeCharacterData[playerid][iSlot][CHARACTER_fAngle]);
		cache_get_value_name_int(i, "interior", g_rgeCharacterData[playerid][iSlot][CHARACTER_iInterior]);
		cache_get_value_name_int(i, "world", g_rgeCharacterData[playerid][iSlot][CHARACTER_iWorld]);
		g_rgiCharacterCount[playerid]++;
	}

	CallLocalFunction("OnPlayerCharactersLoaded", "ii", playerid, g_rgiCharacterCount[playerid]);
	return Character_ShowMenu(playerid);
}

public Character_OnCreated(playerid, iAccountId, iSlot, const szName[], iGender)
{
	if (!IsPlayerConnected(playerid) || g_rgeAccountData[playerid][ACCOUNT_iId] != iAccountId) return 0;

	g_rgbCharacterBusy[playerid] = false;
	if (!cache_affected_rows()) return Character_ShowCreateName(playerid, CHARACTER_TEXT_NAME_TAKEN);

	Character_Fill(playerid, iSlot, cache_insert_id(), szName, iGender);
	g_rgiCharacterCount[playerid]++;
	return Character_Spawn(playerid, iSlot);
}

public Character_OnAutosave()
{
	for (new i = 0; i < MAX_PLAYERS; i++)
	{
		if (IsPlayerConnected(i))
		{ 
			Character_Save(i);
			Inv_SaveAll(i);
		}
	}

	return 1;
}

public OnGameModeInit()
{
	SetTimer("Character_OnAutosave", CHARACTER_AUTOSAVE_INTERVAL, true);
	#if defined CHAR_OnGameModeInit
		return CHAR_OnGameModeInit();
	#else
		return 1;
	#endif
}
#if defined _ALS_OnGameModeInit
	#undef OnGameModeInit
#else
	#define _ALS_OnGameModeInit
#endif
#define OnGameModeInit CHAR_OnGameModeInit
#if defined CHAR_OnGameModeInit
	forward CHAR_OnGameModeInit();
#endif

public OnPlayerSpawn(playerid)
{
	if (g_rgiCharacterActive[playerid] != -1) Character_ApplySpawn(playerid);
	#if defined CHAR_OnPlayerSpawn
		return CHAR_OnPlayerSpawn(playerid);
	#else
		return 1;
	#endif
}
#if defined _ALS_OnPlayerSpawn
	#undef OnPlayerSpawn
#else
	#define _ALS_OnPlayerSpawn
#endif
#define OnPlayerSpawn CHAR_OnPlayerSpawn
#if defined CHAR_OnPlayerSpawn
	forward CHAR_OnPlayerSpawn(playerid);
#endif

public OnPlayerConnect(playerid)
{
	Character_Reset(playerid);
	#if defined CHAR_OnPlayerConnect
		return CHAR_OnPlayerConnect(playerid);
	#else
		return 1;
	#endif
}
#if defined _ALS_OnPlayerConnect
	#undef OnPlayerConnect
#else
	#define _ALS_OnPlayerConnect
#endif
#define OnPlayerConnect CHAR_OnPlayerConnect
#if defined CHAR_OnPlayerConnect
	forward CHAR_OnPlayerConnect(playerid);
#endif

public OnPlayerDisconnect(playerid, reason)
{
	Character_Save(playerid);
	#if defined CHAR_OnPlayerDisconnect
		return CHAR_OnPlayerDisconnect(playerid, reason);
	#else
		return 1;
	#endif
}
#if defined _ALS_OnPlayerDisconnect
	#undef OnPlayerDisconnect
#else
	#define _ALS_OnPlayerDisconnect
#endif
#define OnPlayerDisconnect CHAR_OnPlayerDisconnect
#if defined CHAR_OnPlayerDisconnect
	forward CHAR_OnPlayerDisconnect(playerid, reason);
#endif

public OnDialogResponse(playerid, dialogid, response, listitem, inputtext[])
{
	switch (dialogid)
	{
		case CHARACTER_DIALOG_SELECT, CHARACTER_DIALOG_NAME, CHARACTER_DIALOG_GENDER:
		{
			return Character_OnDialog(playerid, dialogid, response, listitem, inputtext);
		}
	}
	#if defined CHAR_OnDialogResponse
		return CHAR_OnDialogResponse(playerid, dialogid, response, listitem, inputtext);
	#else
		return 0;
	#endif
}
#if defined _ALS_OnDialogResponse
	#undef OnDialogResponse
#else
	#define _ALS_OnDialogResponse
#endif
#define OnDialogResponse CHAR_OnDialogResponse
#if defined CHAR_OnDialogResponse
	forward CHAR_OnDialogResponse(playerid, dialogid, response, listitem, inputtext[]);
#endif
