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

// Sistemas
#include "server/systems/core.inc"
#include "server/systems/chat.inc"
#include "server/systems/jobs.inc"
#include "server/systems/bank.inc"
#include "server/systems/extra.inc"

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
    Jobs_Init();
    SetTimer("Core_OnMinute", 60000, true);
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
    Core_SaveExtra(playerid);
    Inv_SyncAmmo(playerid);
    Inv_Save(playerid, INV_SLOT_RHAND);
    Jobs_Stop(playerid);
    g_iPlayerJob[playerid] = 0;
    g_iPayMinutes[playerid] = 0;
    g_bDataLoaded[playerid] = false;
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

public OnPlayerText(playerid, text[])
{
    if (!IsPlaying(playerid)) return 0;
    RP_Send(playerid, "%s dice: %s", text, -1, 15.0);
    return 0;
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

public OnPlayerSpawn(playerid)
{
    Core_OnSpawn(playerid);
    return 1;
}

public OnPlayerDeath(playerid, killerid, WEAPON:reason)
{
    if (!Inv_HasChar(playerid)) return 1;
    Inv_Close(playerid);
    Jobs_Stop(playerid);
    // reaparece en el hospital All Saints
    SetSpawnInfo(playerid, NO_TEAM, GetPlayerSkin(playerid), 1172.0, -1323.3, 15.4, 270.0, WEAPON_FIST, 0, WEAPON_FIST, 0, WEAPON_FIST, 0);
    SetPlayerInterior(playerid, 0);
    SetPlayerVirtualWorld(playerid, 0);
    return 1;
}

// tecla N: enciende o apaga el motor
public OnPlayerKeyStateChange(playerid, KEY:newkeys, KEY:oldkeys)
{
    if ((newkeys & KEY_NO) && !(oldkeys & KEY_NO) && IsPlaying(playerid) && GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
    {
        Vehicle_Toggle(playerid, false);
    }
    // ALT: recoger objetos del suelo
    if ((newkeys & KEY_WALK) && !(oldkeys & KEY_WALK) && IsPlaying(playerid))
    {
        Inv_PickUp(playerid);
    }
    return 1;
}

public OnPlayerEnterCheckpoint(playerid)
{
    Jobs_OnCheckpoint(playerid);
    return 1;
}

// descuenta las balas disparadas del objeto en la mano derecha
public OnPlayerWeaponShot(playerid, WEAPON:weaponid, BULLET_HIT_TYPE:hittype, hitid, Float:fX, Float:fY, Float:fZ)
{
    if (!Inv_HasChar(playerid)) return 1;
    new item = CHAR_ACTIVE(playerid)[CHARACTER_iRightHand];
    if (0 < item < sizeof g_rgeInventoryData && g_rgeInventoryData[item][g_iWeaponID] == _:weaponid && CHAR_ACTIVE(playerid)[CHARACTER_iRightHandAmount] > 0)
    {
        CHAR_ACTIVE(playerid)[CHARACTER_iRightHandAmount]--;
    }
    return 1;
}

public OnPlayerStateChange(playerid, PLAYER_STATE:newstate, PLAYER_STATE:oldstate)
{
    Jobs_OnStateChange(playerid, newstate, oldstate);
    return 1;
}

public OnVehicleDeath(vehicleid, killerid)
{
    Jobs_OnVehicleDeath(vehicleid);
    return 1;
}
