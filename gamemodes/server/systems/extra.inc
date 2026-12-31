// Funciones basicas
CMD:mp(playerid, params[])
{
	new target, text[100], str[145];
	if (sscanf(params, "us[100]", target, text)) return SendClientMessage(playerid, COLOR_ERROR, "Uso: /mp [ID] [mensaje]");
	if (target == playerid || !IsPlayerConnected(target) || !IsPlaying(target)) return SendClientMessage(playerid, COLOR_ERROR, "Jugador no disponible.");
	format(str, sizeof str, "(( MP de %s [%d]: %s ))", RP_Name(playerid), playerid, text);
	SendClientMessage(target, COLOR_ADMIN, str);
	format(str, sizeof str, "(( MP a %s [%d]: %s ))", RP_Name(target), target, text);
	SendClientMessage(playerid, COLOR_ADMIN, str);
	return 1;
}

CMD:id(playerid, params[])
{
	new target;
	if (sscanf(params, "u", target) || !IsPlayerConnected(target) || !IsPlaying(target)) return SendClientMessage(playerid, COLOR_ERROR, "Uso: /id [nombre o ID]");
	SendClientMessageEx(playerid, COLOR_INFO, "%s - ID %d - ping %d", RP_Name(target), target, GetPlayerPing(target));
	return 1;
}

CMD:admins(playerid, params[])
{
	new count;
	for (new i; i < MAX_PLAYERS; i++)
	{
		if (!IsPlayerConnected(i) || !IsPlaying(i) || !g_rgeAccountData[i][ACCOUNT_iAdminLevel]) continue;
		SendClientMessageEx(playerid, COLOR_ADMIN, "%s [%d] - nivel %d", RP_Name(i), i, g_rgeAccountData[i][ACCOUNT_iAdminLevel]);
		count++;
	}
	if (!count) SendClientMessage(playerid, COLOR_INFO, "No hay staff conectado.");
	return 1;
}

new g_iLastReport[MAX_PLAYERS];

CMD:reporte(playerid, params[])
{
	if (!params[0]) return SendClientMessage(playerid, COLOR_ERROR, "Uso: /reporte [texto]");
	if (GetTickCount() - g_iLastReport[playerid] < 30000) return SendClientMessage(playerid, COLOR_ERROR, "Espera 30 segundos entre reportes.");
	new str[145], count;
	format(str, sizeof str, "[REPORTE] %s [%d]: %s", RP_Name(playerid), playerid, params);
	for (new i; i < MAX_PLAYERS; i++)
	{
		if (!IsPlayerConnected(i) || !IsPlaying(i) || !g_rgeAccountData[i][ACCOUNT_iAdminLevel]) continue;
		SendClientMessage(i, COLOR_ADMIN, str);
		count++;
	}
	if (!count) return SendClientMessage(playerid, COLOR_INFO, "No hay staff conectado ahora.");
	g_iLastReport[playerid] = GetTickCount();
	SendClientMessage(playerid, COLOR_OK, "Reporte enviado.");
	return 1;
}

CMD:dado(playerid, params[])
{
	new str[96];
	format(str, sizeof str, "* %s tira un dado y sale %d.", RP_Name(playerid), random(6) + 1);
	SendNearby(playerid, 10.0, COLOR_ME, str);
	return 1;
}

CMD:hora(playerid, params[])
{
	new h, m, s;
	gettime(h, m, s);
	SendClientMessageEx(playerid, COLOR_INFO, "Son las %02d:%02d.", h, m);
	return 1;
}

CMD:guardar(playerid, params[])
{
	Character_Save(playerid);
	Core_SaveExtra(playerid);
	Inv_SaveAll(playerid);
	SendClientMessage(playerid, COLOR_OK, "Personaje guardado.");
	return 1;
}

stock Anim_Check(playerid)
{
	if (GetPlayerState(playerid) == PLAYER_STATE_ONFOOT) return 1;
	SendClientMessage(playerid, COLOR_ERROR, "Tienes que estar a pie.");
	return 0;
}

CMD:manos(playerid, params[])
{
	if (Anim_Check(playerid)) SetPlayerSpecialAction(playerid, SPECIAL_ACTION_HANDSUP);
	return 1;
}

CMD:bailar(playerid, params[])
{
	if (Anim_Check(playerid)) SetPlayerSpecialAction(playerid, SPECIAL_ACTION_DANCE1);
	return 1;
}

CMD:sentarse(playerid, params[])
{
	if (Anim_Check(playerid)) ApplyAnimation(playerid, "BEACH", "ParkSit_M_loop", 4.1, true, false, false, false, 0);
	return 1;
}

CMD:parar(playerid, params[])
{
	if (!Anim_Check(playerid)) return 1;
	SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
	ClearAnimations(playerid);
	return 1;
}

// para corregir coordenadas: parate en el lugar y usa /pos
CMD:pos(playerid, params[])
{
	if (g_rgeAccountData[playerid][ACCOUNT_iAdminLevel] < 3) return SendClientMessage(playerid, COLOR_ERROR, "No tienes permiso.");
	new Float:x, Float:y, Float:z, Float:a;
	GetPlayerPos(playerid, x, y, z);
	GetPlayerFacingAngle(playerid, a);
	SendClientMessageEx(playerid, COLOR_INFO, "Posicion: %.2f, %.2f, %.2f, %.2f", x, y, z, a);
	printf("[pos] %.4f, %.4f, %.4f, %.4f", x, y, z, a);
	return 1;
}

#define DIALOG_TEST     (7102)

// vista previa del diseno
CMD:testdialogo(playerid, params[])
{
	ShowPlayerDialog(playerid, DIALOG_TEST, DIALOG_STYLE_TABLIST_HEADERS, "Interacci\243n / Nina",
		"Opci\243n\tEstado\n[Guardar a tu mascota]\nSexo\tHembra\nHambre\t{8FBF7F}100,0%\nSed\t{8FBF7F}98,8%\nFelicidad\t{8FBF7F}71,0%\nAcariciar\nEnse\241ar muertito\t{D6C96B}0,0%\n{D9706B}[Deshacerte de tu mascota]",
		"Elegir", "Cerrar");
	return 1;
}

// vista previa de las notificaciones, el texto lateral y la barra de progreso
CMD:testox(playerid, params[])
{
	Ox_Notify(playerid, "Banco", "Depositaste $500", "success");
	Ox_TextUI(playerid, "[R] Comprar");
	Ox_Progress(playerid, "Cargando...", 4000);
	SetTimerEx("Ox_TestEnd", 6000, false, "i", playerid);
	return 1;
}

forward Ox_TestEnd(playerid);
public Ox_TestEnd(playerid)
{
	if (IsPlayerConnected(playerid)) Ox_HideTextUI(playerid);
	return 1;
}
