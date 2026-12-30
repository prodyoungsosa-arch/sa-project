#if defined _MODULE_LOGIN_CHARACTERS
	#endinput
#endif
#define _MODULE_LOGIN_CHARACTERS


#define CHAR_NAME_DB_MAX	(24)                  // largo de characters.name

// Valores para personajes NUEVOS. Cambialos por los de tu servidor.
#define CHAR_SKIN_MALE		(60)                  // el skin de tu personaje actual
#define CHAR_SKIN_FEMALE	(192)                 // placeholder: pon un skin femenino de tu servidor
#define CHAR_START_MONEY	(500)
#define CHAR_START_BANK		(2500)
#define CHAR_SPAWN_INTERIOR	(0)
#define CHAR_SPAWN_WORLD	(0)
// x, y, z, angulo: la posicion de tu personaje actual (Los Santos)
new const Float:g_rgfCharSpawn[4] = {1813.67, -1849.09, 13.5781, 342.244};

// Personaje activo de cada jugador
new g_iActiveCharId[MAX_PLAYERS];
new g_szActiveCharName[MAX_PLAYERS][CHAR_NAME_DB_MAX + 1];
// true desde que se elige el personaje hasta su primer spawn: ahi OnPlayerSpawn aplica manos y espalda
new bool:g_rgbInvPendingApply[MAX_PLAYERS];
// buffers globales (no en el stack): columnas de inventario y consulta de seleccion
new g_szCharInvCols[1024];
new g_szCharSelectQuery[1536];

stock Character_GetActiveId(playerid)
{
	return g_iActiveCharId[playerid];
}

stock Character_GetActiveName(playerid, szOut[], iSize)
{
	format(szOut, iSize, "%s", g_szActiveCharName[playerid]);
}

// Texto de la ranura. Con fecha: "Hombre - Ultimo acceso 2026-11-19". Sin fecha: "Hombre".
stock Char_FormatInfo(szOut[], iSize, iGender, const szLastPlayed[])
{
	new bool:bHasDate = (szLastPlayed[0] != EOS && strcmp(szLastPlayed, "NULL", true) != 0);
	new szDate[11];
	if (bHasDate) strmid(szDate, szLastPlayed, 0, 10);     // "2026-11-19 06:08:52" -> "2026-11-19"

	if (bHasDate)
	{
		if (iGender == 1) format(szOut, iSize, "Mujer - Ultimo acceso %s", szDate);
		else format(szOut, iSize, "Hombre - Ultimo acceso %s", szDate);
	}
	else
	{
		if (iGender == 1) format(szOut, iSize, "Mujer");
		else format(szOut, iSize, "Hombre");
	}
}

forward Character_Load(playerid, iAccountId);
public Character_Load(playerid, iAccountId)
{
	g_iActiveCharId[playerid] = 0;
	g_szActiveCharName[playerid][0] = EOS;

	new szQuery[DB_QUERY_SIZE];
	mysql_format(g_hMySQL, szQuery, sizeof szQuery,
		"SELECT `slot`, `name`, `gender`, `last_played` FROM `characters` WHERE `account_id` = %d ORDER BY `slot`",
		iAccountId);
	mysql_tquery(g_hMySQL, szQuery, "Char_OnLoaded", "ii", playerid, iAccountId);
	return 1;
}

forward Char_OnLoaded(playerid, iAccountId);
public Char_OnLoaded(playerid, iAccountId)
{
	if (!IsPlayerConnected(playerid) || g_rgeAccountData[playerid][ACCOUNT_iId] != iAccountId) return 0;
	if (g_rgeAccountData[playerid][ACCOUNT_iState] != LOGIN_STATE_CHARSELECT) return 0;

	new iRows;
	cache_get_row_count(iRows);

	new iSlot, iGender, szName[CHAR_NAME_DB_MAX + 1], szLastPlayed[32], szInfo[64];
	for (new i; i < iRows; i++)
	{
		cache_get_value_name_int(i, "slot", iSlot);
		if (iSlot < 0 || iSlot >= LOGIN_CHAR_MAX_SLOTS) continue;

		cache_get_value_name(i, "name", szName, sizeof szName);
		cache_get_value_name_int(i, "gender", iGender);
		cache_get_value_name(i, "last_played", szLastPlayed, sizeof szLastPlayed);

		Char_FormatInfo(szInfo, sizeof szInfo, iGender, szLastPlayed);
		Login_CharSlot(playerid, iSlot, szName, szInfo);
	}
	return 1;
}

