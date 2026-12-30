CMD:darskin(playerid, params[])
{
    new iTarget, iSkin;

    if(sscanf(params, "ui", iTarget, iSkin))
    {
        ShowNotification(playerid, "Boulevard.es", "Uso: /darskin [ID/nombre] [skin]", "error", 5000, "lc");
        return 1;
    }

    if(!IsPlayerConnected(iTarget))
    {
        ShowNotification(playerid, "Boulevard.es", "El usuario no esta conectado.", "error", 5000, "lc");
        return 1;
    }

    if(iSkin < 0 || iSkin > 300)
    {
        ShowNotification(playerid, "Boulevard.es", "El skin que has introducido no es valido.", "error", 5000, "lc");
        return 1;
    }

    new i, iSlot;
    cache_get_value_name_int(i, "slot", iSlot);

    SetPlayerSkin(iTarget, iSkin);

    new szCharacterTable[] = "character";
    new szSkinField[] = "skin";
    guardar_int_mysql(szCharacterTable, szSkinField, g_rgeCharacterData[iTarget][iSlot][CHARACTER_iId], iSkin);
    
    new szSkinFieldTarget[64];
    format(szSkinFieldTarget, sizeof szSkinFieldTarget, "Tu skin ha sido cambiada a: %d", iSkin);
    
    new szSkinFieldAdmin[64];
    format(szSkinFieldAdmin, sizeof szSkinFieldAdmin, "Has cambiado la skin de %d a: %d", iTarget, iSkin);

    ShowNotification(playerid, "Boulevard.es", szSkinFieldAdmin, "success", 5000, "lc");
    ShowNotification(iTarget, "Boulevard.es", szSkinFieldTarget, "success", 5000, "tc");
    return 1;
}

CMD:dardinero(playerid, params[])
{
    new iTarget, iMoney;

    if(sscanf(params, "ui", iTarget, iMoney))
    {
        ShowNotification(playerid, "Boulevard.es", "Uso: /dardinero [ID/nombre] [dinero]", "error", 5000, "lc");
        return 1;
    }

    if(!IsPlayerConnected(iTarget))
    {
        ShowNotification(playerid, "Boulevard.es", "El usuario no esta conectado.", "error", 5000, "lc");
        return 1;
    }

    new i, iSlot;
    cache_get_value_name_int(i, "slot", iSlot);

    new szCharacterTable[] = "character";
    new szMoneyField[] = "money";
    guardar_int_mysql(szCharacterTable, szMoneyField, g_rgeCharacterData[iTarget][iSlot][CHARACTER_iId], iMoney);

    new strMoney[32];
    format(strMoney, sizeof strMoney, "Has cambiado el dinero de %d a: %d", iTarget, iMoney);
    ShowNotification(playerid, "Boulevard.es", strMoney, "info", 5000, "lc");

    new strMoneyTarget[32];
    format(strMoneyTarget, sizeof strMoneyTarget, "Tu dinero ha sido cambiado a: %d", iMoney);
    ShowNotification(iTarget, "Boulevard.es", strMoneyTarget, "success", 5000, "tc");
    return 1;
}

CMD:darobjeto(playerid, params[])
{
    new iTarget, iObject;
    if(sscanf(params, "ii", iTarget, iObject) != 2)
    {
        ShowNotification(playerid, "Boulevard.es", "Uso: /darobjeto [ID/nombre] [objeto]", "error", 5000, "lc");
        return 1;
    }
    if(!IsPlayerConnected(iTarget))
    {
        ShowNotification(playerid, "Boulevard.es", "El usuario no esta conectado.", "error", 5000, "lc");
        return 1;
    }
    PonerObjeto(iTarget, 1, iObject);

    new strObject[64];
    format(strObject, sizeof strObject, "Has dado el objeto %d a %d", iObject, iTarget);
    ShowNotification(playerid, "Boulevard.es", strObject, "info", 5000, "lc");


    new strObjectTarget[64];
    format(strObjectTarget, sizeof strObjectTarget, "Has recibido el objeto %d", iObject);
    ShowNotification(iTarget, "Boulevard.es", strObjectTarget, "success", 5000, "tc");
    return 1;
}