#if defined _MODULE_DATABASE_FUNCTIONS
    #endinput
#endif
#define _MODULE_DATABASE_FUNCTIONS

new MySQL: db_samp;

#define samp_host       "localhost"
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
