stock bool:Inv_HasChar(playerid)
{
	if (playerid < 0 || playerid >= MAX_PLAYERS) return false;
	return (IsPlayerConnected(playerid) && g_rgiCharacterActive[playerid] >= 0);
}

stock bool:Inv_HandsFree(playerid)
{
	return (CHAR_ACTIVE(playerid)[CHARACTER_iRightHand] == 0 || CHAR_ACTIVE(playerid)[CHARACTER_iLeftHand] == 0);
}

stock PonerObjeto(iPlayerID, iPlace, iItemID)
{
	if (!Inv_HasChar(iPlayerID)) return 0;
	new iModelID = g_rgeInventoryData[iItemID][g_iModelID];
	switch (iPlace)
	{
		case 1: //mano derecha
		{
			switch (iItemID)
			{
				case 1..40: SetPlayerAttachedObject(iPlayerID, 7, iModelID, 6); //weapons
				case 41: SetPlayerAttachedObject(iPlayerID, 7, iModelID, 6, 0.059000, 0.041000, 0.012999, 0.199999, -21.399997, 0.099999, 0.389000, 0.939000, 0.409999); //encendedor
				case 42: SetPlayerAttachedObject(iPlayerID, 7, iModelID, 6, 0.057000, 0.035999, 0.003999, -105.099983, -2.200000, -171.699981, 1.000000, 1.000000, 1.000000); //paquete de cigarros
				case 43..46: SetPlayerAttachedObject(iPlayerID, 7, iModelID, 6, 0.073000, 0.073000, 0.015999, -9.699999, 0.600041, -0.299999, 1.000000, 1.000000, 1.000000); //marihuana, crack, metanfetamina, cocaína
				case 47: SetPlayerAttachedObject(iPlayerID, 7, iModelID, 6, 0.098000, 0.034000, 0.037999, 111.599998, 19.299999, 8.299999, 1.000000, 1.000000, 1.000000); //canuto de marihuana
				case 48: SetPlayerAttachedObject(iPlayerID, 7, iModelID, 6, 0.045999, 0.111999, 0.032000, 0.000000, 0.000000, 0.000000, 1.000000, 1.000000, 1.000000); //blunt de marihuana
				case 49: SetPlayerAttachedObject(iPlayerID, 7, iModelID, 6, 0.121999, -0.004000, 0.004999, 9.599995, 0.000000, 0.000000, 1.000000, 1.000000, 1.000000); //cigarro
				case 50: SetPlayerAttachedObject(iPlayerID, 7, iModelID, 6, 0.093999, 0.012000, -0.010999, -81.199974, 10.000000, 179.099945, 0.990999, 0.829000, 0.903000); //teléfono s10
				case 51: SetPlayerAttachedObject(iPlayerID, 7, iModelID, 6, 0.388999, 0.034000, 0.101999, 0.000000, -100.599998, 0.399999, 1.000000, 1.000000, 1.000000); //boombox
				case 52: SetPlayerAttachedObject(iPlayerID, 7, iModelID, 6, 0.048000, -0.001999, 0.000000, 0.000000, 0.000000, 0.000000, 1.000000, 1.000000, 1.000000); //dinamita
				case 53: SetPlayerAttachedObject(iPlayerID, 7, iModelID, 6, 0.178000, 0.019999, 0.031998, 0.000000, -101.600021, 0.000000, 0.630999, 0.452998, 0.611998); //botiquin
				case 54: SetPlayerAttachedObject(iPlayerID, 7, iModelID, 6); //escopetita
				case 55: SetPlayerAttachedObject(iPlayerID, 7, iModelID, 6, 0.152999, 0.106998, 0.034999, -85.699996, 179.999969, 78.399993, 1.038999, 0.752000, 0.854999); //caja especial
				case 56..60: SetPlayerAttachedObject(iPlayerID, 7, iModelID, 6, 0.083999, 0.039000, -0.003999, 0.799998, -5.099998, -92.599990, 1.000000, 1.000000, 1.000000); //cargador pequeño
				case 61..64: SetPlayerAttachedObject(iPlayerID, 7, iModelID, 6, 0.064999, 0.035998, 0.018999, 1.599980, -105.499984, 1.800009, 0.649999, 0.910999, 0.476999); //cargador grande
				case 65: SetPlayerAttachedObject(iPlayerID, 7, iModelID, 6, 0.042000, 0.055999, -0.085000, 10.800001, 1.100013, 0.000000, 1.000000, 1.000000, 1.000000); //cerveza
				case 66: SetPlayerAttachedObject(iPlayerID, 7, iModelID, 6); //chaleco
				case 67: SetPlayerAttachedObject(iPlayerID, 7, iModelID, 6, 0.359000, 0.000000, 0.051000, 0.000000, -104.400009, -2.099995, 0.898000, 0.936000, 1.000000); //sixpack de cerveza
				case 68..85: SetPlayerAttachedObject(iPlayerID, 7, iModelID, 6, 0.073000, 0.073000, 0.015999, -9.699999, 0.600041, -0.299999, 1.000000, 1.000000, 1.000000); // drugs
				case 86: SetPlayerAttachedObject(iPlayerID, 7, iModelID, 6, 0.585001, 0.051998, 0.042997, 2.899997, 176.400024, 0.000000, 1.000000, 1.000000); // mochila
				case 87..91: SetPlayerAttachedObject(iPlayerID, 7, iModelID, 6, 0.069998, 0.057998, -0.008000, 0.000000, 0.000000, 0.000000, 1.116000, 1.000000, 1.254999); // Pescado
				case 92: SetPlayerAttachedObject(iPlayerID, 7, iModelID, 5, 0.049000, 0.042999, -0.027000, 17.399976, -34.500000, 175.000015, 1.000000, 1.000000, 1.000000); //Caña
			}
		}
		case 2: //mano izquierda
		{
			switch (iItemID)
			{
				case 1: SetPlayerAttachedObject(iPlayerID, 8, iModelID, 5, 0.024999, 0.000000, -0.005999, 0.000000, 0.000000, 0.000000, 1.000000, 1.000000, 1.000000); //nudillera
				case 2: SetPlayerAttachedObject(iPlayerID, 8, iModelID, 5, -0.040000, 0.067000, -0.003000, -29.899999, 152.000000, 176.000030, 1.000000, 1.000000, 1.000000); //palo de golf
				case 3: SetPlayerAttachedObject(iPlayerID, 8, iModelID, 5, -0.115999, 0.113999, 0.087999, 0.000000, 44.500000, 0.000000, 1.000000, 1.000000, 1.000000); //porra
				case 4: SetPlayerAttachedObject(iPlayerID, 8, iModelID, 5, -0.007000, 0.060999, -0.013000, 156.600051, 9.100000, -14.800011, 1.000000, 1.000000, 1.000000); //cuchillo
				case 5: SetPlayerAttachedObject(iPlayerID, 8, iModelID, 5, 0.135999, 0.030999, 0.053999, -17.900001, 153.800018, 0.000000, 1.000000, 1.000000, 1.000000); //bate
				case 6: SetPlayerAttachedObject(iPlayerID, 8, iModelID, 5, 0.041999, 0.051999, -0.080000, -27.899986, 155.800018, -167.499938, 1.000000, 1.000000, 1.000000); //pala
				case 7: SetPlayerAttachedObject(iPlayerID, 8, iModelID, 5, 0.156999, 0.092000, 0.071999, -25.099998, 172.899963, -19.899995, 1.000000, 1.000000, 1.000000); //palo de billar
				case 8: SetPlayerAttachedObject(iPlayerID, 8, iModelID, 5, 0.058000, 0.008000, -0.109000, -27.999998, 155.100036, 172.699966, 1.000000, 1.000000, 1.000000); //sable
				case 9: SetPlayerAttachedObject(iPlayerID, 8, iModelID, 5, 0.000000, 0.078999, -0.009000, 155.599990, 7.200000, 4.800000, 1.000000, 1.000000, 1.000000); //motosierra
				case 10: SetPlayerAttachedObject(iPlayerID, 8, iModelID, 5, 0.015000, 0.041000, -0.068000, -25.599971, 162.900054, -175.300018, 1.000000, 1.000000, 1.000000); //consolador 1
				case 11: SetPlayerAttachedObject(iPlayerID, 8, iModelID, 5, 0.023999, 0.052999, -0.041999, 157.899978, 2.499999, 0.000000, 1.000000, 1.000000, 1.000000); //consolador 2
				case 12: SetPlayerAttachedObject(iPlayerID, 8, iModelID, 5, -0.002000, 0.074000, 0.001000, 151.200042, 23.000000, -9.100001, 1.000000, 1.000000, 1.000000); //consolador 3
				case 13: SetPlayerAttachedObject(iPlayerID, 8, iModelID, 5, 0.017999, 0.003999, -0.047999, 168.200012, 18.300003, -27.900005, 1.000000, 1.000000, 1.000000); //consolador 4
				case 14: SetPlayerAttachedObject(iPlayerID, 8, iModelID, 5, 0.176000, 0.000000, -0.011000, -23.399999, 160.599990, -6.399995, 1.000000, 1.000000, 1.000000); //flores
				case 15: SetPlayerAttachedObject(iPlayerID, 8, iModelID, 5, 0.008999, -0.018999, -0.047999, -33.199996, 159.900085, 156.399902, 1.000000, 1.000000, 1.000000); //bastón
				case 16: SetPlayerAttachedObject(iPlayerID, 8, iModelID, 5, 0.019000, 0.047000, -0.021000, 164.499984, 0.000000, -17.599994, 1.000000, 1.000000, 1.000000); //granada
				case 17: SetPlayerAttachedObject(iPlayerID, 8, iModelID, 5, 0.034000, 0.063000, -0.037999, 164.500000, 14.599996, -4.700009, 1.000000, 1.000000, 1.000000); //granada de gas
				case 18: SetPlayerAttachedObject(iPlayerID, 8, iModelID, 5, 0.022999, 0.039000, -0.125999, 165.700012, 0.000000, 0.000000, 1.000000, 1.000000, 1.000000); //molotov
				case 19: SetPlayerAttachedObject(iPlayerID, 8, iModelID, 5, 0.033000, 0.057999, -0.017999, 146.299987, 14.999998, -4.700002, 1.000000, 1.000000, 1.000000); //9mm + silenciador
				case 20: SetPlayerAttachedObject(iPlayerID, 8, iModelID, 5, 0.050999, 0.038000, -0.021999, 144.500015, 9.100000, -11.600002, 1.000000, 1.000000, 1.000000); //9mm
				case 21: SetPlayerAttachedObject(iPlayerID, 8, iModelID, 5, 0.041000, 0.038000, -0.026999, 173.899963, 0.000000, 1.799999, 1.000000, 1.000000, 1.000000); //desert eagle
				case 22: SetPlayerAttachedObject(iPlayerID, 8, iModelID, 5, 0.000000, 0.089000, 0.000000, 153.500015, 10.000001, 4.800000, 1.000000, 1.000000, 1.000000); //escopeta
				case 23: SetPlayerAttachedObject(iPlayerID, 8, iModelID, 5, 0.040000, 0.026000, 0.011000, -156.300003, 0.000000, 2.600000, 1.000000, 1.000000, 1.000000); //recortada
				case 24: SetPlayerAttachedObject(iPlayerID, 8, iModelID, 5, 0.023000, 0.048999, -0.013000, 172.200012, 14.400005, 0.599999, 1.000000, 1.000000, 1.000000); //escopeta combate
				case 25: SetPlayerAttachedObject(iPlayerID, 8, iModelID, 5, 0.024999, 0.048000, -0.012000, 172.000076, -3.099988, -2.099991, 1.000000, 1.000000, 1.000000); //UZI
				case 26: SetPlayerAttachedObject(iPlayerID, 8, iModelID, 5, 0.005000, 0.065000, -0.016000, 162.399963, 9.599999, 8.400000, 1.000000, 1.000000, 1.000000); //MP5K
				case 27: SetPlayerAttachedObject(iPlayerID, 8, iModelID, 5, 0.057999, 0.076999, -0.023999, 162.799942, 14.399999, 0.000000, 1.000000, 1.000000, 1.000000); //AK47
				case 28: SetPlayerAttachedObject(iPlayerID, 8, iModelID, 5, 0.043999, 0.028999, -0.038000, 167.499969, 15.999998, 0.000000, 1.000000, 1.000000, 1.000000); //M4
				case 29: SetPlayerAttachedObject(iPlayerID, 8, iModelID, 5, 0.048000, 0.049999, 0.011000, -172.600006, -2.299995, 5.999999, 1.000000, 1.000000, 1.000000); //tec9
				case 30: SetPlayerAttachedObject(iPlayerID, 8, iModelID, 5, -0.043000, 0.065999, -0.044999, 167.499954, 17.399999, 0.000000, 1.000000, 1.000000, 1.000000); //rifle de caza
				case 31: SetPlayerAttachedObject(iPlayerID, 8, iModelID, 5, -0.018000, 0.085000, 0.033000, 167.399978, 12.200000, -0.299997, 1.000000, 1.000000, 1.000000); //rifle de francotirador
				case 32: SetPlayerAttachedObject(iPlayerID, 8, iModelID, 5, -0.019999, 0.053999, -0.042000, -33.100013, -174.800018, 171.199890, 0.757999, 0.782000, 0.979999); //cohete
				case 33: SetPlayerAttachedObject(iPlayerID, 8, iModelID, 5, 0.171999, 0.079999, -0.111999, -124.399993, 166.300018, -93.599990, 1.038999, 0.752000, 0.854999); //RPG
				case 34: SetPlayerAttachedObject(iPlayerID, 8, iModelID, 5, 0.044999, 0.083999, 0.034999, 47.699974, -79.599967, -89.300102, 0.654999, 0.782000, 0.758000); //lanzallamas
				case 35: SetPlayerAttachedObject(iPlayerID, 8, iModelID, 5, 0.023000, 0.048999, -0.013000, 172.200012, 14.400005, 0.599999, 1.000000, 1.000000, 1.000000); //minigun
				case 36: SetPlayerAttachedObject(iPlayerID, 8, iModelID, 5, 0.036999, 0.026999, -0.079999, 152.899993, 14.900004, -0.400000, 1.000000, 1.000000, 1.000000); //spray
				case 37: SetPlayerAttachedObject(iPlayerID, 8, iModelID, 5, 0.004000, 0.061999, -0.063999, 126.599990, 33.099998, 2.200000, 1.000000, 1.000000, 1.000000); //extintor
				case 38: SetPlayerAttachedObject(iPlayerID, 8, iModelID, 5, 0.018000, 0.062999, 0.074999, -109.400039, 0.000000, 0.000000, 1.000000, 1.000000, 1.000000); //cámara fotográfica
				case 39: SetPlayerAttachedObject(iPlayerID, 8, iModelID, 5, 0.018000, 0.062999, 0.074999, -109.400039, 0.000000, 0.000000, 1.000000, 1.000000, 1.000000); //paracaidas
				case 40: SetPlayerAttachedObject(iPlayerID, 8, iModelID, 5, 0.050999, 0.038000, -0.021999, 144.500015, 9.100000, -11.600002, 1.000000, 1.000000, 1.000000); //táser
				case 41: SetPlayerAttachedObject(iPlayerID, 8, iModelID, 5, 0.084000, 0.026000, -0.014000, 156.000076, -21.299989, -1.399998, 0.389000, 0.939000, 0.409999); //encendedor
				case 42: SetPlayerAttachedObject(iPlayerID, 8, iModelID, 5, 0.086000, 0.043999, -0.010000, -89.599967, -2.199996, 1.099998, 1.000000, 1.000000, 1.000000); //paquete de cigarros
				case 43..46: SetPlayerAttachedObject(iPlayerID, 8, iModelID, 5, 0.094000, 0.065000, -0.026000, 0.000000, -177.499969, 0.000000, 1.000000, 1.000000, 1.000000); //marihuana,crack, metanfetamina, cocaína
				case 47: SetPlayerAttachedObject(iPlayerID, 8, iModelID, 5, 0.116999, 0.034000, -0.037000, 111.599998, 19.299999, 8.299999, 1.000000, 1.000000, 1.000000); //canuto de marihuana
				case 48: SetPlayerAttachedObject(iPlayerID, 8, iModelID, 5, 0.036000, 0.074000, 0.000000, 0.000000, 0.000000, 0.000000, 1.000000, 1.000000, 1.000000); //blunt de marihuana
				case 49: SetPlayerAttachedObject(iPlayerID, 8, iModelID, 5, 0.130000, 0.013999, 0.007999, 9.599995, 6.699999, 29.500005, 1.000000, 1.000000, 1.000000); //cigarro
				case 50: SetPlayerAttachedObject(iPlayerID, 8, iModelID, 5, 0.056000, 0.000000, 0.007000, -97.100006, 0.000000, 0.000000, 0.990999, 0.829000, 0.903000); //teléfono s10
				case 51: SetPlayerAttachedObject(iPlayerID, 8, iModelID, 5, 0.423000, 0.000000, 0.019999, 6.100001, -101.499984, 36.800006, 1.000000, 1.000000, 1.000000); //boombox
				case 52: SetPlayerAttachedObject(iPlayerID, 8, iModelID, 5, 0.050999, 0.072000, 0.000000, -34.699996, -21.000000, 1.699999, 1.000000, 1.000000, 1.000000); //dinamita
				case 53: SetPlayerAttachedObject(iPlayerID, 8, iModelID, 5, 0.193000, 0.029000, -0.001001, 0.000000, -101.600021, 12.900000, 0.630999, 0.452998, 0.611998); //botiquin
				case 54: SetPlayerAttachedObject(iPlayerID, 8, iModelID, 5, 0.000000, 0.089000, 0.000000, 153.500015, 10.000001, 4.800000, 1.000000, 1.000000, 1.000000); //escopetita
				case 55: SetPlayerAttachedObject(iPlayerID, 8, iModelID, 5, 0.171999, 0.079999, -0.111999, -124.399993, 166.300018, -93.599990, 1.038999, 0.752000, 0.854999); //caja especial
				case 56..60: SetPlayerAttachedObject(iPlayerID, 8, iModelID, 5, 0.088999, 0.023000, 0.006000, -9.600001, 178.099945, 92.899978, 1.000000, 1.000000, 1.000000); //cargador pequeño
				case 61..64: SetPlayerAttachedObject(iPlayerID, 8, iModelID, 5, 0.092000, 0.038000, -0.026000, -37.200008, 82.199996, 3.499996, 0.649999, 0.910999, 0.476999); //cargador grande
				case 65: SetPlayerAttachedObject(iPlayerID, 8, iModelID, 5, 0.092000, 0.114000, 0.069000, -37.200008, -173.000015, 3.499995, 1.000000, 1.000000, 1.000000); //cerveza
				case 66: SetPlayerAttachedObject(iPlayerID, 8, iModelID, 5, 0.023000, 0.048999, -0.013000, 172.200012, 14.400005, 0.599999, 1.000000, 1.000000, 1.000000); //chaleco
				case 67: SetPlayerAttachedObject(iPlayerID, 8, iModelID, 5, 0.366999, 0.000000, 0.000000, -171.600021, -88.899925, -166.500076, 0.898000, 0.936000, 1.000000); //sixpack de cerveza
				case 68..85: SetPlayerAttachedObject(iPlayerID, 8, iModelID, 5, 0.094000, 0.065000, -0.026000, 0.000000, -177.499969, 0.000000, 1.000000, 1.000000, 1.000000); //marihuana,crack, metanfetamina, cocaína
				case 86: SetPlayerAttachedObject(iPlayerID, 8, iModelID, 5, 0.562000, 0.197997, 0.003997, 2.899996, 176.400024, -19.299999, 1.000000, 1.000000); //mochila
				case 87..91: SetPlayerAttachedObject(iPlayerID, 8, iModelID, 5, 0.024999, 0.000000, -0.005999, 0.000000, 0.000000, 0.000000, 1.000000, 1.000000, 1.000000); //nudillera
				case 92: SetPlayerAttachedObject(iPlayerID, 8, iModelID, 5, 0.023999, 0.052999, -0.041999, 157.899978, 2.499999, 0.000000, 1.000000, 1.000000, 1.000000);
			}
		}
		case 3: //espalda
		{
			if (iItemID == 86) SetPlayerAttachedObject(iPlayerID, INV_ATTACH_BACK, iModelID, 1, -0.129999, -0.067001, -0.011002, 0.000000, -2.699996, 0.000000);
			else SetPlayerAttachedObject(iPlayerID, INV_ATTACH_BACK, iModelID, 1, 0.000000, -0.170000, 0.000000, 0.000000, 45.000000, 0.000000);
		}
	}
	return 1;
}

