// Empleos. Para agregar uno nuevo: una fila en g_rgeJobs y sus puntos en g_fJobRoutes.
enum E_JOB
{
	JOB_szName[24],
	Float:JOB_fX,
	Float:JOB_fY,
	Float:JOB_fZ,
	JOB_iVehicle,   // 0 = a pie
	JOB_iPay,       // pago por punto
	JOB_iBonus      // bono al volver a la base
}

#define JOB_COUNT (6)
#define JOB_MAX_POINTS (8)
#define JOB_LEAVE_TIME (60000)

new const g_rgeJobs[JOB_COUNT][E_JOB] =
{
	{"Desempleado", 0.0, 0.0, 0.0, 0, 0, 0},
	{"Basurero",   2195.3, -1973.0, 13.6, 408, 60, 200},
	{"Camionero",  2180.6, -2252.6, 13.3, 414, 90, 250},
	{"Pizzero",    2105.5, -1806.5, 13.6, 448, 45, 150},
	{"Autobusero", 1801.3, -1897.6, 13.4, 431, 55, 220},
	{"Barrendero", 1481.0, -1772.3, 18.8, 574, 35, 120}
};

// aparicion del vehiculo, sobre la calle mas cercana (x, y, z, angulo)
new const Float:g_fJobSpawns[JOB_COUNT][4] =
{
	{0.0, 0.0, 0.0, 0.0},
	{2213.6, -1972.2, 14.0, 358.3},
	{2198.0, -2258.4, 14.1, 145.9},
	{2096.1, -1796.9, 14.0, 82.9},
	{1799.1, -1891.2, 14.0, 280.2},
	{1479.5, -1732.2, 14.0, 270.0}
};

// rutas fijas sobre nodos de calle; el ultimo punto de cada una es la base
new const Float:g_fJobRoutes[JOB_COUNT][JOB_MAX_POINTS][3] =
{
	{{0.0, 0.0, 0.0}, {0.0, 0.0, 0.0}, {0.0, 0.0, 0.0}, {0.0, 0.0, 0.0}, {0.0, 0.0, 0.0}, {0.0, 0.0, 0.0}, {0.0, 0.0, 0.0}, {0.0, 0.0, 0.0}},
	{{2413.5, -1921.6, 13.4}, {2413.8, -1732.2, 13.4}, {2495.9, -1659.5, 13.5}, {2230.0, -1651.6, 15.2}, {2064.2, -1695.0, 13.5}, {2076.8, -1932.2, 13.2}, {2213.6, -1972.2, 13.4}, {0.0, 0.0, 0.0}},
	{{1947.4, -2123.8, 13.5}, {1312.4, -1572.0, 13.4}, {1357.5, -1280.4, 13.2}, {1849.2, -1435.9, 13.4}, {2342.4, -1502.8, 23.8}, {2198.0, -2258.4, 13.5}, {0.0, 0.0, 0.0}, {0.0, 0.0, 0.0}},
	{{2064.2, -1695.0, 13.5}, {2230.0, -1651.6, 15.2}, {2454.4, -1658.9, 13.2}, {2413.5, -1921.6, 13.4}, {2076.8, -1932.2, 13.2}, {2096.1, -1796.9, 13.4}, {0.0, 0.0, 0.0}, {0.0, 0.0, 0.0}},
	{{1689.5, -1592.1, 13.4}, {1429.4, -1592.1, 13.4}, {1198.8, -1399.6, 13.2}, {1357.4, -1143.1, 23.9}, {1849.2, -1180.8, 23.6}, {1941.5, -1752.1, 13.4}, {1799.1, -1891.2, 13.4}, {0.0, 0.0, 0.0}},
	{{1389.4, -1732.2, 13.4}, {1312.4, -1572.0, 13.4}, {1429.4, -1592.1, 13.4}, {1529.5, -1592.1, 13.4}, {1529.6, -1732.2, 13.4}, {1389.1, -1872.1, 13.4}, {1479.5, -1732.2, 13.4}, {0.0, 0.0, 0.0}}
};
new const g_iJobPoints[JOB_COUNT] = {0, 7, 6, 6, 7, 7};

#define JOB_LAPS        (3)      // recorridos por jornada
#define JOB_LOAD_TIME   (3000)
#define JOB_REST        (60000)  // descanso entre jornadas

new const g_iJobSkins[JOB_COUNT] = {0, 16, 133, 155, 253, 236};
new g_iJobLap[MAX_PLAYERS];
new g_iJobEarned[MAX_PLAYERS];
new g_iJobLoadTimer[MAX_PLAYERS];
new g_iJobEnded[MAX_PLAYERS];

