// Facciones: policia, medicos, mafia y pandilla. Rango 1 a 5 (5 = lider)
#define FAC_POLICE  (1)
#define FAC_MEDIC   (2)
#define FAC_MAFIA   (3)
#define FAC_GANG    (4)

new const g_szFactions[5][16] = {"Civil", "Policia", "Medicos", "Mafia", "Pandilla"};
new const Float:g_fPoliceStation[3] = {1554.6, -1675.6, 16.2};
new const Float:g_fMedicBase[3] = {1172.0, -1323.3, 15.4};
new g_iInvite[MAX_PLAYERS];
new g_iInviter[MAX_PLAYERS];

stock Factions_Init()
{
	CreateDynamicMapIcon(g_fPoliceStation[0], g_fPoliceStation[1], g_fPoliceStation[2], 30, 0);
	CreateDynamicMapIcon(g_fMedicBase[0], g_fMedicBase[1], g_fMedicBase[2], 22, 0);
}

stock bool:IsCop(playerid) return g_iFaction[playerid] == FAC_POLICE && g_bDuty[playerid];
stock bool:IsMedic(playerid) return g_iFaction[playerid] == FAC_MEDIC && g_bDuty[playerid];

stock Faction_Send(faction, const text[], bool:onlyDuty = false)
{
	for (new i; i < MAX_PLAYERS; i++)
	{
		if (!IsPlayerConnected(i) || IsPlayerNPC(i) || !IsPlaying(i) || g_iFaction[i] != faction) continue;
		if (onlyDuty && !g_bDuty[i]) continue;
		SendClientMessage(i, COLOR_INFO, text);
	}
}

// lee un ID de params y exige que este cerca
stock Target_Near(playerid, const params[], &target, Float:range = 3.0)
{
	new Float:x, Float:y, Float:z;
	if (sscanf(params, "u", target) || target == playerid || !IsPlayerConnected(target) || IsPlayerNPC(target) || !IsPlaying(target))
		return SendClientMessage(playerid, COLOR_ERROR, "Indica un jugador valido (ID)."), 0;
	GetPlayerPos(target, x, y, z);
	if (!IsPlayerInRangeOfPoint(playerid, range, x, y, z) || GetPlayerInterior(playerid) != GetPlayerInterior(target) || GetPlayerVirtualWorld(playerid) != GetPlayerVirtualWorld(target))
		return SendClientMessage(playerid, COLOR_ERROR, "Esta muy lejos."), 0;
	return 1;
}

stock SetCuffed(playerid, bool:on)
{
	g_bCuffed[playerid] = on;
	if (on)
	{
		Inv_Close(playerid);
		ResetPlayerWeapons(playerid);
		SetPlayerSpecialAction(playerid, SPECIAL_ACTION_CUFFED);
		SetPVarInt(playerid, "EstaCrack", 1);
	}
	else
	{
		SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
		DeletePVar(playerid, "EstaCrack");
		Inv_ApplyHand(playerid, INV_SLOT_RHAND);
	}
}

stock Jail_Apply(playerid)
{
	SetCuffed(playerid, false);
	ResetPlayerWeapons(playerid);
	SetPlayerInterior(playerid, 6);
	SetPlayerVirtualWorld(playerid, 0);
	SetPlayerPos(playerid, 264.6, 77.5, 1001.1);
}

stock Jail_Tick()
{
	for (new i; i < MAX_PLAYERS; i++)
	{
		if (!IsPlayerConnected(i) || IsPlayerNPC(i) || !IsPlaying(i) || !g_iJail[i]) continue;
		if (--g_iJail[i]) continue;
		SetPlayerInterior(i, 0);
		SetPlayerPos(i, g_fPoliceStation[0], g_fPoliceStation[1], g_fPoliceStation[2]);
		SendClientMessage(i, COLOR_OK, "Cumpliste tu condena.");
		Core_SaveExtra(i);
	}
}

stock Police_RemoveGear(playerid)
{
	new item, amount;
	for (new s; s < INV_SLOTS; s++)
	{
		Inv_GetSlot(playerid, s, item, amount);
		if (item == 3 || item == 40)
		{
			Inv_SetSlot(playerid, s, 0, 0);
			Inv_AfterChange(playerid, s);
		}
	}
}

