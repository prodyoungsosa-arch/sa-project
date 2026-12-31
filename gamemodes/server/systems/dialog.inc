// Dialogos con la interfaz de ox_lib (scriptfiles/cef/ox). Engancha ShowPlayerDialog, HidePlayerDialog y GetPlayerDialogID:
// el resto de la GM usa los dialogos como siempre y responde en OnDialogResponse.
// Debe incluirse ANTES de cualquier archivo que muestre dialogos.
#define DLG_BROWSER_ID  (4002)

new bool:g_bDlgReady[MAX_PLAYERS];
new g_iDlgId[MAX_PLAYERS] = {-1, ...};
new g_iDlgStyle[MAX_PLAYERS];
new g_iDlgSeq[MAX_PLAYERS];
new g_szDlgBody[MAX_PLAYERS][2048];

stock bool:Dlg_IsOpen(playerid) return g_iDlgId[playerid] != -1;

// los bytes fuera de ASCII viajan como &#N; para no romper los acentos
stock Dlg_Encode(const src[], dest[], size)
{
	new len;
	for (new i; src[i] && len < size - 8; i++)
	{
		new c = src[i] & 0xFF;
		if (c < 128) dest[len++] = c;
		else
		{
			new tmp[8];
			format(tmp, sizeof tmp, "&#%d;", c);
			for (new k; tmp[k]; k++) dest[len++] = tmp[k];
		}
	}
	dest[len] = EOS;
}

// Flechas, Enter y Esc tambien se leen desde el servidor, por si la pagina no recibe el teclado
new const g_iDlgKeys[] = {13, 27, 38, 40};
new g_iDlgEscTimer[MAX_PLAYERS];

stock Dlg_Keys(playerid, bool:on)
{
	if (on) CEF_SetKeyCapture(playerid, true);
	for (new i; i < sizeof g_iDlgKeys; i++) CEF_EnableKey(playerid, g_iDlgKeys[i], on);
}

// devuelve 1 si la tecla era del dialogo
stock Dlg_OnKey(playerid, key, bool:down, bool:repeat)
{
	if (!Dlg_IsOpen(playerid)) return 0;
	for (new i; i < sizeof g_iDlgKeys; i++)
	{
		if (key != g_iDlgKeys[i]) continue;
		if (down && !repeat) CEF_EmitEvent(playerid, DLG_BROWSER_ID, "dlg:key", CEF_INT(key));
		return 1;
	}
	return 0;
}

// el menu de pausa vuelve un momento despues, para que el mismo Esc no lo abra
forward Dlg_RestoreEsc(playerid);
public Dlg_RestoreEsc(playerid)
{
	g_iDlgEscTimer[playerid] = 0;
	if (IsPlayerConnected(playerid) && !Dlg_IsOpen(playerid)) CEF_SetEscapeMenuMode(playerid, CEF_ESCAPE_MENU_GTA);
	return 1;
}

stock Dlg_Close(playerid)
{
	if (!Dlg_IsOpen(playerid)) return;
	g_iDlgId[playerid] = -1;
	Dlg_Keys(playerid, false);
	if (g_iDlgEscTimer[playerid]) KillTimer(g_iDlgEscTimer[playerid]);
	g_iDlgEscTimer[playerid] = SetTimerEx("Dlg_RestoreEsc", 500, false, "i", playerid);
	CEF_EmitEvent(playerid, DLG_BROWSER_ID, "dlg:hide");
	CEF_FocusBrowser(playerid, DLG_BROWSER_ID, false);
}

stock bool:Dlg_Show(playerid, dialogid, DIALOG_STYLE:style, const title[], const body[], const button1[], const button2[] = "")
{
	// sin CEF (o todavia cargando) se usa el dialogo original
	if (!g_bDlgReady[playerid]) return ShowPlayerDialog(playerid, dialogid, style, title, body, button1, button2);
	if (dialogid < 0) { Dlg_Close(playerid); return true; }

	static szTitle[512], szBody[8192], szB1[128], szB2[128];
	Dlg_Encode(title, szTitle, sizeof szTitle);
	Dlg_Encode(body, szBody, sizeof szBody);
	Dlg_Encode(button1, szB1, sizeof szB1);
	Dlg_Encode(button2, szB2, sizeof szB2);

	Inv_Close(playerid);
	g_iDlgId[playerid] = dialogid;
	g_iDlgStyle[playerid] = _:style;
	g_iDlgSeq[playerid]++;
	g_szDlgBody[playerid][0] = EOS;
	strcat(g_szDlgBody[playerid], body, sizeof g_szDlgBody[]);

	CEF_FocusBrowser(playerid, DLG_BROWSER_ID, true);
	Dlg_Keys(playerid, true);
	CEF_SetEscapeMenuMode(playerid, CEF_ESCAPE_MENU_CUSTOM);
	CEF_EmitEvent(playerid, DLG_BROWSER_ID, "dlg:show", CEF_INT(g_iDlgSeq[playerid]), CEF_INT(_:style),
		CEF_STR(szTitle), CEF_STR(szBody), CEF_STR(szB1), CEF_STR(szB2));
	return true;
}