new g_iJobVehicle[MAX_PLAYERS];
new g_iJobStops[MAX_PLAYERS];
new g_iJobLeaveTimer[MAX_PLAYERS];
new bool:g_bWorking[MAX_PLAYERS];

stock Jobs_Init()
{
	for (new i = 1; i < JOB_COUNT; i++)
	{
		CreateDynamicPickup(1210, 1, g_rgeJobs[i][JOB_fX], g_rgeJobs[i][JOB_fY], g_rgeJobs[i][JOB_fZ]);
		CreateDynamicMapIcon(g_rgeJobs[i][JOB_fX], g_rgeJobs[i][JOB_fY], g_rgeJobs[i][JOB_fZ], 56, 0);
	}
	CreateDynamicPickup(1274, 1, g_fBankPos[0], g_fBankPos[1], g_fBankPos[2]);
	CreateDynamicMapIcon(g_fBankPos[0], g_fBankPos[1], g_fBankPos[2], 52, 0);
}

stock Jobs_KillLeaveTimer(playerid)
{
	if (g_iJobLeaveTimer[playerid]) KillTimer(g_iJobLeaveTimer[playerid]);
	g_iJobLeaveTimer[playerid] = 0;
}

stock Job_Level(playerid)
{
	new level = g_iJobXP[playerid] / 20;
	return level > 5 ? 5 : level;
}

stock Jobs_Stop(playerid)
{
	Jobs_KillLeaveTimer(playerid);
	if (g_iJobLoadTimer[playerid])
	{
		KillTimer(g_iJobLoadTimer[playerid]);
		g_iJobLoadTimer[playerid] = 0;
		Ox_ProgressCancel(playerid);
		TogglePlayerControllable(playerid, true);
	}
	if (g_bWorking[playerid])
	{
		DisablePlayerCheckpoint(playerid);
		SetPlayerSkin(playerid, CHAR_ACTIVE(playerid)[CHARACTER_iSkin]);
		g_iJobEnded[playerid] = GetTickCount();
	}
	if (g_iJobVehicle[playerid]) DestroyVehicle(g_iJobVehicle[playerid]);
	g_iJobVehicle[playerid] = 0;
	g_bWorking[playerid] = false;
}

stock Jobs_ShowPoint(playerid)
{
	new job = g_iPlayerJob[playerid], p = g_iJobStops[playerid];
	SetPlayerCheckpoint(playerid, g_fJobRoutes[job][p][0], g_fJobRoutes[job][p][1], g_fJobRoutes[job][p][2], 5.0);
}

stock Jobs_NearPoint(playerid)
{
	for (new i = 1; i < JOB_COUNT; i++)
		if (IsPlayerInRangeOfPoint(playerid, 4.0, g_rgeJobs[i][JOB_fX], g_rgeJobs[i][JOB_fY], g_rgeJobs[i][JOB_fZ])) return i;
	return 0;
}

stock Jobs_OnCheckpoint(playerid)
{
	if (!g_bWorking[playerid] || !IsPlaying(playerid) || g_iJobLoadTimer[playerid]) return;
	if (GetPlayerVehicleID(playerid) != g_iJobVehicle[playerid] || GetPlayerState(playerid) != PLAYER_STATE_DRIVER)
	{
		SendClientMessage(playerid, COLOR_ERROR, "Debes llegar conduciendo tu vehiculo de trabajo.");
		return;
	}
	DisablePlayerCheckpoint(playerid);
	PlayerPlaySound(playerid, 1057, 0.0, 0.0, 0.0);
	TogglePlayerControllable(playerid, false);
	Ox_Progress(playerid, "Cargando / entregando...", JOB_LOAD_TIME);
	g_iJobLoadTimer[playerid] = SetTimerEx("Jobs_OnLoaded", JOB_LOAD_TIME, false, "i", playerid);
}