stock Duty_Off(playerid)
{
	if (!g_bDuty[playerid]) return;
	g_bDuty[playerid] = false;
	if (g_iFaction[playerid] == FAC_POLICE) Police_RemoveGear(playerid);
	SetPlayerSkin(playerid, CHAR_ACTIVE(playerid)[CHARACTER_iSkin]);
}

CMD:setlider(playerid, params[])
{
	if (g_rgeAccountData[playerid][ACCOUNT_iAdminLevel] < 3) return SendClientMessage(playerid, COLOR_ERROR, "No tienes permiso.");
	new target, f;
	if (sscanf(params, "ud", target, f) || f < 0 || f > FAC_GANG || !IsPlayerConnected(target) || IsPlayerNPC(target) || !IsPlaying(target))
		return SendClientMessage(playerid, COLOR_ERROR, "Uso: /setlider [ID] [0 civil, 1 policia, 2 medicos, 3 mafia, 4 pandilla]");
	Duty_Off(target);
	g_iFaction[target] = f;
	g_iRank[target] = f ? 5 : 0;
	Core_SaveExtra(target);
	SendClientMessageEx(target, COLOR_OK, "Ahora perteneces a: %s.", g_szFactions[f]);
	return 1;
}

CMD:invitar(playerid, params[])
{
	new target;
	if (!g_iFaction[playerid] || g_iRank[playerid] < 4) return SendClientMessage(playerid, COLOR_ERROR, "Necesitas rango 4 o mas.");
	if (!Target_Near(playerid, params, target)) return 1;
	if (g_iFaction[target]) return SendClientMessage(playerid, COLOR_ERROR, "Ya esta en una faccion.");
	g_iInvite[target] = g_iFaction[playerid];
	g_iInviter[target] = playerid;
	SendClientMessageEx(target, COLOR_INFO, "%s te invito a %s. Usa /aceptar.", RP_Name(playerid), g_szFactions[g_iFaction[playerid]]);
	SendClientMessage(playerid, COLOR_OK, "Invitacion enviada.");
	return 1;
}

CMD:aceptar(playerid, params[])
{
	new f = g_iInvite[playerid], from = g_iInviter[playerid];
	if (!f || !IsPlayerConnected(from) || g_iFaction[from] != f || g_iFaction[playerid]) return SendClientMessage(playerid, COLOR_ERROR, "No tienes invitaciones.");
	g_iFaction[playerid] = f;
	g_iRank[playerid] = 1;
	g_iInvite[playerid] = 0;
	Core_SaveExtra(playerid);
	new str[96];
	format(str, sizeof str, "%s se unio a la faccion.", RP_Name(playerid));
	Faction_Send(f, str);
	return 1;
}

CMD:expulsar(playerid, params[])
{
	new target;
	if (!g_iFaction[playerid] || g_iRank[playerid] < 4) return SendClientMessage(playerid, COLOR_ERROR, "Necesitas rango 4 o mas.");
	if (sscanf(params, "u", target) || !IsPlayerConnected(target) || !IsPlaying(target) || g_iFaction[target] != g_iFaction[playerid] || g_iRank[target] >= g_iRank[playerid])
		return SendClientMessage(playerid, COLOR_ERROR, "No puedes expulsar a ese jugador.");
	Duty_Off(target);
	g_iFaction[target] = 0;
	g_iRank[target] = 0;
	Core_SaveExtra(target);
	SendClientMessage(target, COLOR_ERROR, "Fuiste expulsado de la faccion.");
	SendClientMessage(playerid, COLOR_OK, "Expulsado.");
	return 1;
}

CMD:rango(playerid, params[])
{
	new target, r;
	if (!g_iFaction[playerid] || g_iRank[playerid] < 5) return SendClientMessage(playerid, COLOR_ERROR, "Solo el lider.");
	if (sscanf(params, "ud", target, r) || r < 1 || r > 5 || target == playerid || !IsPlayerConnected(target) || !IsPlaying(target) || g_iFaction[target] != g_iFaction[playerid])
		return SendClientMessage(playerid, COLOR_ERROR, "Uso: /rango [ID de tu faccion] [1-5]");
	g_iRank[target] = r;
	Core_SaveExtra(target);
	SendClientMessageEx(target, COLOR_OK, "Tu rango ahora es %d.", r);
	SendClientMessage(playerid, COLOR_OK, "Rango cambiado.");
	return 1;
}

