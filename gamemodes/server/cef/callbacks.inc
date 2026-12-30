#if defined _MODULE_CEF_CALLBACKS
	#endinput
#endif
#define _MODULE_CEF_CALLBACKS

public OnCefInitialize(playerid, bool:success, E_CEF_INIT_REASON:reason, const message[])
{
	if (!success)
	{
		Kick(playerid);
	}

	#if defined CEFM_OnCefInitialize
		return CEFM_OnCefInitialize(playerid, success, reason, message);
	#else
		return 1;
	#endif
}

#if defined _ALS_OnCefInitialize
	#undef OnCefInitialize
#else
	#define _ALS_OnCefInitialize
#endif
#define OnCefInitialize CEFM_OnCefInitialize

#if defined CEFM_OnCefInitialize
	forward CEFM_OnCefInitialize(playerid, bool:success, E_CEF_INIT_REASON:reason, const message[]);
#endif


public OnCefReady(playerid)
{
	Inv_OnCefReady(playerid);
	#if defined CEFM_OnCefReady
		return CEFM_OnCefReady(playerid);
	#else
		return 1;
	#endif
}

#if defined _ALS_OnCefReady
	#undef OnCefReady
#else
	#define _ALS_OnCefReady
#endif
#define OnCefReady CEFM_OnCefReady

#if defined CEFM_OnCefReady
	forward CEFM_OnCefReady(playerid);
#endif


public OnCefPressKey(playerid, key, bool:down, bool:repeat)
{
	Inv_OnPressKey(playerid, key, down, repeat);
	#if defined CEFM_OnCefPressKey
		return CEFM_OnCefPressKey(playerid, key, down, repeat);
	#else
		return 1;
	#endif
}

#if defined _ALS_OnCefPressKey
	#undef OnCefPressKey
#else
	#define _ALS_OnCefPressKey
#endif
#define OnCefPressKey CEFM_OnCefPressKey

#if defined CEFM_OnCefPressKey
	forward CEFM_OnCefPressKey(playerid, key, bool:down, bool:repeat);
#endif

public OnCefBrowserCreated(playerid, browserid, bool:success)
{
	Inv_OnBrowserCreated(playerid, browserid, success);
	#if defined CEFM_OnCefBrowserCreated
		return CEFM_OnCefBrowserCreated(playerid, browserid, success);
	#else
		return 1;
	#endif
}

#if defined _ALS_OnCefBrowserCreated
	#undef OnCefBrowserCreated
#else
	#define _ALS_OnCefBrowserCreated
#endif
#define OnCefBrowserCreated CEFM_OnCefBrowserCreated

#if defined CEFM_OnCefBrowserCreated
	forward CEFM_OnCefBrowserCreated(playerid, browserid, bool:success);
#endif