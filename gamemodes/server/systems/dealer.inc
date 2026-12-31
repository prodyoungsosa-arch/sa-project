// Concesionarios dinamicos (base de datos), catalogo y vehiculos propios
#define DEALER_BROWSER  (4003)
#define MAX_DEALERS     (10)
#define MAX_CATALOG     (80)
#define MAX_OWNED       (5)
#define CAT_COUNT       (6)
#define TEST_TIME       (60000)

#define DIALOG_GARAGE   (7120)
#define DIALOG_CAR      (7121)

enum E_DEALER
{
	D_iId, D_szName[32], Float:D_fPos[3], Float:D_fSpawn[4], D_iCats,
	D_iPickup, D_iIcon
}
new g_eDealer[MAX_DEALERS][E_DEALER];
new g_iDealerCount;

enum E_CAR
{
	C_iModel, C_szName[32], C_iCat, C_iPrice, C_iStock, C_iSpeed, C_iAccel, C_iBrake, C_iHandling
}
new g_eCatalog[MAX_CATALOG][E_CAR];
new g_iCatalogCount;

enum E_OWNED
{
	O_iId, O_iModel, O_iColor1, O_iColor2, Float:O_fPos[4], Float:O_fFuel, Float:O_fHealth, O_iLocked, O_iVehicle
}
new g_eOwned[MAX_PLAYERS][MAX_OWNED][E_OWNED];
new g_iOwned[MAX_PLAYERS];

new bool:g_bDealerUI[MAX_PLAYERS];
new g_iPreview[MAX_PLAYERS];
new g_iPreviewModel[MAX_PLAYERS];
new Float:g_fPreviewAngle[MAX_PLAYERS];
new g_iTestTimer[MAX_PLAYERS];
new Float:g_fTestBack[MAX_PLAYERS][3];
new g_iMenuCar[MAX_PLAYERS];
new g_iFindIcon[MAX_PLAYERS];


// ---------------- carga ----------------
stock Dealer_CreateEntities(d)
{
	g_eDealer[d][D_iPickup] = CreateDynamicPickup(1274, 1, g_eDealer[d][D_fPos][0], g_eDealer[d][D_fPos][1], g_eDealer[d][D_fPos][2]);
	g_eDealer[d][D_iIcon] = CreateDynamicMapIcon(g_eDealer[d][D_fPos][0], g_eDealer[d][D_fPos][1], g_eDealer[d][D_fPos][2], 55, 0);
}

stock Dealer_Load()
{
	for (new d; d < g_iDealerCount; d++)
	{
		DestroyDynamicPickup(g_eDealer[d][D_iPickup]);
		DestroyDynamicMapIcon(g_eDealer[d][D_iIcon]);
	}
	g_iDealerCount = 0;
	new Cache:cache = mysql_query(g_hMySQL, "SELECT * FROM `dealerships` ORDER BY `id`"), rows;
	cache_get_row_count(rows);
	for (new r; r < rows && r < MAX_DEALERS; r++)
	{
		cache_get_value_name_int(r, "id", g_eDealer[r][D_iId]);
		cache_get_value_name(r, "name", g_eDealer[r][D_szName], 32);
		cache_get_value_name_float(r, "x", g_eDealer[r][D_fPos][0]);
		cache_get_value_name_float(r, "y", g_eDealer[r][D_fPos][1]);
		cache_get_value_name_float(r, "z", g_eDealer[r][D_fPos][2]);
		cache_get_value_name_float(r, "sx", g_eDealer[r][D_fSpawn][0]);
		cache_get_value_name_float(r, "sy", g_eDealer[r][D_fSpawn][1]);
		cache_get_value_name_float(r, "sz", g_eDealer[r][D_fSpawn][2]);
		cache_get_value_name_float(r, "sa", g_eDealer[r][D_fSpawn][3]);
		cache_get_value_name_int(r, "cats", g_eDealer[r][D_iCats]);
		g_iDealerCount++;
		Dealer_CreateEntities(r);
	}
	cache_delete(cache);
}

stock Catalog_Load()
{
	g_iCatalogCount = 0;
	new Cache:cache = mysql_query(g_hMySQL, "SELECT * FROM `catalog` ORDER BY `category`, `price`"), rows;
	cache_get_row_count(rows);
	for (new r; r < rows && r < MAX_CATALOG; r++)
	{
		cache_get_value_name_int(r, "model", g_eCatalog[r][C_iModel]);
		cache_get_value_name(r, "name", g_eCatalog[r][C_szName], 32);
		cache_get_value_name_int(r, "category", g_eCatalog[r][C_iCat]);
		cache_get_value_name_int(r, "price", g_eCatalog[r][C_iPrice]);
		cache_get_value_name_int(r, "stock", g_eCatalog[r][C_iStock]);
		cache_get_value_name_int(r, "speed", g_eCatalog[r][C_iSpeed]);
		cache_get_value_name_int(r, "accel", g_eCatalog[r][C_iAccel]);
		cache_get_value_name_int(r, "brake", g_eCatalog[r][C_iBrake]);
		cache_get_value_name_int(r, "handling", g_eCatalog[r][C_iHandling]);
		g_iCatalogCount++;
	}
	cache_delete(cache);
}

stock Catalog_Add(model, const name[], category, price, stock_, speed, accel, brake, handling)
{
	new query[256];
	mysql_format(g_hMySQL, query, sizeof query, "REPLACE INTO `catalog` (`model`,`name`,`category`,`price`,`stock`,`speed`,`accel`,`brake`,`handling`) VALUES (%d,'%e',%d,%d,%d,%d,%d,%d,%d)",
		model, name, category, price, stock_, speed, accel, brake, handling);
	mysql_query(g_hMySQL, query, false);
}