CMD:salirfaccion(playerid, params[])
{
	if (!g_iFaction[playerid]) return SendClientMessage(playerid, COLOR_ERROR, "No estas en una faccion.");
	Duty_Off(playerid);
	g_iFaction[playerid] = 0;
	g_iRank[playerid] = 0;
	Core_SaveExtra(playerid);
	SendClientMessage(playerid, COLOR_OK, "Saliste de la faccion.");
	return 1;
}

CMD:f(playerid, params[])
{
	if (!g_iFaction[playerid] || !params[0]) return SendClientMessage(playerid, COLOR_ERROR, "Uso: /f [mensaje] (en una faccion)");
	new str[145];
	format(str, sizeof str, "[%s] %s (%d): %s", g_szFactions[g_iFaction[playerid]], RP_Name(playerid), g_iRank[playerid], params);
	Faction_Send(g_iFaction[playerid], str);
	return 1;
}

CMD:faccion(playerid, params[])
{
	if (!g_iFaction[playerid]) return SendClientMessage(playerid, COLOR_ERROR, "Eres civil.");
	for (new i; i < MAX_PLAYERS; i++)
		if (IsPlayerConnected(i) && !IsPlayerNPC(i) && IsPlaying(i) && g_iFaction[i] == g_iFaction[playerid])
			SendClientMessageEx(playerid, COLOR_INFO, "%s [%d] rango %d%s", RP_Name(i), i, g_iRank[i], g_bDuty[i] ? (" (en servicio)") : (""));
	return 1;
}

CMD:servicio(playerid, params[])
{
	new f = g_iFaction[playerid];
	if (f != FAC_POLICE && f != FAC_MEDIC) return SendClientMessage(playerid, COLOR_ERROR, "Tu faccion no tiene servicio.");
	new near;
	if (f == FAC_POLICE) near = IsPlayerInRangeOfPoint(playerid, 5.0, g_fPoliceStation[0], g_fPoliceStation[1], g_fPoliceStation[2]);
	else near = IsPlayerInRangeOfPoint(playerid, 6.0, g_fMedicBase[0], g_fMedicBase[1], g_fMedicBase[2]);
	if (!near) return SendClientMessage(playerid, COLOR_ERROR, "Ve a tu base.");
	if (g_bDuty[playerid]) { Duty_Off(playerid); return SendClientMessage(playerid, COLOR_INFO, "Fuera de servicio."); }
	g_bDuty[playerid] = true;
	SetPlayerSkin(playerid, f == FAC_POLICE ? 280 : 274);
	SendClientMessage(playerid, COLOR_OK, "En servicio.");
	return 1;
}

CMD:armeria(playerid, params[])
{
	if (!IsCop(playerid) || !IsPlayerInRangeOfPoint(playerid, 5.0, g_fPoliceStation[0], g_fPoliceStation[1], g_fPoliceStation[2]))
		return SendClientMessage(playerid, COLOR_ERROR, "Solo policias en servicio, en la comisaria.");
	Police_RemoveGear(playerid);
	new const items[2] = {3, 40};
	for (new i; i < 2; i++)
	{
		new slot = Inv_FreeHand(playerid);
		if (g_rgeInventoryData[items[i]][g_iStorageType] == 1 && Inv_FreePocket(playerid) != -1) slot = Inv_FreePocket(playerid);
		if (slot == -1) continue;
		Inv_SetSlot(playerid, slot, items[i], g_rgeInventoryData[items[i]][g_iDefaultAmount]);
		Inv_AfterChange(playerid, slot);
	}
	SetPlayerArmour(playerid, 100.0);
	SendClientMessage(playerid, COLOR_OK, "Equipo entregado.");
	return 1;
}

CMD:esposar(playerid, params[])
{
	new t;
	if (!IsCop(playerid) && g_iFaction[playerid] != FAC_MAFIA && g_iFaction[playerid] != FAC_GANG) return SendClientMessage(playerid, COLOR_ERROR, "No puedes hacer eso.");
	if (!Target_Near(playerid, params, t)) return 1;
	// los delincuentes solo pueden atar a alguien inconsciente o con las manos arriba
	if (!IsCop(playerid) && !(g_iInjury[t] & INJ_DOWN) && GetPlayerSpecialAction(t) != SPECIAL_ACTION_HANDSUP)
		return SendClientMessage(playerid, COLOR_ERROR, "Debe estar inconsciente o con las manos arriba (/manos).");
	if (g_iInjury[t] & INJ_DOWN && IsCop(playerid)) return SendClientMessage(playerid, COLOR_ERROR, "Esta inconsciente.");
	SetCuffed(t, true);
	new str[96];
	format(str, sizeof str, "* %s inmoviliza a %s.", RP_Name(playerid), RP_Name(t));
	SendNearby(playerid, 15.0, COLOR_ME, str);
	return 1;
}