forward tirar_objeto(iItemID, iAmount, Float: fPosX, Float: fPosY, Float: fPosZ, iVirtualWorld, iInterior, iUseOriginalZ);
public tirar_objeto(iItemID, iAmount, Float: fPosX, Float: fPosY, Float: fPosZ, iVirtualWorld, iInterior, iUseOriginalZ)
{
	if (iItemID != 0)
	{
		new Float: fRotX, Float: fRotY, Float: fRotZ;
		for (new iDropIndex = 0; iDropIndex < sizeof(g_rgeGroundItemData); iDropIndex++)
		{
			if (g_rgeGroundItemData[iDropIndex][g_iDropItemID] == 0)
			{
				g_rgeGroundItemData[iDropIndex][g_iDropItemID] = iItemID;
				g_rgeGroundItemData[iDropIndex][g_iDropAmount] = iAmount;
				g_rgeGroundItemData[iDropIndex][g_fDropPosX] = fPosX;
				g_rgeGroundItemData[iDropIndex][g_fDropPosY] = fPosY;
				g_rgeGroundItemData[iDropIndex][g_fDropPosZ] = fPosZ;
				g_rgeGroundItemData[iDropIndex][g_iDropVirtualWorld] = iVirtualWorld;
				g_rgeGroundItemData[iDropIndex][g_iDropInterior] = iInterior;
				switch (iItemID)
				{
					case 1..5: { fRotX = 85; fRotY = 1; fRotZ = 8; fPosZ += 0; }
					case 6: { fRotX = 8.5; fRotY = 90; fRotZ = -82; fPosZ += 0.1; }
					case 7,8: { fRotX = 85; fRotY = 1; fRotZ = 8; fPosZ += 0; }
					case 9: { fRotX = 95; fRotY = -69; fRotZ = 8; fPosZ += 0.08; }
					case 10..13: { fRotX = 90; fRotY = 1; fRotZ =  8; fPosZ+= 0; }
					case 14: { fRotX = 70; fRotY = 1; fRotZ =  8; fPosZ+= 0; }
					case 15: { fRotX = 87; fRotY = 1; fRotZ =  8; fPosZ+= 0; }
					case 16: { fRotX = 0; fRotY = -17; fRotZ = 0; fPosZ += 0.05; }
					case 17: { fRotX = 0; fRotY = 0.3; fRotZ = -7; fPosZ += 0.06; }
					case 18: { fRotX = -5.5; fRotY = -1.8; fRotZ = -7; fPosZ += 0.2; }
					case 19: { fRotX = -85; fRotY = 3; fRotZ = 3; fPosZ += 0.04; }
					case 20: { fRotX = -85; fRotY = 3; fRotZ = 3; fPosZ += 0.05; }
					case 21: { fRotX = -85; fRotY = 3; fRotZ = 3; fPosZ += 0.04; }
					case 22: { fRotX = -82; fRotY = 58; fRotZ = 64; fPosZ += 0.06; }
					case 23: { fRotX = -90; fRotY = 58; fRotZ =  64; fPosZ += 0.05; }
					case 24: { fRotX = -82; fRotY = 58; fRotZ =  64; fPosZ += 0.05; }
					case 25,26: { fRotX = -90; fRotY = 0; fRotZ = 0; fPosZ += 0.04; }
					case 27,28: { fRotX = -92.6; fRotY = 0.8; fRotZ = -3.1; fPosZ += 0.06; }
					case 29: { fRotX = -90; fRotY = 0; fRotZ = 0; fPosZ += 0.05; }
					case 30: { fRotX = -112; fRotY = -150; fRotZ = -159; fPosZ += 0.04; }
					case 31: { fRotX = -105; fRotY = -150; fRotZ = -159; fPosZ += 0.04; }
					case 32,33,34: { fRotX = -90; fRotY = 0; fRotZ = 0; fPosZ += 0.07; }
					case 35: {  fRotX = -4.4; fRotY = 27.5; fRotZ = 0; fPosZ += 0.315; }
					case 36: {  fRotX = 0.5; fRotY = -5.5; fRotZ = -4.7; fPosZ += 0.15; }
					case 37: { fRotX = -3.2; fRotY = 40.3; fRotZ = 0; fPosZ += 0.59; }
					case 38: { fRotX = 0; fRotY = -1.8; fRotZ = -30; fPosZ += 0.02; }
					case 39: { fRotX = 0; fRotY = 0; fRotZ = 9.7; fPosZ += 0.19; }
					case 40: { fRotX = -85; fRotY = 3; fRotZ = 3; fPosZ += 0.05; }
					case 41: { fRotX = 0; fRotY = 0; fRotZ = 0; fPosZ += 0.1; }
					case 42: { fRotX = 0; fRotY = 0; fRotZ = 0; fPosZ += 0.02; }
					case 43..46: { fRotX = 0; fRotY = 0; fRotZ = 0; fPosZ += 0.12; }
					case 47: { fRotX = 0; fRotY = -90; fRotZ = 0; fPosZ += 0.02; }
					case 48: { fRotX = 0; fRotY = 0; fRotZ = 90; fPosZ += 0.05; }
					case 49: { fRotX = 0; fRotY = 0; fRotZ = 0; fPosZ += 0.02; }
					case 50: { fRotX = 0; fRotY = 0; fRotZ = 0; fPosZ += 0.02; }
					case 51: { fRotX = 0; fRotY = 0; fRotZ = 0; fPosZ += 0; }
					case 52: { fRotX = 0; fRotY = 0; fRotZ = 0; fPosZ += 0.2; }
					case 53: { fRotX = 0; fRotY = 0; fRotZ = 0; fPosZ += 0.06; }
					case 54: { fRotX = -82; fRotY = 58; fRotZ = 64; fPosZ += 0.06; }
					case 55: { fRotX = 0; fRotY = 0; fRotZ = 0; fPosZ += 0.08; }
					case 56..60: { fRotX = 0; fRotY = 90; fRotZ = 0; fPosZ += 0.02; }
					case 61..64: { fRotX = 0; fRotY = 0; fRotZ = 0; fPosZ += 0.06; }
					case 65: { fRotX = 0; fRotY = 0; fRotZ = 0; fPosZ += 0.15; }
					case 66: { fRotX = 0; fRotY = 0; fRotZ = 0; fPosZ += 0.15; }
					case 67: { fRotX = 0; fRotY = 0; fRotZ = 0; fPosZ += 0; }
					case 86: { fRotX = -89; fRotY = 0; fRotZ = 357; fPosZ += 0; }
					default: { fRotX = 0; fRotY = 0; fRotZ = 0; fPosZ += 0.02; }
				}
				if (IsValidDynamic3DTextLabel(g_rgeGroundItemData[iDropIndex][g_tdDropLabel]))
				{
					DestroyDynamic3DTextLabel(g_rgeGroundItemData[iDropIndex][g_tdDropLabel]);
					g_rgeGroundItemData[iDropIndex][g_tdDropLabel] = Text3D:INVALID_3DTEXT_ID;
				}
				new szLabelText[170];
				format(szLabelText, sizeof szLabelText, "{FFFFFF}%s\n{EBEBEB}Presiona {DAA838}[ALT] {EBEBEB}para recoger", g_rgeInventoryData[iItemID][g_szItemName]);
				if (iUseOriginalZ != 0)
				{
					g_rgeGroundItemData[iDropIndex][g_tdDropLabel] = CreateDynamic3DTextLabel(szLabelText, 0xEBEBEBFF, fPosX, fPosY, fPosZ, 3.0, .worldid = iVirtualWorld, .interiorid = iInterior);
					g_rgeGroundObjects[iDropIndex] = CreateDynamicObject(g_rgeInventoryData[iItemID][g_iModelID], fPosX, fPosY, fPosZ, fRotX, fRotY, fRotZ, iVirtualWorld, iInterior);
				}
				else
				{
					g_rgeGroundItemData[iDropIndex][g_tdDropLabel] = CreateDynamic3DTextLabel(szLabelText, 0xEBEBEBFF, fPosX, fPosY, fPosZ-1, 3.0, .worldid = iVirtualWorld, .interiorid = iInterior);
					g_rgeGroundObjects[iDropIndex] = CreateDynamicObject(g_rgeInventoryData[iItemID][g_iModelID], fPosX, fPosY, fPosZ-1, fRotX, fRotY, fRotZ, iVirtualWorld, iInterior);
				}
				g_rgeGroundTimers[iDropIndex] = SetTimerEx("SueloTime", 3600000*2, false, "i", iDropIndex);
				return 1;
			}
		}
	}
	return 0;
}