forward Jobs_OnLoaded(playerid);
public Jobs_OnLoaded(playerid)
{
	g_iJobLoadTimer[playerid] = 0;
	if (!IsPlayerConnected(playerid) || !g_bWorking[playerid]) return 0;
	TogglePlayerControllable(playerid, true);
	new job = g_iPlayerJob[playerid], bonusPct = 100 + Job_Level(playerid) * 10;
	g_iJobXP[playerid]++;
	if (++g_iJobStops[playerid] < g_iJobPoints[job])
	{
		g_iJobEarned[playerid] += g_rgeJobs[job][JOB_iPay] * bonusPct / 100;
		SendClientMessageEx(playerid, COLOR_OK, "Recorrido %d/%d - parada %d/%d. Acumulado: $%d", g_iJobLap[playerid], JOB_LAPS, g_iJobStops[playerid], g_iJobPoints[job] - 1, g_iJobEarned[playerid]);
		Jobs_ShowPoint(playerid);
		return 1;
	}
	g_iJobEarned[playerid] += g_rgeJobs[job][JOB_iBonus] * bonusPct / 100;
	if (g_iJobLap[playerid] < JOB_LAPS)
	{
		g_iJobLap[playerid]++;
		g_iJobStops[playerid] = 0;
		SendClientMessageEx(playerid, COLOR_INFO, "Comienza el recorrido %d de %d.", g_iJobLap[playerid], JOB_LAPS);
		Jobs_ShowPoint(playerid);
		return 1;
	}
	new Float:health, penalty;
	GetVehicleHealth(g_iJobVehicle[playerid], health);
	if (health < 700.0) penalty = g_iJobEarned[playerid] / 5;
	GiveCash(playerid, g_iJobEarned[playerid] - penalty);
	SendClientMessageEx(playerid, COLOR_OK, "Jornada completa: cobras $%d (descuento por danos: $%d). Nivel %d.", g_iJobEarned[playerid] - penalty, penalty, Job_Level(playerid));
	Jobs_Stop(playerid);
	Core_SaveExtra(playerid);
	return 1;
}

forward Jobs_OnLeaveTimeout(playerid);
public Jobs_OnLeaveTimeout(playerid)
{
	g_iJobLeaveTimer[playerid] = 0;
	if (!g_bWorking[playerid] || GetPlayerVehicleID(playerid) == g_iJobVehicle[playerid]) return 0;
	Jobs_Stop(playerid);
	SendClientMessage(playerid, COLOR_ERROR, "Abandonaste el vehiculo: trabajo cancelado.");
	return 1;
}

stock Jobs_OnStateChange(playerid, PLAYER_STATE:newstate, PLAYER_STATE:oldstate)
{
	if (newstate == PLAYER_STATE_DRIVER)
	{
		new vehicleid = GetPlayerVehicleID(playerid);
		for (new i; i < MAX_PLAYERS; i++)
		{
			if (i != playerid && g_iJobVehicle[i] == vehicleid)
			{
				RemovePlayerFromVehicle(playerid);
				return SendClientMessage(playerid, COLOR_ERROR, "Ese vehiculo es del trabajo de otra persona.");
			}
		}
		if (vehicleid == g_iJobVehicle[playerid]) Jobs_KillLeaveTimer(playerid);
	}
	else if (oldstate == PLAYER_STATE_DRIVER && g_bWorking[playerid] && !g_iJobLeaveTimer[playerid])
	{
		g_iJobLeaveTimer[playerid] = SetTimerEx("Jobs_OnLeaveTimeout", JOB_LEAVE_TIME, false, "i", playerid);
		SendClientMessage(playerid, COLOR_INFO, "Tienes 60 segundos para volver a tu vehiculo.");
	}
	return 1;
}

stock Jobs_OnVehicleDeath(vehicleid)
{
	for (new i; i < MAX_PLAYERS; i++)
	{
		if (g_iJobVehicle[i] != vehicleid) continue;
		Jobs_Stop(i);
		SendClientMessage(i, COLOR_ERROR, "Se destruyo tu vehiculo: trabajo cancelado.");
	}
}

CMD:empleos(playerid, params[])
{
	for (new i = 1; i < JOB_COUNT; i++)
		SendClientMessageEx(playerid, COLOR_INFO, "%s: $%d por parada + $%d por recorrido (jornada de 3)", g_rgeJobs[i][JOB_szName], g_rgeJobs[i][JOB_iPay], g_rgeJobs[i][JOB_iBonus]);
	return 1;
}

CMD:empleo(playerid, params[])
{
	new job = Jobs_NearPoint(playerid);
	if (!job) return SendClientMessage(playerid, COLOR_ERROR, "No estas en un punto de empleo. Usa /empleos.");
	if (!g_bDataLoaded[playerid]) return 1;
	if (g_iPlayerJob[playerid]) return SendClientMessage(playerid, COLOR_ERROR, "Ya tienes empleo. Usa /dejarempleo.");
	g_iPlayerJob[playerid] = job;
	Core_SaveExtra(playerid);
	SendClientMessageEx(playerid, COLOR_OK, "Ahora eres %s. Usa /trabajar.", g_rgeJobs[job][JOB_szName]);
	return 1;
}