CMD:soltar(playerid, params[])
{
	new t;
	if (!Target_Near(playerid, params, t)) return 1;
	if (!g_bCuffed[t]) return SendClientMessage(playerid, COLOR_ERROR, "No esta esposado.");
	SetCuffed(t, false);
	SendClientMessage(playerid, COLOR_OK, "Lo soltaste.");
	return 1;
}

CMD:cachear(playerid, params[])
{
	new t, item, amount;
	if (!Target_Near(playerid, params, t)) return 1;
	if (!IsCop(playerid) && !g_bCuffed[t]) return SendClientMessage(playerid, COLOR_ERROR, "Debe estar inmovilizado.");
	SendClientMessageEx(playerid, COLOR_INFO, "Objetos de %s:", RP_Name(t));
	for (new s; s < INV_SLOTS; s++)
	{
		Inv_GetSlot(t, s, item, amount);
		if (item) SendClientMessageEx(playerid, -1, "- %s x%d", g_rgeInventoryData[item][g_szItemName], amount);
	}
	SendClientMessageEx(t, COLOR_ME, "%s te esta cacheando.", RP_Name(playerid));
	return 1;
}

CMD:incautar(playerid, params[])
{
	new t, item, amount, count;
	if (!IsCop(playerid)) return SendClientMessage(playerid, COLOR_ERROR, "Solo policias en servicio.");
	if (!Target_Near(playerid, params, t)) return 1;
	if (!g_bCuffed[t]) return SendClientMessage(playerid, COLOR_ERROR, "Esposalo primero.");
	for (new s; s < INV_SLOTS; s++)
	{
		Inv_GetSlot(t, s, item, amount);
		// armas y sustancias
		if ((1 <= item <= 39) || (43 <= item <= 46) || (56 <= item <= 64) || (68 <= item <= 72))
		{
			Inv_SetSlot(t, s, 0, 0);
			Inv_AfterChange(t, s);
			count++;
		}
	}
	SendClientMessageEx(playerid, COLOR_OK, "Incautaste %d objetos.", count);
	return 1;
}

CMD:multar(playerid, params[])
{
	new t, amount;
	if (!IsCop(playerid)) return SendClientMessage(playerid, COLOR_ERROR, "Solo policias en servicio.");
	if (sscanf(params, "ud", t, amount) || amount < 1 || amount > 5000 || !IsPlayerConnected(t) || IsPlayerNPC(t) || !IsPlaying(t) || t == playerid)
		return SendClientMessage(playerid, COLOR_ERROR, "Uso: /multar [ID] [1-5000]");
	new Float:x, Float:y, Float:z;
	GetPlayerPos(t, x, y, z);
	if (!IsPlayerInRangeOfPoint(playerid, 5.0, x, y, z)) return SendClientMessage(playerid, COLOR_ERROR, "Esta muy lejos.");
	if (amount > CHAR_ACTIVE(t)[CHARACTER_iBank]) return SendClientMessage(playerid, COLOR_ERROR, "No tiene saldo suficiente en el banco.");
	CHAR_ACTIVE(t)[CHARACTER_iBank] -= amount;
	Core_SaveExtra(t);
	SendClientMessageEx(t, COLOR_ERROR, "Multa de $%d (debitada del banco).", amount);
	SendClientMessage(playerid, COLOR_OK, "Multa aplicada.");
	return 1;
}