stock bool:Dlg_Hide(playerid)
{
	Dlg_Close(playerid);
	return HidePlayerDialog(playerid);
}

stock Dlg_GetID(playerid) return Dlg_IsOpen(playerid) ? g_iDlgId[playerid] : GetPlayerDialogID(playerid);

// primera columna de la fila elegida, sin colores (como el inputtext original).
// Devuelve false si la fila no existe.
stock bool:Dlg_RowText(playerid, item, dest[], size)
{
	new row = (g_iDlgStyle[playerid] == 5) ? -1 : 0, len;
	new bool:first = true;
	dest[0] = EOS;
	for (new i; g_szDlgBody[playerid][i]; i++)
	{
		new c = g_szDlgBody[playerid][i];
		if (c == '\n') { if (row == item) break; row++; first = true; continue; }
		if (row != item) continue;
		if (c == '\t') first = false;
		if (!first) continue;
		if (c == '{' && strlen(g_szDlgBody[playerid][i]) >= 8 && g_szDlgBody[playerid][i + 7] == '}') { i += 7; continue; }
		if (len < size - 1) dest[len++] = c, dest[len] = EOS;
	}
	return row >= item && item >= 0;
}

stock Dlg_Init()
{
	CEF_AddResource("ox");
	CEF_RegisterEvent("dlg:ready", "Dlg_OnReady");
	CEF_RegisterEvent("dlg:response", "Dlg_OnResponse", Argument_Integer, Argument_Integer, Argument_Integer, Argument_String);
}

stock Dlg_Reset(playerid)
{
	g_bDlgReady[playerid] = false;
	g_iDlgId[playerid] = -1;
}

stock Dlg_OnCefReady(playerid)
{
	Dlg_Reset(playerid);
	CEF_CreateBrowser(playerid, DLG_BROWSER_ID, "http://cef/ox/index.html", false, false);
	CEF_SetBrowserLayer(playerid, DLG_BROWSER_ID, 20);
}

forward Dlg_OnReady(playerid, browserid);
public Dlg_OnReady(playerid, browserid)
{
	if (browserid != DLG_BROWSER_ID) return 0;
	g_bDlgReady[playerid] = true;
	return 1;
}

forward Dlg_OnResponse(playerid, browserid, seq, response, listitem, const input[]);
public Dlg_OnResponse(playerid, browserid, seq, response, listitem, const input[])
{
	// solo se acepta la respuesta del dialogo que esta abierto
	if (browserid != DLG_BROWSER_ID || !Dlg_IsOpen(playerid) || seq != g_iDlgSeq[playerid]) return 0;
	new dialogid = g_iDlgId[playerid], style = g_iDlgStyle[playerid], text[128];
	if (style == 2 || style == 4 || style == 5)
	{
		if (!Dlg_RowText(playerid, listitem, text, sizeof text)) return 0;
	}
	else
	{
		listitem = -1;
		strcat(text, input, sizeof text);
	}
	Dlg_Close(playerid); // antes del callback, que puede abrir otro
	CallLocalFunction("OnDialogResponse", "iiiis", playerid, dialogid, response != 0, listitem, text);
	return 1;
}

#if defined _ALS_ShowPlayerDialog
	#undef ShowPlayerDialog
#else
	#define _ALS_ShowPlayerDialog
#endif
#define ShowPlayerDialog Dlg_Show

#if defined _ALS_HidePlayerDialog
	#undef HidePlayerDialog
#else
	#define _ALS_HidePlayerDialog
#endif
#define HidePlayerDialog Dlg_Hide

#if defined _ALS_GetPlayerDialogID
	#undef GetPlayerDialogID
#else
	#define _ALS_GetPlayerDialogID
#endif
#define GetPlayerDialogID Dlg_GetID
