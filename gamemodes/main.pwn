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
#include "server/systems/dialog.inc"
#include "server/systems/ox.inc"

// Headers
#include "server/cef/headers.inc"
#include "server/database/headers.inc"
#include "client/login/headers.inc"
#include "client/character/headers.inc"
#include "server/systems/defs.inc"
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
#include "server/systems/health.inc"
#include "server/systems/factions.inc"
#include "server/systems/npcs.inc"
#include "server/systems/hotbar.inc"
#include "server/systems/world.inc"
#include "server/systems/chat.inc"
#include "server/systems/jobs.inc"
#include "server/systems/bank.inc"
#include "server/systems/dealer.inc"
#include "server/systems/tags.inc"
#include "server/systems/extra.inc"
#include "server/systems/hud_kaze.inc"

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
    Dlg_Init();
    CEF_AddResource("tags");
    CEF_RegisterEvent("tag:ready", "Tags_OnReady");
    Dealer_Init();
    ShowNameTags(false);
    SetTimer("Core_OnTags", 150, true);
    CEF_AddResource("hud");
    CEF_RegisterEvent("hud:ready", "Hud_OnReady");
    Jobs_Init();
    World_Init();
    Factions_Init();
    Peds_Init();
    SetTimer("Core_OnSecond", 1000, true);
    SetTimer("Core_OnHud", 300, true);
    SetTimer("Core_OnMinute", 60000, true);
	return 1;
}

public OnPlayerConnect(playerid)
{
    if (IsPlayerNPC(playerid)) return 1;
    Hud_Reset(playerid);
    Dlg_Reset(playerid);
    Tags_Reset(playerid);
    Login_Begin(playerid);
    // ...codigo de OnPlayerConnect de tu main va aca
    return 1;
}

public OnPlayerDisconnect(playerid, reason)
{
    if (IsPlayerNPC(playerid)) return 1;
    Dealer_OnDisconnect(playerid);
    Rob_Cancel(playerid);
    Fly_Stop(playerid);
    Duty_Off(playerid);
    Core_SaveExtra(playerid);
    Inv_SyncAmmo(playerid);
    Inv_Save(playerid, INV_SLOT_RHAND);
    Jobs_Stop(playerid);
    g_iPlayerJob[playerid] = 0;
    g_iPayMinutes[playerid] = 0;
    g_bDataLoaded[playerid] = false;
    g_iInjury[playerid] = g_iHunger[playerid] = g_iThirst[playerid] = g_iPainkiller[playerid] = g_iDownTime[playerid] = 0;
    g_iFaction[playerid] = g_iRank[playerid] = g_iJobXP[playerid] = g_iJail[playerid] = g_iWanted[playerid] = 0;
    g_bCuffed[playerid] = g_bDuty[playerid] = g_bAdminDuty[playerid] = false;
    g_fMapMark[playerid][0] = g_fMapMark[playerid][1] = 0.0;
    g_iJobEnded[playerid] = 0;
    g_iLastLoot[playerid] = 0;
    g_iInvite[playerid] = 0;
    Inv_OnDisconnect(playerid);
    Login_Reset(playerid);

    return 1;
}

public OnCefReady(playerid)
{
    Hud_OnCefReady(playerid);
    Dlg_OnCefReady(playerid);
    Tags_OnCefReady(playerid);
    Dealer_OnCefReady(playerid);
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
    if ('1' <= key < '1' + HOTBAR_SLOTS)
    {
        if (down && !repeat) Hotbar_Press(playerid, key - '1');
        return 1;
    }
    if (Dlg_OnKey(playerid, key, down, repeat)) return 1;
    if (Dlg_IsOpen(playerid) || Dealer_IsBusy(playerid)) return 1;
    if (key == VK_R)
    {
        if (down && !repeat) Tag_Press(playerid);
        return 1;
    }
    Inv_OnPressKey(playerid, key, scancode, modifiers, down, repeat);   // tecla I
    return 1;
}

public OnPlayerText(playerid, text[])
{
    if (IsPlayerNPC(playerid)) return 0;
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
    if (IsPlayerNPC(playerid)) return 1;
    Core_OnSpawn(playerid);
    return 1;
}