stock bool:Table_IsEmpty(const query[])
{
	new Cache:cache = mysql_query(g_hMySQL, query), rows;
	cache_get_row_count(rows);
	cache_delete(cache);
	return rows == 0;
}

// modelo, categoria, precio, velocidad, aceleracion, frenos, manejo (valores de juego, editables en la BD)
new const g_iSeed[][7] =
{
	{421, 0, 18000, 60, 50, 55, 60}, {426, 0, 22000, 68, 60, 60, 65}, {445, 0, 26000, 64, 58, 62, 64}, {492, 0, 12000, 55, 45, 50, 55}, {507, 0, 24000, 66, 55, 55, 55}, {550, 0, 20000, 58, 52, 55, 62},
	{411, 1, 250000, 100, 95, 85, 90}, {415, 1, 180000, 86, 82, 80, 85}, {451, 1, 210000, 87, 85, 82, 84}, {541, 1, 190000, 91, 90, 80, 80}, {560, 1, 70000, 76, 78, 72, 88}, {562, 1, 62000, 80, 72, 70, 80},
	{400, 2, 38000, 63, 55, 55, 52}, {489, 2, 42000, 56, 55, 55, 58}, {579, 2, 65000, 71, 60, 62, 60}, {500, 2, 30000, 56, 50, 52, 58},
	{589, 3, 28000, 73, 62, 62, 75}, {496, 3, 24000, 73, 65, 60, 76}, {401, 3, 14000, 66, 50, 52, 65}, {436, 3, 11000, 60, 45, 50, 62},
	{402, 4, 80000, 83, 80, 65, 62}, {475, 4, 40000, 70, 68, 55, 58}, {542, 4, 16000, 68, 60, 48, 50}, {603, 4, 72000, 76, 74, 62, 60},
	{522, 5, 90000, 92, 100, 70, 85}, {521, 5, 35000, 82, 85, 68, 82}, {461, 5, 30000, 80, 80, 68, 80}, {463, 5, 18000, 66, 60, 55, 65}, {462, 5, 3500, 40, 35, 45, 70}
};

new const g_szSeedNames[][] =
{
	"Washington", "Premier", "Admiral", "Greenwood", "Elegant", "Sunrise",
	"Infernus", "Cheetah", "Turismo", "Bullet", "Sultan", "Elegy",
	"Landstalker", "Rancher", "Huntley", "Mesa",
	"Club", "Blista Compact", "Bravura", "Previon",
	"Buffalo", "Sabre", "Clover", "Phoenix",
	"NRG-500", "FCR-900", "PCJ-600", "Freeway", "Faggio"
};

stock Dealer_Init()
{
	mysql_query(g_hMySQL, "CREATE TABLE IF NOT EXISTS `dealerships` (`id` INT NOT NULL AUTO_INCREMENT PRIMARY KEY, `name` VARCHAR(32) NOT NULL, `x` FLOAT, `y` FLOAT, `z` FLOAT, `sx` FLOAT, `sy` FLOAT, `sz` FLOAT, `sa` FLOAT, `cats` INT NOT NULL DEFAULT 63)", false);
	mysql_query(g_hMySQL, "CREATE TABLE IF NOT EXISTS `catalog` (`model` INT NOT NULL PRIMARY KEY, `name` VARCHAR(32), `category` INT, `price` INT, `stock` INT, `speed` INT, `accel` INT, `brake` INT, `handling` INT)", false);
	mysql_query(g_hMySQL, "CREATE TABLE IF NOT EXISTS `owned_vehicles` (`id` INT NOT NULL AUTO_INCREMENT PRIMARY KEY, `owner` INT NOT NULL, `model` INT, `color1` INT, `color2` INT, `x` FLOAT, `y` FLOAT, `z` FLOAT, `a` FLOAT, `fuel` FLOAT DEFAULT 0, `health` FLOAT DEFAULT 1000, `locked` INT DEFAULT 0, INDEX (`owner`))", false);

	if (Table_IsEmpty("SELECT `model` FROM `catalog` LIMIT 1"))
		for (new i; i < sizeof g_iSeed; i++)
			Catalog_Add(g_iSeed[i][0], g_szSeedNames[i], g_iSeed[i][1], g_iSeed[i][2], 10, g_iSeed[i][3], g_iSeed[i][4], g_iSeed[i][5], g_iSeed[i][6]);
	if (Table_IsEmpty("SELECT `id` FROM `dealerships` LIMIT 1"))
	{
		mysql_query(g_hMySQL, "INSERT INTO `dealerships` (`name`,`x`,`y`,`z`,`sx`,`sy`,`sz`,`sa`,`cats`) VALUES ('Grotti Los Santos', 529.5, -1262.0, 16.2, 525.0, -1266.5, 16.0, 308.0, 63)", false);
		mysql_query(g_hMySQL, "INSERT INTO `dealerships` (`name`,`x`,`y`,`z`,`sx`,`sy`,`sz`,`sa`,`cats`) VALUES ('Coutt and Schutz', 2146.5, -1137.5, 25.0, 2146.5, -1143.5, 24.9, 269.0, 61)", false);
	}
	Catalog_Load();
	Dealer_Load();

	CEF_AddResource("dealer");
	CEF_RegisterEvent("dealer:ready", "Dealer_OnReady");
	CEF_RegisterEvent("dealer:select", "Dealer_OnSelect", Argument_Integer, Argument_Integer, Argument_Integer);
	CEF_RegisterEvent("dealer:color", "Dealer_OnColor", Argument_Integer, Argument_Integer);
	CEF_RegisterEvent("dealer:rotate", "Dealer_OnRotate", Argument_Integer);
	CEF_RegisterEvent("dealer:buy", "Dealer_OnBuy", Argument_Integer, Argument_Integer, Argument_Integer);
	CEF_RegisterEvent("dealer:test", "Dealer_OnTest", Argument_Integer, Argument_Integer, Argument_Integer);
	CEF_RegisterEvent("dealer:close", "Dealer_OnClose");
}

