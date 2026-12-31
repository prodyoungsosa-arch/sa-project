#define MAX_OBJECTS_FLOOR 150


enum E_GROUND_ITEM_DATA
{
    g_iDropItemID,
    g_iDropAmount,
    Float:g_fDropPosX,
    Float:g_fDropPosY,
    Float:g_fDropPosZ,
    g_iDropVirtualWorld,
    g_iDropInterior,
    Text3D:g_tdDropLabel
};

new g_rgeGroundItemData[MAX_OBJECTS_FLOOR][E_GROUND_ITEM_DATA];
new g_rgeGroundObjects[MAX_OBJECTS_FLOOR];
new g_rgeGroundTimers[MAX_OBJECTS_FLOOR];

enum E_INVENTORY_DATA
{
    g_iItemID,
    g_szItemName[32],
    g_iModelID,
    g_iWeaponID,
    g_iStorageType,
    bool:g_bThrowable,
    g_iDefaultAmount,
    g_iMaxAmount
};

new g_rgeInventoryData[][E_INVENTORY_DATA] =
{
    {0, "Vacio", 0, 0, 0, false, 0, 0},

    // Armas cuerpo a cuerpo
    {1, "Nudillera", 331, 1, 1, false, 1, 1},
    {2, "Palo de golf", 333, 2, 3, false, 1, 1},
    {3, "Porra", 334, 3, 1, false, 1, 1},
    {4, "Cuchillo", 335, 4, 1, true, 1, 1},
    {5, "Bate", 336, 5, 3, false, 1, 1},
    {6, "Pala", 337, 6, 3, false, 1, 1},
    {7, "Palo de billar", 338, 7, 3, false, 1, 1},
    {8, "Katana", 339, 8, 3, false, 1, 1},
    {9, "Motosierra", 341, 9, 3, false, 1, 1},
    {10, "Consolador rosa", 321, 10, 1, false, 1, 1},
    {11, "Consolador pequeno", 322, 11, 1, false, 1, 1},
    {12, "Consolador largo", 323, 12, 1, false, 1, 1},
    {13, "Consolador plateado", 324, 13, 1, false, 1, 1},
    {14, "Flores", 325, 14, 3, false, 1, 1},
    {15, "Baston", 326, 15, 3, false, 1, 1},
    {16, "Granada", 342, 16, 1, true, 1, 1},
    {17, "Granada de gas", 343, 17, 1, true, 5, 10},
    {18, "Molotov", 344, 0, 1, true, 5, 10},

    // Pistolas
    {19, "Colt M1911", 346, 22, 1, false, 30, 90},
    {20, "Colt M1911 silenciada", 347, 23, 1, false, 30, 90},
    {21, "Desert Eagle", 348, 24, 1, false, 14, 36},

    // Escopetas
    {22, "Remington 870", 349, 25, 3, false, 10, 30},
    {23, "Escopeta recortada", 350, 26, 3, false, 14, 35},
    {24, "Spas 12", 351, 27, 3, false, 14, 35},

    // Subfusiles
    {25, "Uzi", 352, 28, 1, false, 50, 150},
    {26, "H&K MP5", 353, 29, 3, false, 60, 120},

    // Fusiles
    {27, "AK47", 355, 30, 3, false, 60, 180},
    {28, "M4A1", 356, 31, 3, false, 60, 180},
    {29, "Tec9", 372, 32, 1, false, 50, 150},
    {30, "Winchester Model 94", 357, 33, 3, false, 10, 20},
    {31, "Winchester Model 70", 358, 34, 3, false, 5, 10},

    // Armas pesadas
    {32, "Cohete", 359, 35, 3, false, 10, 10},
    {33, "RPG Cohete", 360, 0, 3, false, 10, 10},
    {34, "Lanzallamas", 361, 37, 3, false, 10, 10},
    {35, "Minigun", 362, 0, 3, false, 9999, 9999},

    // Otros objetos
    {36, "Spray", 365, 41, 1, false, 9999, 99999},
    {37, "Extintor", 366, 42, 3, false, 500, 1500},
    {38, "Camara", 367, 43, 1, false, 50, 100},
    {39, "Paracaidas", 371, 46, 3, true, 1, 1},
    {40, "Taser", 347, 23, 1, false, 2, 2},

    // Objetos varios
    {41, "Encendedor", 19998, 0, 1, true, 20, 40},
    {42, "Paquete de cigarros", 19896, 0, 1, true, 10, 20},
    {43, "Marihuana", 2709, 0, 1, true, 20, 100},
    {44, "Crack", 2709, 0, 1, true, 20, 100},
    {45, "Metanfetamina", 2709, 0, 1, true, 20, 100},
    {46, "Cocaina", 2709, 0, 1, true, 20, 100},
    {47, "Gallo de marihuana", 3027, 0, 1, true, 5, 5},
    {48, "Blunt de marihuana", 3044, 0, 1, true, 5, 5},
    {49, "Cigarro", 19625, 0, 1, true, 5, 5},
    {50, "Telefono S10", 18865, 0, 1, false, 1, 1},
    {51, "Boombox", 2103, 0, 2, false, 1, 1},
    {52, "Dinamita", 1654, 0, 1, false, 1, 1},
    {53, "Botiquin", 11738, 0, 2, true, 1, 1},
    {54, "Escopeta no-letal", 349, 25, 3, false, 15, 20},
    {55, "Caja", 3052, 0, 2, false, 1, 99999},

    // Municiones y cargadores
    {56, "Cargador .45 ACP de Pistola", 19995, 0, 1, false, 30, 90},
    {57, "Cargador .357 de Pistola", 19995, 0, 1, false, 14, 36},
    {58, "Cargador .45 ACP de Uzi", 19995, 0, 1, false, 50, 150},
    {59, "Cargador 10mm Auto de Mp5", 19995, 0, 1, false, 60, 120},
    {60, "Cargador 9x19mm de Tec9", 19995, 0, 1, false, 50, 150},
    {61, "Cargador 7.62x39 de AK47", 2037, 0, 1, false, 60, 180},
    {62, "Cargador 5.56x45 de M4A1", 2037, 0, 1, false, 60, 180},
    {63, "Cartuchos 7.62x54 de Rifle", 2037, 0, 1, false, 10, 20},
    {64, "Cartuchos 12 Slug de Escopeta", 2037, 0, 2, true, 10, 30},

    // Consumibles
    {65, "Cerveza", 1486, 0, 1, true, 3, 5},
    {66, "Chaleco balistico", 1242, 0, 2, true, 50, 100},
    {67, "Sixpack de cerveza", 19572, 0, 3, true, 6, 6},

    // Sustancias y medicamentos
    {68, "Anfetamina", 2709, 0, 1, true, 20, 100},
    {69, "Metadona", 2709, 0, 1, true, 20, 100},
    {70, "Diazepam", 2709, 0, 1, true, 20, 100},
    {71, "Oxicodona", 2709, 0, 1, true, 20, 100},
    {72, "Naloxona", 2709, 0, 1, true, 20, 100},
    {73, "MDMA", 2709, 0, 1, true, 20, 100},
    {74, "LSD", 2709, 0, 1, true, 20, 100},
    {75, "Planta de cocaina", 2709, 0, 1, true, 20, 100},
    {76, "Heroina", 2709, 0, 1, true, 20, 100},
    {77, "Ketamina", 2709, 0, 1, true, 20, 100},
    {78, "Hongo", 2709, 0, 1, true, 20, 100},
    {79, "Cigarro electrico", 18869, 0, 1, true, 20, 100},
    {80, "Wax", 2709, 0, 1, true, 20, 100},
    {81, "Orange Kush", 2709, 0, 1, true, 20, 100},
    {82, "Gorilla Glue", 2709, 0, 1, true, 20, 100},
    {83, "Semilla de marihuana", 2709, 0, 1, true, 20, 100},
    {84, "Micelio (Alucinogeno)", 2709, 0, 1, true, 20, 100},
    {85, "Semilla de coca", 2709, 0, 1, true, 20, 100},

    // Equipamiento y pesca
    {86, "Mochila", 3026, 0, 2, false, 1, 99999},
    {87, "Trucha tigre", 19630, 0, 1, true, 10, 20},
    {88, "Salmon cereza", 19630, 0, 1, true, 10, 20},
    {89, "Arenque", 19630, 0, 1, true, 10, 20},
    {90, "Besugo", 19630, 0, 1, true, 10, 20},
    {91, "Sargo", 19630, 0, 1, true, 10, 20},
    {92, "Cana de pescar", 18632, 0, 1, true, 20, 100},
    {93, "Venda", 11747, 0, 1, true, 1, 10},
    {94, "Ferula", 11736, 0, 1, true, 1, 3},
    {95, "Analgesico", 2709, 0, 1, true, 1, 10},
    {96, "Agua", 1484, 0, 1, true, 1, 6},
    {97, "Sandwich", 2703, 0, 1, true, 1, 6}
};

