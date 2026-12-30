#if defined _MODULE_DATABASE_CALLBACKS
	#endinput
#endif
#define _MODULE_DATABASE_CALLBACKS

public OnGameModeInit()
{
	if (!Database_Connect() || !Database_CreateSchema())
	{
		print("[database] connection or schema setup failed, shutting down.");
		SendRconCommand("exit");
		return 0;
	}
	#if defined DB_OnGameModeInit
		return DB_OnGameModeInit();
	#else
		return 1;
	#endif
}
#if defined _ALS_OnGameModeInit
	#undef OnGameModeInit
#else
	#define _ALS_OnGameModeInit
#endif
#define OnGameModeInit DB_OnGameModeInit
#if defined DB_OnGameModeInit
	forward DB_OnGameModeInit();
#endif

public OnGameModeExit()
{
	Database_Disconnect();
	#if defined DB_OnGameModeExit
		return DB_OnGameModeExit();
	#else
		return 1;
	#endif
}
#if defined _ALS_OnGameModeExit
	#undef OnGameModeExit
#else
	#define _ALS_OnGameModeExit
#endif
#define OnGameModeExit DB_OnGameModeExit
#if defined DB_OnGameModeExit
	forward DB_OnGameModeExit();
#endif

public OnQueryError(errorid, const error[], const callback[], const query[], MySQL:handle)
{
	printf("[database] error %d in '%s': %s", errorid, callback, error);
	return 1;
}
