// Etiquetas CEF ancladas al mundo: aviso [R] en lugares, jugadores, peatones y vehiculos,
// y nombres sobre la cabeza.
#define TAG_PROMPT      (9000)      // 9001..9004 = nombres
#define TAG_NAMES       (4)
#define TAG_BROWSERS    (TAG_NAMES + 1)
#define VK_R            (0x52)

#define DIALOG_PLAYER   (7110)
#define DIALOG_PAY      (7111)
#define DIALOG_BANK     (7112)
#define DIALOG_BANKAMT  (7113)
#define DIALOG_DUTY     (7114)

enum
{
	TG_NONE, TG_JOB, TG_SHOP, TG_BANK, TG_GAS, TG_POLICE, TG_HOSPITAL, TG_DEALER,
	TG_MYCAR, TG_PLAYER, TG_PED, TG_ITEM
}

new bool:g_bTagReady[MAX_PLAYERS][TAG_BROWSERS];
new g_szTagLast[MAX_PLAYERS][TAG_BROWSERS][128];
new g_iTagTarget[MAX_PLAYERS];
new g_iBankAction[MAX_PLAYERS];

stock Tags_OnCefReady(playerid)
{
	for (new i; i < TAG_BROWSERS; i++)
	{
		g_bTagReady[playerid][i] = false;
		g_szTagLast[playerid][i][0] = EOS;
		CEF_CreateWorld2DBrowser(playerid, TAG_PROMPT + i, "http://cef/tags/index.html", 0.0, 0.0, -200.0, 360.0, 90.0, 0.0, 0.5, 1.0);
	}
	CEF_EnableKey(playerid, VK_R, true);
}

stock Tags_Reset(playerid)
{
	for (new i; i < TAG_BROWSERS; i++) g_bTagReady[playerid][i] = false;
}

forward Tags_OnReady(playerid, browserid);
public Tags_OnReady(playerid, browserid)
{
	new i = browserid - TAG_PROMPT;
	if (!(0 <= i < TAG_BROWSERS)) return 0;
	g_bTagReady[playerid][i] = true;
	g_szTagLast[playerid][i][0] = EOS;
	CEF_SetBrowserVisible(playerid, browserid, false);
	return 1;
}

stock Tag_Hide(playerid, i)
{
	if (!g_bTagReady[playerid][i] || !g_szTagLast[playerid][i][0]) return;
	g_szTagLast[playerid][i][0] = EOS;
	CEF_SetBrowserVisible(playerid, TAG_PROMPT + i, false);
}

stock Tag_Show(playerid, i, Float:x, Float:y, Float:z, const sub[], const title[], const key[], const text[], const color[] = "")
{
	if (!g_bTagReady[playerid][i]) return;
	CEF_SetWorld2DBrowserPos(playerid, TAG_PROMPT + i, x, y, z);
	new hash[128];
	format(hash, sizeof hash, "%s|%s|%s|%s|%s", sub, title, key, text, color);
	if (!strcmp(hash, g_szTagLast[playerid][i])) return;
	g_szTagLast[playerid][i][0] = EOS;
	strcat(g_szTagLast[playerid][i], hash, sizeof g_szTagLast[][]);
	new esub[96], etitle[192], etext[192];
	Dlg_Encode(sub, esub, sizeof esub);
	Dlg_Encode(title, etitle, sizeof etitle);
	Dlg_Encode(text, etext, sizeof etext);
	CEF_EmitEvent(playerid, TAG_PROMPT + i, "tag:set", CEF_STR(esub), CEF_STR(etitle), CEF_STR(key), CEF_STR(etext), CEF_STR(color));
	CEF_SetBrowserVisible(playerid, TAG_PROMPT + i, true);
}

stock bool:At(playerid, const Float:p[], Float:radius)
{
	return bool:IsPlayerInRangeOfPoint(playerid, radius, p[0], p[1], p[2]);
}