forward SueloTime(iDropIndex);
public SueloTime(iDropIndex)
{
	if (IsValidDynamicObject(g_rgeGroundObjects[iDropIndex])) DestroyDynamicObject(g_rgeGroundObjects[iDropIndex]);
	g_rgeGroundObjects[iDropIndex] = 0;
	if (IsValidDynamic3DTextLabel(g_rgeGroundItemData[iDropIndex][g_tdDropLabel]))
	{
		DestroyDynamic3DTextLabel(g_rgeGroundItemData[iDropIndex][g_tdDropLabel]);
		g_rgeGroundItemData[iDropIndex][g_tdDropLabel] = Text3D:INVALID_3DTEXT_ID;
	}
	g_rgeGroundItemData[iDropIndex][g_tdDropLabel] = Text3D:INVALID_3DTEXT_ID;
	g_rgeGroundItemData[iDropIndex][g_fDropPosX] = 0.0;
	g_rgeGroundItemData[iDropIndex][g_fDropPosY] = 0.0;
	g_rgeGroundItemData[iDropIndex][g_fDropPosZ] = 0.0;
	g_rgeGroundItemData[iDropIndex][g_iDropItemID] = 0;
	g_rgeGroundItemData[iDropIndex][g_iDropAmount] = 0;
	KillTimer(g_rgeGroundTimers[iDropIndex]);
	return 1;
}

