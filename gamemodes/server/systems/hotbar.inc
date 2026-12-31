// HUD: hotbar (teclas 1-6 bolsillos, 7 espalda), estado, velocidad y combustible
#define HOTBAR_SLOTS    (7)

new bool:g_bHudReady[MAX_PLAYERS];
new g_szHudLast[MAX_PLAYERS][900];

stock Hud_OnCefReady(playerid)
{
	g_bHudReady[playerid] = false;
	CEF_CreateBrowser(playerid, HUD_BROWSER_ID, "http://cef/hud/index.html", false, false);
	CEF_SetBrowserLayer(playerid, HUD_BROWSER_ID, 5);
	CEF_SetKeyCapture(playerid, true);
	for (new k; k < HOTBAR_SLOTS; k++) CEF_EnableKey(playerid, '1' + k, true);
}

forward Hud_OnReady(playerid, browserid);
public Hud_OnReady(playerid, browserid)
{
	if (browserid != HUD_BROWSER_ID) return 0;
	g_bHudReady[playerid] = true;
	g_szHudLast[playerid][0] = EOS;
	return 1;
}

stock Hud_Reset(playerid)
{
	g_bHudReady[playerid] = false;
	g_iHotFrom[playerid] = -1;
}

stock Float:Vehicle_Speed(vehicleid)
{
	new Float:x, Float:y, Float:z;
	GetVehicleVelocity(vehicleid, x, y, z);
	return floatsqroot(x * x + y * y + z * z) * 180.0;
}

stock Hud_Update(playerid)
{
	if (!g_bHudReady[playerid]) return;
	static json[900], row[96];
	new bool:show = IsPlaying(playerid) && !(Dealer_IsBusy(playerid) && !g_iTestVehicle[playerid]);
	format(json, sizeof json, "{\"v\":%d,\"s\":[", show);
	for (new k; show && k < HOTBAR_SLOTS; k++)
	{
		new slot = (k == 6) ? INV_SLOT_BACK : k, item, amount, held = 0;
		Inv_GetSlot(playerid, slot, item, amount);
		if (!item && g_iHotFrom[playerid] == slot)
		{
			Inv_GetSlot(playerid, INV_SLOT_RHAND, item, amount);
			held = (item != 0);
		}
		if (k) strcat(json, ",");
		if (!item) { strcat(json, "[]"); continue; }
		new capacity = g_rgeInventoryData[item][g_iMaxAmount];
		new pct = (capacity > 1) ? amount * 100 / capacity : 100;
		format(row, sizeof row, "[\"%s\",%d,%d,%d,%d]", g_rgeInventoryData[item][g_szItemName], g_rgeInventoryData[item][g_iModelID], amount, pct > 100 ? 100 : pct, held);
		strcat(json, row);
	}
	new Float:health, speed = -1, fuel = 0;
	GetPlayerHealth(playerid, health);
	if (GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
	{
		new v = GetPlayerVehicleID(playerid);
		speed = floatround(Vehicle_Speed(v));
		fuel = floatround(100.0 - g_fFuelUsed[v]);
	}
	format(row, sizeof row, "],\"st\":[%d,%d,%d,%d,%d,%d]}", floatround(health), 100 - g_iHunger[playerid], 100 - g_iThirst[playerid], g_iInjury[playerid], speed, fuel);
	strcat(json, row);
	if (!strcmp(json, g_szHudLast[playerid])) return;
	strcat((g_szHudLast[playerid][0] = EOS, g_szHudLast[playerid]), json, sizeof g_szHudLast[]);
	CEF_EmitEvent(playerid, HUD_BROWSER_ID, "hud:state", CEF_STR(json));
}

stock Hotbar_Press(playerid, k)
{
	if (!IsPlaying(playerid) || !Inv_CanUse(playerid) || g_bCuffed[playerid] || g_InvOpen[playerid]) return 0;
	if (CEF_IsChatInputOpen(playerid) || GetPlayerDialogID(playerid) != INVALID_DIALOG_ID) return 0;
	new slot = (k == 6) ? INV_SLOT_BACK : k, item, amount, hand, handAmount;
	Inv_SyncAmmo(playerid);
	Inv_GetSlot(playerid, slot, item, amount);
	Inv_GetSlot(playerid, INV_SLOT_RHAND, hand, handAmount);
	if (item)
	{
		if (Inv_Move(playerid, slot, INV_SLOT_RHAND, amount)) g_iHotFrom[playerid] = slot;
	}
	else if (hand && Inv_Move(playerid, INV_SLOT_RHAND, slot, handAmount)) g_iHotFrom[playerid] = -1;
	Hud_Update(playerid);
	return 1;
}
