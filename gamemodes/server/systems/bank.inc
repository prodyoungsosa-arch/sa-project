// Banco y pagos

stock bool:Bank_Check(playerid)
{
	if (IsPlayerInRangeOfPoint(playerid, 4.0, g_fBankPos[0], g_fBankPos[1], g_fBankPos[2])) return true;
	SendClientMessage(playerid, COLOR_ERROR, "Tienes que estar en el banco.");
	return false;
}

CMD:banco(playerid, params[])
{
	if (!Bank_Check(playerid)) return 1;
	SendClientMessageEx(playerid, COLOR_INFO, "Saldo: $%d", CHAR_ACTIVE(playerid)[CHARACTER_iBank]);
	return 1;
}

CMD:depositar(playerid, params[])
{
	new amount;
	if (!Bank_Check(playerid)) return 1;
	if (sscanf(params, "d", amount) || amount <= 0 || amount > GetPlayerMoney(playerid)) return SendClientMessage(playerid, COLOR_ERROR, "Uso: /depositar [cantidad que tengas]");
	CHAR_ACTIVE(playerid)[CHARACTER_iBank] += amount;
	GiveCash(playerid, -amount);
	Core_SaveExtra(playerid);
	SendClientMessageEx(playerid, COLOR_OK, "Depositaste $%d.", amount);
	return 1;
}

CMD:retirar(playerid, params[])
{
	new amount;
	if (!Bank_Check(playerid)) return 1;
	if (sscanf(params, "d", amount) || amount <= 0 || amount > CHAR_ACTIVE(playerid)[CHARACTER_iBank]) return SendClientMessage(playerid, COLOR_ERROR, "Uso: /retirar [cantidad que tengas en el banco]");
	CHAR_ACTIVE(playerid)[CHARACTER_iBank] -= amount;
	GiveCash(playerid, amount);
	Core_SaveExtra(playerid);
	SendClientMessageEx(playerid, COLOR_OK, "Retiraste $%d.", amount);
	return 1;
}

CMD:pagar(playerid, params[])
{
	new target, amount, Float:x, Float:y, Float:z;
	if (sscanf(params, "ud", target, amount)) return SendClientMessage(playerid, COLOR_ERROR, "Uso: /pagar [ID] [cantidad]");
	if (target == playerid || !IsPlayerConnected(target) || !IsPlaying(target)) return SendClientMessage(playerid, COLOR_ERROR, "Jugador no disponible.");
	GetPlayerPos(target, x, y, z);
	if (!IsPlayerInRangeOfPoint(playerid, 3.0, x, y, z) || GetPlayerVirtualWorld(playerid) != GetPlayerVirtualWorld(target)) return SendClientMessage(playerid, COLOR_ERROR, "Esta muy lejos.");
	if (amount <= 0 || amount > GetPlayerMoney(playerid)) return SendClientMessage(playerid, COLOR_ERROR, "No tienes ese dinero.");
	GiveCash(playerid, -amount);
	GiveCash(target, amount);
	Core_SaveExtra(playerid);
	Core_SaveExtra(target);
	SendClientMessageEx(playerid, COLOR_OK, "Pagaste $%d.", amount);
	SendClientMessageEx(target, COLOR_OK, "Recibiste $%d del ID %d.", amount, playerid);
	return 1;
}

CMD:stats(playerid, params[])
{
	SendClientMessageEx(playerid, COLOR_INFO, "%s | Efectivo: $%d | Banco: $%d", RP_Name(playerid), GetPlayerMoney(playerid), CHAR_ACTIVE(playerid)[CHARACTER_iBank]);
	SendClientMessageEx(playerid, COLOR_INFO, "Empleo: %s | Payday en %d minutos", g_rgeJobs[g_iPlayerJob[playerid]][JOB_szName], PAYDAY_MINUTES - g_iPayMinutes[playerid]);
	return 1;
}