stock Dealer_OnCefReady(playerid)
{
	g_bDealerUI[playerid] = false;
	CEF_CreateBrowser(playerid, DEALER_BROWSER, "http://cef/dealer/index.html", false, false);
	CEF_SetBrowserLayer(playerid, DEALER_BROWSER, 15);
}

forward Dealer_OnReady(playerid, browserid);
public Dealer_OnReady(playerid, browserid)
{
	if (browserid != DEALER_BROWSER) return 0;
	g_bDealerUI[playerid] = true;
	CEF_SetBrowserVisible(playerid, DEALER_BROWSER, false);
	return 1;
}

// ---------------- tienda ----------------
stock Dealer_Near(playerid)
{
	for (new d; d < g_iDealerCount; d++)
		if (IsPlayerInRangeOfPoint(playerid, 3.0, g_eDealer[d][D_fPos][0], g_eDealer[d][D_fPos][1], g_eDealer[d][D_fPos][2])) return d;
	return -1;
}

stock Dealer_GetPos(d, Float:pos[3], name[48])
{
	pos[0] = g_eDealer[d][D_fPos][0], pos[1] = g_eDealer[d][D_fPos][1], pos[2] = g_eDealer[d][D_fPos][2];
	format(name, sizeof name, "%s", g_eDealer[d][D_szName]);
}

stock Catalog_Find(model)
{
	for (new i; i < g_iCatalogCount; i++) if (g_eCatalog[i][C_iModel] == model) return i;
	return -1;
}

// indice del catalogo solo si el concesionario abierto vende ese modelo
stock Dealer_Car(playerid, model)
{
	new d = g_iViewDealer[playerid], i = Catalog_Find(model);
	if (d == -1 || i == -1 || !(g_eDealer[d][D_iCats] & (1 << g_eCatalog[i][C_iCat]))) return -1;
	return i;
}

stock Dealer_Camera(playerid)
{
	new d = g_iViewDealer[playerid];
	new Float:x = g_eDealer[d][D_fSpawn][0], Float:y = g_eDealer[d][D_fSpawn][1], Float:z = g_eDealer[d][D_fSpawn][2];
	SetPlayerCameraPos(playerid, x + 7.0 * floatsin(g_fPreviewAngle[playerid], degrees), y + 7.0 * floatcos(g_fPreviewAngle[playerid], degrees), z + 1.8);
	SetPlayerCameraLookAt(playerid, x, y, z);
}

stock Dealer_Preview(playerid, model, c1, c2)
{
	new d = g_iViewDealer[playerid];
	if (g_iPreview[playerid] && g_iPreviewModel[playerid] == model)
	{
		ChangeVehicleColours(g_iPreview[playerid], c1, c2);
		return;
	}
	if (g_iPreview[playerid]) DestroyVehicle(g_iPreview[playerid]);
	new v = CreateVehicle(model, g_eDealer[d][D_fSpawn][0], g_eDealer[d][D_fSpawn][1], g_eDealer[d][D_fSpawn][2], g_eDealer[d][D_fSpawn][3], c1, c2, -1);
	g_iPreview[playerid] = (v == INVALID_VEHICLE_ID) ? 0 : v;
	g_iPreviewModel[playerid] = model;
	if (g_iPreview[playerid]) SetVehicleVirtualWorld(v, GetPlayerVirtualWorld(playerid));
}

stock Dealer_Open(playerid, d)
{
	if (!(0 <= d < g_iDealerCount) || !IsPlaying(playerid) || IsPlayerInAnyVehicle(playerid) || g_bWorking[playerid] || Dealer_IsBusy(playerid)) return 0;
	if (!g_bDealerUI[playerid]) return SendClientMessage(playerid, COLOR_ERROR, "La interfaz todavia esta cargando.");
	Inv_Close(playerid);
	g_iViewDealer[playerid] = d;
	g_iPreview[playerid] = 0;
	g_fPreviewAngle[playerid] = g_eDealer[d][D_fSpawn][3] + 225.0;
	TogglePlayerControllable(playerid, false);
	SetPlayerVirtualWorld(playerid, 5000 + playerid);
	Dealer_Camera(playerid);
	CEF_SetBrowserVisible(playerid, DEALER_BROWSER, true);
	CEF_FocusBrowser(playerid, DEALER_BROWSER, true);

	new name[192];
	Dlg_Encode(g_eDealer[d][D_szName], name, sizeof name);
	CEF_EmitEvent(playerid, DEALER_BROWSER, "dealer:begin", CEF_STR(name), CEF_INT(GetPlayerMoney(playerid) + CHAR_ACTIVE(playerid)[CHARACTER_iBank]));
	for (new i; i < g_iCatalogCount; i++)
	{
		if (!(g_eDealer[d][D_iCats] & (1 << g_eCatalog[i][C_iCat]))) continue;
		Dlg_Encode(g_eCatalog[i][C_szName], name, sizeof name);
		CEF_EmitEvent(playerid, DEALER_BROWSER, "dealer:item", CEF_INT(g_eCatalog[i][C_iModel]), CEF_STR(name), CEF_INT(g_eCatalog[i][C_iCat]),
			CEF_INT(g_eCatalog[i][C_iPrice]), CEF_INT(g_eCatalog[i][C_iStock] != 0), CEF_INT(g_eCatalog[i][C_iSpeed]), CEF_INT(g_eCatalog[i][C_iAccel]),
			CEF_INT(g_eCatalog[i][C_iBrake]), CEF_INT(g_eCatalog[i][C_iHandling]));
	}
	CEF_EmitEvent(playerid, DEALER_BROWSER, "dealer:end");
	return 1;
}

