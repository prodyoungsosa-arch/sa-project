#if defined _MODULE_CEF_FUNCTIONS
	#endinput
#endif
#define _MODULE_CEF_FUNCTIONS

stock Cef_Open(playerid, iBrowserId, const szUrl[])
{
	CEF_CreateBrowser(playerid, iBrowserId, szUrl, true);
}

stock Cef_Close(playerid, iBrowserId)
{
	CEF_FocusBrowser(playerid, iBrowserId, false);
	CEF_DestroyBrowser(playerid, iBrowserId);
}
