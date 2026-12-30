#if defined _MODULE_LOGIN_HEADERS
	#endinput
#endif
#define _MODULE_LOGIN_HEADERS

#define LOGIN_RESOURCE				"login"
#define LOGIN_BROWSER_ID			CEF_BROWSER_LOGIN
#define LOGIN_BROWSER_URL			"http://cef/login/index.html"
#define LOGIN_EVENT_RESULT			"login:result"
#define LOGIN_EVENT_SERVER			"login:server"
#define LOGIN_EVENT_CHAR_SHOW		"char:show"
#define LOGIN_EVENT_CHAR_SLOT		"char:slot"
#define LOGIN_EVENT_CHAR_ERROR		"char:error"
#define LOGIN_EVENT_CHAR_CLOSE		"char:close"

#define LOGIN_BEGIN_DELAY			(300)
#define LOGIN_KICK_DELAY			(1500)
#define LOGIN_REQUEST_TIMEOUT		(8000)
#define LOGIN_MAX_ATTEMPTS			(3)
#define LOGIN_CHAR_CLOSE_DELAY		(400)

#define LOGIN_NAME_MIN				(3)
#define LOGIN_NAME_MAX				(24)
#define LOGIN_PASSWORD_MIN			(6)
#define LOGIN_PASSWORD_MAX			(64)
#define LOGIN_EMAIL_MAX				(64)
#define LOGIN_SALT_LEN				(16)
#define LOGIN_HASH_LEN				(64)
#define LOGIN_CHAR_MAX_SLOTS		(3)
#define LOGIN_CHAR_NAME_MIN			(2)
#define LOGIN_CHAR_NAME_MAX			(20)
#define LOGIN_CHAR_MIN_AGE			(16)

#define LOGIN_CAMERA_INTERIOR		(0)

new const Float:g_rgfLoginCameraPos[3]  = {1481.0, -1750.0, 90.0};
new const Float:g_rgfLoginCameraLook[3] = {1481.0, -1700.0, 60.0};

enum
{
	LOGIN_STATE_NONE,
	LOGIN_STATE_LOADING,
	LOGIN_STATE_READY,
	LOGIN_STATE_BUSY,
	LOGIN_STATE_CHARSELECT,
	LOGIN_STATE_AUTHENTICATED
}

enum
{
	LOGIN_RESULT_OK,
	LOGIN_RESULT_INVALID_NAME,
	LOGIN_RESULT_INVALID_PASSWORD,
	LOGIN_RESULT_INVALID_EMAIL,
	LOGIN_RESULT_NAME_TAKEN,
	LOGIN_RESULT_EMAIL_TAKEN,
	LOGIN_RESULT_NOT_FOUND,
	LOGIN_RESULT_WRONG_PASSWORD,
	LOGIN_RESULT_BANNED,
	LOGIN_RESULT_ALREADY_ONLINE,
	LOGIN_RESULT_TOO_MANY_ATTEMPTS,
	LOGIN_RESULT_DATABASE_ERROR
}

enum E_ACCOUNT_DATA
{
	ACCOUNT_iId,
	ACCOUNT_szName[LOGIN_NAME_MAX + 1],
	ACCOUNT_iState,
	ACCOUNT_iToken,
	ACCOUNT_iAttempts,
	ACCOUNT_iAdminLevel
}

new g_rgeAccountData[MAX_PLAYERS][E_ACCOUNT_DATA];
new const g_rgeAccountDataEmpty[E_ACCOUNT_DATA];
new g_iLoginTokenCounter;

forward Login_OnCefReady(playerid);
forward Login_OnBegin(playerid, iToken);
forward Login_OnTimeout(playerid, iToken);
forward Login_OnKick(playerid, iToken);
forward Login_OnReady(playerid, iBrowserId);
forward Login_OnSubmit(playerid, iBrowserId, const szUsername[], const szPassword[]);
forward Login_OnRegister(playerid, iBrowserId, const szUsername[], const szPassword[], const szEmail[]);
forward Login_OnAccountFetched(playerid, iToken, const szPassword[]);
forward Login_OnRegisterChecked(playerid, iToken, const szUsername[], const szEmail[], const szHash[], const szSalt[]);
forward Login_OnAccountRegistered(playerid, iToken, const szUsername[]);
forward Login_OnCharSelect(playerid, iBrowserId, iSlot);
forward Login_OnCharCreate(playerid, iBrowserId, iSlot, const szFirst[], const szLast[], iGender, const szBirth[], iSkin);
forward Login_OnCharSkin(playerid, iBrowserId, iGender, iIndex);
forward Login_OnCharPreview(playerid, iBrowserId, iSlot);
forward Login_OnCharQuit(playerid, iBrowserId);
forward Char_OnPreviewLoaded(playerid, iSlot);
forward Login_OnCharCloseUI(playerid);

// Las implementa tu GM (ver character_ui_stubs.inc para una version provisional)
forward Character_UISelect(playerid, iSlot);
forward Character_UICreate(playerid, iSlot, const szFirst[], const szLast[], iGender, const szBirth[], iSkin);

// Apariencias que se pueden elegir al crear. El ORDEN y la CANTIDAD deben coincidir con SKIN_COUNT en index.html
// (ahora 4 hombres y 4 mujeres). Cambia los IDs por los de tu servidor.
new const g_rgiCharSkinsMale[]   = {60, 7, 20, 29};
new const g_rgiCharSkinsFemale[] = {192, 9, 12, 13};

stock Char_GetSkin(iGender, iIndex)
{
	if (iGender == 1) return (0 <= iIndex < sizeof g_rgiCharSkinsFemale) ? g_rgiCharSkinsFemale[iIndex] : -1;
	if (iGender == 0) return (0 <= iIndex < sizeof g_rgiCharSkinsMale) ? g_rgiCharSkinsMale[iIndex] : -1;
	return -1;
}