#define INV_BROWSER_ID      (4000)                                  // id de browser que no uses en otra UI
#define INV_RESOURCE        "scriptfiles/cef/inventory"             // carpeta con el index.html
#define INV_URL             "http://cef/inventory/index.html"       // AJUSTALO al formato de URL que usas en tus otros browsers
#define INV_KEY_VK          (0x49)                                  // tecla I

#if !defined CHARACTER_MAX_POCKETS
	#error "Incluye headers.inc ANTES que header.inc (INV_POCKETS usa CHARACTER_MAX_POCKETS)"
#endif

// bolsillos = los mismos que la estructura del personaje (headers.inc). 16 = Pocket_1..Pocket_16 de la DB
#define INV_POCKETS         (CHARACTER_MAX_POCKETS)
// slots fuera de los bolsillos. se derivan de INV_POCKETS para que no puedan desfasarse
#define INV_SLOT_RHAND      (INV_POCKETS)
#define INV_SLOT_LHAND      (INV_POCKETS + 1)
#define INV_SLOT_BACK       (INV_POCKETS + 2)
#define INV_SLOTS           (INV_POCKETS + 3)
#define INV_ATTACH_BACK     (9)                                     // indice de SetPlayerAttachedObject para la espalda

// dinero que muestra la UI: por defecto el del personaje (headers.inc).
// si tu dinero real es GetPlayerMoney, define INV_GET_MONEY antes de incluir este archivo.
#if !defined INV_GET_MONEY
	#define INV_GET_MONEY(%0)   GetPlayerMoney(%0)
#endif

new bool:g_InvOpen[MAX_PLAYERS];
new bool:g_InvCreated[MAX_PLAYERS];
new g_InvLastToggle[MAX_PLAYERS];
// estado de EditAttachedObject (lo usa la espalda). si ya lo declaras en tu main, borra esta linea
new EditandoObjetoJ[MAX_PLAYERS];