// Arma la lista de columnas del inventario para el SELECT:
// , `Pocket_1`, `Pocket_Amount_1`, ... , `Pocket_16`, `Pocket_Amount_16`, `right_hand`, ...
stock Char_InvColumns(szOut[], iSize)
{
	new szPart[64];
	szOut[0] = EOS;
	for (new p = 1; p <= CHARACTER_MAX_POCKETS; p++)
	{
		format(szPart, sizeof szPart, ", `Pocket_%d`, `Pocket_Amount_%d`", p, p);
		strcat(szOut, szPart, iSize);
	}
	strcat(szOut, ", `right_hand`, `right_hand_amount`, `left_hand`, `left_hand_amount`, `back`, `back_amount`", iSize);
	return 1;
}

// Pasa a la memoria del personaje los bolsillos (Pocket_1..16) y las manos.
// Se llama dentro de Char_OnSelectLoaded, con la misma fila del personaje.
stock Char_LoadInventory(playerid, iSlot)
{
	new iItem, iAmount, szCol[32];
	for (new p = 0; p < CHARACTER_MAX_POCKETS; p++)
	{
		iItem = 0;
		iAmount = 0;
		format(szCol, sizeof szCol, "Pocket_%d", p + 1);
		cache_get_value_name_int(0, szCol, iItem);
		format(szCol, sizeof szCol, "Pocket_Amount_%d", p + 1);
		cache_get_value_name_int(0, szCol, iAmount);
		g_rgeCharacterData[playerid][iSlot][CHARACTER_iPockets][p] = iItem;
		g_rgeCharacterData[playerid][iSlot][CHARACTER_iPocketsAmount][p] = iAmount;
	}

	iItem = 0;
	iAmount = 0;
	cache_get_value_name_int(0, "right_hand", iItem);
	cache_get_value_name_int(0, "right_hand_amount", iAmount);
	g_rgeCharacterData[playerid][iSlot][CHARACTER_iRightHand] = iItem;
	g_rgeCharacterData[playerid][iSlot][CHARACTER_iRightHandAmount] = iAmount;

	iItem = 0;
	iAmount = 0;
	cache_get_value_name_int(0, "left_hand", iItem);
	cache_get_value_name_int(0, "left_hand_amount", iAmount);
	g_rgeCharacterData[playerid][iSlot][CHARACTER_iLeftHand] = iItem;
	g_rgeCharacterData[playerid][iSlot][CHARACTER_iLeftHandAmount] = iAmount;

	iItem = 0;
	iAmount = 0;
	cache_get_value_name_int(0, "back", iItem);
	cache_get_value_name_int(0, "back_amount", iAmount);
	g_rgeCharacterData[playerid][iSlot][CHARACTER_iBack] = iItem;
	g_rgeCharacterData[playerid][iSlot][CHARACTER_iBackAmount] = iAmount;
	return 1;
}

/* ---------- Seleccion (boton Jugar) ---------- */

public Character_UISelect(playerid, iSlot)
{
	if (g_rgeAccountData[playerid][ACCOUNT_iState] != LOGIN_STATE_BUSY) return 0;

	Char_InvColumns(g_szCharInvCols, sizeof g_szCharInvCols);
	mysql_format(g_hMySQL, g_szCharSelectQuery, sizeof g_szCharSelectQuery,
		"SELECT `id`, `slot`, `name`, `skin`, `bank`, `interior`, `world`, `money`, `health`, `armour`, `pos_x`, `pos_y`, `pos_z`, `angle`%s FROM `characters` WHERE `account_id` = %d AND `slot` = %d LIMIT 1",
		g_szCharInvCols, g_rgeAccountData[playerid][ACCOUNT_iId], iSlot);
	mysql_tquery(g_hMySQL, g_szCharSelectQuery, "Char_OnSelectLoaded", "i", playerid);
	return 1;
}

