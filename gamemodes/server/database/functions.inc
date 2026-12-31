#if defined _MODULE_DATABASE_FUNCTIONS
    #endinput
#endif
#define _MODULE_DATABASE_FUNCTIONS

// el inventario usa db_samp: debe ser la misma conexion que abre Database_Connect
#define db_samp g_hMySQL

#define samp_host       "127.0.0.1"
#define samp_user       "root"
#define samp_password   ""
#define samp_database   "boulevard"

#define rebel_int			cache_get_value_int
#define rebel_float			cache_get_value_float
#define rebel_string		cache_get_value_name

guardar_int_mysql(tabla[], columna[], id, monto)
{
	new query[210];
	mysql_format(db_samp, query, sizeof query, "UPDATE %s SET %s = '%d' WHERE ID = '%d'", tabla, columna, monto, id);
	mysql_tquery(db_samp, query);
	return 1;
}

guardar_float_mysql(tabla[], columna[], id, Float: monto)
{
	new query[210];
	mysql_format(db_samp, query, sizeof query, "UPDATE %s SET %s = '%f' WHERE ID = '%d'", tabla, columna, monto, id);
	mysql_tquery(db_samp, query);
	return 1;
}

guardar_string_mysql(tabla[], columna[], id, monto[])
{
	new query[740];
	mysql_format(db_samp, query, sizeof query, "UPDATE %s SET %s = '%e' WHERE ID = '%d'", tabla, columna, monto, id);
	mysql_tquery(db_samp, query);
	return 1;
}

stock bool:Database_Connect()
{
    g_hMySQL = mysql_connect(samp_host, samp_user, samp_password, samp_database);

    if (g_hMySQL == MYSQL_INVALID_HANDLE)
    {
        print("[DATABASE] ERROR: mysql_connect_file returned an invalid handle.");
        return false;
    }

    new error = mysql_errno(g_hMySQL);
    if (error != 0)
    {
        printf("[DATABASE] ERROR: MySQL connection failed. Error code: %d", error);
        mysql_close(g_hMySQL);
        g_hMySQL = MYSQL_INVALID_HANDLE;
        return false;
    }

    mysql_set_charset(DB_CHARSET, g_hMySQL);

    error = mysql_errno(g_hMySQL);
    if (error != 0)
    {
        printf("[DATABASE] ERROR: Could not set charset '%s'. MySQL error: %d", DB_CHARSET, error);
        mysql_close(g_hMySQL);
        g_hMySQL = MYSQL_INVALID_HANDLE;
        return false;
    }

    printf("[DATABASE] Connected successfully. Charset: %s", DB_CHARSET);
    return true;
}

stock Database_AddColumn(const szColumn[], const szType[])
{
    new szQuery[160];
    format(szQuery, sizeof szQuery, "ALTER TABLE `characters` ADD COLUMN `%s` %s", szColumn, szType);
    mysql_query(g_hMySQL, szQuery, false);
    new error = mysql_errno(g_hMySQL);
    if (error != 0 && error != 1060) printf("[DATABASE] ERROR: columna %s, MySQL %d", szColumn, error); // 1060 = ya existe
}

// agrega las columnas que faltan sin tocar los datos existentes
stock Database_Migrate()
{
    new szName[24];
    for (new p = 1; p <= CHARACTER_MAX_POCKETS; p++)
    {
        format(szName, sizeof szName, "Pocket_%d", p);
        Database_AddColumn(szName, "INT NOT NULL DEFAULT 0");
        format(szName, sizeof szName, "Pocket_Amount_%d", p);
        Database_AddColumn(szName, "INT NOT NULL DEFAULT 0");
    }
    static const szColumns[][] = {"right_hand", "right_hand_amount", "left_hand", "left_hand_amount", "back", "back_amount", "job", "pay_minutes", "injury", "hunger", "thirst", "faction", "faction_rank", "job_xp", "jail_secs", "wanted"};
    for (new i; i < sizeof szColumns; i++) Database_AddColumn(szColumns[i], "INT NOT NULL DEFAULT 0");
}

stock bool:Database_CreateSchema()
{
    if (g_hMySQL == MYSQL_INVALID_HANDLE)
    {
        print("[DATABASE] ERROR: Cannot create schema; MySQL is not connected.");
        return false;
    }

    for (new i = 0; i < sizeof(g_rgszDbSchema); i++)
    {
        mysql_query(g_hMySQL, g_rgszDbSchema[i], false);

        new error = mysql_errno(g_hMySQL);
        if (error != 0)
        {
            printf("[DATABASE] ERROR: Schema query %d failed. MySQL error: %d", i, error);
            return false;
        }
    }

    Database_Migrate();
    print("[DATABASE] Schema initialized successfully.");
    return true;
}

stock Database_Disconnect()
{
    if (g_hMySQL == MYSQL_INVALID_HANDLE)
        return;

    mysql_close(g_hMySQL);
    g_hMySQL = MYSQL_INVALID_HANDLE;

    print("[DATABASE] Disconnected.");
}
