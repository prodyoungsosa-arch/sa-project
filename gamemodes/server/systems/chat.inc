// Chat de rol
stock RP_Name(playerid)
{
	new name[MAX_PLAYER_NAME + 1];
	GetPlayerName(playerid, name, sizeof name);
	for (new i; name[i]; i++) if (name[i] == '_') name[i] = ' ';
	return name;
}

stock RP_Send(playerid, const fmt[], const text[], color, Float:range)
{
	if (!text[0]) return SendClientMessage(playerid, COLOR_ERROR, "Escribe un mensaje despues del comando.");
	new str[145];
	format(str, sizeof str, fmt, RP_Name(playerid), text);
	SendNearby(playerid, range, color, str);
	return 1;
}

CMD:me(playerid, params[]) return RP_Send(playerid, "* %s %s", params, COLOR_ME, 15.0);
CMD:do(playerid, params[]) return RP_Send(playerid, "* (( %s )) %s", params, COLOR_OK, 15.0);
CMD:g(playerid, params[]) return RP_Send(playerid, "%s grita: %s!", params, -1, 30.0);
CMD:s(playerid, params[]) return RP_Send(playerid, "%s susurra: %s", params, 0xBBBBBBFF, 4.0);
CMD:b(playerid, params[]) return RP_Send(playerid, "(( %s: %s ))", params, 0xAAAAAAFF, 15.0);

CMD:ayuda(playerid, params[])
{
	SendClientMessage(playerid, COLOR_INFO, "Chat: /me /do /g (gritar) /s (susurrar) /b (OOC)");
	SendClientMessage(playerid, COLOR_INFO, "Dinero: /stats /pagar /banco /depositar /retirar");
	SendClientMessage(playerid, COLOR_INFO, "Empleos: /empleos /empleo /trabajar /dejarempleo /terminar");
	SendClientMessage(playerid, COLOR_INFO, "Vehiculo: /motor (tecla N) /luces | Inventario: tecla I o /inv");
	SendClientMessage(playerid, COLOR_INFO, "Otros: /mp /id /admins /reporte /dado /hora /guardar");
	SendClientMessage(playerid, COLOR_INFO, "Gestos: /manos /sentarse /bailar /parar");
	return 1;
}