forward Char_OnSelectLoaded(playerid);
public Char_OnSelectLoaded(playerid)
{
	if (!IsPlayerConnected(playerid) || g_rgeAccountData[playerid][ACCOUNT_iState] != LOGIN_STATE_BUSY) return 0;

	new iRows;
	cache_get_row_count(iRows);
	if (!iRows) return Login_CharError(playerid, "Esa ranura esta vacia.");

	new iCharId, iSlot, iBank, iSkin, iInterior, iWorld, iMoney;
	new Float:fHealth, Float:fArmour, Float:fX, Float:fY, Float:fZ, Float:fAngle;

	cache_get_value_name_int(0, "id", iCharId);
	cache_get_value_name_int(0, "slot", iSlot);
	cache_get_value_name_int(0, "bank", iBank);
	cache_get_value_name(0, "name", g_szActiveCharName[playerid], CHAR_NAME_DB_MAX + 1);
	cache_get_value_name_int(0, "skin", iSkin);
	cache_get_value_name_int(0, "interior", iInterior);
	cache_get_value_name_int(0, "world", iWorld);
	cache_get_value_name_int(0, "money", iMoney);
	cache_get_value_name_float(0, "health", fHealth);
	cache_get_value_name_float(0, "armour", fArmour);
	cache_get_value_name_float(0, "pos_x", fX);
	cache_get_value_name_float(0, "pos_y", fY);
	cache_get_value_name_float(0, "pos_z", fZ);
	cache_get_value_name_float(0, "angle", fAngle);

	g_iActiveCharId[playerid] = iCharId;

	// Alimenta el modulo Character: su autoguardado y el guardado al desconectar (Character_Save) solo
	// guardan si hay un slot activo cargado aqui. Sin esto, el personaje elegido desde la UI nunca se guarda.
	if (iSlot >= 0 && iSlot < CHARACTER_MAX_SLOTS)
	{
		g_rgeCharacterData[playerid][iSlot] = g_rgeCharacterDataEmpty;
		g_rgeCharacterData[playerid][iSlot][CHARACTER_iId] = iCharId;
		strmid(g_rgeCharacterData[playerid][iSlot][CHARACTER_szName], g_szActiveCharName[playerid], 0, strlen(g_szActiveCharName[playerid]), MAX_PLAYER_NAME + 1);
		g_rgeCharacterData[playerid][iSlot][CHARACTER_iSkin] = iSkin;
		g_rgeCharacterData[playerid][iSlot][CHARACTER_iMoney] = iMoney;
		g_rgeCharacterData[playerid][iSlot][CHARACTER_iBank] = iBank;
		g_rgeCharacterData[playerid][iSlot][CHARACTER_fHealth] = fHealth;
		g_rgeCharacterData[playerid][iSlot][CHARACTER_fArmour] = fArmour;
		g_rgeCharacterData[playerid][iSlot][CHARACTER_fPosX] = fX;
		g_rgeCharacterData[playerid][iSlot][CHARACTER_fPosY] = fY;
		g_rgeCharacterData[playerid][iSlot][CHARACTER_fPosZ] = fZ;
		g_rgeCharacterData[playerid][iSlot][CHARACTER_fAngle] = fAngle;
		g_rgeCharacterData[playerid][iSlot][CHARACTER_iInterior] = iInterior;
		g_rgeCharacterData[playerid][iSlot][CHARACTER_iWorld] = iWorld;
		Char_LoadInventory(playerid, iSlot);
		g_rgiCharacterActive[playerid] = iSlot;
		g_rgbInvPendingApply[playerid] = true;
		g_rgbCharacterSpawnPending[playerid] = true;   // OnPlayerSpawn -> Character_ApplySpawn lo libera y habilita el guardado
	}

	new szQuery[DB_QUERY_SIZE];
	mysql_format(g_hMySQL, szQuery, sizeof szQuery, "UPDATE `characters` SET `last_played` = NOW() WHERE `id` = %d", iCharId);
	mysql_tquery(g_hMySQL, szQuery);

	Login_CharFinish(playerid);
	TogglePlayerSpectating(playerid, false);
	SetSpawnInfo(playerid, 0, iSkin, fX, fY, fZ, fAngle, 0, 0, 0, 0);
	SpawnPlayer(playerid);
	SetPlayerInterior(playerid, iInterior);
	SetPlayerVirtualWorld(playerid, iWorld);
	SetPlayerHealth(playerid, fHealth);
	SetPlayerArmour(playerid, fArmour);
	ResetPlayerMoney(playerid);
	GivePlayerMoney(playerid, iMoney);
	SetCameraBehindPlayer(playerid);
	return 1;
}

