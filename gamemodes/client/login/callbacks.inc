#if defined _MODULE_LOGIN_CALLBACKS
	#endinput
#endif
#define _MODULE_LOGIN_CALLBACKS

public Login_OnCefReady(playerid)
{
	if (g_rgeAccountData[playerid][ACCOUNT_iState] != LOGIN_STATE_LOADING) return 0;

	CEF_ToggleChatInput(playerid, false);
	Cef_Open(playerid, LOGIN_BROWSER_ID, LOGIN_BROWSER_URL);
	return 1;
}

public Login_OnBegin(playerid, iToken)
{
	if (!Login_IsTokenValid(playerid, iToken)) return 0;

	TogglePlayerSpectating(playerid, true);
	Login_SetCamera(playerid);
	return 1;
}

public Login_OnTimeout(playerid, iToken)
{
	if (Login_IsTokenValid(playerid, iToken)) Login_Reject(playerid, LOGIN_RESULT_DATABASE_ERROR);
	return 1;
}

public Login_OnKick(playerid, iToken)
{
	if (Login_IsTokenValid(playerid, iToken)) Kick(playerid);
	return 1;
}

public Login_OnReady(playerid, iBrowserId)
{
	if (iBrowserId != LOGIN_BROWSER_ID || g_rgeAccountData[playerid][ACCOUNT_iState] != LOGIN_STATE_LOADING) return 0;

	g_rgeAccountData[playerid][ACCOUNT_iState] = LOGIN_STATE_READY;
	CEF_EmitEvent(playerid, LOGIN_BROWSER_ID, LOGIN_EVENT_SERVER, CEF_BOOL(true), CEF_INT(Login_CountOnline()));
	return 1;
}

public Login_OnSubmit(playerid, iBrowserId, const szUsername[], const szPassword[])
{
	if (iBrowserId != LOGIN_BROWSER_ID || g_rgeAccountData[playerid][ACCOUNT_iState] != LOGIN_STATE_READY) return 0;
	if (!Login_IsValidName(szUsername)) return Login_Reject(playerid, LOGIN_RESULT_INVALID_NAME);
	if (!Login_IsValidPassword(szPassword)) return Login_Reject(playerid, LOGIN_RESULT_INVALID_PASSWORD);

	new szQuery[DB_QUERY_SIZE];
	mysql_format(g_hMySQL, szQuery, sizeof szQuery,
		"SELECT `id`, `username`, `password`, `salt`, `admin_level`, `banned` FROM `accounts` WHERE `username` = '%e' LIMIT 1",
		szUsername);
	mysql_tquery(g_hMySQL, szQuery, "Login_OnAccountFetched", "iis", playerid, Login_BeginRequest(playerid), szPassword);
	return 1;
}

public Login_OnAccountFetched(playerid, iToken, const szPassword[])
{
	if (!Login_IsTokenValid(playerid, iToken)) return 0;

	new iRows;
	cache_get_row_count(iRows);
	if (!iRows) return Login_Reject(playerid, LOGIN_RESULT_NOT_FOUND);

	new iAccountId, iAdminLevel, iBanned;
	new szName[LOGIN_NAME_MAX + 1], szHash[LOGIN_HASH_LEN + 1], szSalt[LOGIN_SALT_LEN + 1], szInput[LOGIN_HASH_LEN + 1];
	cache_get_value_name_int(0, "id", iAccountId);
	cache_get_value_name_int(0, "admin_level", iAdminLevel);
	cache_get_value_name_int(0, "banned", iBanned);
	cache_get_value_name(0, "username", szName, sizeof szName);
	cache_get_value_name(0, "password", szHash, sizeof szHash);
	cache_get_value_name(0, "salt", szSalt, sizeof szSalt);

	if (iBanned) return Login_Reject(playerid, LOGIN_RESULT_BANNED, true);
	if (Login_IsAccountOnline(iAccountId)) return Login_Reject(playerid, LOGIN_RESULT_ALREADY_ONLINE);

	Login_HashPassword(szPassword, szSalt, szInput);
	if (strcmp(szInput, szHash))
	{
		new bool:bLocked = ++g_rgeAccountData[playerid][ACCOUNT_iAttempts] >= LOGIN_MAX_ATTEMPTS;
		return Login_Reject(playerid, bLocked ? LOGIN_RESULT_TOO_MANY_ATTEMPTS : LOGIN_RESULT_WRONG_PASSWORD, bLocked);
	}

	Login_Authenticate(playerid, iAccountId, szName, iAdminLevel);
	return 1;
}

