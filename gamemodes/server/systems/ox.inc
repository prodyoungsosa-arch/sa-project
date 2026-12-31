// API de ox_lib para Pawn (usa el mismo navegador que los dialogos).
//   Ox_Notify(playerid, "Titulo", "Texto", "success", 4000);   // info, success, warning, error
//   Ox_TextUI(playerid, "[R] Comprar");   Ox_HideTextUI(playerid);
//   Ox_Progress(playerid, "Cargando...", 3000);   Ox_ProgressCancel(playerid);
// La barra de progreso es solo visual: el tiempo real lo controla un SetTimerEx del servidor.

stock bool:Ox_Notify(playerid, const title[], const text[], const type[] = "info", duration = 4000)
{
	if (!g_bDlgReady[playerid]) return SendClientMessage(playerid, -1, text);
	static etitle[256], etext[1024];
	Dlg_Encode(title, etitle, sizeof etitle);
	Dlg_Encode(text, etext, sizeof etext);
	CEF_EmitEvent(playerid, DLG_BROWSER_ID, "ox:notify", CEF_STR(etitle), CEF_STR(etext), CEF_STR(type), CEF_INT(duration));
	return true;
}

stock Ox_TextUI(playerid, const text[])
{
	if (!g_bDlgReady[playerid]) return;
	new etext[512];
	Dlg_Encode(text, etext, sizeof etext);
	CEF_EmitEvent(playerid, DLG_BROWSER_ID, "ox:textui", CEF_STR(etext));
}

stock Ox_HideTextUI(playerid) Ox_TextUI(playerid, "");

stock Ox_Progress(playerid, const label[], duration)
{
	if (!g_bDlgReady[playerid]) { GameTextForPlayer(playerid, label, duration, 3); return; }
	new elabel[256];
	Dlg_Encode(label, elabel, sizeof elabel);
	CEF_EmitEvent(playerid, DLG_BROWSER_ID, "ox:progress", CEF_STR(elabel), CEF_INT(duration));
}

stock Ox_ProgressCancel(playerid)
{
	if (g_bDlgReady[playerid]) CEF_EmitEvent(playerid, DLG_BROWSER_ID, "ox:progresscancel");
}

// RxNotify y Notify (include rx_notify) pasan a mostrarse con ox_lib
stock Ox_FromRx(playerid, const title[], const text[], const type[] = "info", length = 3000, confetti = 0, const position[] = "")
{
	#pragma unused confetti, position
	return Ox_Notify(playerid, title, text, type, length);
}
stock Ox_FromNotify(playerid, const text[], const type[] = "info", length = 5000, const caption[] = "")
{
	return Ox_Notify(playerid, caption, text, type, length);
}
#if defined _ALS_RxNotify
	#undef RxNotify
#else
	#define _ALS_RxNotify
#endif
#define RxNotify Ox_FromRx
#if defined _ALS_Notify
	#undef Notify
#else
	#define _ALS_Notify
#endif
#define Notify Ox_FromNotify
