#if defined _MODULE_CHARACTER_HEADERS
	#endinput
#endif
#define _MODULE_CHARACTER_HEADERS

#define CHARACTER_MAX_SLOTS				(3)
#define CHARACTER_MAX_POCKETS				(16)		// bolsillos del personaje = Pocket_1..Pocket_16 de la tabla characters
#define CHARACTER_NAME_MIN				(5)
#define CHARACTER_AUTOSAVE_INTERVAL		(300000)
#define CHARACTER_DEFAULT_MONEY			(500)
#define CHARACTER_DEFAULT_BANK			(2500)
#define CHARACTER_DEFAULT_HEALTH		(100.0)
#define CHARACTER_DEFAULT_ARMOUR		(0.0)

#define CHARACTER_TEXT_SELECT_TITLE		"Selecciona tu personaje"
#define CHARACTER_TEXT_SELECT_NEW		"+ Crear personaje"
#define CHARACTER_TEXT_NAME_TITLE		"Nuevo personaje"
#define CHARACTER_TEXT_NAME_BODY		"Escribe el nombre en formato Nombre_Apellido:"
#define CHARACTER_TEXT_NAME_INVALID		"Nombre invalido. Usa solo letras y un guion bajo.\n\n"
#define CHARACTER_TEXT_NAME_TAKEN		"Ese nombre ya esta en uso.\n\n"
#define CHARACTER_TEXT_NAME_IN_USE		"Ese personaje ya esta conectado."
#define CHARACTER_TEXT_GENDER_TITLE		"Genero"
#define CHARACTER_TEXT_GENDER_LIST		"Masculino\nFemenino"
#define CHARACTER_TEXT_ACCEPT			"Aceptar"
#define CHARACTER_TEXT_CANCEL			"Atras"

enum
{
	CHARACTER_DIALOG_SELECT = 7000,
	CHARACTER_DIALOG_NAME,
	CHARACTER_DIALOG_GENDER
}

enum
{
	CHARACTER_SPAWN_X,
	CHARACTER_SPAWN_Y,
	CHARACTER_SPAWN_Z,
	CHARACTER_SPAWN_ANGLE
}

enum E_CHARACTER_DATA
{
	CHARACTER_iId,
	CHARACTER_szName[MAX_PLAYER_NAME + 1],
	CHARACTER_iGender,
	CHARACTER_iSkin,
	CHARACTER_iMoney,
	CHARACTER_iBank,
	Float:CHARACTER_fHealth,
	Float:CHARACTER_fArmour,
	Float:CHARACTER_fPosX,
	Float:CHARACTER_fPosY,
	Float:CHARACTER_fPosZ,
	Float:CHARACTER_fAngle,
	CHARACTER_iInterior,
	CHARACTER_iWorld,
	CHARACTER_iRightHand,
	CHARACTER_iLeftHand,
	CHARACTER_iRightHandAmount,
	CHARACTER_iLeftHandAmount,
	CHARACTER_iPockets[CHARACTER_MAX_POCKETS],
	CHARACTER_iPocketsAmount[CHARACTER_MAX_POCKETS],
	CHARACTER_iBack,
	CHARACTER_iBackAmount,
	CHARACTER_iBackBone,
	Float:CHARACTER_fBackOffX,
	Float:CHARACTER_fBackOffY,
	Float:CHARACTER_fBackOffZ,
	Float:CHARACTER_fBackRotX,
	Float:CHARACTER_fBackRotY,
	Float:CHARACTER_fBackRotZ,
	CHARACTER_iHoursOn
}

new g_rgeCharacterData[MAX_PLAYERS][CHARACTER_MAX_SLOTS][E_CHARACTER_DATA];
new g_rgiCharacterCount[MAX_PLAYERS];
new g_rgiCharacterActive[MAX_PLAYERS] = {-1, ...};
new bool:g_rgbCharacterBusy[MAX_PLAYERS];
new bool:g_rgbCharacterSpawnPending[MAX_PLAYERS];
new g_rgszCharacterDraftName[MAX_PLAYERS][MAX_PLAYER_NAME + 1];

// acceso a los datos del personaje ACTIVO de un jugador.
// uso:  CHAR_ACTIVE(playerid)[CHARACTER_iMoney]
// OJO: solo es valido si g_rgiCharacterActive[playerid] >= 0 (chequea con Inv_HasChar antes)
#define CHAR_ACTIVE(%0) g_rgeCharacterData[%0][g_rgiCharacterActive[%0]]

new const g_rgeCharacterDataEmpty[E_CHARACTER_DATA];
new const g_rgiCharacterDefaultSkin[] = {7, 233};
new const Float:g_rgfCharacterDefaultSpawn[4] = {1742.0, -1862.0, 13.6, 0.0};

forward Character_OnLoaded(playerid, iAccountId);
forward Character_OnCreated(playerid, iAccountId, iSlot, const szName[], iGender);
forward Character_OnAutosave();