stock IsObjectWearable(objectid)
{
    switch (objectid)
    {
        case 2..15: return 1;
        case 19..40: return 1;
        case 54: return 1;
        case 86: return 1;
    }
    return 0;
}

stock GetNameObjeto(modelo)
{
	static ex_name[64];
	format(ex_name, sizeof ex_name, "%s", g_rgeInventoryData[modelo][g_szItemName]);
	return ex_name;
}

stock Inv_GetSlot(playerid, slot, &item, &amount)
{
	item = 0;
	amount = 0;
	if (!Inv_HasChar(playerid)) return 0;
	if (slot >= 0 && slot < INV_POCKETS)
	{
		item = CHAR_ACTIVE(playerid)[CHARACTER_iPockets][slot];
		amount = CHAR_ACTIVE(playerid)[CHARACTER_iPocketsAmount][slot];
	}
	else if (slot == INV_SLOT_RHAND)
	{
		item = CHAR_ACTIVE(playerid)[CHARACTER_iRightHand];
		amount = CHAR_ACTIVE(playerid)[CHARACTER_iRightHandAmount];
	}
	else if (slot == INV_SLOT_LHAND)
	{
		item = CHAR_ACTIVE(playerid)[CHARACTER_iLeftHand];
		amount = CHAR_ACTIVE(playerid)[CHARACTER_iLeftHandAmount];
	}
	else if (slot == INV_SLOT_BACK)
	{
		item = CHAR_ACTIVE(playerid)[CHARACTER_iBack];
		amount = CHAR_ACTIVE(playerid)[CHARACTER_iBackAmount];
		if (item != 0 && amount <= 0) amount = 1;
	}
	else return 0;

	if (item < 0 || item >= sizeof(g_rgeInventoryData)) { item = 0; amount = 0; }
	return 1;
}

