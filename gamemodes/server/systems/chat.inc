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
	new text[1300];
	strcat(text, "{828BFD}Rol:{FFFFFF} /me /do /g /s /b /mp /dado /manos /sentarse /bailar /parar\n");
	strcat(text, "{828BFD}Inventario:{FFFFFF} I abre, 1-6 bolsillos, 7 espalda, ALT recoge, clic usa lo de la mano\n");
	strcat(text, "{828BFD}Salud:{FFFFFF} /reanimar /hospital (venda, ferula, botiquin, agua, sandwich)\n");
	strcat(text, "{828BFD}Dinero:{FFFFFF} /stats /pagar /banco /depositar /retirar /tienda\n");
	strcat(text, "{828BFD}Trabajo:{FFFFFF} /empleos /empleo /trabajar /terminar /dejarempleo\n");
	strcat(text, "{828BFD}Vehiculo:{FFFFFF} /motor (N) /luces /cargar\n");
	strcat(text, "{828BFD}Calle:{FFFFFF} /robar /saquear /esposar /soltar /cachear\n");
	strcat(text, "{828BFD}Faccion:{FFFFFF} /f /faccion /invitar /aceptar /expulsar /rango /salirfaccion\n");
	strcat(text, "{828BFD}Policia y medicos:{FFFFFF} /servicio /armeria /multar /incautar /arrestar /buscados /tratar\n");
	strcat(text, "{828BFD}Vehiculos:{FFFFFF} R en el concesionario, /misautos /estacionar (R junto al tuyo: seguro)\n");
	strcat(text, "{828BFD}Otros:{FFFFFF} /id /admins /reporte /hora /guardar");
	ShowPlayerDialog(playerid, DIALOG_HELP, DIALOG_STYLE_MSGBOX, "Ayuda", text, "Cerrar", "");
	return 1;
}