stock Dealer_CloseUI(playerid)
{
	CEF_EmitEvent(playerid, DEALER_BROWSER, "dealer:hide");
	CEF_FocusBrowser(playerid, DEALER_BROWSER, false);
	CEF_SetBrowserVisible(playerid, DEALER_BROWSER, false);
}

stock Dealer_Close(playerid)
{
	if (!Dealer_IsBusy(playerid)) return;
	Dealer_CloseUI(playerid);
	if (g_iPreview[playerid]) DestroyVehicle(g_iPreview[playerid]);
	g_iPreview[playerid] = 0;
	g_iViewDealer[playerid] = -1;
	SetPlayerVirtualWorld(playerid, 0);
	SetCameraBehindPlayer(playerid);
	TogglePlayerControllable(playerid, true);
}

forward Dealer_OnSelect(playerid, browserid, model, c1, c2);
public Dealer_OnSelect(playerid, browserid, model, c1, c2)
{
	if (browserid != DEALER_BROWSER || g_iTestVehicle[playerid] || Dealer_Car(playerid, model) == -1 || !(0 <= c1 <= 255) || !(0 <= c2 <= 255)) return 0;
	Dealer_Preview(playerid, model, c1, c2);
	return 1;
}

forward Dealer_OnColor(playerid, browserid, c1, c2);
public Dealer_OnColor(playerid, browserid, c1, c2)
{
	if (browserid != DEALER_BROWSER || !Dealer_IsBusy(playerid) || !g_iPreview[playerid] || !(0 <= c1 <= 255) || !(0 <= c2 <= 255)) return 0;
	ChangeVehicleColours(g_iPreview[playerid], c1, c2);
	return 1;
}

forward Dealer_OnRotate(playerid, browserid, dir);
public Dealer_OnRotate(playerid, browserid, dir)
{
	if (browserid != DEALER_BROWSER || !Dealer_IsBusy(playerid) || g_iTestVehicle[playerid]) return 0;
	g_fPreviewAngle[playerid] += (dir > 0) ? 30.0 : -30.0;
	Dealer_Camera(playerid);
	return 1;
}

forward Dealer_OnClose(playerid, browserid);
public Dealer_OnClose(playerid, browserid)
{
	if (browserid != DEALER_BROWSER) return 0;
	if (!g_iTestVehicle[playerid]) Dealer_Close(playerid);
	return 1;
}

forward Dealer_OnBuy(playerid, browserid, model, c1, c2);
public Dealer_OnBuy(playerid, browserid, model, c1, c2)
{
	if (browserid != DEALER_BROWSER || g_iTestVehicle[playerid] || !(0 <= c1 <= 255) || !(0 <= c2 <= 255)) return 0;
	new i = Dealer_Car(playerid, model), d = g_iViewDealer[playerid];
	if (i == -1) return 0;
	new price = g_eCatalog[i][C_iPrice], cash = GetPlayerMoney(playerid), bank = CHAR_ACTIVE(playerid)[CHARACTER_iBank];
	Dealer_Close(playerid);
	if (!g_eCatalog[i][C_iStock]) return SendClientMessage(playerid, COLOR_ERROR, "Sin stock.");
	if (g_iOwned[playerid] >= MAX_OWNED) return SendClientMessageEx(playerid, COLOR_ERROR, "Solo puedes tener %d vehiculos.", MAX_OWNED);
	if (cash + bank < price) return SendClientMessage(playerid, COLOR_ERROR, "No te alcanza.");

	new query[320];
	mysql_format(g_hMySQL, query, sizeof query, "INSERT INTO `owned_vehicles` (`owner`,`model`,`color1`,`color2`,`x`,`y`,`z`,`a`) VALUES (%d,%d,%d,%d,%f,%f,%f,%f)",
		CHAR_ACTIVE(playerid)[CHARACTER_iId], model, c1, c2, g_eDealer[d][D_fSpawn][0], g_eDealer[d][D_fSpawn][1], g_eDealer[d][D_fSpawn][2], g_eDealer[d][D_fSpawn][3]);
	new Cache:cache = mysql_query(g_hMySQL, query), id = cache_insert_id();
	cache_delete(cache);
	if (!id) return SendClientMessage(playerid, COLOR_ERROR, "No se pudo guardar la compra. No se te cobro.");

	// primero el banco, el resto en efectivo
	new fromBank = bank < price ? bank : price;
	CHAR_ACTIVE(playerid)[CHARACTER_iBank] -= fromBank;
	if (price > fromBank) GiveCash(playerid, -(price - fromBank));
	if (g_eCatalog[i][C_iStock] > 0)
	{
		g_eCatalog[i][C_iStock]--;
		mysql_format(g_hMySQL, query, sizeof query, "UPDATE `catalog` SET `stock`=%d WHERE `model`=%d", g_eCatalog[i][C_iStock], model);
		mysql_tquery(g_hMySQL, query);
	}
	Core_SaveExtra(playerid);

	new s = g_iOwned[playerid]++;
	g_eOwned[playerid][s][O_iId] = id;
	g_eOwned[playerid][s][O_iModel] = model;
	g_eOwned[playerid][s][O_iColor1] = c1;
	g_eOwned[playerid][s][O_iColor2] = c2;
	for (new k; k < 4; k++) g_eOwned[playerid][s][O_fPos][k] = g_eDealer[d][D_fSpawn][k];
	g_eOwned[playerid][s][O_fFuel] = 0.0;
	g_eOwned[playerid][s][O_fHealth] = 1000.0;
	g_eOwned[playerid][s][O_iLocked] = 0;
	g_eOwned[playerid][s][O_iVehicle] = 0;
	Garage_Spawn(playerid, s);
	if (g_eOwned[playerid][s][O_iVehicle]) PutPlayerInVehicle(playerid, g_eOwned[playerid][s][O_iVehicle], 0);
	SendClientMessageEx(playerid, COLOR_OK, "Compraste un %s por $%d. Usa /misautos y /estacionar.", g_eCatalog[i][C_szName], price);
	return 1;
}

