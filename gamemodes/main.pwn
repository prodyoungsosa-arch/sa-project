#include <open_mp>
#include <cef>
#include <a_mysql>
#include <streamer>
#include <Pawn.CMD>
#include <sscanf2>
#include <rx_notify>

#pragma warning disable 203

// Utils
#include "server/macros/utils.inc"

// Headers
#include "server/cef/headers.inc"
#include "server/database/headers.inc"
#include "client/login/headers.inc"
#include "client/character/headers.inc"
#include "client/inventory/header.inc"


// Functions
#include "server/cef/functions.inc"
#include "client/login/characters.inc"
#include "server/database/functions.inc"
#include "client/character/functions.inc"
#include "client/login/functions.inc"
#include "client/inventory/functions.inc"

// Callbacks
//#include "server/cef/callbacks.inc"
#include "server/database/callbacks.inc"
#include "client/character/callbacks.inc"
#include "client/login/callbacks.inc"
#include "client/inventory/callbacks.inc"

// Commands
#include "client/character/commands.inc"
#include "client/admin/commands.inc"


#define GAMEMODE_NAME	"Boulevard Roleplay"

main()
{
	printf("[gamemode] %s loaded.", GAMEMODE_NAME);
}

public OnGameModeInit()
{
	SetGameModeText(GAMEMODE_NAME);
	ShowPlayerMarkers(PLAYER_MARKERS_MODE_OFF);
	EnableStuntBonusForAll(false);
	DisableInteriorEnterExits();
	ManualVehicleEngineAndLights();
	UsePlayerPedAnims();

    CEF_AddResource(LOGIN_RESOURCE);
    Login_RegisterEvents();
    Inv_Init();
	return 1;
}

public OnPlayerConnect(playerid)
{
    Login_Begin(playerid);
    // ...codigo de OnPlayerConnect de tu main va aca
    return 1;
}

public OnPlayerDisconnect(playerid, reason)
{
    Inv_OnDisconnect(playerid);
    Login_Reset(playerid);

    return 1;
}

public OnCefReady(playerid)
{
    Login_OnCefReady(playerid);      // abre la pantalla de login
    Inv_OnCefReady(playerid);        // crea el browser del inventario
    return 1;
}

public OnCefBrowserCreated(playerid, browserid, bool:success)
{
    Inv_OnBrowserCreated(playerid, browserid, success);
    return 1;
}

public OnCefPressKey(playerid, key, scancode, modifiers, bool:down, bool:repeat)
{
    Inv_OnPressKey(playerid, key, scancode, modifiers, down, repeat);   // tecla I
    return 1;
}

public OnPlayerEditAttachedObject(playerid, EDIT_RESPONSE:response, index, modelid, boneid, Float:fOffsetX, Float:fOffsetY, Float:fOffsetZ, Float:fRotX, Float:fRotY, Float:fRotZ, Float:fScaleX, Float:fScaleY, Float:fScaleZ)
{
    Inv_OnEditAttached(playerid, response, index, boneid, fOffsetX, fOffsetY, fOffsetZ, fRotX, fRotY, fRotZ);
    return 1;
}

public OnPlayerText(playerid, text[])
{
    return Login_IsAuthenticated(playerid) ? 1 : 0;
}

public OnPlayerCommandText(playerid, cmdtext[])
{
    if (!Login_IsAuthenticated(playerid)) return 1;
    return 0;
}


forward OnPlayerCharactersLoaded(playerid, iCount);
public OnPlayerCharactersLoaded(playerid, iCount)
{
	printf("[login] %s authenticated with %d character(s).", g_rgeAccountData[playerid][ACCOUNT_szName], iCount);
	return 1;
}