public Login_OnRegister(playerid, iBrowserId, const szUsername[], const szPassword[], const szEmail[])
{
	if (iBrowserId != LOGIN_BROWSER_ID || g_rgeAccountData[playerid][ACCOUNT_iState] != LOGIN_STATE_READY) return 0;
	if (!Login_IsValidName(szUsername)) return Login_Reject(playerid, LOGIN_RESULT_INVALID_NAME);
	if (!Login_IsValidPassword(szPassword)) return Login_Reject(playerid, LOGIN_RESULT_INVALID_PASSWORD);
	if (!Login_IsValidEmail(szEmail)) return Login_Reject(playerid, LOGIN_RESULT_INVALID_EMAIL);

	new szSalt[LOGIN_SALT_LEN + 1], szHash[LOGIN_HASH_LEN + 1], szQuery[DB_QUERY_SIZE];
	Login_GenerateSalt(szSalt);
	Login_HashPassword(szPassword, szSalt, szHash);

	mysql_format(g_hMySQL, szQuery, sizeof szQuery,
		"SELECT `username`, `email` FROM `accounts` WHERE `username` = '%e' OR `email` = '%e' LIMIT 2",
		szUsername, szEmail);
	mysql_tquery(g_hMySQL, szQuery, "Login_OnRegisterChecked", "iissss", playerid, Login_BeginRequest(playerid), szUsername, szEmail, szHash, szSalt);
	return 1;
}

public Login_OnRegisterChecked(playerid, iToken, const szUsername[], const szEmail[], const szHash[], const szSalt[])
{
	if (!Login_IsTokenValid(playerid, iToken)) return 0;

	new iRows;
	cache_get_row_count(iRows);
	if (iRows)
	{
		new szRowName[LOGIN_NAME_MAX + 1];
		for (new i; i < iRows; i++)
		{
			cache_get_value_name(i, "username", szRowName, sizeof szRowName);
			if (!strcmp(szRowName, szUsername, true)) return Login_Reject(playerid, LOGIN_RESULT_NAME_TAKEN);
		}
		return Login_Reject(playerid, LOGIN_RESULT_EMAIL_TAKEN);
	}

	new szIp[16], szQuery[DB_QUERY_SIZE];
	GetPlayerIp(playerid, szIp, sizeof szIp);
	mysql_format(g_hMySQL, szQuery, sizeof szQuery,
		"INSERT IGNORE INTO `accounts` (`username`, `email`, `password`, `salt`, `register_ip`, `last_ip`) VALUES ('%e', '%e', '%e', '%e', '%e', '%e')",
		szUsername, szEmail, szHash, szSalt, szIp, szIp);
	mysql_tquery(g_hMySQL, szQuery, "Login_OnAccountRegistered", "iis", playerid, iToken, szUsername);
	return 1;
}

public Login_OnAccountRegistered(playerid, iToken, const szUsername[])
{
	if (!Login_IsTokenValid(playerid, iToken)) return 0;
	if (!cache_affected_rows()) return Login_Reject(playerid, LOGIN_RESULT_NAME_TAKEN);

	Login_Authenticate(playerid, cache_insert_id(), szUsername, 0);
	return 1;
}

public Login_OnCharSelect(playerid, iBrowserId, iSlot)
{
	if (iBrowserId != LOGIN_BROWSER_ID || g_rgeAccountData[playerid][ACCOUNT_iState] != LOGIN_STATE_CHARSELECT) return 0;
	if (!(0 <= iSlot < LOGIN_CHAR_MAX_SLOTS)) return Login_CharError(playerid, "Ranura no valida.");

	g_rgeAccountData[playerid][ACCOUNT_iState] = LOGIN_STATE_BUSY;
	Character_UISelect(playerid, iSlot);      // la GM termina con Login_CharFinish o Login_CharError
	return 1;
}