CMD:arrestar(playerid, params[])
{
	new t, minutes;
	if (!IsCop(playerid) || !IsPlayerInRangeOfPoint(playerid, 8.0, g_fPoliceStation[0], g_fPoliceStation[1], g_fPoliceStation[2]))
		return SendClientMessage(playerid, COLOR_ERROR, "Solo policias en servicio, en la comisaria.");
	if (sscanf(params, "ud", t, minutes) || minutes < 1 || minutes > 30 || !IsPlayerConnected(t) || IsPlayerNPC(t) || !IsPlaying(t) || t == playerid)
		return SendClientMessage(playerid, COLOR_ERROR, "Uso: /arrestar [ID] [1-30 minutos]");
	new Float:x, Float:y, Float:z;
	GetPlayerPos(t, x, y, z);
	if (!g_bCuffed[t] || !IsPlayerInRangeOfPoint(playerid, 5.0, x, y, z)) return SendClientMessage(playerid, COLOR_ERROR, "Debe estar esposado y a tu lado.");
	g_iJail[t] = minutes * 60;
	g_iWanted[t] = 0;
	SetPlayerWantedLevel(t, 0);
	Jail_Apply(t);
	Core_SaveExtra(t);
	SendClientMessageEx(t, COLOR_ERROR, "Fuiste arrestado por %d minutos.", minutes);
	return 1;
}

CMD:buscados(playerid, params[])
{
	if (!IsCop(playerid)) return SendClientMessage(playerid, COLOR_ERROR, "Solo policias en servicio.");
	new count;
	for (new i; i < MAX_PLAYERS; i++)
		if (IsPlayerConnected(i) && !IsPlayerNPC(i) && g_iWanted[i]) SendClientMessageEx(playerid, COLOR_INFO, "%s [%d] - nivel %d", RP_Name(i), i, g_iWanted[i]), count++;
	if (!count) SendClientMessage(playerid, COLOR_INFO, "No hay buscados.");
	return 1;
}

CMD:reanimar(playerid, params[])
{
	new t, item, amount;
	if (!Target_Near(playerid, params, t)) return 1;
	if (!(g_iInjury[t] & INJ_DOWN)) return SendClientMessage(playerid, COLOR_ERROR, "No esta inconsciente.");
	if (!IsMedic(playerid))
	{
		// sin ser medico hace falta un botiquin en la mano
		Inv_GetSlot(playerid, INV_SLOT_RHAND, item, amount);
		if (item != 53) return SendClientMessage(playerid, COLOR_ERROR, "Necesitas un botiquin en la mano.");
		Inv_SetSlot(playerid, INV_SLOT_RHAND, item, amount - 1);
		Inv_AfterChange(playerid, INV_SLOT_RHAND);
	}
	else GiveCash(playerid, 150);
	Health_Revive(t);
	g_iInjury[t] = 0;
	SetPlayerHealth(t, 50.0);
	new str[96];
	format(str, sizeof str, "* %s reanima a %s.", RP_Name(playerid), RP_Name(t));
	SendNearby(playerid, 15.0, COLOR_ME, str);
	return 1;
}

CMD:tratar(playerid, params[])
{
	new t;
	if (!IsMedic(playerid)) return SendClientMessage(playerid, COLOR_ERROR, "Solo medicos en servicio.");
	if (!Target_Near(playerid, params, t)) return 1;
	if (g_iInjury[t] & INJ_DOWN) return SendClientMessage(playerid, COLOR_ERROR, "Usa /reanimar.");
	g_iInjury[t] = 0;
	SetPlayerHealth(t, 100.0);
	SendClientMessage(t, COLOR_OK, "Un medico curo tus heridas.");
	SendClientMessage(playerid, COLOR_OK, "Paciente tratado.");
	return 1;
}

new g_iLastLoot[MAX_PLAYERS];

CMD:saquear(playerid, params[])
{
	new t;
	if (!Target_Near(playerid, params, t)) return 1;
	if (!(g_iInjury[t] & INJ_DOWN) && !g_bCuffed[t]) return SendClientMessage(playerid, COLOR_ERROR, "Debe estar inconsciente o inmovilizado.");
	if (g_iLastLoot[t] && GetTickCount() - g_iLastLoot[t] < 600000) return SendClientMessage(playerid, COLOR_ERROR, "Ya le vaciaron los bolsillos.");
	new cash = GetPlayerMoney(t) / 5;
	if (cash > 1000) cash = 1000;
	if (cash <= 0) return SendClientMessage(playerid, COLOR_INFO, "No tiene efectivo.");
	g_iLastLoot[t] = GetTickCount();
	GiveCash(t, -cash);
	GiveCash(playerid, cash);
	Core_SaveExtra(t);
	Core_SaveExtra(playerid);
	SendClientMessageEx(playerid, COLOR_OK, "Le sacaste $%d.", cash);
	SendClientMessageEx(t, COLOR_ERROR, "Te robaron $%d.", cash);
	return 1;
}