// que hay delante del jugador; lo usan el aviso y la tecla R
stock Tag_Find(playerid, &data, Float:pos[3], title[48], text[48])
{
	data = 0;
	new bool:driving = (GetPlayerState(playerid) == PLAYER_STATE_DRIVER);
	#define TAGPOS(%0) pos[0] = %0[0], pos[1] = %0[1], pos[2] = %0[2] + 0.6
	if (driving)
	{
		for (new i; i < sizeof g_fGasPos; i++)
		{
			if (!At(playerid, g_fGasPos[i], 14.0)) continue;
			TAGPOS(g_fGasPos[i]);
			title = "Gasolinera", text = "Cargar combustible";
			return TG_GAS;
		}
		return TG_NONE;
	}
	if (IsPlayerInAnyVehicle(playerid)) return TG_NONE;

	new job = Jobs_NearPoint(playerid);
	if (job)
	{
		data = job;
		pos[0] = g_rgeJobs[job][JOB_fX], pos[1] = g_rgeJobs[job][JOB_fY], pos[2] = g_rgeJobs[job][JOB_fZ] + 0.6;
		format(title, sizeof title, "%s", g_rgeJobs[job][JOB_szName]);
		if (!g_iPlayerJob[playerid]) text = "Tomar empleo";
		else if (g_iPlayerJob[playerid] != job) text = "Ya tienes otro empleo";
		else text = g_bWorking[playerid] ? ("Jornada en curso") : ("Empezar jornada");
		return TG_JOB;
	}
	if (At(playerid, g_fShopPos, 2.5)) { TAGPOS(g_fShopPos); title = "Tienda 24/7", text = "Comprar"; return TG_SHOP; }
	if (At(playerid, g_fBankPos, 2.5)) { TAGPOS(g_fBankPos); title = "Banco", text = "Operar"; return TG_BANK; }
	if (At(playerid, g_fPoliceStation, 3.0))
	{
		TAGPOS(g_fPoliceStation); title = "Comisaria";
		if (g_iFaction[playerid] == FAC_POLICE) text = "Servicio policial";
		return TG_POLICE;
	}
	if (At(playerid, g_fMedicBase, 3.0))
	{
		TAGPOS(g_fMedicBase); title = "Hospital";
		if (g_iFaction[playerid] == FAC_MEDIC) text = "Servicio medico";
		return TG_HOSPITAL;
	}
	new d = Dealer_Near(playerid);
	if (d != -1)
	{
		data = d;
		Dealer_GetPos(d, pos, title);
		pos[2] += 0.6;
		text = "Ver vehiculos";
		return TG_DEALER;
	}

	new v = Garage_Near(playerid);
	if (v != -1)
	{
		data = v;
		new vehicleid = Garage_VehicleID(playerid, v);
		GetVehiclePos(vehicleid, pos[0], pos[1], pos[2]);
		pos[2] += 0.8;
		title = "Tu vehiculo";
		text = Garage_IsLocked(playerid, v) ? ("Abrir") : ("Cerrar con seguro");
		return TG_MYCAR;
	}
	new Float:x, Float:y, Float:z;
	for (new i; i < MAX_PLAYERS; i++)
	{
		if (i == playerid || !IsPlayerConnected(i) || IsPlayerNPC(i) || !IsPlaying(i) || GetPlayerVirtualWorld(i) != GetPlayerVirtualWorld(playerid)) continue;
		GetPlayerPos(i, x, y, z);
		if (!IsPlayerInRangeOfPoint(playerid, 2.5, x, y, z)) continue;
		data = i;
		pos[0] = x, pos[1] = y, pos[2] = z;
		text = "Opciones";
		return TG_PLAYER;
	}
	new item, amount;
	Inv_GetSlot(playerid, INV_SLOT_RHAND, item, amount);
	if (item && (1 <= g_rgeInventoryData[item][g_iWeaponID] <= 34) && !IsCop(playerid) && !g_iRobbing[playerid])
	{
		new p = Ped_Near(playerid, 4.0);
		if (p != -1)
		{
			data = p;
			NPC_GetPos(g_iPedId[p], pos[0], pos[1], pos[2]);
			text = "Asaltar";
			return TG_PED;
		}
	}
	for (new i; i < MAX_OBJECTS_FLOOR; i++)
	{
		new it = g_rgeGroundItemData[i][g_iDropItemID];
		if (!it || GetPlayerVirtualWorld(playerid) != g_rgeGroundItemData[i][g_iDropVirtualWorld]) continue;
		if (!IsPlayerInRangeOfPoint(playerid, 2.0, g_rgeGroundItemData[i][g_fDropPosX], g_rgeGroundItemData[i][g_fDropPosY], g_rgeGroundItemData[i][g_fDropPosZ])) continue;
		pos[0] = g_rgeGroundItemData[i][g_fDropPosX], pos[1] = g_rgeGroundItemData[i][g_fDropPosY], pos[2] = g_rgeGroundItemData[i][g_fDropPosZ];
		format(text, sizeof text, "Recoger %s", g_rgeInventoryData[it][g_szItemName]);
		return TG_ITEM;
	}
	#undef TAGPOS
	return TG_NONE;
}

stock bool:Tags_Blocked(playerid)
{
	return !IsPlaying(playerid) || Dlg_IsOpen(playerid) || g_InvOpen[playerid] || Dealer_IsBusy(playerid) || g_bCuffed[playerid] || (g_iInjury[playerid] & INJ_DOWN);
}