// ---------------- prueba de manejo ----------------
stock Test_End(playerid)
{
	if (!g_iTestVehicle[playerid]) return;
	KillTimer(g_iTestTimer[playerid]);
	DestroyVehicle(g_iTestVehicle[playerid]);
	g_iTestVehicle[playerid] = 0;
	g_iViewDealer[playerid] = -1;
	SetPlayerVirtualWorld(playerid, 0);
	SetPlayerPos(playerid, g_fTestBack[playerid][0], g_fTestBack[playerid][1], g_fTestBack[playerid][2]);
	SetCameraBehindPlayer(playerid);
	SendClientMessage(playerid, COLOR_INFO, "Fin de la prueba.");
}

forward Test_Timeout(playerid);
public Test_Timeout(playerid) { Test_End(playerid); return 1; }

forward Dealer_OnTest(playerid, browserid, model, c1, c2);
public Dealer_OnTest(playerid, browserid, model, c1, c2)
{
	if (browserid != DEALER_BROWSER || g_iTestVehicle[playerid] || Dealer_Car(playerid, model) == -1 || !(0 <= c1 <= 255) || !(0 <= c2 <= 255)) return 0;
	Dealer_Preview(playerid, model, c1, c2);
	new v = g_iPreview[playerid];
	if (!v) return 0;
	Dealer_CloseUI(playerid);
	GetPlayerPos(playerid, g_fTestBack[playerid][0], g_fTestBack[playerid][1], g_fTestBack[playerid][2]);
	// el auto de la vista previa pasa a ser el de prueba; el jugador sigue en su mundo privado
	g_iTestVehicle[playerid] = v;
	g_iPreview[playerid] = 0;
	g_fFuelUsed[v] = 0.0;
	TogglePlayerControllable(playerid, true);
	SetCameraBehindPlayer(playerid);
	SetVehicleParamsEx(v, true, false, false, false, false, false, false);
	PutPlayerInVehicle(playerid, v, 0);
	g_iTestTimer[playerid] = SetTimerEx("Test_Timeout", TEST_TIME, false, "i", playerid);
	SendClientMessage(playerid, COLOR_INFO, "Tienes 60 segundos. Bajate para terminar antes.");
	return 1;
}

// ---------------- garaje ----------------
stock Garage_VehicleID(playerid, s) return g_eOwned[playerid][s][O_iVehicle];
stock bool:Garage_IsLocked(playerid, s) return g_eOwned[playerid][s][O_iLocked] != 0;

stock Garage_Near(playerid)
{
	new Float:x, Float:y, Float:z;
	for (new s; s < g_iOwned[playerid]; s++)
	{
		if (!g_eOwned[playerid][s][O_iVehicle]) continue;
		GetVehiclePos(g_eOwned[playerid][s][O_iVehicle], x, y, z);
		if (IsPlayerInRangeOfPoint(playerid, 3.5, x, y, z)) return s;
	}
	return -1;
}

stock Garage_Name(playerid, s)
{
	new name[32], i = Catalog_Find(g_eOwned[playerid][s][O_iModel]);
	if (i != -1) format(name, sizeof name, "%s", g_eCatalog[i][C_szName]);
	else format(name, sizeof name, "Modelo %d", g_eOwned[playerid][s][O_iModel]);
	return name;
}

stock Garage_ApplyLock(vehicleid, locked)
{
	new bool:engine, bool:lights, bool:alarm, bool:doors, bool:bonnet, bool:boot, bool:objective;
	GetVehicleParamsEx(vehicleid, engine, lights, alarm, doors, bonnet, boot, objective);
	SetVehicleParamsEx(vehicleid, engine, lights, alarm, bool:locked, bonnet, boot, objective);
}

stock Garage_Spawn(playerid, s)
{
	if (g_eOwned[playerid][s][O_iVehicle]) return 0;
	new v = CreateVehicle(g_eOwned[playerid][s][O_iModel], g_eOwned[playerid][s][O_fPos][0], g_eOwned[playerid][s][O_fPos][1], g_eOwned[playerid][s][O_fPos][2],
		g_eOwned[playerid][s][O_fPos][3], g_eOwned[playerid][s][O_iColor1], g_eOwned[playerid][s][O_iColor2], -1);
	if (v == INVALID_VEHICLE_ID) return 0;
	g_eOwned[playerid][s][O_iVehicle] = v;
	g_fFuelUsed[v] = g_eOwned[playerid][s][O_fFuel];
	SetVehicleHealth(v, g_eOwned[playerid][s][O_fHealth]);
	SetVehicleParamsEx(v, false, false, false, bool:g_eOwned[playerid][s][O_iLocked], false, false, false);
	return 1;
}