CMD:dejarempleo(playerid, params[])
{
	if (!g_iPlayerJob[playerid]) return SendClientMessage(playerid, COLOR_ERROR, "No tienes empleo.");
	Jobs_Stop(playerid);
	g_iPlayerJob[playerid] = 0;
	Core_SaveExtra(playerid);
	SendClientMessage(playerid, COLOR_OK, "Dejaste tu empleo.");
	return 1;
}

CMD:trabajar(playerid, params[])
{
	new job = g_iPlayerJob[playerid];
	if (!job) return SendClientMessage(playerid, COLOR_ERROR, "No tienes empleo.");
	if (g_bWorking[playerid]) return SendClientMessage(playerid, COLOR_ERROR, "Ya estas trabajando. /terminar para cancelar.");
	if (g_iJobEnded[playerid] && GetTickCount() - g_iJobEnded[playerid] < JOB_REST) return SendClientMessage(playerid, COLOR_ERROR, "Descansa un minuto antes de otra jornada.");
	if (Jobs_NearPoint(playerid) != job || IsPlayerInAnyVehicle(playerid)) return SendClientMessage(playerid, COLOR_ERROR, "Ve a pie al punto de tu empleo.");
	new vehicleid = CreateVehicle(g_rgeJobs[job][JOB_iVehicle], g_fJobSpawns[job][0], g_fJobSpawns[job][1], g_fJobSpawns[job][2], g_fJobSpawns[job][3], 1, 1, -1);
	if (vehicleid == INVALID_VEHICLE_ID) return SendClientMessage(playerid, COLOR_ERROR, "No hay vehiculos disponibles.");
	g_iJobVehicle[playerid] = vehicleid;
	g_bWorking[playerid] = true;
	g_iJobStops[playerid] = 0;
	g_iJobLap[playerid] = 1;
	g_iJobEarned[playerid] = 0;
	g_fFuelUsed[vehicleid] = 0.0;
	SetPlayerSkin(playerid, g_iJobSkins[job]);
	SetVehicleParamsEx(vehicleid, true, false, false, false, false, false, false);
	PutPlayerInVehicle(playerid, vehicleid, 0);
	Jobs_ShowPoint(playerid);
	SendClientMessage(playerid, COLOR_INFO, "Jornada de 3 recorridos: cobras al final. /terminar antes paga la mitad.");
	return 1;
}

CMD:terminar(playerid, params[])
{
	if (!g_bWorking[playerid]) return SendClientMessage(playerid, COLOR_ERROR, "No estas trabajando.");
	new half = g_iJobEarned[playerid] / 2;
	Jobs_Stop(playerid);
	if (half) GiveCash(playerid, half);
	Core_SaveExtra(playerid);
	SendClientMessageEx(playerid, COLOR_OK, "Cortaste la jornada. Cobras $%d.", half);
	return 1;
}

// ---- motor y luces (la GM usa ManualVehicleEngineAndLights) ----
stock Vehicle_Toggle(playerid, bool:bLights)
{
	if (GetPlayerState(playerid) != PLAYER_STATE_DRIVER) return SendClientMessage(playerid, COLOR_ERROR, "Tienes que estar conduciendo.");
	new vehicleid = GetPlayerVehicleID(playerid), bool:engine, bool:lights, bool:alarm, bool:doors, bool:bonnet, bool:boot, bool:objective;
	GetVehicleParamsEx(vehicleid, engine, lights, alarm, doors, bonnet, boot, objective);
	if (!bLights && _:engine != 1 && g_fFuelUsed[vehicleid] >= 100.0) return SendClientMessage(playerid, COLOR_ERROR, "Sin combustible.");
	// -1 (sin definir) cuenta como apagado
	if (bLights) lights = (_:lights == 1) ? false : true;
	else engine = (_:engine == 1) ? false : true;
	SetVehicleParamsEx(vehicleid, engine, lights, alarm, doors, bonnet, boot, objective);
	new str[64];
	format(str, sizeof str, "* %s %s", RP_Name(playerid), bLights ? ("acciona las luces.") : ("acciona el motor."));
	SendNearby(playerid, 15.0, COLOR_ME, str);
	return 1;
}

CMD:motor(playerid, params[]) return Vehicle_Toggle(playerid, false);
CMD:luces(playerid, params[]) return Vehicle_Toggle(playerid, true);