stock Inv_SetSlot(playerid, slot, item, amount)
{
	if (!Inv_HasChar(playerid)) return 0;
	if (amount <= 0) { item = 0; amount = 0; }
	if (slot >= 0 && slot < INV_POCKETS)
	{
		CHAR_ACTIVE(playerid)[CHARACTER_iPockets][slot] = item;
		CHAR_ACTIVE(playerid)[CHARACTER_iPocketsAmount][slot] = amount;
	}
	else if (slot == INV_SLOT_RHAND)
	{
		CHAR_ACTIVE(playerid)[CHARACTER_iRightHand] = item;
		CHAR_ACTIVE(playerid)[CHARACTER_iRightHandAmount] = amount;
	}
	else if (slot == INV_SLOT_LHAND)
	{
		CHAR_ACTIVE(playerid)[CHARACTER_iLeftHand] = item;
		CHAR_ACTIVE(playerid)[CHARACTER_iLeftHandAmount] = amount;
	}
	else if (slot == INV_SLOT_BACK)
	{
		CHAR_ACTIVE(playerid)[CHARACTER_iBack] = item;
		CHAR_ACTIVE(playerid)[CHARACTER_iBackAmount] = amount;
	}
	else return 0;
	return 1;
}

stock Inv_Save(playerid, slot)
{
	new query[256], item, amount;
	if (!Inv_GetSlot(playerid, slot, item, amount)) return 0;

	if (slot < INV_POCKETS)
	{
		mysql_format(db_samp, query, sizeof query, "UPDATE characters SET Pocket_%d = '%d', Pocket_Amount_%d = '%d' WHERE ID = '%d'", slot + 1, item, slot + 1, amount, CHAR_ACTIVE(playerid)[CHARACTER_iId]);
	}
	else if (slot == INV_SLOT_RHAND)
	{
		mysql_format(db_samp, query, sizeof query, "UPDATE characters SET right_hand = '%d', right_hand_amount = '%d' WHERE ID = '%d'", item, amount, CHAR_ACTIVE(playerid)[CHARACTER_iId]);
	}
	else if (slot == INV_SLOT_LHAND)
	{
		mysql_format(db_samp, query, sizeof query, "UPDATE characters SET left_hand = '%d', left_hand_amount = '%d' WHERE ID = '%d'", item, amount, CHAR_ACTIVE(playerid)[CHARACTER_iId]);
	}
	else if (slot == INV_SLOT_BACK)
	{
		mysql_format(db_samp, query, sizeof query, "UPDATE characters SET back = '%d', back_amount = '%d' WHERE ID = '%d'", item, amount, CHAR_ACTIVE(playerid)[CHARACTER_iId]);
	}
	else return 0;

	mysql_tquery(db_samp, query);
	return 1;
}

// objeto en mano: arma/quita el attached object y el arma real
stock Inv_ApplyHand(playerid, slot)
{
	new item, amount;
	if (slot == INV_SLOT_RHAND)
	{
		Inv_GetSlot(playerid, slot, item, amount);
		RemovePlayerAttachedObject(playerid, 7);
		ResetPlayerWeapons(playerid);
		if (item != 0)
		{
			new weaponid = g_rgeInventoryData[item][g_iWeaponID];
			if (weaponid > 0 && amount > 0) GivePlayerWeapon(playerid, WEAPON:weaponid, amount);
			PonerObjeto(playerid, 1, item);
		}
	}
	else if (slot == INV_SLOT_LHAND)
	{
		Inv_GetSlot(playerid, slot, item, amount);
		RemovePlayerAttachedObject(playerid, 8);
		if (item != 0) PonerObjeto(playerid, 2, item);
	}
	else if (slot == INV_SLOT_BACK)
	{
		Inv_GetSlot(playerid, slot, item, amount);
		RemovePlayerAttachedObject(playerid, INV_ATTACH_BACK);
		if (item != 0) PonerObjeto(playerid, 3, item);
	}
	return 1;
}

// despues de cambiar un slot: efectos de mano + base de datos
stock Inv_AfterChange(playerid, slot)
{
	if (slot >= INV_POCKETS) Inv_ApplyHand(playerid, slot);
	Inv_Save(playerid, slot);
	return 1;
}

// true = se puede partir en cantidades (armas, cargadores y objetos con "usos" no)
stock bool:Inv_CanSplit(item)
{
	if (item <= 0 || item >= sizeof(g_rgeInventoryData)) return false;
	if (g_rgeInventoryData[item][g_iWeaponID] > 0) return false;
	if (item >= 19 && item <= 31) return false;
	if (item == 40 || item == 41 || item == 55) return false;
	if (item >= 47 && item <= 49) return false;
	if (item >= 56 && item <= 64) return false;
	return true;
}

// true = el jugador esta cargando un arma en la mano derecha (para el chequeo anti balas)
stock bool:Inv_RightHandIsWeapon(playerid)
{
	if (!Inv_HasChar(playerid)) return false;
	new item = CHAR_ACTIVE(playerid)[CHARACTER_iRightHand];
	return (item > 0 && item < sizeof(g_rgeInventoryData) && g_rgeInventoryData[item][g_iWeaponID] > 0);
}

stock bool:Inv_CanUse(playerid)
{
	if (!Inv_HasChar(playerid)) return false;
	if (GetPVarInt(playerid, "EstaCrack") == 1 || Dealer_IsBusy(playerid)) return false;
	new PLAYER_STATE:state_ = GetPlayerState(playerid);
	return (state_ == PLAYER_STATE_ONFOOT || state_ == PLAYER_STATE_DRIVER || state_ == PLAYER_STATE_PASSENGER);
}

