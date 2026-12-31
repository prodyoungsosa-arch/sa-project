// Variables compartidas entre sistemas (se incluye con los headers)
#define HUD_BROWSER_ID  (4001)
#define INJ_BLEED       (1)
#define INJ_LEG         (2)
#define INJ_DOWN        (4)

new g_iInjury[MAX_PLAYERS];
new g_iHunger[MAX_PLAYERS];      // 0 = lleno, 100 = muerto de hambre
new g_iThirst[MAX_PLAYERS];
new g_iPainkiller[MAX_PLAYERS];  // segundos
new g_iDownTime[MAX_PLAYERS];
new g_iFaction[MAX_PLAYERS];
new g_iRank[MAX_PLAYERS];
new g_iJobXP[MAX_PLAYERS];
new g_iJail[MAX_PLAYERS];        // segundos que faltan
new g_iWanted[MAX_PLAYERS];
new bool:g_bCuffed[MAX_PLAYERS];
new bool:g_bDuty[MAX_PLAYERS];
new bool:g_bAdminDuty[MAX_PLAYERS];
new g_iHotFrom[MAX_PLAYERS];     // slot del que salio lo que hay en la mano
new Float:g_fFuelUsed[MAX_VEHICLES + 1];
new g_iViewDealer[MAX_PLAYERS] = {-1, ...};  // concesionario abierto
new g_iTestVehicle[MAX_PLAYERS];
stock bool:Dealer_IsBusy(playerid) return g_iViewDealer[playerid] != -1;