stock Tags_Update(playerid)
{
	if (Tags_Blocked(playerid))
	{
		for (new i; i < TAG_BROWSERS; i++) Tag_Hide(playerid, i);
		return;
	}
	new data, Float:pos[3], title[48], text[48];
	new type = Tag_Find(playerid, data, pos, title, text);
	if (type == TG_NONE) Tag_Hide(playerid, 0);
	else Tag_Show(playerid, 0, pos[0], pos[1], pos[2], "", title, (type == TG_ITEM) ? ("ALT") : ("R"), text);

	// nombres de los jugadores cercanos
	new used = 1, Float:x, Float:y, Float:z, name[48], sub[24], color[8];
	for (new i; i < MAX_PLAYERS && used < TAG_BROWSERS; i++)
	{
		if (i == playerid || !IsPlayerConnected(i) || IsPlayerNPC(i) || !IsPlaying(i) || !IsPlayerStreamedIn(i, playerid)) continue;
		GetPlayerPos(i, x, y, z);
		if (!IsPlayerInRangeOfPoint(playerid, 12.0, x, y, z)) continue;
		sub[0] = EOS, color[0] = EOS;
		if (g_bAdminDuty[i]) name = "STAFF";
		else if (IsCop(i)) format(name, sizeof name, "Policia #%d", i), color = "6ea8ff";
		else if (IsMedic(i)) format(name, sizeof name, "Medico #%d", i), color = "6fe0a0";
		else format(name, sizeof name, "Desconocido #%d", i);
		if (g_iInjury[i] & INJ_DOWN) sub = "Inconsciente";
		else if (g_iWanted[i]) sub = "Sospechoso";
		Tag_Show(playerid, used++, x, y, z + 1.1, sub, name, "", "", color);
	}
	while (used < TAG_BROWSERS) Tag_Hide(playerid, used++);
}

stock Tag_Press(playerid)
{
	if (Tags_Blocked(playerid) || CEF_IsChatInputOpen(playerid)) return 0;
	new data, Float:pos[3], title[48], text[48], empty[1];
	switch (Tag_Find(playerid, data, pos, title, text))
	{
		case TG_JOB:
		{
			if (!g_iPlayerJob[playerid]) pc_cmd_empleo(playerid, empty);
			else if (g_iPlayerJob[playerid] == data) pc_cmd_trabajar(playerid, empty);
			else SendClientMessage(playerid, COLOR_ERROR, "Usa /dejarempleo antes de tomar otro.");
		}
		case TG_SHOP: pc_cmd_tienda(playerid, empty);
		case TG_GAS: pc_cmd_cargar(playerid, empty);
		case TG_DEALER: Dealer_Open(playerid, data);
		case TG_MYCAR: Garage_ToggleLock(playerid, data);
		case TG_PED: pc_cmd_robar(playerid, empty);
		case TG_BANK:
		{
			new str[128];
			format(str, sizeof str, "Saldo: $%d\nDepositar\nRetirar", CHAR_ACTIVE(playerid)[CHARACTER_iBank]);
			ShowPlayerDialog(playerid, DIALOG_BANK, DIALOG_STYLE_LIST, "Banco", str, "Elegir", "Cerrar");
		}
		case TG_POLICE:
			if (g_iFaction[playerid] == FAC_POLICE) ShowPlayerDialog(playerid, DIALOG_DUTY, DIALOG_STYLE_LIST, "Comisaria", "Entrar o salir de servicio\nRetirar equipo", "Elegir", "Cerrar");
		case TG_HOSPITAL:
			if (g_iFaction[playerid] == FAC_MEDIC) pc_cmd_servicio(playerid, empty);
		case TG_PLAYER:
		{
			g_iTagTarget[playerid] = data;
			ShowPlayerDialog(playerid, DIALOG_PLAYER, DIALOG_STYLE_LIST, "Opciones",
				"Pagar\nDar el objeto de tu mano\nCachear\nEsposar\nSoltar\nReanimar\nTratar heridas\nSaquear", "Elegir", "Cerrar");
		}
	}
	return 1;
}

stock Tags_OnDialog(playerid, dialogid, response, listitem, const input[])
{
	if (!response || !IsPlaying(playerid)) return 1;
	new empty[1], args[24], target = g_iTagTarget[playerid];
	switch (dialogid)
	{
		case DIALOG_PLAYER:
		{
			format(args, sizeof args, "%d", target);
			switch (listitem)
			{
				case 0: ShowPlayerDialog(playerid, DIALOG_PAY, DIALOG_STYLE_INPUT, "Pagar", "Cuanto quieres dar?", "Pagar", "Cancelar");
				case 1: { if (Inv_CanUse(playerid)) Inv_Give(playerid, 0); }
				case 2: pc_cmd_cachear(playerid, args);
				case 3: pc_cmd_esposar(playerid, args);
				case 4: pc_cmd_soltar(playerid, args);
				case 5: pc_cmd_reanimar(playerid, args);
				case 6: pc_cmd_tratar(playerid, args);
				case 7: pc_cmd_saquear(playerid, args);
			}
		}
		case DIALOG_PAY:
		{
			format(args, sizeof args, "%d %d", target, strval(input));
			pc_cmd_pagar(playerid, args);
		}
		case DIALOG_BANK:
		{
			if (listitem == 1 || listitem == 2)
			{
				g_iBankAction[playerid] = listitem;
				ShowPlayerDialog(playerid, DIALOG_BANKAMT, DIALOG_STYLE_INPUT, "Banco", "Cantidad:", "Aceptar", "Cancelar");
			}
		}
		case DIALOG_BANKAMT:
		{
			format(args, sizeof args, "%d", strval(input));
			if (g_iBankAction[playerid] == 1) pc_cmd_depositar(playerid, args);
			else pc_cmd_retirar(playerid, args);
		}
		case DIALOG_DUTY:
		{
			if (listitem == 0) pc_cmd_servicio(playerid, empty);
			else pc_cmd_armeria(playerid, empty);
		}
	}
	return 1;
}