stock Garage_Save(playerid, s)
{
	new v = g_eOwned[playerid][s][O_iVehicle], query[320];
	if (v)
	{
		g_eOwned[playerid][s][O_fFuel] = g_fFuelUsed[v];
		GetVehicleHealth(v, g_eOwned[playerid][s][O_fHealth]);
		if (g_eOwned[playerid][s][O_fHealth] < 300.0) g_eOwned[playerid][s][O_fHealth] = 300.0;
	}
	mysql_format(g_hMySQL, query, sizeof query, "UPDATE `owned_vehicles` SET `x`=%f,`y`=%f,`z`=%f,`a`=%f,`fuel`=%f,`health`=%f,`locked`=%d WHERE `id`=%d",
		g_eOwned[playerid][s][O_fPos][0], g_eOwned[playerid][s][O_fPos][1], g_eOwned[playerid][s][O_fPos][2], g_eOwned[playerid][s][O_fPos][3],
		g_eOwned[playerid][s][O_fFuel], g_eOwned[playerid][s][O_fHealth], g_eOwned[playerid][s][O_iLocked], g_eOwned[playerid][s][O_iId]);
	mysql_tquery(g_hMySQL, query);
}

stock Garage_Despawn(playerid, s)
{
	if (!g_eOwned[playerid][s][O_iVehicle]) return;
	Garage_Save(playerid, s);
	DestroyVehicle(g_eOwned[playerid][s][O_iVehicle]);
	g_eOwned[playerid][s][O_iVehicle] = 0;
}

stock Garage_ToggleLock(playerid, s)
{
	if (!(0 <= s < g_iOwned[playerid]) || !g_eOwned[playerid][s][O_iVehicle]) return 0;
	g_eOwned[playerid][s][O_iLocked] = !g_eOwned[playerid][s][O_iLocked];
	Garage_ApplyLock(g_eOwned[playerid][s][O_iVehicle], g_eOwned[playerid][s][O_iLocked]);
	Garage_Save(playerid, s);
	PlayerPlaySound(playerid, g_eOwned[playerid][s][O_iLocked] ? 1145 : 1057, 0.0, 0.0, 0.0);
	SendClientMessage(playerid, COLOR_INFO, g_eOwned[playerid][s][O_iLocked] ? ("Vehiculo cerrado.") : ("Vehiculo abierto."));
	return 1;
}

stock Garage_Load(playerid)
{
	g_iOwned[playerid] = 0;
	new query[128], charid = CHAR_ACTIVE(playerid)[CHARACTER_iId];
	mysql_format(g_hMySQL, query, sizeof query, "SELECT * FROM `owned_vehicles` WHERE `owner`=%d ORDER BY `id` LIMIT %d", charid, MAX_OWNED);
	mysql_tquery(g_hMySQL, query, "Garage_OnLoaded", "ii", playerid, charid);
}

forward Garage_OnLoaded(playerid, charid);
public Garage_OnLoaded(playerid, charid)
{
	if (!IsPlayerConnected(playerid) || !Inv_HasChar(playerid) || CHAR_ACTIVE(playerid)[CHARACTER_iId] != charid) return 0;
	new rows;
	cache_get_row_count(rows);
	for (new r; r < rows && r < MAX_OWNED; r++)
	{
		cache_get_value_name_int(r, "id", g_eOwned[playerid][r][O_iId]);
		cache_get_value_name_int(r, "model", g_eOwned[playerid][r][O_iModel]);
		cache_get_value_name_int(r, "color1", g_eOwned[playerid][r][O_iColor1]);
		cache_get_value_name_int(r, "color2", g_eOwned[playerid][r][O_iColor2]);
		cache_get_value_name_float(r, "x", g_eOwned[playerid][r][O_fPos][0]);
		cache_get_value_name_float(r, "y", g_eOwned[playerid][r][O_fPos][1]);
		cache_get_value_name_float(r, "z", g_eOwned[playerid][r][O_fPos][2]);
		cache_get_value_name_float(r, "a", g_eOwned[playerid][r][O_fPos][3]);
		cache_get_value_name_float(r, "fuel", g_eOwned[playerid][r][O_fFuel]);
		cache_get_value_name_float(r, "health", g_eOwned[playerid][r][O_fHealth]);
		cache_get_value_name_int(r, "locked", g_eOwned[playerid][r][O_iLocked]);
		g_eOwned[playerid][r][O_iVehicle] = 0;
		g_iOwned[playerid]++;
	}
	return 1;
}

stock Dealer_OnDisconnect(playerid)
{
	Test_End(playerid);
	Dealer_Close(playerid);
	for (new s; s < g_iOwned[playerid]; s++) Garage_Despawn(playerid, s);
	g_iOwned[playerid] = 0;
	g_bDealerUI[playerid] = false;
	if (g_iFindIcon[playerid]) DestroyDynamicMapIcon(g_iFindIcon[playerid]);
	g_iFindIcon[playerid] = 0;
}

// no se puede conducir un auto ajeno cerrado; bajarse termina la prueba
stock Dealer_OnStateChange(playerid, PLAYER_STATE:newstate, PLAYER_STATE:oldstate)
{
	if (g_iTestVehicle[playerid] && oldstate == PLAYER_STATE_DRIVER) Test_End(playerid);
	if (newstate != PLAYER_STATE_DRIVER && newstate != PLAYER_STATE_PASSENGER) return;
	new v = GetPlayerVehicleID(playerid);
	for (new i; i < MAX_PLAYERS; i++)
	{
		if (i == playerid) continue;
		for (new s; s < g_iOwned[i]; s++)
		{
			if (g_eOwned[i][s][O_iVehicle] != v || !g_eOwned[i][s][O_iLocked]) continue;
			RemovePlayerFromVehicle(playerid);
			SendClientMessage(playerid, COLOR_ERROR, "El vehiculo esta cerrado.");
			return;
		}
	}
}

