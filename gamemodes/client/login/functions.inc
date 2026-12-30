#if defined _MODULE_LOGIN_FUNCTIONS
	#endinput
#endif
#define _MODULE_LOGIN_FUNCTIONS

stock Login_NextToken(playerid)
{
	return g_rgeAccountData[playerid][ACCOUNT_iToken] = ++g_iLoginTokenCounter;
}

stock bool:Login_IsTokenValid(playerid, iToken)
{
	return IsPlayerConnected(playerid) && g_rgeAccountData[playerid][ACCOUNT_iToken] == iToken;
}

stock bool:Login_IsAuthenticated(playerid)
{
	return g_rgeAccountData[playerid][ACCOUNT_iState] == LOGIN_STATE_AUTHENTICATED;
}

stock bool:Login_IsValidName(const szName[])
{
	new iLen = strlen(szName);
	if (!(LOGIN_NAME_MIN <= iLen <= LOGIN_NAME_MAX)) return false;

	for (new i, c; i < iLen; i++)
	{
		c = szName[i];
		if (!('a' <= c <= 'z' || 'A' <= c <= 'Z' || '0' <= c <= '9' || c == '_')) return false;
	}
	return true;
}

stock bool:Login_IsValidPassword(const szPassword[])
{
	new iLen = strlen(szPassword);
	return LOGIN_PASSWORD_MIN <= iLen <= LOGIN_PASSWORD_MAX;
}

stock bool:Login_IsValidEmail(const szEmail[])
{
	new iLen = strlen(szEmail);
	if (iLen > LOGIN_EMAIL_MAX || strfind(szEmail, " ") != -1) return false;

	new iAt = strfind(szEmail, "@");
	if (iAt < 1 || strfind(szEmail, "@", false, iAt + 1) != -1) return false;

	new iDot = strfind(szEmail, ".", false, iAt);
	return iDot > iAt + 1 && iDot < iLen - 1;
}

stock Login_GenerateSalt(szSalt[], iLen = LOGIN_SALT_LEN)
{
	static const szCharset[] = "0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
	for (new i; i < iLen; i++)
	{
		szSalt[i] = szCharset[random(sizeof szCharset - 1)];
	}
	szSalt[iLen] = EOS;
}

stock Login_HashPassword(const szPassword[], const szSalt[], szHash[], iSize = LOGIN_HASH_LEN + 1)
{
	SHA256_PassHash(szPassword, szSalt, szHash, iSize);
}

stock Login_CountOnline()
{
	new iCount;
	for (new i; i < MAX_PLAYERS; i++)
	{
		if (IsPlayerConnected(i)) iCount++;
	}
	return iCount;
}

stock bool:Login_IsAccountOnline(iAccountId)
{
	for (new i; i < MAX_PLAYERS; i++)
	{
		if (IsPlayerConnected(i) && g_rgeAccountData[i][ACCOUNT_iId] == iAccountId) return true;
	}
	return false;
}

stock Login_Reset(playerid)
{
	g_rgeAccountData[playerid] = g_rgeAccountDataEmpty;
	Character_Reset(playerid);
}

stock Login_SetCamera(playerid)
{
	SetPlayerInterior(playerid, LOGIN_CAMERA_INTERIOR);
	SetPlayerCameraPos(playerid, g_rgfLoginCameraPos[0], g_rgfLoginCameraPos[1], g_rgfLoginCameraPos[2]);
	SetPlayerCameraLookAt(playerid, g_rgfLoginCameraLook[0], g_rgfLoginCameraLook[1], g_rgfLoginCameraLook[2]);
	Streamer_UpdateEx(playerid, g_rgfLoginCameraPos[0], g_rgfLoginCameraPos[1], g_rgfLoginCameraPos[2], -1, LOGIN_CAMERA_INTERIOR, -1, -1, 0);
}

stock Login_Reject(playerid, iResult, bool:bKick = false)
{
	new iToken = Login_NextToken(playerid);
	g_rgeAccountData[playerid][ACCOUNT_iState] = bKick ? LOGIN_STATE_NONE : LOGIN_STATE_READY;
	CEF_EmitEvent(playerid, LOGIN_BROWSER_ID, LOGIN_EVENT_RESULT, CEF_INT(iResult));
	if (bKick) SetTimerEx("Login_OnKick", LOGIN_KICK_DELAY, false, "ii", playerid, iToken);
	return 0;
}

stock Login_BeginRequest(playerid)
{
	new iToken = Login_NextToken(playerid);
	g_rgeAccountData[playerid][ACCOUNT_iState] = LOGIN_STATE_BUSY;
	SetTimerEx("Login_OnTimeout", LOGIN_REQUEST_TIMEOUT, false, "ii", playerid, iToken);
	return iToken;
}

/* ---------- Seleccion de personaje (la interfaz esta en CEF) ---------- */

stock Login_CharIdle(playerid)
{
	// Si habia una peticion en curso (BUSY), vuelve a permitir elegir personaje
	if (g_rgeAccountData[playerid][ACCOUNT_iState] == LOGIN_STATE_BUSY) g_rgeAccountData[playerid][ACCOUNT_iState] = LOGIN_STATE_CHARSELECT;
}

stock bool:Login_IsValidCharName(const szName[])
{
	new iLen = strlen(szName);
	if (!(LOGIN_CHAR_NAME_MIN <= iLen <= LOGIN_CHAR_NAME_MAX)) return false;

	for (new i, c; i < iLen; i++)
	{
		c = szName[i];
		if (!('a' <= c <= 'z' || 'A' <= c <= 'Z')) return false;
	}
	return true;
}