public Login_OnCharCreate(playerid, iBrowserId, iSlot, const szFirst[], const szLast[], iGender, const szBirth[], iSkin)
{
	if (iBrowserId != LOGIN_BROWSER_ID || g_rgeAccountData[playerid][ACCOUNT_iState] != LOGIN_STATE_CHARSELECT) return 0;
	if (!(0 <= iSlot < LOGIN_CHAR_MAX_SLOTS)) return Login_CharError(playerid, "Ranura no valida.");
	if (!Login_IsValidCharName(szFirst)) return Login_CharError(playerid, "El nombre debe tener entre 2 y 20 letras, sin espacios ni tildes.");
	if (!Login_IsValidCharName(szLast)) return Login_CharError(playerid, "El apellido debe tener entre 2 y 20 letras, sin espacios ni tildes.");
	if (!(iGender == 0 || iGender == 1)) return Login_CharError(playerid, "Sexo no valido.");
	if (Char_GetSkin(iGender, iSkin) == -1) return Login_CharError(playerid, "Apariencia no valida.");
	if (!Login_IsValidCharBirth(szBirth)) return Login_CharError(playerid, "Revisa la fecha de nacimiento.");

	g_rgeAccountData[playerid][ACCOUNT_iState] = LOGIN_STATE_BUSY;
	Character_UICreate(playerid, iSlot, szFirst, szLast, iGender, szBirth, iSkin);   // la GM responde con Login_CharSlot o Login_CharError
	return 1;
}

// Vista previa de la apariencia mientras se usan las flechas en "Crear personaje"
public Login_OnCharSkin(playerid, iBrowserId, iGender, iIndex)
{
	if (iBrowserId != LOGIN_BROWSER_ID || g_rgeAccountData[playerid][ACCOUNT_iState] != LOGIN_STATE_CHARSELECT) return 0;

	new iSkin = Char_GetSkin(iGender, iIndex);
	if (iSkin == -1) return 0;
	SetPlayerSkin(playerid, iSkin);
	return 1;
}

// Muestra el skin del personaje seleccionado en la lista
public Login_OnCharPreview(playerid, iBrowserId, iSlot)
{
	if (iBrowserId != LOGIN_BROWSER_ID || g_rgeAccountData[playerid][ACCOUNT_iState] != LOGIN_STATE_CHARSELECT) return 0;
	if (!(0 <= iSlot < LOGIN_CHAR_MAX_SLOTS)) return 0;

	new szQuery[DB_QUERY_SIZE];
	mysql_format(g_hMySQL, szQuery, sizeof szQuery,
		"SELECT `skin` FROM `characters` WHERE `account_id` = %d AND `slot` = %d LIMIT 1",
		g_rgeAccountData[playerid][ACCOUNT_iId], iSlot);
	mysql_tquery(g_hMySQL, szQuery, "Char_OnPreviewLoaded", "ii", playerid, iSlot);
	return 1;
}

public Char_OnPreviewLoaded(playerid, iSlot)
{
	#pragma unused iSlot
	if (!IsPlayerConnected(playerid) || g_rgeAccountData[playerid][ACCOUNT_iState] != LOGIN_STATE_CHARSELECT) return 0;

	new iRows, iSkin;
	cache_get_row_count(iRows);
	if (!iRows) return 0;
	cache_get_value_name_int(0, "skin", iSkin);
	SetPlayerSkin(playerid, iSkin);
	return 1;
}

public Login_OnCharQuit(playerid, iBrowserId)
{
	if (iBrowserId != LOGIN_BROWSER_ID) return 0;
	Kick(playerid);
	return 1;
}

public Login_OnCharCloseUI(playerid)
{
	if (IsPlayerConnected(playerid) && g_rgeAccountData[playerid][ACCOUNT_iState] == LOGIN_STATE_AUTHENTICATED) Cef_Close(playerid, LOGIN_BROWSER_ID);
	return 1;
}