stock Dealer_OnVehicleDeath(vehicleid)
{
	for (new i; i < MAX_PLAYERS; i++)
	{
		if (g_iTestVehicle[i] == vehicleid) Test_End(i);
		for (new s; s < g_iOwned[i]; s++)
		{
			if (g_eOwned[i][s][O_iVehicle] != vehicleid) continue;
			DestroyVehicle(vehicleid);
			g_eOwned[i][s][O_iVehicle] = 0;
			g_eOwned[i][s][O_fHealth] = 1000.0;
			Garage_Save(i, s);
			SendClientMessage(i, COLOR_ERROR, "Tu vehiculo fue destruido. Puedes sacarlo de nuevo en /misautos.");
		}
	}
}

CMD:misautos(playerid, params[])
{
	if (!g_iOwned[playerid]) return SendClientMessage(playerid, COLOR_INFO, "No tienes vehiculos. Visita un concesionario.");
	new list[384], row[64];
	for (new s; s < g_iOwned[playerid]; s++)
	{
		format(row, sizeof row, "%s\t%s\n", Garage_Name(playerid, s), g_eOwned[playerid][s][O_iVehicle] ? ("En la calle") : ("Guardado"));
		strcat(list, row);
	}
	ShowPlayerDialog(playerid, DIALOG_GARAGE, DIALOG_STYLE_TABLIST, "Mis vehiculos", list, "Elegir", "Cerrar");
	return 1;
}

stock Garage_OnDialog(playerid, dialogid, response, listitem)
{
	if (!response || !IsPlaying(playerid)) return 1;
	if (dialogid == DIALOG_GARAGE)
	{
		if (!(0 <= listitem < g_iOwned[playerid])) return 1;
		g_iMenuCar[playerid] = listitem;
		return ShowPlayerDialog(playerid, DIALOG_CAR, DIALOG_STYLE_LIST, "Vehiculo", "Sacar\nLocalizar\nGuardar\nVender (50%)", "Elegir", "Cerrar");
	}
	new s = g_iMenuCar[playerid], v;
	if (!(0 <= s < g_iOwned[playerid])) return 1;
	v = g_eOwned[playerid][s][O_iVehicle];
	new Float:x = g_eOwned[playerid][s][O_fPos][0], Float:y = g_eOwned[playerid][s][O_fPos][1], Float:z = g_eOwned[playerid][s][O_fPos][2];
	if (v) GetVehiclePos(v, x, y, z);
	switch (listitem)
	{
		case 0: SendClientMessage(playerid, COLOR_INFO, Garage_Spawn(playerid, s) ? ("Tu vehiculo esta donde lo estacionaste. Usa Localizar.") : ("Ya esta en la calle."));
		case 1:
		{
			if (g_iFindIcon[playerid]) DestroyDynamicMapIcon(g_iFindIcon[playerid]);
			g_iFindIcon[playerid] = CreateDynamicMapIcon(x, y, z, 41, 0, -1, -1, playerid, 6000.0, MAPICON_GLOBAL);
			SendClientMessage(playerid, COLOR_INFO, "Marcado en el mapa.");
		}
		case 2, 3:
		{
			if (v && !IsPlayerInRangeOfPoint(playerid, 10.0, x, y, z)) return SendClientMessage(playerid, COLOR_ERROR, "Acercate al vehiculo.");
			if (listitem == 2) { Garage_Despawn(playerid, s); return SendClientMessage(playerid, COLOR_OK, "Guardado."); }
			new i = Catalog_Find(g_eOwned[playerid][s][O_iModel]), value = (i == -1) ? 0 : g_eCatalog[i][C_iPrice] / 2;
			if (v) DestroyVehicle(v);
			new query[96];
			mysql_format(g_hMySQL, query, sizeof query, "DELETE FROM `owned_vehicles` WHERE `id`=%d", g_eOwned[playerid][s][O_iId]);
			mysql_tquery(g_hMySQL, query);
			for (new k = s; k < g_iOwned[playerid] - 1; k++) g_eOwned[playerid][k] = g_eOwned[playerid][k + 1];
			g_iOwned[playerid]--;
			CHAR_ACTIVE(playerid)[CHARACTER_iBank] += value;
			Core_SaveExtra(playerid);
			SendClientMessageEx(playerid, COLOR_OK, "Vendido por $%d (al banco).", value);
		}
	}
	return 1;
}