// ---------------------------------------------------------------------
//  ENVIO DE DATOS A LA UI
// ---------------------------------------------------------------------
// Fila por slot: [id, cantidad, "nombre", modelo, storageType, max, vestible, divisible, esArma]   (vacio = [])
// "modelo" sale de g_iModelID: con ese numero la UI arma la imagen en gtastuff.namecdsl.xyz/thumbnails/<modelo>.png
stock Inv_BuildState(playerid, out[], size)
{
	if (!Inv_HasChar(playerid)) { out[0] = 0; return 0; }
	new name[64], row[192], item, amount;
	format(name, sizeof name, "%s", GetNameFormat(playerid));
	format(out, size, "{\"nm\":\"%s\",\"mo\":%d,\"s\":[", name, INV_GET_MONEY(playerid));

	for (new slot = 0; slot < INV_SLOTS; slot++)
	{
		if (slot > 0) strcat(out, ",", size);
		Inv_GetSlot(playerid, slot, item, amount);
		if (item <= 0 || amount <= 0)
		{
			strcat(out, "[]", size);
			continue;
		}
		format(row, sizeof row, "[%d,%d,\"%s\",%d,%d,%d,%d,%d,%d]",
			item, amount,
			g_rgeInventoryData[item][g_szItemName],
			g_rgeInventoryData[item][g_iModelID],
			g_rgeInventoryData[item][g_iStorageType],
			g_rgeInventoryData[item][g_iMaxAmount],
			IsObjectWearable(item) ? 1 : 0,
			Inv_CanSplit(item) ? 1 : 0,
			(g_rgeInventoryData[item][g_iWeaponID] > 0) ? 1 : 0);
		strcat(out, row, size);
	}
	strcat(out, "]}", size);
	return 1;
}

stock Inv_Refresh(playerid)
{
	if (!IsPlayerConnected(playerid) || !g_InvOpen[playerid]) return 0;
	static json[2048];
	Inv_BuildState(playerid, json, sizeof json);
	CEF_EmitEvent(playerid, INV_BROWSER_ID, "inv:state", CEF_STR(json));
	return 1;
}

// aviso en la UI (si esta cerrada, va al chat). type: 1 = ok, 2 = error
stock Inv_Toast(playerid, const text[], type = 2)
{
	if (g_InvOpen[playerid]) CEF_EmitEvent(playerid, INV_BROWSER_ID, "inv:toast", CEF_STR(text), CEF_INT(type));
	else SendClientMessage(playerid, -1, text);
	return 0;
}

// ---------------------------------------------------------------------
//  ABRIR / CERRAR
// ---------------------------------------------------------------------
stock Inv_Open(playerid)
{
	if (!CEF_PlayerHasPlugin(playerid)) return SendClientMessage(playerid, -1, "Necesitas el cliente CEF para abrir el inventario.");
	if (GetPVarInt(playerid, "EstaCrack") == 1) return SendClientMessage(playerid, -1, "No puedes usar el inventario mientras estas herido.");
	if (!Inv_CanUse(playerid)) return 0;
	if (!g_InvCreated[playerid]) return SendClientMessage(playerid, -1, "El inventario todavia se esta cargando.");

	static json[2048];
	Inv_BuildState(playerid, json, sizeof json);
	g_InvOpen[playerid] = true;
	CEF_SetBrowserVisible(playerid, INV_BROWSER_ID, true);
	CEF_FocusBrowser(playerid, INV_BROWSER_ID, true);
	CEF_EmitEvent(playerid, INV_BROWSER_ID, "inv:open", CEF_STR(json));
	return 1;
}

stock Inv_Close(playerid)
{
	g_InvOpen[playerid] = false;
	if (!g_InvCreated[playerid]) return 0;
	CEF_FocusBrowser(playerid, INV_BROWSER_ID, false);
	CEF_SetBrowserVisible(playerid, INV_BROWSER_ID, false);
	return 1;
}

// el guard de 400 ms evita que la tecla I (servidor) y la tecla I (UI) abran y cierren a la vez
stock Inv_Toggle(playerid)
{
	new now = GetTickCount();
	if (now - g_InvLastToggle[playerid] < 400) return 0;
	g_InvLastToggle[playerid] = now;
	if (g_InvOpen[playerid]) return Inv_Close(playerid);
	return Inv_Open(playerid);
}

// ---------------------------------------------------------------------
//  ACCIONES (todas validadas en el servidor)
// ---------------------------------------------------------------------
stock bool:Inv_IsConsumable(item)
{
	return item == 49 || item == 53 || item == 65 || item == 66 || (93 <= item <= 97);
}

stock Inv_Consume(playerid, slot)
{
	new item, amount, used = 1;
	Inv_GetSlot(playerid, slot, item, amount);
	new Float:health, Float:armour;
	GetPlayerHealth(playerid, health);
	GetPlayerArmour(playerid, armour);
	switch (item)
	{
		case 49: SetPlayerSpecialAction(playerid, SPECIAL_ACTION_SMOKE_CIGGY);
		case 53:
		{
			if (health >= 100.0 && !(g_iInjury[playerid] & INJ_BLEED)) return Inv_Toast(playerid, "Ya tienes la vida completa.");
			SetPlayerHealth(playerid, health + 50.0 > 100.0 ? 100.0 : health + 50.0);
			g_iInjury[playerid] &= ~INJ_BLEED;
		}
		case 65: g_iThirst[playerid] = g_iThirst[playerid] > 15 ? g_iThirst[playerid] - 15 : 0;
		case 93:
		{
			if (!(g_iInjury[playerid] & INJ_BLEED)) return Inv_Toast(playerid, "No estas sangrando.");
			g_iInjury[playerid] &= ~INJ_BLEED;
		}
		case 94:
		{
			if (!(g_iInjury[playerid] & INJ_LEG)) return Inv_Toast(playerid, "No tienes nada roto.");
			g_iInjury[playerid] &= ~INJ_LEG;
		}
		case 95: g_iPainkiller[playerid] = 120;
		case 96: g_iThirst[playerid] = g_iThirst[playerid] > 40 ? g_iThirst[playerid] - 40 : 0;
		case 97: g_iHunger[playerid] = g_iHunger[playerid] > 40 ? g_iHunger[playerid] - 40 : 0;
		case 66:
		{
			if (armour >= float(amount)) return Inv_Toast(playerid, "Ya llevas un chaleco igual o mejor.");
			SetPlayerArmour(playerid, float(amount > 100 ? 100 : amount));
			used = amount;
		}
	}
	SendClientMessageEx(playerid, 0x828BFDFF, "Usas: %s.", g_rgeInventoryData[item][g_szItemName]);
	Inv_SetSlot(playerid, slot, item, amount - used);
	Inv_AfterChange(playerid, slot);
	return 1;
}

stock Inv_FreeHand(playerid)
{
	if (!CHAR_ACTIVE(playerid)[CHARACTER_iRightHand]) return INV_SLOT_RHAND;
	if (!CHAR_ACTIVE(playerid)[CHARACTER_iLeftHand]) return INV_SLOT_LHAND;
	return -1;
}

stock Inv_FreePocket(playerid)
{
	for (new i; i < INV_POCKETS; i++) if (!CHAR_ACTIVE(playerid)[CHARACTER_iPockets][i]) return i;
	return -1;
}

// boton USAR: consume, saca a la mano o guarda
stock Inv_Use(playerid, slot)
{
	new item, amount;
	if (!Inv_GetSlot(playerid, slot, item, amount) || !item) return 0;
	if (slot != INV_SLOT_BACK && Inv_IsConsumable(item)) return Inv_Consume(playerid, slot);
	if (slot < INV_POCKETS || slot == INV_SLOT_BACK)
	{
		new hand = Inv_FreeHand(playerid);
		if (hand == -1) return Inv_Toast(playerid, "Tienes las manos ocupadas.");
		return Inv_Move(playerid, slot, hand, amount);
	}
	new pocket = Inv_FreePocket(playerid);
	if (pocket == -1 || g_rgeInventoryData[item][g_iStorageType] != 1) return Inv_Toast(playerid, "No cabe en los bolsillos.");
	return Inv_Move(playerid, slot, pocket, amount);
}