public OnPlayerDeath(playerid, killerid, WEAPON:reason)
{
    if (IsPlayerNPC(playerid)) return 1;
    Dlg_Close(playerid);
    Test_End(playerid);
    Dealer_Close(playerid);
    if (!Inv_HasChar(playerid)) return 1;
    Inv_Close(playerid);
    Rob_Cancel(playerid);
    Fly_Stop(playerid);
    Jobs_Stop(playerid);
    new Float:x, Float:y, Float:z, Float:a, interior = GetPlayerInterior(playerid), world = GetPlayerVirtualWorld(playerid);
    GetPlayerPos(playerid, x, y, z);
    GetPlayerFacingAngle(playerid, a);
    g_bCuffed[playerid] = false;
    DeletePVar(playerid, "EstaCrack");
    if ((g_iInjury[playerid] & INJ_DOWN) || z < -5.0)
    {
        g_iInjury[playerid] = 0;
        x = 1172.0, y = -1323.3, z = 15.4, a = 270.0, interior = 0, world = 0;
        new bill = CHAR_ACTIVE(playerid)[CHARACTER_iBank] < HOSPITAL_BILL ? CHAR_ACTIVE(playerid)[CHARACTER_iBank] : HOSPITAL_BILL;
        if (bill > 0) CHAR_ACTIVE(playerid)[CHARACTER_iBank] -= bill;
    }
    else g_iInjury[playerid] = INJ_DOWN;
    SetSpawnInfo(playerid, NO_TEAM, GetPlayerSkin(playerid), x, y, z, a, WEAPON_FIST, 0, WEAPON_FIST, 0, WEAPON_FIST, 0);
    SetPlayerInterior(playerid, interior);
    SetPlayerVirtualWorld(playerid, world);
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
    if (IsPlayerNPC(playerid)) return 1;
    Jobs_OnStateChange(playerid, newstate, oldstate);
    Dealer_OnStateChange(playerid, newstate, oldstate);
    return 1;
}

public OnVehicleDeath(vehicleid, killerid)
{
    Jobs_OnVehicleDeath(vehicleid);
    Dealer_OnVehicleDeath(vehicleid);
    return 1;
}

forward Core_OnSecond();
public Core_OnSecond()
{
    Health_Tick();
    Jail_Tick();
    Fuel_Tick();
    Peds_Tick();
    return 1;
}

forward Core_OnHud();
public Core_OnHud()
{
    for (new i; i < MAX_PLAYERS; i++)
        if (IsPlayerConnected(i) && !IsPlayerNPC(i)) { Hud_Kaze(i); Hud_Update(i); }
    return 1;
}

public OnNPCFinishMove(npcid)
{
    for (new i; i < PED_COUNT; i++)
        if (g_iPedId[i] == npcid) Ped_Walk(i);
    return 1;
}

public OnPlayerTakeDamage(playerid, issuerid, Float:amount, WEAPON:weaponid, bodypart)
{
    Health_OnDamage(playerid, amount, weaponid, bodypart);
    return 1;
}

public OnPlayerClickMap(playerid, Float:fX, Float:fY, Float:fZ)
{
    World_OnMapClick(playerid, fX, fY, fZ);
    return 1;
}

public OnDialogResponse(playerid, dialogid, response, listitem, inputtext[])
{
    if (dialogid == DIALOG_SHOP) return Shop_OnDialog(playerid, response, listitem);
    if (dialogid == DIALOG_HELP) return 1;
    if (DIALOG_PLAYER <= dialogid <= DIALOG_DUTY) return Tags_OnDialog(playerid, dialogid, response, listitem, inputtext);
    if (dialogid == DIALOG_GARAGE || dialogid == DIALOG_CAR) return Garage_OnDialog(playerid, dialogid, response, listitem);
    if (dialogid == DIALOG_TEST)
    {
        if (response) SendClientMessageEx(playerid, COLOR_INFO, "Elegiste %d: %s", listitem, inputtext);
        return 1;
    }
    return 0;
}

public OnGameModeExit()
{
    Peds_Exit();
    return 1;
}

forward Core_OnTags();
public Core_OnTags()
{
    for (new i; i < MAX_PLAYERS; i++)
        if (IsPlayerConnected(i) && !IsPlayerNPC(i)) Tags_Update(i);
    return 1;
}