CMD:estacionar(playerid, params[])
{
	new v = GetPlayerVehicleID(playerid);
	if (GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
	{
		for (new s; s < g_iOwned[playerid]; s++)
		{
			if (g_eOwned[playerid][s][O_iVehicle] != v) continue;
			GetVehiclePos(v, g_eOwned[playerid][s][O_fPos][0], g_eOwned[playerid][s][O_fPos][1], g_eOwned[playerid][s][O_fPos][2]);
			GetVehicleZAngle(v, g_eOwned[playerid][s][O_fPos][3]);
			Garage_Save(playerid, s);
			return SendClientMessage(playerid, COLOR_OK, "Lugar de estacionamiento guardado.");
		}
	}
	return SendClientMessage(playerid, COLOR_ERROR, "Conduce uno de tus vehiculos.");
}

// ---------------- administracion ----------------
#define DEALER_ADMIN if (g_rgeAccountData[playerid][ACCOUNT_iAdminLevel] < 3) return SendClientMessage(playerid, COLOR_ERROR, "No tienes permiso.")

CMD:crearconce(playerid, params[])
{
	DEALER_ADMIN;
	if (!params[0] || g_iDealerCount >= MAX_DEALERS) return SendClientMessage(playerid, COLOR_ERROR, "Uso: /crearconce [nombre] (max 10)");
	new Float:x, Float:y, Float:z, Float:a, query[320];
	GetPlayerPos(playerid, x, y, z);
	GetPlayerFacingAngle(playerid, a);
	// los autos salen 6 m delante de quien lo crea
	mysql_format(g_hMySQL, query, sizeof query, "INSERT INTO `dealerships` (`name`,`x`,`y`,`z`,`sx`,`sy`,`sz`,`sa`) VALUES ('%e',%f,%f,%f,%f,%f,%f,%f)",
		params, x, y, z, x - 6.0 * floatsin(a, degrees), y + 6.0 * floatcos(a, degrees), z, a + 90.0);
	mysql_query(g_hMySQL, query, false);
	Dealer_Load();
	SendClientMessage(playerid, COLOR_OK, "Concesionario creado. Ajusta la salida con /concesalida y el tipo con /concetipo.");
	return 1;
}

CMD:borrarconce(playerid, params[])
{
	DEALER_ADMIN;
	new d = Dealer_Near(playerid), query[96];
	if (d == -1) return SendClientMessage(playerid, COLOR_ERROR, "Parate en el concesionario.");
	for (new i; i < MAX_PLAYERS; i++) if (Dealer_IsBusy(i)) Dealer_Close(i);
	mysql_format(g_hMySQL, query, sizeof query, "DELETE FROM `dealerships` WHERE `id`=%d", g_eDealer[d][D_iId]);
	mysql_query(g_hMySQL, query, false);
	Dealer_Load();
	SendClientMessage(playerid, COLOR_OK, "Concesionario borrado.");
	return 1;
}

CMD:concesalida(playerid, params[])
{
	DEALER_ADMIN;
	new d, Float:x, Float:y, Float:z, Float:a, query[192];
	if (sscanf(params, "d", d) || !(1 <= d <= g_iDealerCount)) return SendClientMessage(playerid, COLOR_ERROR, "Uso: /concesalida [numero] (ver /conces)");
	GetPlayerPos(playerid, x, y, z);
	GetPlayerFacingAngle(playerid, a);
	mysql_format(g_hMySQL, query, sizeof query, "UPDATE `dealerships` SET `sx`=%f,`sy`=%f,`sz`=%f,`sa`=%f WHERE `id`=%d", x, y, z, a, g_eDealer[d - 1][D_iId]);
	mysql_query(g_hMySQL, query, false);
	Dealer_Load();
	SendClientMessage(playerid, COLOR_OK, "Salida actualizada.");
	return 1;
}

CMD:concetipo(playerid, params[])
{
	DEALER_ADMIN;
	new d, cat, query[96];
	if (sscanf(params, "dd", d, cat) || !(1 <= d <= g_iDealerCount) || !(0 <= cat < CAT_COUNT))
		return SendClientMessage(playerid, COLOR_ERROR, "Uso: /concetipo [numero] [0 sedan,1 deportivo,2 suv,3 compacto,4 muscle,5 moto] (activa/desactiva)");
	mysql_format(g_hMySQL, query, sizeof query, "UPDATE `dealerships` SET `cats`=%d WHERE `id`=%d", g_eDealer[d - 1][D_iCats] ^ (1 << cat), g_eDealer[d - 1][D_iId]);
	mysql_query(g_hMySQL, query, false);
	Dealer_Load();
	SendClientMessage(playerid, COLOR_OK, "Categorias actualizadas.");
	return 1;
}

CMD:conces(playerid, params[])
{
	DEALER_ADMIN;
	for (new d; d < g_iDealerCount; d++) SendClientMessageEx(playerid, COLOR_INFO, "%d) %s", d + 1, g_eDealer[d][D_szName]);
	return 1;
}

CMD:conceauto(playerid, params[])
{
	DEALER_ADMIN;
	new model, cat, price, stock_, name[32];
	if (sscanf(params, "dddds[32]", model, cat, price, stock_, name) || model < 400 || model > 611 || !(0 <= cat < CAT_COUNT) || price < 1 || stock_ < -1)
		return SendClientMessage(playerid, COLOR_ERROR, "Uso: /conceauto [modelo] [categoria 0-5] [precio] [stock, -1 sin limite] [nombre]");
	if (Catalog_Find(model) == -1 && g_iCatalogCount >= MAX_CATALOG) return SendClientMessage(playerid, COLOR_ERROR, "Catalogo lleno.");
	Catalog_Add(model, name, cat, price, stock_, 60, 60, 60, 60);
	Catalog_Load();
	SendClientMessage(playerid, COLOR_OK, "Vehiculo guardado en el catalogo.");
	return 1;
}

CMD:quitarauto(playerid, params[])
{
	DEALER_ADMIN;
	new model, query[96];
	if (sscanf(params, "d", model) || Catalog_Find(model) == -1) return SendClientMessage(playerid, COLOR_ERROR, "Uso: /quitarauto [modelo]");
	mysql_format(g_hMySQL, query, sizeof query, "DELETE FROM `catalog` WHERE `model`=%d", model);
	mysql_query(g_hMySQL, query, false);
	Catalog_Load();
	SendClientMessage(playerid, COLOR_OK, "Quitado del catalogo.");
	return 1;
}