// arrastrar de un slot a otro (mover, apilar, partir cantidad o intercambiar)
stock Inv_Move(playerid, from, to, amount)
{
	if (from == to) return 0;
	if (from < 0 || from >= INV_SLOTS || to < 0 || to >= INV_SLOTS) return 0;

	new itemA, amtA, itemB, amtB;
	Inv_GetSlot(playerid, from, itemA, amtA);
	if (itemA == 0) return 0;
	Inv_GetSlot(playerid, to, itemB, amtB);

	if (amount <= 0 || amount > amtA || !Inv_CanSplit(itemA) || to == INV_SLOT_BACK) amount = amtA;

	if (to == INV_SLOT_BACK && !IsObjectWearable(itemA)) return Inv_Toast(playerid, "Ese objeto no se puede llevar en la espalda.");
	if (to < INV_POCKETS && g_rgeInventoryData[itemA][g_iStorageType] != 1)
		return Inv_Toast(playerid, "Este objeto es demasiado grande para los bolsillos.");

	if (itemB == 0)
	{
		Inv_SetSlot(playerid, to, itemA, amount);
		Inv_SetSlot(playerid, from, itemA, amtA - amount);
	}
	else if (itemB == itemA && Inv_CanSplit(itemA) && to != INV_SLOT_BACK)
	{
		new room = g_rgeInventoryData[itemA][g_iMaxAmount] - amtB;
		if (room <= 0) return Inv_Toast(playerid, "Ese slot ya esta lleno.");
		if (amount > room) amount = room;
		Inv_SetSlot(playerid, to, itemA, amtB + amount);
		Inv_SetSlot(playerid, from, itemA, amtA - amount);
	}
	else
	{
		if (amount != amtA) return Inv_Toast(playerid, "Para intercambiar tienes que mover la cantidad completa.");
		if (from < INV_POCKETS && g_rgeInventoryData[itemB][g_iStorageType] != 1)
			return Inv_Toast(playerid, "Ese objeto es demasiado grande para los bolsillos.");
		if (from == INV_SLOT_BACK && !IsObjectWearable(itemB)) return Inv_Toast(playerid, "Ese objeto no va en la espalda.");
		Inv_SetSlot(playerid, to, itemA, amtA);
		Inv_SetSlot(playerid, from, itemB, amtB);
	}

	Inv_AfterChange(playerid, from);
	Inv_AfterChange(playerid, to);
	return 1;
}

// granadas, spray y extintor no disparan OnPlayerWeaponShot: se lee la municion real
stock Inv_SyncAmmo(playerid)
{
	if (!Inv_HasChar(playerid)) return 0;
	new item = CHAR_ACTIVE(playerid)[CHARACTER_iRightHand];
	if (item <= 0 || item >= sizeof(g_rgeInventoryData)) return 0;
	new id = g_rgeInventoryData[item][g_iWeaponID];
	if (id != 16 && id != 17 && id != 41 && id != 42) return 0;
	new WEAPON:weapon, ammo;
	GetPlayerWeaponData(playerid, WEAPON_SLOT:((id <= 17) ? 8 : 9), weapon, ammo);
	if (_:weapon != id) return 0;
	Inv_SetSlot(playerid, INV_SLOT_RHAND, item, ammo);
	if (ammo <= 0) Inv_AfterChange(playerid, INV_SLOT_RHAND);
	return 1;
}

// ALT junto a un objeto del suelo
stock Inv_PickUp(playerid)
{
	if (!Inv_CanUse(playerid) || IsPlayerInAnyVehicle(playerid)) return 0;
	for (new i; i < MAX_OBJECTS_FLOOR; i++)
	{
		new item = g_rgeGroundItemData[i][g_iDropItemID];
		if (!item) continue;
		if (GetPlayerVirtualWorld(playerid) != g_rgeGroundItemData[i][g_iDropVirtualWorld] || GetPlayerInterior(playerid) != g_rgeGroundItemData[i][g_iDropInterior]) continue;
		if (!IsPlayerInRangeOfPoint(playerid, 2.0, g_rgeGroundItemData[i][g_fDropPosX], g_rgeGroundItemData[i][g_fDropPosY], g_rgeGroundItemData[i][g_fDropPosZ])) continue;

		new slot = Inv_FreeHand(playerid);
		if (slot == -1 && g_rgeInventoryData[item][g_iStorageType] == 1) slot = Inv_FreePocket(playerid);
		if (slot == -1) return Inv_Toast(playerid, "No tienes lugar para recogerlo.");

		Inv_SetSlot(playerid, slot, item, g_rgeGroundItemData[i][g_iDropAmount]);
		KillTimer(g_rgeGroundTimers[i]);
		SueloTime(i);
		Inv_AfterChange(playerid, slot);
		SendClientMessageEx(playerid, 0x828BFDFF, "Recoges %s.", g_rgeInventoryData[item][g_szItemName]);
		Inv_Refresh(playerid);
		return 1;
	}
	return 0;
}

// tirar al suelo (usa tu tirar_objeto)
stock Inv_Drop(playerid, slot, amount)
{
	if (slot < 0 || slot >= INV_SLOTS) return 0;


	new item, amt;
	Inv_GetSlot(playerid, slot, item, amt);
	if (item == 0) return 0;
	if (amount <= 0 || amount > amt || !Inv_CanSplit(item)) amount = amt;

	// tirar_objeto descarta el objeto si no hay un lugar libre en el suelo, asi que se comprueba antes
	new bool:hayLugar = false;
	for (new g = 0; g < MAX_OBJECTS_FLOOR; g++)
	{
		if (g_rgeGroundItemData[g][g_iDropItemID] == 0) { hayLugar = true; break; }
	}
	if (!hayLugar) return Inv_Toast(playerid, "No hay espacio en el suelo para tirar mas objetos.");

	Inv_SetSlot(playerid, slot, item, amt - amount);
	Inv_AfterChange(playerid, slot);

	new Float:x, Float:y, Float:z, str[96];
	GetPlayerPos(playerid, x, y, z);
	tirar_objeto(item, amount, x, y, z, GetPlayerVirtualWorld(playerid), GetPlayerInterior(playerid), 0);
	format(str, sizeof str, "tira %s.", g_rgeInventoryData[item][g_szItemName]);
	//rol_ame(playerid, str);
	return 1;
}

stock Inv_NearestPlayer(playerid, Float:range)
{
	new Float:x, Float:y, Float:z, best = INVALID_PLAYER_ID, Float:bestDist = range;
	GetPlayerPos(playerid, x, y, z);
	for (new i = 0; i < MAX_PLAYERS; i++)
	{
		if (i == playerid || !IsPlayerConnected(i) || IsPlayerNPC(i)) continue;
		if (!Inv_HasChar(i)) continue;
		if (GetPlayerVirtualWorld(i) != GetPlayerVirtualWorld(playerid) || GetPlayerInterior(i) != GetPlayerInterior(playerid)) continue;
		new Float:d = GetPlayerDistanceFromPoint(i, x, y, z);
		if (d < bestDist) { bestDist = d; best = i; }
	}
	return best;
}

