CMD:notify(playerid)
{
    ShowNotification(playerid, "Test", "Esto es una notificacion de prueba.", "info", 5000, "lc");
    return 1;
}

CMD:inv(playerid, params[])
{
    Inv_Toggle(playerid);
    return 1;
}