stock bool:Login_IsValidCharBirth(const szBirth[])
{
	// Formato AAAA-MM-DD, que es el que envia la UI
	if (strlen(szBirth) != 10 || szBirth[4] != '-' || szBirth[7] != '-') return false;
	for (new i; i < 10; i++)
	{
		if (i == 4 || i == 7) continue;
		if (!('0' <= szBirth[i] <= '9')) return false;
	}

	new szPart[5], iYear, iMonth, iDay;
	strmid(szPart, szBirth, 0, 4);
	iYear = strval(szPart);
	strmid(szPart, szBirth, 5, 7);
	iMonth = strval(szPart);
	strmid(szPart, szBirth, 8, 10);
	iDay = strval(szPart);

	if (iYear < 1900 || !(1 <= iMonth <= 12)) return false;

	static const iDaysInMonth[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
	new iMaxDay = iDaysInMonth[iMonth - 1];
	if (iMonth == 2 && ((iYear % 4 == 0 && iYear % 100 != 0) || iYear % 400 == 0)) iMaxDay = 29;
	if (!(1 <= iDay <= iMaxDay)) return false;

	new iNowYear, iNowMonth, iNowDay;
	getdate(iNowYear, iNowMonth, iNowDay);
	new iAge = iNowYear - iYear;
	if (iNowMonth < iMonth || (iNowMonth == iMonth && iNowDay < iDay)) iAge--;
	return iAge >= LOGIN_CHAR_MIN_AGE;
}

// Abre la lista de personajes en la UI (se llama al autenticar la cuenta)
stock Login_CharShow(playerid, const szAccount[])
{
	CEF_EmitEvent(playerid, LOGIN_BROWSER_ID, LOGIN_EVENT_CHAR_SHOW, CEF_INT(LOGIN_CHAR_MAX_SLOTS), CEF_STR(szAccount));
}

// Rellena una ranura de la lista. Nombre vacio = ranura libre.
// Formato del nombre: "Nombre_Apellido" (la UI muestra el guion bajo como espacio).
stock Login_CharSlot(playerid, iSlot, const szName[] = "", const szInfo[] = "")
{
	Login_CharIdle(playerid);
	CEF_EmitEvent(playerid, LOGIN_BROWSER_ID, LOGIN_EVENT_CHAR_SLOT, CEF_INT(iSlot), CEF_STR(szName), CEF_STR(szInfo));
}

// Muestra un aviso en la UI y deja al jugador listo para reintentar
stock Login_CharError(playerid, const szMsg[])
{
	Login_CharIdle(playerid);
	CEF_EmitEvent(playerid, LOGIN_BROWSER_ID, LOGIN_EVENT_CHAR_ERROR, CEF_STR(szMsg));
	return 0;
}

// Termina la seleccion: el jugador ya entro al juego con su personaje
stock Login_CharFinish(playerid)
{
	g_rgeAccountData[playerid][ACCOUNT_iState] = LOGIN_STATE_AUTHENTICATED;
	CEF_ToggleChatInput(playerid, true);
	CEF_EmitEvent(playerid, LOGIN_BROWSER_ID, LOGIN_EVENT_CHAR_CLOSE);
	SetTimerEx("Login_OnCharCloseUI", LOGIN_CHAR_CLOSE_DELAY, false, "i", playerid);
}

stock Login_Authenticate(playerid, iAccountId, const szName[], iAdminLevel)
{
	Login_NextToken(playerid);
	g_rgeAccountData[playerid][ACCOUNT_iId] = iAccountId;
	g_rgeAccountData[playerid][ACCOUNT_iState] = LOGIN_STATE_CHARSELECT;
	g_rgeAccountData[playerid][ACCOUNT_iAdminLevel] = iAdminLevel;
	g_rgeAccountData[playerid][ACCOUNT_iAttempts] = 0;
	strmid(g_rgeAccountData[playerid][ACCOUNT_szName], szName, 0, strlen(szName), LOGIN_NAME_MAX + 1);

	// La pantalla de login NO se cierra: la misma UI muestra ahora la seleccion de personaje.
	// El chat queda apagado hasta que el jugador entre al juego con un personaje.
	CEF_ToggleChatInput(playerid, false);

	new szIp[16], szQuery[DB_QUERY_SIZE];
	GetPlayerIp(playerid, szIp, sizeof szIp);
	mysql_format(g_hMySQL, szQuery, sizeof szQuery, "UPDATE `accounts` SET `last_login` = NOW(), `last_ip` = '%e' WHERE `id` = %d", szIp, iAccountId);
	mysql_tquery(g_hMySQL, szQuery);

	Login_CharShow(playerid, szName);
	Character_Load(playerid, iAccountId);
}

stock Login_RegisterEvents()
{
	CEF_RegisterEvent("login:ready", "Login_OnReady");
	CEF_RegisterEvent("login:submit", "Login_OnSubmit", Argument_String, Argument_String);
	CEF_RegisterEvent("login:register", "Login_OnRegister", Argument_String, Argument_String, Argument_String);
	CEF_RegisterEvent("char:select", "Login_OnCharSelect", Argument_Integer);
	CEF_RegisterEvent("char:create", "Login_OnCharCreate", Argument_Integer, Argument_String, Argument_String, Argument_Integer, Argument_String, Argument_Integer);
	CEF_RegisterEvent("char:skin", "Login_OnCharSkin", Argument_Integer, Argument_Integer);
	CEF_RegisterEvent("char:preview", "Login_OnCharPreview", Argument_Integer);
	CEF_RegisterEvent("char:quit", "Login_OnCharQuit");
}

stock Login_Begin(playerid)
{
	Login_Reset(playerid);
	g_rgeAccountData[playerid][ACCOUNT_iState] = LOGIN_STATE_LOADING;
	SetTimerEx("Login_OnBegin", LOGIN_BEGIN_DELAY, false, "ii", playerid, Login_NextToken(playerid));
}