/* ---------- Creacion (formulario de nuevo personaje) ---------- */

public Character_UICreate(playerid, iSlot, const szFirst[], const szLast[], iGender, const szBirth[], iSkin)
{
	#pragma unused szBirth                      // la tabla no guarda la fecha de nacimiento
	if (g_rgeAccountData[playerid][ACCOUNT_iState] != LOGIN_STATE_BUSY) return 0;

	if (strlen(szFirst) + 1 + strlen(szLast) > CHAR_NAME_DB_MAX)
		return Login_CharError(playerid, "El nombre completo no puede tener mas de 24 caracteres.");

	new szFullName[CHAR_NAME_DB_MAX + 1];
	format(szFullName, sizeof szFullName, "%s_%s", szFirst, szLast);

	// Ranura ocupada o nombre repetido (la columna name es UNIQUE)
	new szQuery[DB_QUERY_SIZE];
	mysql_format(g_hMySQL, szQuery, sizeof szQuery,
		"SELECT `slot`, `name` FROM `characters` WHERE (`account_id` = %d AND `slot` = %d) OR `name` = '%e' LIMIT 2",
		g_rgeAccountData[playerid][ACCOUNT_iId], iSlot, szFullName);
	mysql_tquery(g_hMySQL, szQuery, "Char_OnCreateChecked", "iisii", playerid, iSlot, szFullName, iGender, iSkin);
	return 1;
}

forward Char_OnCreateChecked(playerid, iSlot, const szFullName[], iGender, iSkin);
public Char_OnCreateChecked(playerid, iSlot, const szFullName[], iGender, iSkin)
{
	if (!IsPlayerConnected(playerid) || g_rgeAccountData[playerid][ACCOUNT_iState] != LOGIN_STATE_BUSY) return 0;

	new iRows;
	cache_get_row_count(iRows);

	new szRowName[CHAR_NAME_DB_MAX + 1];
	for (new i; i < iRows; i++)
	{
		cache_get_value_name(i, "name", szRowName, sizeof szRowName);
		if (!strcmp(szRowName, szFullName, true)) return Login_CharError(playerid, "Ese nombre ya esta en uso.");
	}
	if (iRows) return Login_CharError(playerid, "Esa ranura ya esta ocupada.");

	new szQuery[DB_QUERY_SIZE];
	mysql_format(g_hMySQL, szQuery, sizeof szQuery,
		"INSERT IGNORE INTO `characters` (`account_id`, `slot`, `name`, `gender`, `skin`, `money`, `bank`, `health`, `armour`, `pos_x`, `pos_y`, `pos_z`, `angle`, `interior`, `world`) VALUES (%d, %d, '%e', %d, %d, %d, %d, %f, %f, %f, %f, %f, %f, %d, %d)",
		g_rgeAccountData[playerid][ACCOUNT_iId], iSlot, szFullName, iGender,
		Char_GetSkin(iGender, iSkin),
		CHAR_START_MONEY, CHAR_START_BANK,
		100.0, 0.0,
		g_rgfCharSpawn[0], g_rgfCharSpawn[1], g_rgfCharSpawn[2], g_rgfCharSpawn[3],
		CHAR_SPAWN_INTERIOR, CHAR_SPAWN_WORLD);
	mysql_tquery(g_hMySQL, szQuery, "Char_OnCreateInserted", "iisi", playerid, iSlot, szFullName, iGender);
	return 1;
}

forward Char_OnCreateInserted(playerid, iSlot, const szFullName[], iGender);
public Char_OnCreateInserted(playerid, iSlot, const szFullName[], iGender)
{
	if (!IsPlayerConnected(playerid) || g_rgeAccountData[playerid][ACCOUNT_iState] != LOGIN_STATE_BUSY) return 0;
	if (!cache_affected_rows()) return Login_CharError(playerid, "No se pudo crear el personaje. Intentalo de nuevo.");

	new szInfo[64];
	Char_FormatInfo(szInfo, sizeof szInfo, iGender, "");     // personaje nuevo: sin ultimo acceso
	Login_CharSlot(playerid, iSlot, szFullName, szInfo);     // la UI vuelve sola a la lista
	return 1;
}