// dar el objeto de la mano derecha al jugador mas cercano (3 m)
stock Inv_Give(playerid, amount)
{
	new item, amt;
	Inv_GetSlot(playerid, INV_SLOT_RHAND, item, amt);
	if (item == 0) return Inv_Toast(playerid, "Tienes que llevar el objeto en la mano derecha.");

	if (Inv_RightHandIsWeapon(playerid))
	{
		//if (IntentoChitearBalas(playerid)) return 0;
		Inv_GetSlot(playerid, INV_SLOT_RHAND, item, amt);
	}

	new target = Inv_NearestPlayer(playerid, 3.0);
	if (target == INVALID_PLAYER_ID) return Inv_Toast(playerid, "No hay nadie cerca.");

	new tItem, tAmt, tSlot = -1;
	Inv_GetSlot(target, INV_SLOT_RHAND, tItem, tAmt);
	if (tItem == 0) tSlot = INV_SLOT_RHAND;
	else
	{
		Inv_GetSlot(target, INV_SLOT_LHAND, tItem, tAmt);
		if (tItem == 0) tSlot = INV_SLOT_LHAND;
	}
	if (tSlot == -1) return Inv_Toast(playerid, "Esa persona tiene las manos ocupadas.");

	if (amount <= 0 || amount > amt || !Inv_CanSplit(item)) amount = amt;

	Inv_SetSlot(target, tSlot, item, amount);
	Inv_SetSlot(playerid, INV_SLOT_RHAND, item, amt - amount);
	Inv_AfterChange(target, tSlot);
	Inv_AfterChange(playerid, INV_SLOT_RHAND);

	SendClientMessageEx(playerid, 0x828BFDFF, "Le das %s a %s.", g_rgeInventoryData[item][g_szItemName], GetNameFormat(target));
	SendClientMessageEx(target, 0x828BFDFF, "%s te da %s.", GetNameFormat(playerid), g_rgeInventoryData[item][g_szItemName]);
	Inv_Refresh(target);
	return 1;
}

// ---------------------------------------------------------------------
//  EVENTOS DESDE LA UI (JavaScript -> Pawn)
// ---------------------------------------------------------------------
forward OnInvReady(playerid, browserid);
public OnInvReady(playerid, browserid)
{
	if (browserid != INV_BROWSER_ID) return 0;
	Inv_Refresh(playerid);
	return 1;
}

forward OnInvUse(playerid, browserid, slot);
public OnInvUse(playerid, browserid, slot)
{
	if (browserid != INV_BROWSER_ID) return 0;
	if (!g_InvOpen[playerid]) return 1;
	if (!Inv_CanUse(playerid)) { Inv_Close(playerid); return 1; }
	Inv_SyncAmmo(playerid);
	Inv_Use(playerid, slot);
	Inv_Refresh(playerid);
	return 1;
}

forward OnInvMove(playerid, browserid, from, to, amount);
public OnInvMove(playerid, browserid, from, to, amount)
{
	if (browserid != INV_BROWSER_ID) return 0;
	if (!g_InvOpen[playerid]) return 1;
	if (!Inv_CanUse(playerid)) { Inv_Close(playerid); return 1; }
	Inv_SyncAmmo(playerid);
	Inv_Move(playerid, from, to, amount);
	Inv_Refresh(playerid);          // siempre se reenvia el estado real: si el movimiento fallo, la UI vuelve atras
	return 1;
}

forward OnInvDrop(playerid, browserid, slot, amount);
public OnInvDrop(playerid, browserid, slot, amount)
{
	if (browserid != INV_BROWSER_ID) return 0;
	if (!g_InvOpen[playerid]) return 1;
	if (!Inv_CanUse(playerid)) { Inv_Close(playerid); return 1; }
	Inv_SyncAmmo(playerid);
	Inv_Drop(playerid, slot, amount);
	Inv_Refresh(playerid);
	return 1;
}

forward OnInvGive(playerid, browserid, amount);
public OnInvGive(playerid, browserid, amount)
{
	if (browserid != INV_BROWSER_ID) return 0;
	if (!g_InvOpen[playerid]) return 1;
	if (!Inv_CanUse(playerid)) { Inv_Close(playerid); return 1; }
	Inv_SyncAmmo(playerid);
	Inv_Give(playerid, amount);
	Inv_Refresh(playerid);
	return 1;
}

forward OnInvClose(playerid, browserid);
public OnInvClose(playerid, browserid)
{
	if (browserid != INV_BROWSER_ID) return 0;
	g_InvLastToggle[playerid] = GetTickCount();
	Inv_Close(playerid);
	return 1;
}

stock Inv_Init()
{
	CEF_AddResource("inventory");
	CEF_RegisterEvent("inv:ready", "OnInvReady");
	CEF_RegisterEvent("inv:use",   "OnInvUse",   Argument_Integer);
	CEF_RegisterEvent("inv:move",  "OnInvMove",  Argument_Integer, Argument_Integer, Argument_Integer);
	CEF_RegisterEvent("inv:drop",  "OnInvDrop",  Argument_Integer, Argument_Integer);
	CEF_RegisterEvent("inv:give",  "OnInvGive",  Argument_Integer);
	CEF_RegisterEvent("inv:close", "OnInvClose");
	return 1;
}

stock Inv_OnCefReady(playerid)
{
	g_InvOpen[playerid] = false;
	g_InvCreated[playerid] = false;
	CEF_CreateBrowser(playerid, INV_BROWSER_ID, INV_URL, false);
	CEF_SetBrowserLayer(playerid, INV_BROWSER_ID, 10);
	CEF_SetKeyCapture(playerid, true);
	CEF_EnableKey(playerid, INV_KEY_VK, true);
	return 1;
}

stock Inv_OnBrowserCreated(playerid, browserid, bool:success)
{
	if (browserid != INV_BROWSER_ID) return 0;
	if (!success) { printf("[INVENTARIO] No se pudo crear el browser para el jugador %d (revisa INV_URL).", playerid); return 1; }
	g_InvCreated[playerid] = true;
	CEF_SetBrowserVisible(playerid, INV_BROWSER_ID, false);
	return 1;
}

stock Inv_OnPressKey(playerid, key, scancode, modifiers, bool:down, bool:repeat)
{
	if (key != INV_KEY_VK || !down || repeat) return 0;
	if (CEF_IsChatInputOpen(playerid)) return 0;
	Inv_Toggle(playerid);
	return 1;
}

stock Inv_OnDisconnect(playerid)
{
	g_InvOpen[playerid] = false;
	g_InvCreated[playerid] = false;
	g_InvLastToggle[playerid] = 0;
	return 1;
}

// ---------------------------------------------------------------------
//  CICLO DE VIDA DEL PERSONAJE  (ganchos para headers.inc)
// ---------------------------------------------------------------------
// reaplica manos y espalda cuando el personaje ya esta cargado.
// si el personaje carga ANTES de spawnear, llama esto desde tu flujo de spawn:
// los objetos adjuntos no sobreviven a un SetPlayerAttachedObject previo al spawn.
stock Inv_OnCharacterLoaded(playerid)
{
	if (!Inv_HasChar(playerid)) return 0;
	g_InvOpen[playerid] = false;

	new item, amount;
	Inv_ApplyHand(playerid, INV_SLOT_RHAND);
	Inv_ApplyHand(playerid, INV_SLOT_LHAND);

	Inv_GetSlot(playerid, INV_SLOT_BACK, item, amount);
	Inv_ApplyHand(playerid, INV_SLOT_BACK);
	return 1;
}

// guarda todo el inventario del personaje activo (bolsillos, manos y espalda)
stock Inv_SaveAll(playerid)
{
	if (!Inv_HasChar(playerid)) return 0;
	Inv_SyncAmmo(playerid);
	for (new slot = 0; slot < INV_SLOTS; slot++) Inv_Save(playerid, slot);
	return 1;
}

