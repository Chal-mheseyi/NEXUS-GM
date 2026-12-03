Dialog:HouseSpawn_Option(playerid, response, listitem, inputtext[])
{
	if(!response)
	{
		ShowPlayerDialog(playerid, DIALOG_SELECT_SPAWNEXPIRED, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Select Spawn Location",
		"Spawn Point\tDetail\tLocation\
		\nInternational Airport\tYou will spawn at the airport\tLos Santos\
		\nLast Exit\tYou will spawn at the Last Exit\tOcean Docks\
		\nLas Venturas Airport\tYou will spawn at the airport\tLas Venturas\
		\nCarnival\tYou will spawn at the carnival ride\tSanta Maria Beach\
		\nHouse\tYou will spawn in front of your house\t-\
		\nApartment\tYou will spawn in front of your rented motel\t-", "Select", "");
		return 1;
	}
	if(response)
	{
		switch(listitem)
		{
			case 0: // Private
			{
				foreach(new i : House)
				{
					if(HouseData[i][hsOwnerID] == AccountData[playerid][pID] && !strcmp(HouseData[i][hsOwner], AccountData[playerid][pName], true))
					{
						AccountData[playerid][pPosX] = HouseData[i][hsExtPos][0];
						AccountData[playerid][pPosY] = HouseData[i][hsExtPos][1];
						AccountData[playerid][pPosZ] = HouseData[i][hsExtPos][2];
						AccountData[playerid][pPosA] = HouseData[i][hsExtPos][3];
						SetPlayerInteriorEx(playerid, 0);
						SetPlayerVirtualWorldEx(playerid, 0);

						SetPlayerPositionEx(playerid, AccountData[playerid][pPosX], AccountData[playerid][pPosY], AccountData[playerid][pPosZ], AccountData[playerid][pPosA], 6000);
					}
				}
			}
			case 1: // Friend's House
			{
				foreach(new i : House)
				{
					if(AccountData[playerid][pFriendHouseID] == i)
					{
						AccountData[playerid][pPosX] = HouseData[i][hsExtPos][0];
						AccountData[playerid][pPosY] = HouseData[i][hsExtPos][1];
						AccountData[playerid][pPosZ] = HouseData[i][hsExtPos][2];
						AccountData[playerid][pPosA] = HouseData[i][hsExtPos][3];
						SetPlayerInteriorEx(playerid, 0);
						SetPlayerVirtualWorldEx(playerid, 0);

						SetPlayerPositionEx(playerid, AccountData[playerid][pPosX], AccountData[playerid][pPosY], AccountData[playerid][pPosZ], AccountData[playerid][pPosA], 6000);
					}
				}
			}
		}
	}
	return 1;
}

Dialog:DialogGpsClothes(playerid, response, listitem, inputtext[])
{
    if(response)
    {
        new count = 0;
        for(new i = 0; i < MAX_WARUNG; i++)
        {
            if(WarungData[i][warungType] == 3) // type 3 = clothing store
            {
                if(count == listitem)
                {
                    SetPlayerRaceCheckpoint(playerid, 1, WarungData[i][warungPOS][0], WarungData[i][warungPOS][1], WarungData[i][warungPOS][2], 0.0, 0.0, 0.0, 5.0);
                    Info(playerid, "Please follow the blip marker that has been marked on your map!");
					
					//(playerid,  WarungData[i][warungPOS][0], WarungData[i][warungPOS][1], WarungData[i][warungPOS][2], COLOR_BLUE);
                    break;
                }
                count++;
            }
        }
    }
    return 1;
}

Dialog:DialogGpsShop(playerid, response, listitem, inputtext[])
{
	if(response)
    {
        new count = 0;
        for(new i = 0; i < MAX_WARUNG; i++)
        {
            if(WarungData[i][warungType] == 1) // type 1 = shop store
            {
                if(count == listitem)
                {
                    SetPlayerRaceCheckpoint(playerid, 1, WarungData[i][warungPOS][0], WarungData[i][warungPOS][1], WarungData[i][warungPOS][2], 0.0, 0.0, 0.0, 5.0);
                    Info(playerid, "Please follow the blip marker that has been marked on your map!");
					
					//(playerid,  WarungData[i][warungPOS][0], WarungData[i][warungPOS][1], WarungData[i][warungPOS][2], COLOR_BLUE);
                    break;
                }
                count++;
            }
        }
    }
    return 1;
}

Dialog:DialogGpsElek(playerid, response, listitem, inputtext[])
{
    if(response)
    {
        new count = 0;
        for(new i = 0; i < MAX_WARUNG; i++)
        {
            if(WarungData[i][warungType] == 2) // type 2 = electronics store
            {
                if(count == listitem)
                {
                    SetPlayerRaceCheckpoint(playerid, 1, WarungData[i][warungPOS][0], WarungData[i][warungPOS][1], WarungData[i][warungPOS][2], 0.0, 0.0, 0.0, 5.0);
                    Info(playerid, "Please follow the blip marker that has been marked on your map!");
					
					//(playerid,  WarungData[i][warungPOS][0], WarungData[i][warungPOS][1], WarungData[i][warungPOS][2], COLOR_BLUE);
                    break;
                }
                count++;
            }
        }
    }
    return 1;
}

Dialog:DialogGpsAtm(playerid, response, listitem, inputtext[])
{
	if(response)
	{
	    new id = listitem;

        SetPlayerRaceCheckpoint(playerid, 1, AtmData[id][atmX], AtmData[id][atmY], AtmData[id][atmZ], 0.0, 0.0, 0.0, 5.0);
		Info(playerid, "Please follow the blip marker that has been marked on your map!");	
		
		//(playerid,  AtmData[id][atmX], AtmData[id][atmY], AtmData[id][atmZ], COLOR_BLUE);
	}
    return 1;
}

Dialog:DialogGpsTrash(playerid, response, listitem, inputtext[])
{
	if(response)
	{
	    new id = listitem;

        SetPlayerRaceCheckpoint(playerid, 1, TrashData[id][trashPos][0], TrashData[id][trashPos][1], TrashData[id][trashPos][2], 0.0, 0.0, 0.0, 5.0);
		Info(playerid, "Please follow the blip marker that has been marked on your map!");	
		
		//(playerid,  TrashData[id][trashPos][0], TrashData[id][trashPos][1], TrashData[id][trashPos][2], COLOR_BLUE);
	}
    return 1;
}

Dialog:DialogGpsGarasi(playerid, response, listitem, inputtext[])
{
    if(response)
	{
	    new id = listitem;

        SetPlayerRaceCheckpoint(playerid, 1, PublicGarage[id][pgPOS][0], PublicGarage[id][pgPOS][1], PublicGarage[id][pgPOS][2], 0.0, 0.0, 0.0, 5.0);
		Info(playerid, "Please follow the blip marker that has been marked on your map!");	
		
		//(playerid,  PublicGarage[id][pgPOS][0], PublicGarage[id][pgPOS][1], PublicGarage[id][pgPOS][2], COLOR_BLUE);
	}
    return 1;
}

public OnDialogResponse(playerid, dialogid, response, listitem, inputtext[])
{
	printf("[OnDialogResponse]: %s(%d) has used dialog id: %d Listitem: %d", AccountData[playerid][pUCP], playerid, dialogid, listitem);
	if(dialogid == DIALOG_REGISTER)
    {
		if (!response) return Kick(playerid);
	
		if (strlen(inputtext) <= 5) return ShowPlayerDialog(playerid, DIALOG_REGISTER, DIALOG_STYLE_PASSWORD, "Register - "TCRP"Nexus City", ""WHITE"Create your password correctly\n"WHITE"NOTE: Password must be at least 5 characters!\n\n"YELLOW"(Please fill in and always remember your password below):", "Register", "Cancel");
		
		if(!IsValidPassword(inputtext))
		{
			Error(playerid, "Valid characters: A-Z, a-z, 0-9, _, [ ], ( )");
			ShowPlayerDialog(playerid, DIALOG_REGISTER, DIALOG_STYLE_PASSWORD, "Register - "TCRP"Nexus City", ""WHITE"The password you used contains invalid characters!\n\n"YELLOW"(Please fill in and always remember your password below):", "Register", "Cancel");
			return 1;
		}
		
		for (new i = 0; i < 16; i++) AccountData[playerid][pSalt][i] = random(94) + 33;
		SHA256_PassHash(inputtext, AccountData[playerid][pSalt], AccountData[playerid][pPassword], 65);

		new query[842], PlayerIP[16];
		GetPlayerIp(playerid, PlayerIP, sizeof(PlayerIP));
		AccountData[playerid][pExtraChar] = 0;
		mysql_format(g_SQL, query, sizeof query, "UPDATE playerucp SET password = '%s', salt = '%e', extrac = '%d' WHERE ucp = '%e'", AccountData[playerid][pPassword], AccountData[playerid][pSalt], AccountData[playerid][pExtraChar], AccountData[playerid][pUCP]);
		mysql_tquery(g_SQL, query, "CheckCharacters", "d", playerid);
		return 1;
	}
	if(dialogid == DIALOG_LOGIN)
	{
		if(!response) return KickEx(playerid);
		
		new hashed_pass[65], frmxtdialog[598];
		SHA256_PassHash(inputtext, AccountData[playerid][pSalt], hashed_pass, 65);

		SetPVarInt(playerid, "UCPBlacklist", 1);

		if (strcmp(hashed_pass, AccountData[playerid][pPassword]) == 0)
		{
			if(!Blacklist_Check(playerid, "name", AccountData[playerid][pUCP])) {
				CheckCharacters(playerid);
				DeletePVar(playerid, "UCPBlacklist");
				Info(playerid, "Our system has successfully processed your account. Please select a character to play.");
			}
		}
		else
		{
			LoginAttemps[playerid] ++;

			if(LoginAttemps[playerid] >= 3)
			{
				ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, "UCP - Login", "The password you entered is incorrect!\n\n"YELLOW"You have been kicked from the server!", "Exit", "");
				KickEx(playerid);
			}
			else
			{
				format(frmxtdialog, sizeof(frmxtdialog), ""WHITE"Welcome to "TCRP"Nexus City\n"RED"Error: Incorrect Password! Login Attempts %d/3\n"WHITE"This UCP is registered!\nUCP Name: "LIGHTGREEN"%s\
				\n"WHITE"Version: "TCRP""TEXT_GAMEMODE"\n"YELLOW"(Please enter your password to login):", LoginAttemps[playerid], AccountData[playerid][pUCP]);
				ShowPlayerDialog(playerid, DIALOG_LOGIN, DIALOG_STYLE_PASSWORD, "UCP - Login", frmxtdialog, "Input", "Exit");
			}
		}
	}
	if(dialogid == DIALOG_FIXMEACC)
	{
		new id = ListFixme[playerid][listitem];
		if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "You have canceled the selection");
		if(response)
		{
			if(!IsPlayerConnected(id)) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is not connected to the server!");
			switch(FixmeOption[id])
			{
				case 1:
				{
					if(AccountData[id][pInRusun] != -1)
					{
						SetPlayerInteriorEx(id, 5);
						SetPlayerVirtualWorldEx(id, AccountData[id][pInRusun]);
						SetPlayerPositionEx(id, 2233.7300, -1115.1899, 1050.8828, 0.1506, 2500);
					}

					else if(AccountData[id][pInHouse] != -1)
					{
						SetPlayerInteriorEx(id, HouseData[AccountData[id][pInHouse]][hsInt]);
						SetPlayerVirtualWorldEx(id, AccountData[id][pInHouse]);
						SetPlayerPositionEx(id, HouseData[AccountData[id][pInHouse]][hsIntPos][0], HouseData[AccountData[id][pInHouse]][hsIntPos][1], HouseData[AccountData[id][pInHouse]][hsIntPos][2], HouseData[AccountData[id][pInHouse]][hsIntPos][3], 2500);
					}

					else if(AccountData[id][pInDoor] != -1)
					{
						SetPlayerInteriorEx(id, DoorData[AccountData[id][pInDoor]][dIntint]);
						SetPlayerVirtualWorldEx(id, DoorData[AccountData[id][pInDoor]][dIntvw]);
						SetPlayerPositionEx(id, DoorData[AccountData[id][pInDoor]][dIntposX], DoorData[AccountData[id][pInDoor]][dIntposY], DoorData[AccountData[id][pInDoor]][dIntposZ], DoorData[AccountData[id][pInDoor]][dIntposA], 2500);
					}

					else if(AccountData[id][pInFamily] != -1)
					{
						SetPlayerInteriorEx(id, FamData[AccountData[id][pInFamily]][famInterior]);
						SetPlayerVirtualWorldEx(id, AccountData[id][pInFamily]);
						SetPlayerPositionEx(id, FamData[AccountData[id][pInFamily]][famIntPos][0], FamData[AccountData[id][pInFamily]][famIntPos][1], FamData[AccountData[id][pInFamily]][famIntPos][2], FamData[AccountData[id][pInFamily]][famIntPos][3], 2500);
					}

					else
					{
						SetPlayerVirtualWorldEx(id, 0);
						SetPlayerInteriorEx(id, 0);
					}
					FixmeExists[id] = false;
					FixmeOption[id] = -1;
					FixmeTime[id] = 0;
					SendClientMessageEx(id, X11_ARWIN, "[AdmCmd] "RED"%s"ARWIN1" has responded to your fix request", AccountData[playerid][pAdminname]);
					SendStaffMessage(X11_ARWIN, ""RED"%s"ARWIN1" has responded to fix request from "YELLOW"%s(%d).", AccountData[playerid][pAdminname], AccountData[id][pName], id);
				}
				case 2: // stuck
				{
					if(AccountData[id][pArrest] != 0 && AccountData[id][pArrestTime] > 0)
						return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is currently in custody!");
						
					new Float:POS[3];
					GetPlayerPos(id, POS[0], POS[1], POS[2]);
					SetPlayerPos(id, POS[0], POS[1], POS[2] + 9.0);
					if(IsPlayerInAnyVehicle(id)) 
					{
						RemovePlayerFromVehicle(id);
					}
					FixmeExists[id] = false;
					FixmeOption[id] = -1;
					FixmeTime[id] = 0;
					SendClientMessageEx(id, X11_ARWIN, "[AdmCmd] "RED"%s"ARWIN1" has responded to your fix request", AccountData[playerid][pAdminname]);
					SendStaffMessage(X11_ARWIN, ""RED"%s"ARWIN1" has responded to fix request from "YELLOW"%s(%d).", AccountData[playerid][pAdminname], AccountData[id][pName], id);
				}
				case 3: //freezing
				{
					if(AccountData[id][pStunned]) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is stunned due to taser!");

					AccountData[id][pFreeze] = 0;
					TogglePlayerControllable(id, 1);
				
					FixmeExists[id] = false;
					FixmeOption[id] = -1;
					FixmeTime[id] = 0;
					SendClientMessageEx(id, X11_ARWIN, "[AdmCmd] "RED"%s"ARWIN1" has responded to your fix request", AccountData[playerid][pAdminname]);
					SendStaffMessage(X11_ARWIN, ""RED"%s"ARWIN1" has responded to fix request from "YELLOW"%s(%d).", AccountData[playerid][pAdminname], AccountData[id][pName], id);
				}
			}
			if(id != playerid)
			{
				AccountData[playerid][aReceivedReports] ++;
			}
		}
	}
	if(dialogid == DIALOG_CHARLIST)
	{
		if(!response) 
		{
			SendClientMessage(playerid, X11_DARKORANGE, "[i] You have been kicked from the server because you canceled character selection");
			return KickEx(playerid);
		}
		else
		{
			if(PlayerChar[playerid][listitem][0] == EOS) return ShowPlayerDialog(playerid, DIALOG_MAKE_CHAR, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Character Creation",
			""WHITE"Welcome to "TCRP"Nexus City\n"WHITE"Before playing you must create a character first\
			\nEnter a character name using an Indonesian name format\nExample: Dudung_Sutarman, Aldy_Firmansyah", "Input", "");
			
			AccountData[playerid][pChar] = listitem;
			SetPlayerName(playerid, PlayerChar[playerid][listitem]);
			StopStream(playerid);
			
			if(!Blacklist_Check(playerid, "name", PlayerChar[playerid][listitem])) 
			{
				mysql_tquery(g_SQL, sprintf("SELECT * FROM `player_characters` WHERE `Char_Name` = '%s' LIMIT 1;", PlayerChar[playerid][AccountData[playerid][pChar]]), "LoadPlayerData", "d", playerid);
			}
		}
		/*new query[255];
		mysql_format(g_SQL, query, sizeof(query), "SELECT * FROM `player_characters` WHERE `Char_Name`= '%s' LIMIT 1;", PlayerChar[playerid][AccountData[playerid][pChar]]);
		mysql_tquery(g_SQL, query, "LoadPlayerData", "d", playerid);*/
	}
	if(dialogid == DIALOG_MAKE_CHAR)
	{
		new shstr[596];
		format(shstr, sizeof(shstr), ""WHITE"Welcome to "TCRP"Nexus City\nBefore playing you must create a character first\
		\nEnter a character name using an Indonesian name format\n\nExample: Ucok_Siregar, Dadang_Sucipto");
		if(!response) return KickEx(playerid);

		if(strlen(inputtext) < 1 || strlen(inputtext) > 24)
		{
			ShowPlayerDialog(playerid, DIALOG_MAKE_CHAR, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Character Creation",
			""WHITE"Welcome to "TCRP"Nexus City\n"WHITE"Error: Name cannot be less than 1 or more than 24 characters\nBefore playing you must create a character first\
			\nEnter a character name using an Indonesian name format\n\nExample: Ucok_Siregar, Dadang_Sucipto", "Input", "Back");
			return 1;
		}

		if(!IsValidRoleplayName(inputtext))
		{
			ShowPlayerDialog(playerid, DIALOG_MAKE_CHAR, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Character Creation",
			""WHITE"Welcome to "TCRP"Nexus City\n"WHITE"Error: Invalid name!\nBefore playing you must create a character first\
			\nEnter a character name using an Indonesian name format\n\nExample: Ucok_Siregar, Dadang_Sucipto", "Input", "Back");
			return 1;
		}

		new cQuery[225];
		mysql_format(g_SQL, cQuery, sizeof(cQuery), "SELECT * FROM `player_characters` WHERE `Char_Name` = '%s'", inputtext);
		mysql_tquery(g_SQL, cQuery, "InsertPlayerName", "ds", playerid, inputtext);
		format(AccountData[playerid][pUCP], 22, GetName(playerid));
	}
	if(dialogid == DIALOG_AGE)
    {
		if(!response) 
		{
			return ShowPlayerDialog(playerid, DIALOG_AGE, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Date of Birth", "Please enter your date of birth in the format dd/mm/yyyy e.g: (25/09/2001)", "Input", "");
		}
		if(response)
		{
			new
				iDay,
				iMonth,
				iYear,
				day,
				month,
				year;
				
			getdate(year, month, day);

			static const
					arrMonthDays[] = {31, 29, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

			if(sscanf(inputtext, "p</>ddd", iDay, iMonth, iYear)) {
				ShowPlayerDialog(playerid, DIALOG_AGE, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Date of Birth", "Please enter your date of birth in the format dd/mm/yyyy e.g: (25/09/2001)", "Input", "");
			}
			else if(iYear < 1900 || iYear > year) {
				ShowPlayerDialog(playerid, DIALOG_AGE, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Birth Year", "ERROR: Invalid Birth Year\nPlease enter your date of birth in the format dd/mm/yyyy e.g: (25/09/2001)", "Input", "");
			}
			else if(iMonth < 1 || iMonth > 12) {
				ShowPlayerDialog(playerid, DIALOG_AGE, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Birth Month", "ERROR: Invalid Birth Month\nPlease enter your date of birth in the format dd/mm/yyyy e.g: (25/09/2001)", "Input", "");
			}
			else if(iDay < 1 || iDay > arrMonthDays[iMonth - 1]) {
				ShowPlayerDialog(playerid, DIALOG_AGE, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Birth Date", "ERROR: Invalid Birth Date\nPlease enter your date of birth in the format dd/mm/yyyy e.g: (25/09/2001)", "Input", "");
			}
			else 
			{
				SetPVarInt(playerid, "CreateAge", 1);
				format(AccountData[playerid][pAge], 50, inputtext);
				new AtmInfo[256];
				format(AtmInfo,1000,"%s", inputtext);
				PlayerTextDrawSetString(playerid, RegisterNexusCity[playerid][32], AtmInfo);
				PlayerTextDrawShow(playerid, RegisterNexusCity[playerid][32]);
				CreateCharStepDone[playerid][1] = true;
				//ShowPlayerDialog(playerid, DIALOG_ORIGIN, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Country of Origin", "Please enter your character's country of origin.\nNote: Enter a valid country name (e.g: Indonesia).", "Input", "");
			}
		}
		return 1;
	}
	if(dialogid == DIALOG_ORIGIN)
	{
		if(response)
		{
			if(isnull(inputtext) || IsNumeric(inputtext))
			{
				ShowTDN(playerid, NOTIFICATION_ERROR, "Cannot contain numbers!");
				return ShowPlayerDialog(playerid, DIALOG_ORIGIN, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Country of Origin", "Please enter your character's country of origin.\nNote: Enter a valid country name (e.g: Indonesia).", "Input", "");
			}
			
			if (isnull(inputtext) || strlen(inputtext) > 50) 
			{
				ShowTDN(playerid, NOTIFICATION_ERROR, "Country of origin is too long!");
		        return ShowPlayerDialog(playerid, DIALOG_ORIGIN, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Country of Origin", "Please enter your character's country of origin.\nNote: Enter a valid country name (e.g: Indonesia).", "Input", "");
			}
			else for (new i = 0, len = strlen(inputtext); i != len; i ++) {
			    if ((inputtext[i] >= 'A' && inputtext[i] <= 'Z') || (inputtext[i] >= 'a' && inputtext[i] <= 'z') || (inputtext[i] >= '0' && inputtext[i] <= '9') || (inputtext[i] == ' ') || (inputtext[i] == ',') || (inputtext[i] == '.'))
					continue;

				else return ShowPlayerDialog(playerid, DIALOG_ORIGIN, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Country of Origin", "Please enter your character's country of origin.\nNote: Enter a valid country name (e.g: Indonesia).", "Input", "");
			}
			format(AccountData[playerid][pOrigin], 32, inputtext);
			SetPVarInt(playerid, "CreateOrigin", 1);
			CreateCharStepDone[playerid][2] = true;

            new AtmInfo[128];
			format(AtmInfo,1000,"%s", inputtext);
			PlayerTextDrawSetString(playerid, RegisterNexusCity[playerid][31], AtmInfo);

			//ShowPlayerDialog(playerid, DIALOG_TINGGIBADAN, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE" - Height (cm)", "Please enter your character's height in cm!\nNote: Format must be numbers only (e.g: 163).", "Input", "");
		}
		else ShowPlayerDialog(playerid, DIALOG_ORIGIN, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Country of Origin", "Please enter your character's country of origin.\nNote: Enter a valid country name (e.g: Indonesia).", "Input", "");
	}
	if(dialogid == DIALOG_TINGGIBADAN)
	{
		if(response)
		{
			new tinggi = floatround(strval(inputtext));
			if(isnull(inputtext) || !IsNumeric(inputtext))
			{
				ShowTDN(playerid, NOTIFICATION_ERROR, "Format must be numbers only in cm!");
				return ShowPlayerDialog(playerid, DIALOG_TINGGIBADAN, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE" - Height (cm)", "Please enter your character's height in cm!\nNote: Format must be numbers only (e.g: 163).", "Input", "");
			}
			
			if(tinggi <= 150 || tinggi >= 200)
			{
				ShowTDN(playerid, NOTIFICATION_ERROR, "Minimum height is 150 cm and maximum is 200 cm");
				return ShowPlayerDialog(playerid, DIALOG_TINGGIBADAN, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE" - Height (cm)", "Please enter your character's height in cm!\nNote: Format must be numbers only (e.g: 163).", "Input", "");
			}
			AccountData[playerid][pTinggiBadan] = tinggi;
			SetPVarInt(playerid, "CreateHeight", 1);
			new AtmInfo[256];
			format(AtmInfo,1000,"%s Cm", inputtext);
			PlayerTextDrawSetString(playerid, RegisterNexusCity[playerid][29], AtmInfo);
			CreateCharStepDone[playerid][3] = true;
			//ShowPlayerDialog(playerid, DIALOG_BERATBADAN, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE" - Weight (kg)", "Please enter your character's weight in kg!\nNote: Format must be numbers only (e.g: 75).", "Input", "");
		}
		else return ShowPlayerDialog(playerid, DIALOG_TINGGIBADAN, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE" - Height", "Please enter your character's height!\nNote: Format must be numbers between 165-180cm (e.g: 160)", "Input", "Back");
	}
	if(dialogid == DIALOG_BERATBADAN)
	{
		if(response)
		{
			new berat = floatround(strval(inputtext));
			if(isnull(inputtext) || !IsNumeric(inputtext))
				return ShowPlayerDialog(playerid, DIALOG_BERATBADAN, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE" - Weight (kg)", "Please enter your character's weight in kg!\nNote: Format must be numbers only (e.g: 75).", "Input", "");
			
			if(berat <= 40)
				return ShowPlayerDialog(playerid, DIALOG_BERATBADAN, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE" - Weight (kg)", "Cannot be below 40kg!", "Input", "");

			if(berat >= 95)
				return ShowPlayerDialog(playerid, DIALOG_BERATBADAN, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE" - Weight (kg)", "Cannot be above 95kg!", "Input", "");

			AccountData[playerid][pBeratBadan] = berat;
			SetPVarInt(playerid, "CreateWeight", 1);
			new AtmInfo[256];
			format(AtmInfo,1000,"%s Kg", inputtext);
			PlayerTextDrawSetString(playerid, RegisterNexusCity[playerid][30], AtmInfo);
			CreateCharStepDone[playerid][4] = true;
			//ShowPlayerDialog(playerid, DIALOG_GENDER, DIALOG_STYLE_LIST, ""TCRP"Nexus City "WHITE"- Gender", ""WHITE"Male\n"GRAY"Female", "Select", "");
		}
	}
	if(dialogid == DIALOG_GENDER)
    {
		if(response)
		{
			AccountData[playerid][pGender] = listitem + 1;
			AccountData[playerid][pSkin] = (listitem) ? (193) : (59);

			ShowTDN(playerid, NOTIFICATION_SUKSES, "Character creation successful!");
			SetPlayerCameraPos(playerid, 534.065, -2102.218, 98.480);
			SetPlayerCameraLookAt(playerid, 531.651, -2098.260, 96.606);
			// ShowPlayerDialog(playerid, DIALOG_SELECT_SPAWN, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Select Spawn Location",
			// "Spawn Point\tDetail\tLocation\
			// \nLos Santos International Airport\tYou land by plane\tLos Santos\
			// \n"GRAY"Merak Port (Ocean Docks)\tYou land by ship\tLos Santos", "Select", "");
		}
		SetSpawnInfo(playerid, NO_TEAM, AccountData[playerid][pSkin], 1694.7468, -2332.3428, 13.5469, 0.0377, 0, 0, 0, 0, 0, 0);

		new characterQuery[178];
		if(GetPVarInt(playerid, "CreateName") && GetPVarInt(playerid, "CreateOrigin") && GetPVarInt(playerid, "CreateAge") && GetPVarInt(playerid, "CreateHeight") && GetPVarInt(playerid, "CreateWeight"))
		{
			mysql_format(g_SQL, characterQuery, sizeof(characterQuery), "INSERT INTO player_characters (Char_Name, Char_UCP, Char_Skin, Char_RegisterDate) VALUES ('%s', '%s', %d, CURRENT_TIMESTAMP())", AccountData[playerid][pTempName], AccountData[playerid][pUCP], AccountData[playerid][pSkin]);
			mysql_tquery(g_SQL, characterQuery, "OnPlayerRegister", "d", playerid);
			SetPlayerName(playerid, AccountData[playerid][pTempName]);
		}
		return 1;
	}
	if(dialogid == DialogTrackMyVeh)
	{
		if(!response)
		{
			return ShowTDN(playerid, NOTIFICATION_INFO, "You have canceled the selection");
		}

		if(PlayerKargoVars[playerid][KargoStarted])
			return ShowTDN(playerid, NOTIFICATION_ERROR, "You are currently working as a Cargo Driver!");

		new
			Float:POS[3];
		
		if(isnull(inputtext))
		{
			ShowPlayerDialog(playerid, DialogTrackMyVeh, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Track Vehicle",
			"Error: Cannot be empty!\nSearch Vehicle\n"YELLOW"(Enter the Vehicle ID you want to find):", "Input", "Cancel");
			return 1;
		}

		if(!IsNumeric(inputtext))
		{
			ShowPlayerDialog(playerid, DialogTrackMyVeh, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Track Vehicle",
			"Error: Only numbers allowed!\nSearch Vehicle\n"YELLOW"(Enter the Vehicle ID you want to find):", "Input", "Cancel");
			return 1;
		}

		foreach(new i : PvtVehicles) if (PlayerVehicle[i][pVehExists])
		{
			if(strval(inputtext) == PlayerVehicle[i][pVehID]) return ShowTDN(playerid, NOTIFICATION_ERROR, "That vehicle is not spawned!");
			if(PlayerVehicle[i][pVehPhysic] == strval(inputtext))
			{
				if(IsValidVehicle(PlayerVehicle[i][pVehPhysic]))
				{
					if(PlayerVehicle[i][pVehOwnerID] != AccountData[playerid][pID]) return ShowTDN(playerid, NOTIFICATION_ERROR, "This vehicle is not yours!");
					
					GetVehiclePos(PlayerVehicle[i][pVehPhysic], POS[0], POS[1], POS[2]);
					AccountData[playerid][pTrackCar] = 1;

					SetPlayerRaceCheckpoint(playerid, 1, POS[0], POS[1], POS[2], 0.0, 0.0, 0.0, 3.5);
					//(playerid,  POS[0], POS[1], POS[2], COLOR_BLUE);
					
					SendClientMessageEx(playerid, -1, "[i] Our system has helped you find your missing vehicle. Follow the marker on the map!");
				}
			}
		}
	}
	if(dialogid == DIALOG_TOY)
	{
		if(response)
		{
			switch(listitem)
			{
				case 0: //slot 1
				{
					new status[256], status2[256];
					if(pToys[playerid][0][toy_status] == 1)
					{
						status = ""VERONA_ARWIN"Hide";
						status2 = ""VERONA_ARWIN"(If you want to hide it)";
					}
					else 
					{
						status = ""VERONA_ARWIN"Show";
						status2 = ""VERONA_ARWIN"(If you want to show it)";
					}

					AccountData[playerid][toySelected] = 0;
					if(pToys[playerid][0][toy_model] == 0)
					{
						ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have a Hat/Helmet");
					}
					else
					{
						new string[1800];
						format(string, sizeof string, "Setting\tParameter\n");
						format(string, sizeof string, "%s"WHITE"Edit Position\t(PC Only)\n", string);
						format(string, sizeof string, "%s"VERONA_ARWIN"Edit Position\t(Android Only)\n", string);
						format(string, sizeof string, "%s"WHITE"Change Bone Position\t(Bone)\n", string);
						format(string, sizeof string, "%s"VERONA_ARWIN"Position X:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_x]);
						format(string, sizeof string, "%s"WHITE"Position Y:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_y]);
						format(string, sizeof string, "%s"VERONA_ARWIN"Position Z:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_z]);
						format(string, sizeof string, "%s"WHITE"Rotation X:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_rx]);
						format(string, sizeof string, "%s"VERONA_ARWIN"Rotation Y:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_ry]);
						format(string, sizeof string, "%s"WHITE"Rotation Z:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_rz]);
						format(string, sizeof string, "%s"VERONA_ARWIN"Scale X:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_sx]);
						format(string, sizeof string, "%s"WHITE"Scale Y:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_sy]);
						format(string, sizeof string, "%s"VERONA_ARWIN"Scale Z:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_sz]);
						format(string, sizeof string, "%s"WHITE"Delete\t(Select if you want to permanently delete)\n", string);
						format(string, sizeof string, "%s"VERONA_ARWIN"%s\t%s\n", string, status, status2);
						ShowPlayerDialog(playerid, DialogToyEdit, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Edit Fashion (Hat/Helmet)", string, "Select", "Cancel");
					}
				}
				case 1: //slot 2
				{
					new status[256], status2[256];
					if(pToys[playerid][1][toy_status] == 1)
					{
						status = ""VERONA_ARWIN"Hide";
						status2 = ""VERONA_ARWIN"(If you want to hide it)";
					}
					else 
					{
						status = ""VERONA_ARWIN"Show";
						status2 = ""VERONA_ARWIN"(If you want to show it)";
					}
					
					AccountData[playerid][toySelected] = 1;
					if(pToys[playerid][1][toy_model] == 0)
					{
						ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have Glasses!");
					}
					else
					{
						new string[1800];
						format(string, sizeof string, "Setting\tParameter\n");
						format(string, sizeof string, "%s"WHITE"Edit Position\t(PC Only)\n", string);
						format(string, sizeof string, "%s"VERONA_ARWIN"Edit Position\t(Android Only)\n", string);
						format(string, sizeof string, "%s"WHITE"Change Bone Position\t(Bone)\n", string);
						format(string, sizeof string, "%s"VERONA_ARWIN"Position X:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_x]);
						format(string, sizeof string, "%s"WHITE"Position Y:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_y]);
						format(string, sizeof string, "%s"VERONA_ARWIN"Position Z:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_z]);
						format(string, sizeof string, "%s"WHITE"Rotation X:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_rx]);
						format(string, sizeof string, "%s"VERONA_ARWIN"Rotation Y:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_ry]);
						format(string, sizeof string, "%s"WHITE"Rotation Z:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_rz]);
						format(string, sizeof string, "%s"VERONA_ARWIN"Scale X:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_sx]);
						format(string, sizeof string, "%s"WHITE"Scale Y:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_sy]);
						format(string, sizeof string, "%s"VERONA_ARWIN"Scale Z:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_sz]);
						format(string, sizeof string, "%s"WHITE"Delete\t(Select if you want to permanently delete)\n", string);
						format(string, sizeof string, "%s"VERONA_ARWIN"%s\t%s\n", string, status, status2);
						ShowPlayerDialog(playerid, DialogToyEdit, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Edit Fashion (Glasses)", string, "Select", "Cancel");
					}
				}
				case 2: //slot 3
				{
					new status[256], status2[256];
					if(pToys[playerid][2][toy_status] == 1)
					{
						status = ""VERONA_ARWIN"Hide";
						status2 = ""VERONA_ARWIN"(If you want to hide it)";
					}
					else 
					{
						status = ""VERONA_ARWIN"Show";
						status2 = ""VERONA_ARWIN"(If you want to show it)";
					}

					AccountData[playerid][toySelected] = 2;
					if(pToys[playerid][2][toy_model] == 0)
					{
						ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have Accessories!");
					}
					else
					{
						new string[1800];
						format(string, sizeof string, "Setting\tParameter\n");
						format(string, sizeof string, "%s"WHITE"Edit Position\t(PC Only)\n", string);
						format(string, sizeof string, "%s"VERONA_ARWIN"Edit Position\t(Android Only)\n", string);
						format(string, sizeof string, "%s"WHITE"Change Bone Position\t(Bone)\n", string);
						format(string, sizeof string, "%s"VERONA_ARWIN"Position X:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_x]);
						format(string, sizeof string, "%s"WHITE"Position Y:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_y]);
						format(string, sizeof string, "%s"VERONA_ARWIN"Position Z:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_z]);
						format(string, sizeof string, "%s"WHITE"Rotation X:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_rx]);
						format(string, sizeof string, "%s"VERONA_ARWIN"Rotation Y:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_ry]);
						format(string, sizeof string, "%s"WHITE"Rotation Z:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_rz]);
						format(string, sizeof string, "%s"VERONA_ARWIN"Scale X:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_sx]);
						format(string, sizeof string, "%s"WHITE"Scale Y:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_sy]);
						format(string, sizeof string, "%s"VERONA_ARWIN"Scale Z:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_sz]);
						format(string, sizeof string, "%s"WHITE"Delete\t(Select if you want to permanently delete)\n", string);
						format(string, sizeof string, "%s"VERONA_ARWIN"%s\t%s\n", string, status, status2);
						ShowPlayerDialog(playerid, DialogToyEdit, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Edit Fashion (Accessories)", string, "Select", "Cancel");
					}
				}
				case 3: //slot 4
				{
					new status[256], status2[256];
					if(pToys[playerid][3][toy_status] == 1)
					{
						status = ""VERONA_ARWIN"Hide";
						status2 = ""VERONA_ARWIN"(If you want to hide it)";
					}
					else 
					{
						status = ""VERONA_ARWIN"Show";
						status2 = ""VERONA_ARWIN"(If you want to show it)";
					}

					AccountData[playerid][toySelected] = 3;
					if(pToys[playerid][3][toy_model] == 0)
					{
						ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have a Bag/Suitcase!");
					}
					else
					{
						new string[1800];
						format(string, sizeof string, "Setting\tParameter\n");
						format(string, sizeof string, "%s"WHITE"Edit Position\t(PC Only)\n", string);
						format(string, sizeof string, "%s"VERONA_ARWIN"Edit Position\t(Android Only)\n", string);
						format(string, sizeof string, "%s"WHITE"Change Bone Position\t(Bone)\n", string);
						format(string, sizeof string, "%s"VERONA_ARWIN"Position X:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_x]);
						format(string, sizeof string, "%s"WHITE"Position Y:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_y]);
						format(string, sizeof string, "%s"VERONA_ARWIN"Position Z:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_z]);
						format(string, sizeof string, "%s"WHITE"Rotation X:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_rx]);
						format(string, sizeof string, "%s"VERONA_ARWIN"Rotation Y:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_ry]);
						format(string, sizeof string, "%s"WHITE"Rotation Z:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_rz]);
						format(string, sizeof string, "%s"VERONA_ARWIN"Scale X:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_sx]);
						format(string, sizeof string, "%s"WHITE"Scale Y:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_sy]);
						format(string, sizeof string, "%s"VERONA_ARWIN"Scale Z:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_sz]);
						format(string, sizeof string, "%s"WHITE"Delete\t(Select if you want to permanently delete)\n", string);
						format(string, sizeof string, "%s"VERONA_ARWIN"%s\t%s\n", string, status, status2);
						ShowPlayerDialog(playerid, DialogToyEdit, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Edit Fashion (Bag/Suitcase)", string, "Select", "Cancel");
					}
				}
				case 4:
				{
					if(AccountData[playerid][PurchasedToy] == true)
					{
						for(new i = 0; i < 4; i++)
						{
							pToys[playerid][i][toy_model] = 0;
							pToys[playerid][i][toy_bone] = 1;
							pToys[playerid][i][toy_status] = 1;
							pToys[playerid][i][toy_x] = 0.0;
							pToys[playerid][i][toy_y] = 0.0;
							pToys[playerid][i][toy_z] = 0.0;
							pToys[playerid][i][toy_rx] = 0.0;
							pToys[playerid][i][toy_ry] = 0.0;
							pToys[playerid][i][toy_rz] = 0.0;
							pToys[playerid][i][toy_sx] = 1.0;
							pToys[playerid][i][toy_sy] = 1.0;
							pToys[playerid][i][toy_sz] = 1.0;
							
							if(IsPlayerAttachedObjectSlotUsed(playerid, i))
							{
								RemovePlayerAttachedObject(playerid, i);
							}
						}
						new string[128];
						mysql_format(g_SQL, string, sizeof(string), "DELETE FROM toys WHERE Owner = '%s'", AccountData[playerid][pName]);
						mysql_tquery(g_SQL, string);
						AccountData[playerid][PurchasedToy] = false;
						GameTextForPlayer(playerid, "~r~~h~All Toy Reset!~y~!", 3000, 4);
					}
				}
			}
		}
		return 1;
	}
	if(dialogid == DialogToyEdit)
	{
		new id = AccountData[playerid][toySelected];
		if(response)
		{
			switch(listitem)
			{
				case 0: // Edit PC
				{
					if(EditingWeapon[playerid]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are in editing mode!");

					if(IsPlayerAttachedObjectSlotUsed(playerid, id))
					{
						EditAttachedObject(playerid, id);
					}
					else ShowTDN(playerid, NOTIFICATION_ERROR, "Toys not attached!");
				}
				case 1: // Edit Android
				{
					ShowTDToys(playerid);
				}
				case 2: // change bone
				{
					ShowPlayerDialog(playerid, DIALOG_TOYPOSISI, DIALOG_STYLE_LIST, ""TCRP"Nexus City"WHITE"- Change Bone Position",
					"Spine\
					\n"GRAY"Head\
					\nLeft Upper Arm\
					\n"GRAY"Right Upper Arm\
					\nLeft Hand\
					\n"GRAY"Right Hand\
					\nLeft Thigh\
					\n"GRAY"Right Thigh\
					\nLeft Foot\
					\n"GRAY"Right Foot\
					\nRight Calf\
					\n"GRAY"Left Calf\
					\nLeft Forearm\
					\n"GRAY"Right Forearm\
					\nLeft Clavicle\
					\n"GRAY"Right Clavicle\
					\nNeck\
					\n"GRAY"Jaw", "Select", "Cancel");
				}
				case 3:
				{
					new mstr[128];
					format(mstr, sizeof mstr, ""WHITE"Position X (current): %f\n"YELLOW"(Enter new Position X):", pToys[playerid][AccountData[playerid][toySelected]][toy_x]);
					ShowPlayerDialog(playerid, DIALOG_TOYPOSX, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Edit Position X", mstr, "Edit", "Cancel");
				}
				case 4:
				{
					new mstr[128];
					format(mstr, sizeof mstr, ""WHITE"Position Y (current): %f\n"YELLOW"(Enter new Position Y):", pToys[playerid][AccountData[playerid][toySelected]][toy_y]);
					ShowPlayerDialog(playerid, DIALOG_TOYPOSY, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Edit Position Y", mstr, "Edit", "Cancel");
				}
				case 5:
				{
					new mstr[128];
					format(mstr, sizeof mstr, ""WHITE"Position Z (current): %f\n"YELLOW"(Enter new Position Z):", pToys[playerid][AccountData[playerid][toySelected]][toy_z]);
					ShowPlayerDialog(playerid, DIALOG_TOYPOSZ, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Edit Position Z", mstr, "Edit", "Cancel");
				}
				case 6:
				{
					new mstr[128];
					format(mstr, sizeof mstr, ""WHITE"Rotation X (current): %f\n"YELLOW"(Enter new Rotation X):", pToys[playerid][AccountData[playerid][toySelected]][toy_rx]);
					ShowPlayerDialog(playerid, DIALOG_TOYPOSRX, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Edit Rotation X", mstr, "Edit", "Cancel");
				}
				case 7:
				{
					new mstr[128];
					format(mstr, sizeof mstr, ""WHITE"Rotation Y (current): %f\n"YELLOW"(Enter new Rotation Y):", pToys[playerid][AccountData[playerid][toySelected]][toy_ry]);
					ShowPlayerDialog(playerid, DIALOG_TOYPOSRY, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Edit Rotation Y", mstr, "Edit", "Cancel");
				}
				case 8:
				{
					new mstr[128];
					format(mstr, sizeof mstr, ""WHITE"Rotation Z (current): %f\n"YELLOW"(Enter new Rotation Z):", pToys[playerid][AccountData[playerid][toySelected]][toy_rz]);
					ShowPlayerDialog(playerid, DIALOG_TOYPOSRZ, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Edit Rotation Z", mstr, "Edit", "Cancel");
				}
				case 9:
				{
					new mstr[128];
					format(mstr, sizeof mstr, ""WHITE"Scale X (current): %f\n"YELLOW"(Enter new Scale X):", pToys[playerid][AccountData[playerid][toySelected]][toy_sx]);
					ShowPlayerDialog(playerid, DIALOG_TOYPOSSX, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Edit Scale X", mstr, "Edit", "Cancel");
				}
				case 10:
				{
					new mstr[128];
					format(mstr, sizeof mstr, ""WHITE"Scale Y (current): %f\n"YELLOW"(Enter new Scale Y):", pToys[playerid][AccountData[playerid][toySelected]][toy_sy]);
					ShowPlayerDialog(playerid, DIALOG_TOYPOSSY, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Edit Scale Y", mstr, "Edit", "Cancel");
				}
				case 11:
				{
					new mstr[128];
					format(mstr, sizeof mstr, ""WHITE"Scale Z (current): %f\n"YELLOW"(Enter new Scale Z):", pToys[playerid][AccountData[playerid][toySelected]][toy_sz]);
					ShowPlayerDialog(playerid, DIALOG_TOYPOSSZ, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Edit Scale Z", mstr, "Edit", "Cancel");
				}
				case 12: // remove toy
				{
					if(IsPlayerAttachedObjectSlotUsed(playerid, AccountData[playerid][toySelected]))
					{
						RemovePlayerAttachedObject(playerid, AccountData[playerid][toySelected]);
					}
					pToys[playerid][AccountData[playerid][toySelected]][toy_model] = 0;
					ShowTDN(playerid, NOTIFICATION_SUKSES, "Successfully removed Accessory");
					SetPVarInt(playerid, "UpdatedToy", 1);
					TogglePlayerControllable(playerid, true);
				}
				case 13:
				{
					if(pToys[playerid][AccountData[playerid][toySelected]][toy_status] == 1)
					{
						if(IsPlayerAttachedObjectSlotUsed(playerid, AccountData[playerid][toySelected]))
						{
							RemovePlayerAttachedObject(playerid, AccountData[playerid][toySelected]);
						}
						pToys[playerid][AccountData[playerid][toySelected]][toy_status] = 0;
						ShowTDN(playerid, NOTIFICATION_INFO, "Toy has been hidden!");
					}
					else
					{
						SetPlayerAttachedObject(playerid,
							AccountData[playerid][toySelected],
							pToys[playerid][AccountData[playerid][toySelected]][toy_model],
							pToys[playerid][AccountData[playerid][toySelected]][toy_bone],
							pToys[playerid][AccountData[playerid][toySelected]][toy_x],
							pToys[playerid][AccountData[playerid][toySelected]][toy_y],
							pToys[playerid][AccountData[playerid][toySelected]][toy_z],
							pToys[playerid][AccountData[playerid][toySelected]][toy_rx],
							pToys[playerid][AccountData[playerid][toySelected]][toy_ry],
							pToys[playerid][AccountData[playerid][toySelected]][toy_rz],
							pToys[playerid][AccountData[playerid][toySelected]][toy_sx],
							pToys[playerid][AccountData[playerid][toySelected]][toy_sy],
							pToys[playerid][AccountData[playerid][toySelected]][toy_sz]);

						SetPVarInt(playerid, "UpdatedToy", 1);
						pToys[playerid][AccountData[playerid][toySelected]][toy_status] = 1;
						ShowTDN(playerid, NOTIFICATION_INFO, "Toy has been shown!");
					}
				}
				case 14:	//share toy pos
				{
					SendNearbyMessage(playerid, 10.0, -1, ""VERONA_ARWIN"[Coordinates By %s] "WHITE_E"PosX: %.3f | PosY: %.3f | PosZ: %.3f | PosRX: %.3f | PosRY: %.3f | PosRZ: %.3f",
					AccountData[playerid][pName], pToys[playerid][AccountData[playerid][toySelected]][toy_x], pToys[playerid][AccountData[playerid][toySelected]][toy_y], pToys[playerid][AccountData[playerid][toySelected]][toy_z],
					pToys[playerid][AccountData[playerid][toySelected]][toy_rx], pToys[playerid][AccountData[playerid][toySelected]][toy_ry], pToys[playerid][AccountData[playerid][toySelected]][toy_rz]);
				}
			}
		}
		else
		{
			new string[350];
			if(pToys[playerid][0][toy_model] == 0)
			{
				strcat(string, ""WHITE"Hat/Helmet\n");
			}
			else strcat(string, ""WHITE"Hat/Helmet\n");

			if(pToys[playerid][1][toy_model] == 0)
			{
				strcat(string, ""VERONA_ARWIN"Glasses\n");
			}
			else strcat(string, ""VERONA_ARWIN"Glasses\n");

			if(pToys[playerid][2][toy_model] == 0)
			{
				strcat(string, ""WHITE"Accessories\n");
			}
			else strcat(string, ""WHITE"Accessories\n");

			if(pToys[playerid][3][toy_model] == 0)
			{
				strcat(string, ""VERONA_ARWIN"Bag/Suitcase\n");
			}
			else strcat(string, ""VERONA_ARWIN"Bag/Suitcase\n");

			ShowPlayerDialog(playerid, DIALOG_TOY, DIALOG_STYLE_LIST, ""TCRP"Nexus City "WHITE"- Edit Fashion", string, "Select", "Cancel");
		}
		return 1;
	}
	if(dialogid == DIALOG_TOYEDIT_ANDROID)
	{
		if(response)
		{
			switch(listitem)
			{
				case 0: //Pos X
				{
					new mstr[128];
					format(mstr, sizeof(mstr), ""WHITE_E"Current Toy PosX: %f\nInput new Toy PosX:(Float)", pToys[playerid][AccountData[playerid][toySelected]][toy_x]);
					ShowPlayerDialog(playerid, DIALOG_TOYPOSX, DIALOG_STYLE_INPUT, "Toy PosX", mstr, "Edit", "Cancel");
				}
				case 1: //Pos Y
				{
					new mstr[128];
					format(mstr, sizeof(mstr), ""WHITE_E"Current Toy PosY: %f\nInput new Toy PosY:(Float)", pToys[playerid][AccountData[playerid][toySelected]][toy_y]);
					ShowPlayerDialog(playerid, DIALOG_TOYPOSY, DIALOG_STYLE_INPUT, "Toy PosY", mstr, "Edit", "Cancel");
				}
				case 2: //Pos Z
				{
					new mstr[128];
					format(mstr, sizeof(mstr), ""WHITE_E"Current Toy PosZ: %f\nInput new Toy PosZ:(Float)", pToys[playerid][AccountData[playerid][toySelected]][toy_z]);
					ShowPlayerDialog(playerid, DIALOG_TOYPOSZ, DIALOG_STYLE_INPUT, "Toy PosZ", mstr, "Edit", "Cancel");
				}
				case 3: //Pos RX
				{
					new mstr[128];
					format(mstr, sizeof(mstr), ""WHITE_E"Current Toy PosRX: %f\nInput new Toy PosRX:(Float)", pToys[playerid][AccountData[playerid][toySelected]][toy_rx]);
					ShowPlayerDialog(playerid, DIALOG_TOYPOSRX, DIALOG_STYLE_INPUT, "Toy PosRX", mstr, "Edit", "Cancel");
				}
				case 4: //Pos RY
				{
					new mstr[128];
					format(mstr, sizeof(mstr), ""WHITE_E"Current Toy PosRY: %f\nInput new Toy PosRY:(Float)", pToys[playerid][AccountData[playerid][toySelected]][toy_ry]);
					ShowPlayerDialog(playerid, DIALOG_TOYPOSRY, DIALOG_STYLE_INPUT, "Toy PosRY", mstr, "Edit", "Cancel");
				}
				case 5: //Pos RZ
				{
					new mstr[128];
					format(mstr, sizeof(mstr), ""WHITE_E"Current Toy PosRZ: %f\nInput new Toy PosRZ:(Float)", pToys[playerid][AccountData[playerid][toySelected]][toy_rz]);
					ShowPlayerDialog(playerid, DIALOG_TOYPOSRZ, DIALOG_STYLE_INPUT, "Toy PosRZ", mstr, "Edit", "Cancel");
				}
				case 6: //Pos ScaleX
				{
					new mstr[128];
					format(mstr, sizeof(mstr), ""WHITE_E"Current Toy ScaleX: %f\nInput new Toy ScaleX:(Float)", pToys[playerid][AccountData[playerid][toySelected]][toy_sx]);
					ShowPlayerDialog(playerid, DIALOG_TOYPOSSX, DIALOG_STYLE_INPUT, "Toy ScaleX", mstr, "Edit", "Cancel");
				}
				case 7: //Pos ScaleY
				{
					new mstr[128];
					format(mstr, sizeof(mstr), ""WHITE_E"Current Toy ScaleY: %f\nInput new Toy ScaleY:(Float)", pToys[playerid][AccountData[playerid][toySelected]][toy_sy]);
					ShowPlayerDialog(playerid, DIALOG_TOYPOSSY, DIALOG_STYLE_INPUT, "Toy ScaleY", mstr, "Edit", "Cancel");
				}
				case 8: //Pos ScaleZ
				{
					new mstr[128];
					format(mstr, sizeof(mstr), ""WHITE_E"Current Toy ScaleZ: %f\nInput new Toy ScaleZ:(Float)", pToys[playerid][AccountData[playerid][toySelected]][toy_sz]);
					ShowPlayerDialog(playerid, DIALOG_TOYPOSSZ, DIALOG_STYLE_INPUT, "Toy ScaleZ", mstr, "Edit", "Cancel");
				}
			}
		}
		else
		{
			new string[512];
			format(string, sizeof(string), ""dot"Edit Toy Position(PC Only)\n"dot"Edit Toy Coordinate(Android)\n"dot"Change Bone\n"dot""GREY_E"Remove Toy\n"dot"Share Toy Pos");
			ShowPlayerDialog(playerid, DIALOG_TOYEDIT, DIALOG_STYLE_LIST, ""WHITE_E"Player Toys", string, "Select", "Cancel");
		}
	}
	if(dialogid == DIALOG_TOYPOSISI)
	{
		if(response)
		{
			listitem++;
			pToys[playerid][AccountData[playerid][toySelected]][toy_bone] = listitem;
			if(IsPlayerAttachedObjectSlotUsed(playerid, AccountData[playerid][toySelected]))
			{
				RemovePlayerAttachedObject(playerid, AccountData[playerid][toySelected]);
			}
			listitem = AccountData[playerid][toySelected];
			SetPlayerAttachedObject(playerid,
					listitem,
					pToys[playerid][listitem][toy_model],
					pToys[playerid][listitem][toy_bone],
					pToys[playerid][listitem][toy_x],
					pToys[playerid][listitem][toy_y],
					pToys[playerid][listitem][toy_z],
					pToys[playerid][listitem][toy_rx],
					pToys[playerid][listitem][toy_ry],
					pToys[playerid][listitem][toy_rz],
					pToys[playerid][listitem][toy_sx],
					pToys[playerid][listitem][toy_sy],
					pToys[playerid][listitem][toy_sz]);
			ShowTDN(playerid, NOTIFICATION_SUKSES, "You have successfully changed the bone of that fashion!");
			// GameTextForPlayer(playerid, "~g~~h~Bone Changed~y~!", 3000, 4);
			SetPVarInt(playerid, "UpdatedToy", 1);
		}
		return 1;
	}
	if(dialogid == DIALOG_TOYPOSISIBUY)
	{
		if(response)
		{
			listitem++;
			pToys[playerid][AccountData[playerid][toySelected]][toy_bone] = listitem;
			SetPlayerAttachedObject(playerid, AccountData[playerid][toySelected], pToys[playerid][AccountData[playerid][toySelected]][toy_model], listitem);
			if(AccountData[playerid][PurchasedToy] == false)
			{
				new query[255];
				mysql_format(g_SQL, query, sizeof(query), "INSERT INTO `toys` (`Owner`) VALUES ('%s')" , AccountData[playerid][pName]);
				mysql_tquery(g_SQL, query);
			}
			
			MySQL_SavePlayerToys(playerid);
		}
		return 1;
	}
	if(dialogid == DIALOG_TOYPOSX)
	{
		if(response)
		{
			new Float:posisi = floatstr(inputtext);

			SetPlayerAttachedObject(playerid,
				AccountData[playerid][toySelected],
				pToys[playerid][AccountData[playerid][toySelected]][toy_model],
				pToys[playerid][AccountData[playerid][toySelected]][toy_bone],
				posisi,
				pToys[playerid][AccountData[playerid][toySelected]][toy_y],
				pToys[playerid][AccountData[playerid][toySelected]][toy_z],
				pToys[playerid][AccountData[playerid][toySelected]][toy_rx],
				pToys[playerid][AccountData[playerid][toySelected]][toy_ry],
				pToys[playerid][AccountData[playerid][toySelected]][toy_rz],
				pToys[playerid][AccountData[playerid][toySelected]][toy_sx],
				pToys[playerid][AccountData[playerid][toySelected]][toy_sy],
				pToys[playerid][AccountData[playerid][toySelected]][toy_sz]);
			
			pToys[playerid][AccountData[playerid][toySelected]][toy_x] = posisi;
			SetPVarInt(playerid, "UpdatedToy", 1);
			//MySQL_SavePlayerToys(playerid);

			new minsty[612];
			if(AccountData[playerid][toySelected] == 0)
			{
				minsty = "Hat/Helmet";
			}
			else if(AccountData[playerid][toySelected] == 1)
			{
				minsty = "Glasses";
			}
			else if(AccountData[playerid][toySelected] == 2)
			{
				minsty = "Accessories";
			}
			else if(AccountData[playerid][toySelected] == 3)
			{
				minsty = "Bag/Suitcase";
			}
			new string[1800], toys[128];
			format(toys, sizeof(toys), ""TCRP"Nexus City"WHITE" - Edit Fashion (%s)", minsty);
			format(string, sizeof string, "Setting\tParameter\n");
			format(string, sizeof string, "%s"WHITE"Edit Position\t(PC Only)\n", string);
			format(string, sizeof string, "%s"VERONA_ARWIN"Edit Position\t(Android Only)\n", string);
			format(string, sizeof string, "%s"WHITE"Change Bone Position\t(Bone)\n", string);
			format(string, sizeof string, "%s"VERONA_ARWIN"Position X:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_x]);
			format(string, sizeof string, "%s"WHITE"Position Y:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_y]);
			format(string, sizeof string, "%s"VERONA_ARWIN"Position Z:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_z]);
			format(string, sizeof string, "%s"WHITE"Rotation X:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_rx]);
			format(string, sizeof string, "%s"VERONA_ARWIN"Rotation Y:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_ry]);
			format(string, sizeof string, "%s"WHITE"Rotation Z:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_rz]);
			format(string, sizeof string, "%s"VERONA_ARWIN"Scale X:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_sx]);
			format(string, sizeof string, "%s"WHITE"Scale Y:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_sy]);
			format(string, sizeof string, "%s"VERONA_ARWIN"Scale Z:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_sz]);
			format(string, sizeof string, "%s"WHITE"Delete\t(Select if you want to permanently delete)\n", string);
			format(string, sizeof string, "%s"VERONA_ARWIN"Hide\t(If you want to hide it)\n", string);
			ShowPlayerDialog(playerid, DialogToyEdit, DIALOG_STYLE_TABLIST_HEADERS, toys, string, "Select", "Cancel");
		}
	}
	if(dialogid == DIALOG_TOYPOSY)
	{
		if(response)
		{
			new Float:posisi = floatstr(inputtext);
			
			SetPlayerAttachedObject(playerid,
				AccountData[playerid][toySelected],
				pToys[playerid][AccountData[playerid][toySelected]][toy_model],
				pToys[playerid][AccountData[playerid][toySelected]][toy_bone],
				pToys[playerid][AccountData[playerid][toySelected]][toy_x],
				posisi,
				pToys[playerid][AccountData[playerid][toySelected]][toy_z],
				pToys[playerid][AccountData[playerid][toySelected]][toy_rx],
				pToys[playerid][AccountData[playerid][toySelected]][toy_ry],
				pToys[playerid][AccountData[playerid][toySelected]][toy_rz],
				pToys[playerid][AccountData[playerid][toySelected]][toy_sx],
				pToys[playerid][AccountData[playerid][toySelected]][toy_sy],
				pToys[playerid][AccountData[playerid][toySelected]][toy_sz]);
			
			pToys[playerid][AccountData[playerid][toySelected]][toy_y] = posisi;
			SetPVarInt(playerid, "UpdatedToy", 1);
			//MySQL_SavePlayerToys(playerid);
			
			new minsty[612];
			if(AccountData[playerid][toySelected] == 0)
			{
				minsty = "Hat/Helmet";
			}
			else if(AccountData[playerid][toySelected] == 1)
			{
				minsty = "Glasses";
			}
			else if(AccountData[playerid][toySelected] == 2)
			{
				minsty = "Accessories";
			}
			else if(AccountData[playerid][toySelected] == 3)
			{
				minsty = "Bag/Suitcase";
			}
			new string[1800], toys[128];
			format(toys, sizeof(toys), ""TCRP"Nexus City"WHITE" - Edit Fashion (%s)", minsty);
			format(string, sizeof string, "Setting\tParameter\n");
			format(string, sizeof string, "%s"WHITE"Edit Position\t(PC Only)\n", string);
			format(string, sizeof string, "%s"VERONA_ARWIN"Edit Position\t(Android Only)\n", string);
			format(string, sizeof string, "%s"WHITE"Change Bone Position\t(Bone)\n", string);
			format(string, sizeof string, "%s"VERONA_ARWIN"Position X:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_x]);
			format(string, sizeof string, "%s"WHITE"Position Y:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_y]);
			format(string, sizeof string, "%s"VERONA_ARWIN"Position Z:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_z]);
			format(string, sizeof string, "%s"WHITE"Rotation X:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_rx]);
			format(string, sizeof string, "%s"VERONA_ARWIN"Rotation Y:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_ry]);
			format(string, sizeof string, "%s"WHITE"Rotation Z:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_rz]);
			format(string, sizeof string, "%s"VERONA_ARWIN"Scale X:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_sx]);
			format(string, sizeof string, "%s"WHITE"Scale Y:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_sy]);
			format(string, sizeof string, "%s"VERONA_ARWIN"Scale Z:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_sz]);
			format(string, sizeof string, "%s"WHITE"Delete\t(Select if you want to permanently delete)\n", string);
			format(string, sizeof string, "%s"VERONA_ARWIN"Hide\t(If you want to hide it)\n", string);
			ShowPlayerDialog(playerid, DialogToyEdit, DIALOG_STYLE_TABLIST_HEADERS, toys, string, "Select", "Cancel");
		}
	}
	if(dialogid == DIALOG_TOYPOSZ)
	{
		if(response)
		{
			new Float:posisi = floatstr(inputtext);
			
			SetPlayerAttachedObject(playerid,
				AccountData[playerid][toySelected],
				pToys[playerid][AccountData[playerid][toySelected]][toy_model],
				pToys[playerid][AccountData[playerid][toySelected]][toy_bone],
				pToys[playerid][AccountData[playerid][toySelected]][toy_x],
				pToys[playerid][AccountData[playerid][toySelected]][toy_y],
				posisi,
				pToys[playerid][AccountData[playerid][toySelected]][toy_rx],
				pToys[playerid][AccountData[playerid][toySelected]][toy_ry],
				pToys[playerid][AccountData[playerid][toySelected]][toy_rz],
				pToys[playerid][AccountData[playerid][toySelected]][toy_sx],
				pToys[playerid][AccountData[playerid][toySelected]][toy_sy],
				pToys[playerid][AccountData[playerid][toySelected]][toy_sz]);
			
			pToys[playerid][AccountData[playerid][toySelected]][toy_z] = posisi;
			SetPVarInt(playerid, "UpdatedToy", 1);
			//MySQL_SavePlayerToys(playerid);
			
			new minsty[612];
			if(AccountData[playerid][toySelected] == 0)
			{
				minsty = "Hat/Helmet";
			}
			else if(AccountData[playerid][toySelected] == 1)
			{
				minsty = "Glasses";
			}
			else if(AccountData[playerid][toySelected] == 2)
			{
				minsty = "Accessories";
			}
			else if(AccountData[playerid][toySelected] == 3)
			{
				minsty = "Bag/Suitcase";
			}
			new string[1800], toys[128];
			format(toys, sizeof(toys), ""TCRP"Nexus City"WHITE" - Edit Fashion (%s)", minsty);
			format(string, sizeof string, "Setting\tParameter\n");
			format(string, sizeof string, "%s"WHITE"Edit Position\t(PC Only)\n", string);
			format(string, sizeof string, "%s"VERONA_ARWIN"Edit Position\t(Android Only)\n", string);
			format(string, sizeof string, "%s"WHITE"Change Bone Position\t(Bone)\n", string);
			format(string, sizeof string, "%s"VERONA_ARWIN"Position X:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_x]);
			format(string, sizeof string, "%s"WHITE"Position Y:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_y]);
			format(string, sizeof string, "%s"VERONA_ARWIN"Position Z:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_z]);
			format(string, sizeof string, "%s"WHITE"Rotation X:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_rx]);
			format(string, sizeof string, "%s"VERONA_ARWIN"Rotation Y:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_ry]);
			format(string, sizeof string, "%s"WHITE"Rotation Z:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_rz]);
			format(string, sizeof string, "%s"VERONA_ARWIN"Scale X:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_sx]);
			format(string, sizeof string, "%s"WHITE"Scale Y:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_sy]);
			format(string, sizeof string, "%s"VERONA_ARWIN"Scale Z:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_sz]);
			format(string, sizeof string, "%s"WHITE"Delete\t(Select if you want to permanently delete)\n", string);
			format(string, sizeof string, "%s"VERONA_ARWIN"Hide\t(If you want to hide it)\n", string);
			ShowPlayerDialog(playerid, DialogToyEdit, DIALOG_STYLE_TABLIST_HEADERS, toys, string, "Select", "Cancel");
		}
	}
	if(dialogid == DIALOG_TOYPOSRX)
	{
		if(response)
		{
			new Float:posisi = floatstr(inputtext);
			
			SetPlayerAttachedObject(playerid,
				AccountData[playerid][toySelected],
				pToys[playerid][AccountData[playerid][toySelected]][toy_model],
				pToys[playerid][AccountData[playerid][toySelected]][toy_bone],
				pToys[playerid][AccountData[playerid][toySelected]][toy_x],
				pToys[playerid][AccountData[playerid][toySelected]][toy_y],
				pToys[playerid][AccountData[playerid][toySelected]][toy_z],
				posisi,
				pToys[playerid][AccountData[playerid][toySelected]][toy_ry],
				pToys[playerid][AccountData[playerid][toySelected]][toy_rz],
				pToys[playerid][AccountData[playerid][toySelected]][toy_sx],
				pToys[playerid][AccountData[playerid][toySelected]][toy_sy],
				pToys[playerid][AccountData[playerid][toySelected]][toy_sz]);
			
			pToys[playerid][AccountData[playerid][toySelected]][toy_rx] = posisi;
			SetPVarInt(playerid, "UpdatedToy", 1);
			//MySQL_SavePlayerToys(playerid);
			
			new minsty[612];
			if(AccountData[playerid][toySelected] == 0)
			{
				minsty = "Hat/Helmet";
			}
			else if(AccountData[playerid][toySelected] == 1)
			{
				minsty = "Glasses";
			}
			else if(AccountData[playerid][toySelected] == 2)
			{
				minsty = "Accessories";
			}
			else if(AccountData[playerid][toySelected] == 3)
			{
				minsty = "Bag/Suitcase";
			}
			new string[1800], toys[128];
			format(toys, sizeof(toys), ""TCRP"Nexus City"WHITE" - Edit Fashion (%s)", minsty);
			format(string, sizeof string, "Setting\tParameter\n");
			format(string, sizeof string, "%s"WHITE"Edit Position\t(PC Only)\n", string);
			format(string, sizeof string, "%s"VERONA_ARWIN"Edit Position\t(Android Only)\n", string);
			format(string, sizeof string, "%s"WHITE"Change Bone Position\t(Bone)\n", string);
			format(string, sizeof string, "%s"VERONA_ARWIN"Position X:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_x]);
			format(string, sizeof string, "%s"WHITE"Position Y:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_y]);
			format(string, sizeof string, "%s"VERONA_ARWIN"Position Z:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_z]);
			format(string, sizeof string, "%s"WHITE"Rotation X:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_rx]);
			format(string, sizeof string, "%s"VERONA_ARWIN"Rotation Y:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_ry]);
			format(string, sizeof string, "%s"WHITE"Rotation Z:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_rz]);
			format(string, sizeof string, "%s"VERONA_ARWIN"Scale X:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_sx]);
			format(string, sizeof string, "%s"WHITE"Scale Y:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_sy]);
			format(string, sizeof string, "%s"VERONA_ARWIN"Scale Z:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_sz]);
			format(string, sizeof string, "%s"WHITE"Delete\t(Select if you want to permanently delete)\n", string);
			format(string, sizeof string, "%s"VERONA_ARWIN"Hide\t(If you want to hide it)\n", string);
			ShowPlayerDialog(playerid, DialogToyEdit, DIALOG_STYLE_TABLIST_HEADERS, toys, string, "Select", "Cancel");
		}
	}
	if(dialogid == DIALOG_TOYPOSRY)
	{
		if(response)
		{
			new Float:posisi = floatstr(inputtext);
			
			SetPlayerAttachedObject(playerid,
				AccountData[playerid][toySelected],
				pToys[playerid][AccountData[playerid][toySelected]][toy_model],
				pToys[playerid][AccountData[playerid][toySelected]][toy_bone],
				pToys[playerid][AccountData[playerid][toySelected]][toy_x],
				pToys[playerid][AccountData[playerid][toySelected]][toy_y],
				pToys[playerid][AccountData[playerid][toySelected]][toy_z],
				pToys[playerid][AccountData[playerid][toySelected]][toy_rx],
				posisi,
				pToys[playerid][AccountData[playerid][toySelected]][toy_rz],
				pToys[playerid][AccountData[playerid][toySelected]][toy_sx],
				pToys[playerid][AccountData[playerid][toySelected]][toy_sy],
				pToys[playerid][AccountData[playerid][toySelected]][toy_sz]);
			
			pToys[playerid][AccountData[playerid][toySelected]][toy_ry] = posisi;
			SetPVarInt(playerid, "UpdatedToy", 1);
			//MySQL_SavePlayerToys(playerid);
			
			new minsty[612];
			if(AccountData[playerid][toySelected] == 0)
			{
				minsty = "Hat/Helmet";
			}
			else if(AccountData[playerid][toySelected] == 1)
			{
				minsty = "Glasses";
			}
			else if(AccountData[playerid][toySelected] == 2)
			{
				minsty = "Accessories";
			}
			else if(AccountData[playerid][toySelected] == 3)
			{
				minsty = "Bag/Suitcase";
			}
			new string[1800], toys[128];
			format(toys, sizeof(toys), ""TCRP"Nexus City"WHITE" - Edit Fashion (%s)", minsty);
			format(string, sizeof string, "Setting\tParameter\n");
			format(string, sizeof string, "%s"WHITE"Edit Position\t(PC Only)\n", string);
			format(string, sizeof string, "%s"VERONA_ARWIN"Edit Position\t(Android Only)\n", string);
			format(string, sizeof string, "%s"WHITE"Change Bone Position\t(Bone)\n", string);
			format(string, sizeof string, "%s"VERONA_ARWIN"Position X:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_x]);
			format(string, sizeof string, "%s"WHITE"Position Y:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_y]);
			format(string, sizeof string, "%s"VERONA_ARWIN"Position Z:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_z]);
			format(string, sizeof string, "%s"WHITE"Rotation X:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_rx]);
			format(string, sizeof string, "%s"VERONA_ARWIN"Rotation Y:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_ry]);
			format(string, sizeof string, "%s"WHITE"Rotation Z:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_rz]);
			format(string, sizeof string, "%s"VERONA_ARWIN"Scale X:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_sx]);
			format(string, sizeof string, "%s"WHITE"Scale Y:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_sy]);
			format(string, sizeof string, "%s"VERONA_ARWIN"Scale Z:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_sz]);
			format(string, sizeof string, "%s"WHITE"Delete\t(Select if you want to permanently delete)\n", string);
			format(string, sizeof string, "%s"VERONA_ARWIN"Hide\t(If you want to hide it)\n", string);
			ShowPlayerDialog(playerid, DialogToyEdit, DIALOG_STYLE_TABLIST_HEADERS, toys, string, "Select", "Cancel");
		}
	}
	if(dialogid == DIALOG_TOYPOSRZ)
	{
		if(response)
		{
			new Float:posisi = floatstr(inputtext);
			
			SetPlayerAttachedObject(playerid,
				AccountData[playerid][toySelected],
				pToys[playerid][AccountData[playerid][toySelected]][toy_model],
				pToys[playerid][AccountData[playerid][toySelected]][toy_bone],
				pToys[playerid][AccountData[playerid][toySelected]][toy_x],
				pToys[playerid][AccountData[playerid][toySelected]][toy_y],
				pToys[playerid][AccountData[playerid][toySelected]][toy_z],
				pToys[playerid][AccountData[playerid][toySelected]][toy_rx],
				pToys[playerid][AccountData[playerid][toySelected]][toy_ry],
				posisi,
				pToys[playerid][AccountData[playerid][toySelected]][toy_sx],
				pToys[playerid][AccountData[playerid][toySelected]][toy_sy],
				pToys[playerid][AccountData[playerid][toySelected]][toy_sz]);
			
			pToys[playerid][AccountData[playerid][toySelected]][toy_rz] = posisi;
			SetPVarInt(playerid, "UpdatedToy", 1);
			//MySQL_SavePlayerToys(playerid);
			
			new minsty[612];
			if(AccountData[playerid][toySelected] == 0)
			{
				minsty = "Hat/Helmet";
			}
			else if(AccountData[playerid][toySelected] == 1)
			{
				minsty = "Glasses";
			}
			else if(AccountData[playerid][toySelected] == 2)
			{
				minsty = "Accessories";
			}
			else if(AccountData[playerid][toySelected] == 3)
			{
				minsty = "Bag/Suitcase";
			}
			new string[1800], toys[128];
			format(toys, sizeof(toys), ""TCRP"Nexus City"WHITE" - Edit Fashion (%s)", minsty);
			format(string, sizeof string, "Setting\tParameter\n");
			format(string, sizeof string, "%s"WHITE"Edit Position\t(PC Only)\n", string);
			format(string, sizeof string, "%s"VERONA_ARWIN"Edit Position\t(Android Only)\n", string);
			format(string, sizeof string, "%s"WHITE"Change Bone Position\t(Bone)\n", string);
			format(string, sizeof string, "%s"VERONA_ARWIN"Position X:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_x]);
			format(string, sizeof string, "%s"WHITE"Position Y:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_y]);
			format(string, sizeof string, "%s"VERONA_ARWIN"Position Z:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_z]);
			format(string, sizeof string, "%s"WHITE"Rotation X:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_rx]);
			format(string, sizeof string, "%s"VERONA_ARWIN"Rotation Y:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_ry]);
			format(string, sizeof string, "%s"WHITE"Rotation Z:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_rz]);
			format(string, sizeof string, "%s"VERONA_ARWIN"Scale X:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_sx]);
			format(string, sizeof string, "%s"WHITE"Scale Y:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_sy]);
			format(string, sizeof string, "%s"VERONA_ARWIN"Scale Z:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_sz]);
			format(string, sizeof string, "%s"WHITE"Delete\t(Select if you want to permanently delete)\n", string);
			format(string, sizeof string, "%s"VERONA_ARWIN"Hide\t(If you want to hide it)\n", string);
			ShowPlayerDialog(playerid, DialogToyEdit, DIALOG_STYLE_TABLIST_HEADERS, toys, string, "Select", "Cancel");
		}
		
	}
	if(dialogid == DIALOG_TOYPOSSX)
	{
		if(response)
		{
			new Float:posisi = floatstr(inputtext);
			
			SetPlayerAttachedObject(playerid,
				AccountData[playerid][toySelected],
				pToys[playerid][AccountData[playerid][toySelected]][toy_model],
				pToys[playerid][AccountData[playerid][toySelected]][toy_bone],
				pToys[playerid][AccountData[playerid][toySelected]][toy_x],
				pToys[playerid][AccountData[playerid][toySelected]][toy_y],
				pToys[playerid][AccountData[playerid][toySelected]][toy_z],
				pToys[playerid][AccountData[playerid][toySelected]][toy_rx],
				pToys[playerid][AccountData[playerid][toySelected]][toy_ry],
				pToys[playerid][AccountData[playerid][toySelected]][toy_rz],
				posisi,
				pToys[playerid][AccountData[playerid][toySelected]][toy_sy],
				pToys[playerid][AccountData[playerid][toySelected]][toy_sz]);
			
			pToys[playerid][AccountData[playerid][toySelected]][toy_sx] = posisi;
			SetPVarInt(playerid, "UpdatedToy", 1);
			//MySQL_SavePlayerToys(playerid);
			
			new minsty[612];
			if(AccountData[playerid][toySelected] == 0)
			{
				minsty = "Hat/Helmet";
			}
			else if(AccountData[playerid][toySelected] == 1)
			{
				minsty = "Glasses";
			}
			else if(AccountData[playerid][toySelected] == 2)
			{
				minsty = "Accessories";
			}
			else if(AccountData[playerid][toySelected] == 3)
			{
				minsty = "Bag/Suitcase";
			}
			new string[1800], toys[128];
			format(toys, sizeof(toys), ""TCRP"Nexus City"WHITE" - Edit Fashion (%s)", minsty);
			format(string, sizeof string, "Setting\tParameter\n");
			format(string, sizeof string, "%s"WHITE"Edit Position\t(PC Only)\n", string);
			format(string, sizeof string, "%s"VERONA_ARWIN"Edit Position\t(Android Only)\n", string);
			format(string, sizeof string, "%s"WHITE"Change Bone Position\t(Bone)\n", string);
			format(string, sizeof string, "%s"VERONA_ARWIN"Position X:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_x]);
			format(string, sizeof string, "%s"WHITE"Position Y:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_y]);
			format(string, sizeof string, "%s"VERONA_ARWIN"Position Z:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_z]);
			format(string, sizeof string, "%s"WHITE"Rotation X:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_rx]);
			format(string, sizeof string, "%s"VERONA_ARWIN"Rotation Y:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_ry]);
			format(string, sizeof string, "%s"WHITE"Rotation Z:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_rz]);
			format(string, sizeof string, "%s"VERONA_ARWIN"Scale X:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_sx]);
			format(string, sizeof string, "%s"WHITE"Scale Y:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_sy]);
			format(string, sizeof string, "%s"VERONA_ARWIN"Scale Z:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_sz]);
			format(string, sizeof string, "%s"WHITE"Delete\t(Select if you want to permanently delete)\n", string);
			format(string, sizeof string, "%s"VERONA_ARWIN"Hide\t(If you want to hide it)\n", string);
			ShowPlayerDialog(playerid, DialogToyEdit, DIALOG_STYLE_TABLIST_HEADERS, toys, string, "Select", "Cancel");
		}
	}
	if(dialogid == DIALOG_TOYPOSSY)
	{
		if(response)
		{
			new Float:posisi = floatstr(inputtext);
			
			SetPlayerAttachedObject(playerid,
				AccountData[playerid][toySelected],
				pToys[playerid][AccountData[playerid][toySelected]][toy_model],
				pToys[playerid][AccountData[playerid][toySelected]][toy_bone],
				pToys[playerid][AccountData[playerid][toySelected]][toy_x],
				pToys[playerid][AccountData[playerid][toySelected]][toy_y],
				pToys[playerid][AccountData[playerid][toySelected]][toy_z],
				pToys[playerid][AccountData[playerid][toySelected]][toy_rx],
				pToys[playerid][AccountData[playerid][toySelected]][toy_ry],
				pToys[playerid][AccountData[playerid][toySelected]][toy_rz],
				pToys[playerid][AccountData[playerid][toySelected]][toy_sx],
				posisi,
				pToys[playerid][AccountData[playerid][toySelected]][toy_sz]);
			
			pToys[playerid][AccountData[playerid][toySelected]][toy_sy] = posisi;
			SetPVarInt(playerid, "UpdatedToy", 1);
			//MySQL_SavePlayerToys(playerid);
			
			new minsty[612];
			if(AccountData[playerid][toySelected] == 0)
			{
				minsty = "Hat/Helmet";
			}
			else if(AccountData[playerid][toySelected] == 1)
			{
				minsty = "Glasses";
			}
			else if(AccountData[playerid][toySelected] == 2)
			{
				minsty = "Accessories";
			}
			else if(AccountData[playerid][toySelected] == 3)
			{
				minsty = "Bag/Suitcase";
			}
			new string[1800], toys[128];
			format(toys, sizeof(toys), ""TCRP"Nexus City"WHITE" - Edit Fashion (%s)", minsty);
			format(string, sizeof string, "Setting\tParameter\n");
			format(string, sizeof string, "%s"WHITE"Edit Position\t(PC Only)\n", string);
			format(string, sizeof string, "%s"VERONA_ARWIN"Edit Position\t(Android Only)\n", string);
			format(string, sizeof string, "%s"WHITE"Change Bone Position\t(Bone)\n", string);
			format(string, sizeof string, "%s"VERONA_ARWIN"Position X:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_x]);
			format(string, sizeof string, "%s"WHITE"Position Y:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_y]);
			format(string, sizeof string, "%s"VERONA_ARWIN"Position Z:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_z]);
			format(string, sizeof string, "%s"WHITE"Rotation X:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_rx]);
			format(string, sizeof string, "%s"VERONA_ARWIN"Rotation Y:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_ry]);
			format(string, sizeof string, "%s"WHITE"Rotation Z:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_rz]);
			format(string, sizeof string, "%s"VERONA_ARWIN"Scale X:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_sx]);
			format(string, sizeof string, "%s"WHITE"Scale Y:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_sy]);
			format(string, sizeof string, "%s"VERONA_ARWIN"Scale Z:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_sz]);
			format(string, sizeof string, "%s"WHITE"Delete\t(Select if you want to permanently delete)\n", string);
			format(string, sizeof string, "%s"VERONA_ARWIN"Hide\t(If you want to hide it)\n", string);
			ShowPlayerDialog(playerid, DialogToyEdit, DIALOG_STYLE_TABLIST_HEADERS, toys, string, "Select", "Cancel");
		}
	}
	if(dialogid == DIALOG_TOYPOSSZ)
	{
		if(response)
		{
			new Float:posisi = floatstr(inputtext);
			
			SetPlayerAttachedObject(playerid,
				AccountData[playerid][toySelected],
				pToys[playerid][AccountData[playerid][toySelected]][toy_model],
				pToys[playerid][AccountData[playerid][toySelected]][toy_bone],
				pToys[playerid][AccountData[playerid][toySelected]][toy_x],
				pToys[playerid][AccountData[playerid][toySelected]][toy_y],
				pToys[playerid][AccountData[playerid][toySelected]][toy_z],
				pToys[playerid][AccountData[playerid][toySelected]][toy_rx],
				pToys[playerid][AccountData[playerid][toySelected]][toy_ry],
				pToys[playerid][AccountData[playerid][toySelected]][toy_rz],
				pToys[playerid][AccountData[playerid][toySelected]][toy_sx],
				pToys[playerid][AccountData[playerid][toySelected]][toy_sy],
				posisi);
			
			pToys[playerid][AccountData[playerid][toySelected]][toy_sz] = posisi;
			SetPVarInt(playerid, "UpdatedToy", 1);
			//MySQL_SavePlayerToys(playerid);
			
			new minsty[612];
			if(AccountData[playerid][toySelected] == 0)
			{
				minsty = "Hat/Helmet";
			}
			else if(AccountData[playerid][toySelected] == 1)
			{
				minsty = "Glasses";
			}
			else if(AccountData[playerid][toySelected] == 2)
			{
				minsty = "Accessories";
			}
			else if(AccountData[playerid][toySelected] == 3)
			{
				minsty = "Bag/Suitcase";
			}
			new string[1800], toys[128];
			format(toys, sizeof(toys), ""TCRP"Nexus City"WHITE" - Edit Fashion (%s)", minsty);
			format(string, sizeof string, "Setting\tParameter\n");
			format(string, sizeof string, "%s"WHITE"Edit Position\t(PC Only)\n", string);
			format(string, sizeof string, "%s"VERONA_ARWIN"Edit Position\t(Android Only)\n", string);
			format(string, sizeof string, "%s"WHITE"Change Bone Position\t(Bone)\n", string);
			format(string, sizeof string, "%s"VERONA_ARWIN"Position X:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_x]);
			format(string, sizeof string, "%s"WHITE"Position Y:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_y]);
			format(string, sizeof string, "%s"VERONA_ARWIN"Position Z:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_z]);
			format(string, sizeof string, "%s"WHITE"Rotation X:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_rx]);
			format(string, sizeof string, "%s"VERONA_ARWIN"Rotation Y:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_ry]);
			format(string, sizeof string, "%s"WHITE"Rotation Z:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_rz]);
			format(string, sizeof string, "%s"VERONA_ARWIN"Scale X:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_sx]);
			format(string, sizeof string, "%s"WHITE"Scale Y:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_sy]);
			format(string, sizeof string, "%s"VERONA_ARWIN"Scale Z:\t%f\n", string, pToys[playerid][AccountData[playerid][toySelected]][toy_sz]);
			format(string, sizeof string, "%s"WHITE"Delete\t(Select if you want to permanently delete)\n", string);
			format(string, sizeof string, "%s"VERONA_ARWIN"Hide\t(If you want to hide it)\n", string);
			ShowPlayerDialog(playerid, DialogToyEdit, DIALOG_STYLE_TABLIST_HEADERS, toys, string, "Select", "Cancel");
		}
	}
	if(dialogid == DIALOG_EDITBONE)
	{
		if(response)
		{
			new weaponid = EditingWeapon[playerid], weaponname[18], string[150];
	 
			GetWeaponName(weaponid, weaponname, sizeof(weaponname));
		   
			WeaponSettings[playerid][weaponid - 22][Bone] = listitem + 1;

			ShowTDN(playerid, NOTIFICATION_SUKSES, sprintf("Successfully changed bone position for %s", weaponname));
			// SendClientMessageEx(playerid, -1, ""GREEN"[!] "WHITE"You have successfully changed the bone of your %s.", weaponname);
		   
			mysql_format(g_SQL, string, sizeof(string), "INSERT INTO weaponsettings (Owner, WeaponID, Bone) VALUES ('%d', %d, %d) ON DUPLICATE KEY UPDATE Bone = VALUES(Bone)", AccountData[playerid][pID], weaponid, listitem + 1);
			mysql_tquery(g_SQL, string);
		}
		EditingWeapon[playerid] = 0;
	}
	if(dialogid == DIALOG_DYNAMIC_HELP)
	{
		if(!response) return 1;
		if(AccountData[playerid][pAdmin] < 1) return PermissionError(playerid);
		switch(listitem)
		{
			case 0:// Actor
			{
				ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Dynamic Actor",
				"Command\tDescription\n\
				/addactor [skinid] [name]\tCreate Actor\n\
				"GRAY"/editactor [id] [model] [new model]\t"GRAY"Change Actor Skin Model\n\
				/editactor [id] [name] [new name]\tChange Actor Name\n\
				"GRAY"/editactor [id] [pos]\t"GRAY"Change Actor Position\n\
				/editactor [id] [anim] [anim index]\tChange Actor Animation\n\
				"GRAY"/editactor [id] [clearanim]\t"GRAY"Remove Actor Animation\n\
				/gotoactor [id]\tTeleport to Actor\n\
				"GRAY"/destroyactor [id]\t"GRAY"Delete Dynamic Actor", "Close", "");
			}
			case 1: // Dynamic Rental
			{
				ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Dynamic Rents",
				"Command\tDescription\n\
				/addrent\tAdd Dynamic Rents\n\
				"GRAY"/editrent [id] [location]\t"GRAY"Change Dynamic Rents Position\n\
				/editrent [id] [delete]\tDelete Dynamic Rents\n\
				"GRAY"/editrent [id] [spawnpos]\t"GRAY"Set Rents Vehicle Spawn Position", "Close", "");
			}
			case 2: // Dynamic Door
			{
				static str[4046];

				format(str, sizeof(str), "Command\tDescription\n\
				/createdoor [name]\tCreate Dynamic Door\n\
				"GRAY"/gotodoor [id]\t"GRAY"Teleport to Dynamic Door\n\
				/editdoor [id] [location]\tChange Door Exterior Position\n\
				"GRAY"/editdoor [id] [interior]\t"GRAY"Change Door Interior Position\n\
				/editdoor [id] [password] [input]\tSet Dynamic Door Password\n\
				"GRAY"/editdoor [id] [locked] [0/1]\t"GRAY"Lock or Unlock Dynamic Door\n\
				/editdoor [id] [name] [new name]\tChange Dynamic Door Name\n\
				"GRAY"/editdoor [id] [admin] [level] [1 - 7]\t"GRAY"Set Dynamic Door Access for Admins Only\n\
				/editdoor [id] [vip]\tCreate Dynamic VIP Door\n\
				"GRAY"/editdoor [id] [faction] [faction id]\t"GRAY"Set Dynamic Door Access for Specific Faction\n\
				/editdoor [id] [family] [family id]\tSet Dynamic Door Access for Specific Family\n\
				"GRAY"/editdoor [id] [garage] [0 - 1]\t"GRAY"Set Door Access as Garage\n\
				/editdoor [id] [iconmap] [0 - 63]\tSet Dynamic Door Map Icon\n\
				"GRAY"/editdoor [id] [delete]\t"GRAY"Delete Dynamic Door", "Close", "");
			}
			case 3: // FiveM Label
			{
				ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Dynamic Label",
				"Command\tDescription\n\
				/addlabel [text]\tAdd Label using Text\n\
				"GRAY"/gotolabel [id]\t"GRAY"Teleport to Dynamic Label\n\
				/removelabel [id]\tDelete Dynamic Label", "Close", "");
			}
			case 4: //public garage
			{
				ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Dynamic Public Garage",
				"Command\tDescription\n\
				/addgarkot\tAdd Dynamic Public Garage\n\
				"GRAY"/editgarkot [id] [name]\t"GRAY"Change Public Garage Name\n\
				/editgarkot [id] [location]\tChange Public Garage Position\n\
				"GRAY"/editgarkot [id] [spawnpos]\t"GRAY"Change Public Garage Vehicle Spawn Position", "Close", "");
			}
			case 5: //Trash Bin
			{
				ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Dynamic Trash",
				"Command\tDescription\n\
				/addtrash\tCreate Dynamic Trash\n\
				"GRAY"/edittrash [id] [model] [model id]\t"GRAY"Change Dynamic Trash Object ID\n\
				/edittrash [id] [position]\tChange Dynamic Trash Position\n\
				"GRAY"/edittrash [id] [delete]\t"GRAY"Delete Dynamic Trash\n\
				/gototrash [id]\tTeleport to Dynamic Trash", "Close", "");
			}
			case 6: //Dynamic ATM
			{
				ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Dynamic ATM",
				"Command\tDescription\n\
				/createatm\tCreate Dynamic ATM\n\
				"GRAY"/editatm [id]\t"GRAY"Change Dynamic ATM Position\n\
				/gotoatm [id]\tTeleport to Dynamic ATM\n\
				"GRAY"/removeatm [id]\t"GRAY"Delete Dynamic ATM", "Close", "");
			}
			case 7: //Cannabis
			{
				ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Dynamic Farm Field",
				"Command\tDescription\n\
				/addkanabis\tCreate Dynamic Cannabis\n\
				"GRAY"/editkanabis [id]\t"GRAY"Change Dynamic Cannabis Position\n\
				/gotokanabis [id]\tTeleport to Dynamic Cannabis\n\
				"GRAY"/removekanabis [id]\t"GRAY"Delete Dynamic Cannabis", "Close", "");
			}
			case 8: //Shop Robbery
			{
				ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Dynamic Robbery",
				"Command\tDescription\n\
				/createrobber\tCreate Dynamic Shop Robbery\n\
				"GRAY"/editrobbery [id]\t"GRAY"Change Dynamic Shop Robbery Position\n\
				/gotorobbery [id]\tTeleport to Dynamic Shop Robbery\n\
				"GRAY"/removerobbery [id]\t"GRAY"Delete Dynamic Shop Robbery", "Close", "");
			}
			case 9: //Shop
			{
				ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Dynamic Shop",
				"Command\tDescription\n\
				/addwarung [type 1 - 3]\tCreate Dynamic Shop with Type Selection\n\
				"GRAY"/gotowarung [id]\t"GRAY"Teleport to Dynamic Shop\n\
				/removewarung [id]\tDelete Dynamic Shop", "Close", "");
			}
			case 10: //Hunting
			{
				ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Dynamic Hunting",
				"Command\tDescription\n\
				/adddeer\tCreate Dynamic Deer\n\
				"GRAY"/editdeer [id]\t"GRAY"Change Dynamic Deer Position\n\
				/gotodeer [id]\tTeleport to Dynamic Deer\n\
				"GRAY"/removedeer [id]\t"GRAY"Delete Dynamic Deer", "Close", "");
			}
			case 11: //Warehouse
			{
				ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Dynamic Warehouse",
				"Command\tDescription\n\
				/addgudang [warehouse name] [rent price 30 days]\tAdd Dynamic Warehouse\n\
				"GRAY"/gotogudang [id]\t"GRAY"Teleport to Dynamic Warehouse\n\
				/removegudang [id]\tDelete Dynamic Warehouse", "Close", "");
			}
			case 12: //Family Garage
			{
				ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Dynamic Family Garage",
				"Command\tDescription\n\
				/addfamgarkot\tAdd Dynamic Family Garage\n\
				"GRAY"/editfamgarkot [id] [famid] [family id]\t"GRAY"Set Garage to Specific Family ID\n\
				/editfamgarkot [id] [position]\tChange Dynamic Family Garage Position\n\
				"GRAY"/editfamgarkot [id] [spawnpos]\t"GRAY"Change Family Garage Vehicle Spawn Position\n\
				/editfamgarkot [id] [delete]\tDelete Dynamic Family Garage\n\
				"GRAY"/gotofamgarkot [id]\t"GRAY"Teleport to Dynamic Family Garage", "Close", "");
			}
			case 13: //Dynamic House
			{
				ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Dynamic Houses",
				"Command\tDescription\n\
				/addhouse [type]\tAdd Dynamic House Based on Type\n\
				"GRAY"/edithouse [id] [garage]\t"GRAY"Add Garage to Dynamic House\n\
				/edithouse [id] [garagespawn]\tChange Dynamic House Garage Spawn Position\n\
				"GRAY"/edithouse [id] [garageremove]\t"GRAY"Remove Garage from Dynamic House\n\
				/edithouse [id] [type]\tChange Dynamic House Type\n\
				"GRAY"/edithouse [id] [delete]\t"GRAY"Delete Dynamic House\n\
				/gotohouse [id]\tTeleport to Dynamic House", "Close", "");
			}
			case 14: //Dynamic Map Icon
			{
				ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Dynamic Icon",
				"Command\tDescription\n\
				/addicon [icon id]\tAdd Dynamic Map Icon Based on Icon ID\n\
				"GRAY"/destroyicon [id]\t"GRAY"Delete Dynamic Map Icon", "Close", "");
			}
			case 15: //Dynamic Button
			{
				ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Dynamic Buttons",
				"Command\tDescription\n\
				/addbutton\tAdd Dynamic Button\n\
				"GRAY"/editbutton [id] [buttonpos]\t"GRAY"Change Dynamic Button Position\n\
				/editbutton [id] [doormodel] [model id]\tAdd Door to Dynamic Button\n\
				"GRAY"/editbutton [id] [close]\t"GRAY"Set Door Position for Closed State\n\
				/editbutton [id] [open]\tSet Door Position for Open State\n\
				"GRAY"/editbutton [id] [speed] [speed]\t"GRAY"Set How Fast/Slow the Door Opens/Closes\n\
				/editbutton [id] [faction] [faction id]\tSet Dynamic Button Access for Specific Faction\n\
				"GRAY"/editbutton [id] [family] [family id]\t"GRAY"Set Dynamic Button Access for Specific Family\n\
				/removebutton [id]\tDelete Dynamic Button", "Close", "");
			}
			case 16: // Object
			{
				ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Dynamic Object",
				"Command\tDescription\n\
				/createobject [model id]\tCreate an object based on the model you input\n\
				"GRAY"/editobject [object id]\t"GRAY"Edit the position of the object\n\
				/clone [object id]\tClone an object you want to duplicate\n\
				"GRAY"/deleteobject\t"GRAY"Delete an object that has been created from the server\n\
				/oswap [object id] [model id]\tChange the model of an existing object", "Close", "");
			}
			case 17: // Uranium
			{
				ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Dynamic Uranium",
				"Command\tDescription\n\
				/adduranium\tAdd Dynamic Uranium\
				\n"GRAY"/edituranium [id] [delete]\t"GRAY"Delete Dynamic Uranium\
				\n/edituranium [id] [pos]\tEdit Dynamic Uranium Position", "Close", "");
			}
		}
	}
	if(dialogid == DIALOG_ADMIN_HELP)
	{
		if(!response) return 1;
		switch(listitem)
		{
			case 0: // Trial & The Stars
			{
				if(AccountData[playerid][pAdmin] < 1 && AccountData[playerid][pTheStars] < 1) return ShowTDN(playerid, NOTIFICATION_ERROR, "This is for Trial Admin and The Stars only!");

				ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Trial Admin",
				"Command\tDescription\n\
				/a\tAccess Staff Chat\n\
				"GRAY"/aduty\t"GRAY"On Duty as Admin / The Stars\n\
				/ans\tAnswer questions on the server\n\
				"GRAY"/ar\t"GRAY"Answer reports on the server\n\
				/asks\tView list of questions on the server\n\
				"GRAY"/reports\t"GRAY"View list of reports on the server\n\
				/spec\tMonitor a player\n\
				"GRAY"/astats\t"GRAY"View player stats\n\
				/ostats\tView player stats (offline)\n\
				"GRAY"/checkucp\t"GRAY"View player UCP and character list\n\
				/avehlist\tView list of vehicles owned by player\n\
				"GRAY"/ntag\t"GRAY"View nickname and UCP of all players\n\
				/gotoveh\tTeleport to vehicle\n\
				"GRAY"/getveh\t"GRAY"Pull vehicle to you\n\
				/gotols\tTeleport to Los Santos\n\
				"GRAY"/goto\t"GRAY"Teleport to player\n\
				/gethere\tPull other player to you\n\
				"GRAY"/getip\t"GRAY"Get player's IP\n\
				/sendto\tSend player to a location\n\
				"GRAY"/dveh\t"GRAY"Destroy vehicle (insure it)\n\
				/kick\tKick player from server\n\
				"GRAY"/slap\t"GRAY"Slap player\n\
				/ainv\tCheck Player Inventory\n\
				"GRAY"/jail\t"GRAY"Jail player\n\
				/unjail\tRemove player's jail status\n\
				"GRAY"/arevive\t"GRAY"Revive injured player\n\
				/takeoutveh\tForce spawn despawned vehicle (Not for The Stars)", "Close", "");
			}
			case 1: //AL2
			{
				if(AccountData[playerid][pAdmin] < 2 && AccountData[playerid][pAdminGirl ]< 1) return ShowTDN(playerid, NOTIFICATION_ERROR, "This is for Helper only!");
				
				ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Helper",
				"Command\tDescription\n\
				/makequiz\tCreate server quiz\n\
				"GRAY"/togooc\t"GRAY"Toggle Global Chat Server\n\
				/unfreeze\tUnfreeze character\n\
				"GRAY"/freeze\t"GRAY"Freeze player\n\
				/reviveall\tRevive all injured players\n\
				"GRAY"/owarn\t"GRAY"Warn player (offline)\n\
				/ojail\tJail player (offline)\n\
				"GRAY"/ann\t"GRAY"Create announcement on all players' screens\n\
				/banip\tBlock player's IP from server\n\
				"GRAY"/unbanip\t"GRAY"Remove player's IP ban status", "Close", "");
			}
			case 2:// AL3
			{
				if(AccountData[playerid][pAdmin] < 3) return ShowTDN(playerid, NOTIFICATION_ERROR, "This is for Admin I only!");
				ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Admin I",
				"Command\tDescription\n\
				/makewargaoff\tMake Faction and Family status to citizen (offline)\n\
				"GRAY"/makewarga\t"GRAY"Make Faction and Family status to citizen\n\
				/near\tView nearby Dynamic Object IDs\n\
				"GRAY"/peject\t"GRAY"Force eject player from vehicle\n\
				/acuff\tCuff player\n\
				"GRAY"/auncuff\t"GRAY"Uncuff player\n\
				/ban\tBan player account from server\n\
				"GRAY"/unban\t"GRAY"Remove player's ban status\n\
				/unbanucp\tRemove UCP ban status\n\
				"GRAY"/sethp\t"GRAY"Set player's health\n\
				/sethpall\tSet health for all online players\n\
				"GRAY"/setam\t"GRAY"Set player's armour\n\
				/afix\tRepair vehicle health\n\
				"GRAY"/setskin\t"GRAY"Change player's skin model\n\
				/reloadweap\tReload player's weapons if not loaded\n\
				"GRAY"/resetweap\t"GRAY"Reset all weapons of a player\n\
				/setstress\tSet player's stress level\n\
				"GRAY"/setstressall\t"GRAY"Set stress level for all online players\n\
				/sethbe\tSet player's hunger and thirst level\n\
				"GRAY"/sethbeall\t"GRAY"Set hunger and thirst for all online players\n\
				/takemoney\tTake player's money\n\
				"GRAY"/explode\t"GRAY"Explode a player", "Close", "");
			}
			case 3: //AL4
			{
				if(AccountData[playerid][pAdmin] < 4) return ShowTDN(playerid, NOTIFICATION_ERROR, "This is for Admin II only!");
				ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Admin II",
				"Command\tDescription\n\
				/ntag\tShow Name Tag with Name, UCP, ID, Health, Armour\n\
				"GRAY"/aduty\t"GRAY"Start duty as administrator\n\
				/arevive\tRevive injured player\n\
				"GRAY"/sethpall\t"GRAY"Set health for all online players\n\
				/setstressall\tSet stress for all online players\n\
				"GRAY"/setvw\t"GRAY"Set player's virtual world ID\n\
				/setint\tSet player's interior ID\n\
				"GRAY"/fixes\t"GRAY"View Fixme requests from players\n\
				/asks\tView list of questions on the server\n\
				"GRAY"/reports\t"GRAY"View list of reports on the server\n\
				/reviveall\tRevive all injured players\n\
				"GRAY"/sethp\t"GRAY"Set player's health\n\
				/setbone\tSet player's bone health\n\
				"GRAY"/sethbe\t"GRAY"Set player's hunger and thirst\n\
				/sethbeall\tSet hunger and thirst for all online players\n\
				"GRAY"/takemoney\t"GRAY"Take player's money\n\
				/dveh\tDestroy vehicle (send to insurance)\n\
				"GRAY"/setam\t"GRAY"Set player's armour\n\
				/setskin\tChange player's skin ID\n\
				"GRAY"/explode\t"GRAY"Create explosion effect on player\n\
				/clearask\tClear all questions on the server\n\
				"GRAY"/clearreports\t"GRAY"Clear all reports on the server\n\
				/setmoney\tSet player's money amount\n\
				"GRAY"/givemoney\t"GRAY"Give money to player\n\
				/givemoneyall\tGive money to all online players\n\
				"GRAY"/dpv\t"GRAY"Delete player vehicle from database", "Close", "");
			}
			case 4: // AL5
			{
				if(AccountData[playerid][pAdmin] < 5) return ShowTDN(playerid, NOTIFICATION_ERROR, "This is for Admin III only!");
				ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Admin III",
				"Command\tDescription\n\
				/setfaction\tSet player's Faction status\n\
				"GRAY"/playnearsong\t"GRAY"Play music for nearby players\n\
				/fightstyle\tChange fighting style\n\
				"GRAY"/addkompensasi\t"GRAY"Add server compensation\n\
				/expiredallkompensasi\tDelete all server compensations\n\
				"GRAY"/restart\t"GRAY"Restart the server\n\
				/avehall\tStart Insurance Around with specified time\n\
				"GRAY"/oreco\t"GRAY"Reset player's economy (offline)\n\
				/reco\tReset player's economy\n\
				"GRAY"/playsong\t"GRAY"Play music for yourself\n\
				/saveallplayer\tSave all player data to database", "Close", "");
			}
			case 5: //
			{
				if(AccountData[playerid][pAdmin] < 6) return ShowTDN(playerid, NOTIFICATION_ERROR, "This is for Management only!");
				ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Management",
				"Command\tDescription\n\
				/setadminname\tChange player's Administrator name\n\
				"GRAY"/setadmin\t"GRAY"Set player's Administrator level\n\
				/kickall\tKick all online players from server\n\
				"GRAY"/panel\t"GRAY"Server settings\n\
				/setvip\tSet player's VIP level\n\
				"GRAY"/makepv\t"GRAY"Create player vehicle", "Close", "");
			}
			case 6: //management
			{
				if(AccountData[playerid][pAdmin] < 7) return ShowTDN(playerid, NOTIFICATION_ERROR, "This is for Management only!");
				ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Management",
				"Command\tDescription\n\
				/dynhelp\tYou can access everything", "Close", "");
			}
			case 7: //goodside
			{
				if(AccountData[playerid][pAdmin] < 7 && AccountData[playerid][pHandleGoodside] < 1) return ShowTDN(playerid, NOTIFICATION_ERROR, "This is for Management & Handle Goodside only!");
				ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Management",
				"Command\tDescription\n\
				/setfaction\tYou can set player's faction with limitation of giving up to 2 ranks", "Close", "");
			}
			case 8: //badside
			{
				if(AccountData[playerid][pAdmin] < 7 && AccountData[playerid][pHandleBadside] < 1) return ShowTDN(playerid, NOTIFICATION_ERROR, "This is for Management & Handle Badside only!");
				ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Management",
				"Command\tDescription\n\
				/famcreate\tYou can create a family\n\
				/famedit\tYou can set everything except items and weapons\n\
				/famgotodoor\tYou can teleport to the family you want\n\
				/famdelete\tYou can delete a family\n\
				/setfamilies\tYou can set player as family member\n\
				/setskin\tTo set player's skin\n\
				/setkevlar\tTo give Kevlar to player", "Close", "");
			}
			case 9: //admin girl
			{
				if(AccountData[playerid][pAdmin] < 7 && AccountData[playerid][pAdminGirl] < 1) return ShowTDN(playerid, NOTIFICATION_ERROR, "This is for Management & Admin Girl only!");
				ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Admin Girl",
				"Command\tDescription\n\
				/setbenefitgirl\tTo give girl benefit as per Discord web\n\
				Has access same as Admin II", "Close", "");
			}
		}
	}
	if(dialogid == DIALOG_SETAMOUNT)
	{
		if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "You have canceled the selection");

		if(isnull(inputtext))
		{
			ShowPlayerDialog(playerid, DIALOG_SETAMOUNT, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Set Amount",
			"Error: Cannot be empty!\nPlease enter how many items will be given:", "Set", "Cancel");
			return 1;
		}

		if(!IsNumeric(inputtext))
		{
			ShowPlayerDialog(playerid, DIALOG_SETAMOUNT, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Set Amount",
			"Error: Only numbers allowed!\nPlease enter how many items will be given:", "Set", "Cancel");
			return 1;
		}

		if(strval(inputtext) < 1) 
		{
			ShowPlayerDialog(playerid, DIALOG_SETAMOUNT, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Set Amount",
			"Error: Invalid amount!\nPlease enter how many items will be given:", "Set", "Cancel");
			return 1;
		}

		AccountData[playerid][pAmountInv] = strval(inputtext);
		PlayerTextDrawSetString(playerid, inv::textdraw[playerid][43], inputtext);
		PlayerTextDrawShow(playerid, inv::textdraw[playerid][43]);
	}
	if(dialogid == DIALOG_MEMBERI)
	{
		if(!response)
		{
			return ShowTDN(playerid, NOTIFICATION_INFO, "You have canceled the selection");
		}
		new itemid = AccountData[playerid][pSelectItem];
		new amount = AccountData[playerid][pAmountInv];
		new model = InventoryData[playerid][itemid][invModel];
		static itemname[125];
		strunpack(itemname, InventoryData[playerid][itemid][invItem]);

		new targetid = NearestPlayer[playerid][listitem];
		if(!IsPlayerConnected(targetid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is not connected to the server!");
		if(GetTotalWeightFloat(targetid) > 50) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player's inventory is full!");
		if(Inventory_Items(targetid) >= MAX_INVENTORY) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player doesn't have empty inventory slots!");
		if(itemid == -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "You haven't selected an item!");
		if(amount > InventoryData[playerid][itemid][invQuantity]) return ShowTDN(playerid, NOTIFICATION_ERROR, sprintf("You don't have that many %s!", itemname));

		Inventory_Remove(playerid, itemname, amount);
		Inventory_Add(targetid, itemname, model, amount);

		ShowItemBox(playerid, sprintf("Removed %dx", amount), itemname, model);
		ShowItemBox(targetid, sprintf("Received %dx", amount), itemname, model);
		Inventory_Close(playerid);
	}
	if(dialogid == DIALOG_GOPAYWITHDRAW)
	{
		if(!response) return true;
		new amount = floatround(strval(inputtext));
		if(amount > AccountData[playerid][pSaldoGopay]) return ShowPlayerDialog(playerid, DIALOG_GOPAYWITHDRAW, DIALOG_STYLE_INPUT, ""TCRP"Nexus City"WHITE" - Withdraw Gopay Balance", "ERROR: You don't have that much balance\n\nInput the amount of Gopay balance you want to withdraw:", "Submit", "Cancel");
		if(amount < 1) return ShowPlayerDialog(playerid, DIALOG_GOPAYWITHDRAW, DIALOG_STYLE_INPUT, ""TCRP"Nexus City"WHITE" - Withdraw Gopay Balance", "ERROR: You entered an invalid amount!\n\nInput the amount of Gopay balance you want to withdraw:", "Submit", "Cancel");

		else
		{
			new query[512];
			AccountData[playerid][pSaldoGopay] -= amount;
			GiveMoney(playerid, amount);
			mysql_format(g_SQL, query, sizeof(query), "UPDATE player_characters SET Char_Money=%d,Char_Gopay=%d WHERE pID=%d", AccountData[playerid][pMoney], AccountData[playerid][pSaldoGopay], AccountData[playerid][pID]);
			mysql_tquery(g_SQL, query);

			new str[100];
			format(str, sizeof(str), "Successfully withdrew Gopay balance of ~g~%s", FormatMoney(amount));
			ShowTDN(playerid, NOTIFICATION_SUKSES, str);
		}
	}
	if(dialogid == DialogElist)
	{
		if(!response) return 0;
		if(response)
		{
			switch(listitem)
			{
				case 0:
				{
					new str[15000];
					
					strcat(str, "liptang\nliptang2\nliptang3\nliptang4\nrokok\nrokok2\nrokok3\nmedis\nmedis2\n");
					strcat(str, "cium\ncium2\ncium3\ncium4\ncium5\ncium6\njoget\njoget2\njoget3\njoget4\njoget5\n");
					strcat(str, "joget6\njoget7\njoget8\njoget9\njoget10\nonani\nonani2\nonani3\nangtang\n");
					strcat(str, "baseball\nbaseball2\nbaseball3\nbaseball4\nbaseball5\ntampar\n");
					strcat(str, "bartender\nbartender2\nbartender3\nbartender4\nbartender5\nbartender6\nbartender7\nbartender8\n");
					strcat(str, "geledah\nsantai\nsantai2\nsantai3\nsantai4\nsantai5\ngatal\ngang\ngang2\ngang3\ngang4\ngang5\ngang6\ngang7\ngang8\n");
					strcat(str, "bicara\nbicara2\nbicara3\nbicara4\nbicara5\nbicara6\n");
					strcat(str, "angkat\nangkat2\nangkat3\nangkat4\nkesakitan\nturu\nturu2\nlompat\bmuntah\n");
					strcat(str, "sorak\nsorak2\nsorak3\nsorak4\nsorak5\nsorak6\nsorak7\nsorak8\n");
					strcat(str, "lambai\nlambai2\nlambai3\nkerja\nkerja2\nkerja3\nkerja4\nkerja5\nkerja6\ntusuk\ntusuk2\ntertusuk\n");
					strcat(str, "dj\ndj2\ndj3\nnodong\nnodong2\nnodong3\nnodong4\nkungfu\nnunduk\nnunjuk\nmabuk\nnangis\nlelah\nlelah2\n");
					strcat(str, "duduk\nduduk2\nduduk3\nduduk4\nduduk5\nduduk6\njarteng\n");
					strcat(str, "pusing\nped\nped2\nped3\nped4\nped5\nped6\nped7\nped8\nped9\nped10\nped11\nped12\nped13\nped14\nped15\nped15\nkencing\nx\n");
					ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_LIST, ""TCRP"Nexus City"WHITE" - Animation List", str, "Close", "");
				}
				case 1:
				{
					ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_LIST, ""TCRP"Nexus City "WHITE"- Emote Property",
					"TV\
					\nChair\
					\nBaseball\
					\nBasket\
					\nFlower\
					\nBox\
					\nBox1\
					\nBox2\
					\nBox3\
					\nBox 4\
					\nFlag\
					\nFlag2\
					\nBumper\
					\nGuitar\
					\nCamera\
					\nCamera2\
					\nCamera3\
					\nChair\
					\nChair2\
					\nNitro\
					\nMic", "Close", "");
				}
				case 2:
				{
					new str[512];
					format(str, sizeof(str), "Hug\n"GRAY"Greet\n");
					ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_LIST, ""TCRP"Nexus City "WHITE"- Interaction Animation List", str, "Close", "");
				}
			}
		}
	}
	/*if(dialogid == DialogMyVeh)
	{
		if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "You have canceled the selection");
		ShowPlayerDialog(playerid, DialogTrackMyVeh, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Track Vehicle",
		""WHITE"Search vehicle\n"YELLOW"(Enter the Vehicle ID you want to find):", "Input", "Cancel");
		return 1;
	}*/
	if(dialogid == DialogMyVeh)
	{
		if(!response) return Info(playerid, "You have canceled the selection");
		SetPVarInt(playerid, "ClickVehicle", ReturnPlayerVehID(playerid, (listitem+1)));

		ShowPlayerDialog(playerid, DIALOG_MYV_MENU, DIALOG_STYLE_LIST, ""TCRP"Nexus City "WHITE"- My Vehicles",
		"Search Vehicle\
		\n"GRAY"Vehicle Details", "Select", "Cancel");
		return 1;
	}
	if(dialogid == DIALOG_MYV_MENU)
	{
		if(!response) return Info(playerid, "You have canceled the selection");
		switch(listitem)
		{
			case 0: // Search Vehicle
			{
				ShowPlayerDialog(playerid, DialogTrackMyVeh, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Track Vehicle",
				""WHITE"Search vehicle\n"YELLOW"(Enter the Vehicle ID you want to find):", "Input", "Cancel");
			}
			case 1: // Vehicle Details
			{
				static strings[3048], Float:vHealth;
				new vehid = GetPVarInt(playerid, "ClickVehicle");
				if(!IsValidVehicle(PlayerVehicle[vehid][pVehPhysic])) return ShowTDN(playerid, NOTIFICATION_ERROR, "That vehicle has not spawned!");
				if(GetNearestVehicle(playerid) != PlayerVehicle[vehid][pVehPhysic]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not near the vehicle you want to check details of!");

				GetVehicleHealth(PlayerVehicle[vehid][pVehPhysic], vHealth);

				format(strings, sizeof(strings), ""DEEPSKYBLUE1"Main\
				\n"WHITE"VID (Database):"YELLOW" %d\
				\n"WHITE"Vehicle:"YELLOW" %s\
				\n"WHITE"License Plate"YELLOW" %s\
				\n\n"DEEPSKYBLUE1"Upgrade:\
				\n"WHITE"- Engine Upgrade %s\
				\n"WHITE"- Body Upgrade %s\
				\n\n"DEEPSKYBLUE1"Others\
				\n"WHITE"Fuel Capacity:"YELLOW" %d.0/100.0\
				\n"WHITE"Max Vehicle Health:"YELLOW" %.1f/%s\
				\n"WHITE"Vehicle Body Health:"YELLOW" %.1f/1000.0\
				\n\nEnter Player ID or Player Name to show this information to them"LIGHTGREEN" (Input)", PlayerVehicle[vehid][pVehID], GetVehicleName(PlayerVehicle[vehid][pVehPhysic]), PlayerVehicle[vehid][pVehPlate],
				(PlayerVehicle[vehid][pVehEngineUpgrade] != 1) ? ""RED"None" : ""GREEN"Upgrade", (PlayerVehicle[vehid][pVehBodyUpgrade] != 3) ? ""RED"None" : ""GREEN"Upgrade",
				GetFuel(PlayerVehicle[vehid][pVehPhysic]), vHealth, (PlayerVehicle[vehid][pVehEngineUpgrade] != 1) ? "1000.0" : "2000.0", PlayerVehicle[vehid][pVehBodyRepair]);
				ShowPlayerDialog(playerid, DIALOG_VEHICLE_DETAIL, DIALOG_STYLE_INPUT, sprintf(""TCRP"Nexus City "WHITE"- %s Vehicle Details", AccountData[playerid][pName]), strings, "Submit", "Cancel");
			}
		}
	}
	if(dialogid == DIALOG_VEHICLE_DETAIL)
	{
		if(!response) return Info(playerid, "You have canceled the selection");
		new otherid = strval(inputtext);
		if(!IsPlayerConnected(otherid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is not connected to the server!");
		if(!IsPlayerNearPlayer(playerid, otherid, 4.0)) return ShowTDN(playerid, NOTIFICATION_ERROR, "You must be near that player!");

		static strings[3048], Float:vHealth;
		new vehid = GetPVarInt(playerid, "ClickVehicle");
		if(!IsValidVehicle(PlayerVehicle[vehid][pVehPhysic])) return ShowTDN(playerid, NOTIFICATION_ERROR, "That vehicle has not spawned!");
		if(GetNearestVehicle(playerid) != PlayerVehicle[vehid][pVehPhysic]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not near the vehicle you want to check details of!");

		GetVehicleHealth(PlayerVehicle[vehid][pVehPhysic], vHealth);

		format(strings, sizeof(strings), ""DEEPSKYBLUE1"Main\
		\n"WHITE"VID (Database):"YELLOW" %d\
		\n"WHITE"Vehicle:"YELLOW" %s\
		\n"WHITE"License Plate"YELLOW" %s\
		\n\n"DEEPSKYBLUE1"Upgrade:\
		\n"WHITE"- Engine Upgrade %s\
		\n"WHITE"- Body Upgrade %s\
		\n\n"DEEPSKYBLUE1"Others\
		\n"WHITE"Fuel Capacity:"YELLOW" %d.0/100.0\
		\n"WHITE"Max Vehicle Health:"YELLOW" %.1f/%s\
		\n"WHITE"Vehicle Body Health:"YELLOW" %.1f/1000.0", PlayerVehicle[vehid][pVehID], GetVehicleName(PlayerVehicle[vehid][pVehPhysic]), PlayerVehicle[vehid][pVehPlate],
		(PlayerVehicle[vehid][pVehEngineUpgrade] != 1) ? ""RED"None" : ""GREEN"Upgrade", (PlayerVehicle[vehid][pVehBodyUpgrade] != 3) ? ""RED"None" : ""GREEN"Upgrade",
		GetFuel(PlayerVehicle[vehid][pVehPhysic]), vHealth, (PlayerVehicle[vehid][pVehEngineUpgrade] != 1) ? "1000.0" : "2000.0", PlayerVehicle[vehid][pVehBodyRepair]);
		ShowPlayerDialog(otherid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, sprintf(""TCRP"Nexus City "WHITE"- %s Vehicle Details", AccountData[playerid][pName]), strings, "Close", "");
	}
	if(dialogid == DIALOG_SELECT_SPAWNEXPIRED)
	{
		if(!response) 
		{
			ShowTDN(playerid, NOTIFICATION_ERROR, "You must set a spawn location!");
			ShowPlayerDialog(playerid, DIALOG_SELECT_SPAWNEXPIRED, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Select Spawn Location",
			"Spawn Point\tDetail\tLocation\
			\nInternational Airport\tYou will spawn at the airport\tLos Santos\
			\nLast Exit\tYou will spawn at the Last Exit\tOcean Docks\
			\nLas Venturas Airport\tYou will spawn at the airport\tLas Venturas\
			\nCarnival\tYou will spawn at the carnival ride\tSanta Maria Beach\
			\nHouse\tYou will spawn in front of your house\t-\
			\nApartment\tYou will spawn in front of your rented motel\t-", "Select", "");
			return 1;
		}

		switch(listitem)
		{
			case 0: //airport
			{
				new rand = random(sizeof(SpawnBandara));
				AccountData[playerid][pPosX] = SpawnBandara[rand][0];
				AccountData[playerid][pPosY] = SpawnBandara[rand][1];
				AccountData[playerid][pPosZ] = SpawnBandara[rand][2];
				AccountData[playerid][pPosA] = SpawnBandara[rand][3];
				SetPlayerInteriorEx(playerid, 0);
				SetPlayerVirtualWorldEx(playerid, 0);

				SetPlayerPositionEx(playerid, AccountData[playerid][pPosX], AccountData[playerid][pPosY], AccountData[playerid][pPosZ], AccountData[playerid][pPosA], 6000);
			}
			case 1: //Harbor
			{
				SetSpawnInfo(playerid, NO_TEAM, AccountData[playerid][pSkin], AccountData[playerid][pPosX], AccountData[playerid][pPosY], AccountData[playerid][pPosZ], AccountData[playerid][pPosA], 0, 0, 0, 0, 0, 0);
				SpawnPlayer(playerid);
				Streamer_UpdateEx(playerid, AccountData[playerid][pPosX], AccountData[playerid][pPosY], AccountData[playerid][pPosZ]);
				SetPlayerVirtualWorldEx(playerid, AccountData[playerid][pWorld]);
				SetPlayerInteriorEx(playerid, AccountData[playerid][pInt]);
				SetPlayerPositionEx(playerid, AccountData[playerid][pPosX], AccountData[playerid][pPosY], AccountData[playerid][pPosZ], AccountData[playerid][pPosA], 6000);
			}
			case 2: //Las Venturas Airport
			{
				new rand = random(sizeof(SpawnVenturas));
				AccountData[playerid][pPosX] = SpawnVenturas[rand][0];
				AccountData[playerid][pPosY] = SpawnVenturas[rand][1];
				AccountData[playerid][pPosZ] = SpawnVenturas[rand][2];
				AccountData[playerid][pPosA] = SpawnVenturas[rand][3];
				SetPlayerInteriorEx(playerid, 0);
				SetPlayerVirtualWorldEx(playerid, 0);

				SetPlayerPositionEx(playerid, AccountData[playerid][pPosX], AccountData[playerid][pPosY], AccountData[playerid][pPosZ], AccountData[playerid][pPosA], 6000);
			}
			case 3: // Carnival
			{
				AccountData[playerid][pPosX] = 375.5105;
				AccountData[playerid][pPosY] = -1899.5723;
				AccountData[playerid][pPosZ] = 7.8359;
				AccountData[playerid][pPosA] = 88.7574;
				SetPlayerInteriorEx(playerid, 0);
				SetPlayerVirtualWorldEx(playerid, 0);

				SetPlayerPositionEx(playerid, AccountData[playerid][pPosX], AccountData[playerid][pPosY], AccountData[playerid][pPosZ], AccountData[playerid][pPosA], 6000);
			}
			case 4: // House
			{
				foreach(new hid : House) 
				{
					if(AccountData[playerid][pOwnedHouse] == -1 && AccountData[playerid][pFriendHouseID] == -1)
					{
						ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have a house!");
						ShowPlayerDialog(playerid, DIALOG_SELECT_SPAWNEXPIRED, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Select Spawn Location",
						"Spawn Point\tDetail\tLocation\
						\nInternational Airport\tYou will spawn at the airport\tLos Santos\
						\nLast Exit\tYou will spawn at the Last Exit\tOcean Docks\
						\nLas Venturas Airport\tYou will spawn at the airport\tLas Venturas\
						\nCarnival\tYou will spawn at the carnival ride\tSanta Maria Beach\
						\nHouse\tYou will spawn in front of your house\t-\
						\nApartment\tYou will spawn in front of your rented motel\t-", "Select", "");
						return 1;
					}
					else if(AccountData[playerid][pOwnedHouse] != -1 && AccountData[playerid][pFriendHouseID] == -1)
					{
						if(HouseData[hid][hsOwnerID] == AccountData[playerid][pID] && !strcmp(HouseData[hid][hsOwner], AccountData[playerid][pName], true))
						{
							AccountData[playerid][pPosX] = HouseData[hid][hsExtPos][0];
							AccountData[playerid][pPosY] = HouseData[hid][hsExtPos][1];
							AccountData[playerid][pPosZ] = HouseData[hid][hsExtPos][2];
							AccountData[playerid][pPosA] = HouseData[hid][hsExtPos][3];
							SetPlayerInteriorEx(playerid, 0);
							SetPlayerVirtualWorldEx(playerid, 0);

							SetPlayerPositionEx(playerid, AccountData[playerid][pPosX], AccountData[playerid][pPosY], AccountData[playerid][pPosZ], AccountData[playerid][pPosA], 6000);
						}
					}
					else if(AccountData[playerid][pOwnedHouse] == -1 && AccountData[playerid][pFriendHouseID] == hid)
					{
						AccountData[playerid][pPosX] = HouseData[AccountData[playerid][pFriendHouseID]][hsExtPos][0];
						AccountData[playerid][pPosY] = HouseData[AccountData[playerid][pFriendHouseID]][hsExtPos][1];
						AccountData[playerid][pPosZ] = HouseData[AccountData[playerid][pFriendHouseID]][hsExtPos][2];
						AccountData[playerid][pPosA] = HouseData[AccountData[playerid][pFriendHouseID]][hsExtPos][3];
						SetPlayerInteriorEx(playerid, 0);
						SetPlayerVirtualWorldEx(playerid, 0);

						SetPlayerPositionEx(playerid, AccountData[playerid][pPosX], AccountData[playerid][pPosY], AccountData[playerid][pPosZ], AccountData[playerid][pPosA], 6000);
					}
					else if(AccountData[playerid][pOwnedHouse] != -1 && AccountData[playerid][pFriendHouseID] != -1)
					{
						Dialog_Show(playerid, HouseSpawn_Option, DIALOG_STYLE_TABLIST, ""TCRP"Nexus City "WHITE"- House Options", "Private House\n"GRAY"Friend's House", "Select", "Cancel");
					}
				}
			}
			case 5: // apartment
			{
				if(AccountData[playerid][pOwnedRusun] == -1) 
				{
					ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have an apartment!");
					ShowPlayerDialog(playerid, DIALOG_SELECT_SPAWNEXPIRED, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Select Spawn Location",
					"Spawn Point\tDetail\tLocation\
					\nInternational Airport\tYou will spawn at the airport\tLos Santos\
					\nLast Exit\tYou will spawn at the Last Exit\tOcean Docks\
					\nLas Venturas Airport\tYou will spawn at the airport\tLas Venturas\
					\nCarnival\tYou will spawn at the carnival ride\tSanta Maria Beach\
					\nHouse\tYou will spawn in front of your house\t-\
					\nApartment\tYou will spawn in front of your rented motel\t-", "Select", "");
					return 1;
				}

				foreach(new rsid : Rusun) 
				{
					if(RusunData[rsid][rusunOwnerID] == AccountData[playerid][pID])
					{
						AccountData[playerid][pPosX] = RusunData[rsid][rusunExtPos][0];
						AccountData[playerid][pPosY] = RusunData[rsid][rusunExtPos][1];
						AccountData[playerid][pPosZ] = RusunData[rsid][rusunExtPos][2];
						AccountData[playerid][pPosA] = RusunData[rsid][rusunExtPos][3];
						SetPlayerInteriorEx(playerid, 0);
						SetPlayerVirtualWorldEx(playerid, 0);

						SetPlayerPositionEx(playerid, AccountData[playerid][pPosX], AccountData[playerid][pPosY], AccountData[playerid][pPosZ], AccountData[playerid][pPosA], 6000);
					}
				}
			}
		}
		AccountData[playerid][playerClickSpawn] = 1;
		// SetPVarInt(playerid, "SpawnExpired", 1);
	}
	if(dialogid == DIALOG_SELECT_SPAWN)
	{
		if(!response)
		{
			ShowTDN(playerid, NOTIFICATION_ERROR, "You must set a spawn location!");
			ShowPlayerDialog(playerid, DIALOG_SELECT_SPAWN, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Select Spawn Location",
			"Spawn Point\tDetail\tLocation\nInternational Airport\tYou will spawn at the airport\tLos Santos\n", "Select", "");
			return 1;
		}

		switch(listitem)
		{
			case 0: //airport
			{
				Login::Screen_Show(playerid, 1);
			}
			/*case 1: //harbor
			{
				new rand = random(sizeof(SpawnPelabuhan));
				AccountData[playerid][pPosX] = SpawnPelabuhan[rand][0];
				AccountData[playerid][pPosY] = SpawnPelabuhan[rand][1];
				AccountData[playerid][pPosZ] = SpawnPelabuhan[rand][2];
				AccountData[playerid][pPosA] = SpawnPelabuhan[rand][3];
				SetPlayerVirtualWorldEx(playerid, 0);
				SetPlayerInteriorEx(playerid, 0);
			}*/
		}
	} 
	if(dialogid == DialogGudangList)
	{
		if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "You have canceled the selection");

        new idx = 0, id;
        for(id = 0; id < MAX_DYNAMIC_GUDANG; id++)
        {
            if(!Iter_Contains(Gudang, id)) continue;

            if(idx == listitem)
            {
                AccountData[playerid][pTempValue] = id;
                break;
            }
            idx++;
        }

        if(AccountData[playerid][pTempValue] == -1)
            return ShowTDN(playerid, NOTIFICATION_ERROR, "Invalid warehouse!");

        ShowPlayerDialog(playerid, DialogInputGudang, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Enter Player ID to rent this warehouse to", "Example ID 1", "OK", "Cancel");
	}
	if(dialogid == DialogInputGudang)
	{
		if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "You canceled the Player ID input");

        new targetid = strval(inputtext); // convert input to integer
        if(!IsPlayerConnected(targetid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Invalid PlayerID or not online!");

        new id = AccountData[playerid][pTempValue]; // warehouse ID
        if(id == -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Invalid warehouse!");

        if(AccountData[targetid][pHasGudangID] != -1)
            return ShowTDN(playerid, NOTIFICATION_ERROR, sprintf("Player %s is already renting warehouse %s", AccountData[targetid][pName], GudangData[AccountData[targetid][pHasGudangID]][gudangName]));

        // Set rental directly to player
        AccountData[targetid][pHasGudangID] = id;
        AccountData[targetid][pGudangRentTime] = gettime() + (3600 * 24 * 30); // 30 days

        ShowTDN(playerid, NOTIFICATION_SUKSES, sprintf("Successfully rented Warehouse %s to %s for 30 days", GudangData[id][gudangName], AccountData[targetid][pName]));
        ShowTDN(targetid, NOTIFICATION_SUKSES, sprintf("You have received Warehouse %s rental for 30 days from the government", GudangData[id][gudangName]));

        new query[256];
        mysql_format(g_SQL, query, sizeof(query), "UPDATE player_characters SET Char_HasGudangID=%d WHERE pID=%d", id, AccountData[targetid][pID]);
        mysql_tquery(g_SQL, query);

        AccountData[playerid][pTempValue] = -1; // reset
	}
	if(dialogid == DIALOG_LOCKER_LIST)
    {
        if(!response) return 1;
        if(listitem < 0 || listitem >= lockerCount) return 1;

        new pname[24];
        GetPlayerName(playerid, pname, sizeof(pname));

        if(strcmp(pname, lockerData[listitem][lOwner], true) != 0)
        {
            ShowTDN(playerid, NOTIFICATION_ERROR, "This is not your weapon!");
            return 1;
        }

        g_PendingTake[playerid] = listitem;

        new wname[32];
        GetWeaponNameById(lockerData[listitem][lWeapon], wname, sizeof(wname));

        new msg[128];
        format(msg, sizeof(msg), "Take %s (%d ammo)?", wname, lockerData[listitem][lAmmo]);
        ShowPlayerDialog(playerid, DIALOG_LOCKER_CONFIRM, DIALOG_STYLE_MSGBOX, "Confirm Take", msg, "Yes", "No");
        return 1;
    }
	if(dialogid == DIALOG_LOCKER_CONFIRM)
    {
        if(!response) return 1;
        new idx = g_PendingTake[playerid];
        if(idx < 0 || idx >= lockerCount) return 1;

        new pname[24];
        GetPlayerName(playerid, pname, sizeof(pname));
        if(strcmp(pname, lockerData[idx][lOwner], true) != 0)
            return ShowTDN(playerid, NOTIFICATION_ERROR, "This is not your weapon!");

        GivePlayerWeaponEx(playerid, lockerData[idx][lWeapon], lockerData[idx][lAmmo]);
        ShowTDN(playerid, NOTIFICATION_SUKSES, "Weapon successfully taken from locker.");
        Locker_RemoveAt(idx);
        g_PendingTake[playerid] = -1;
        return 1;
    }
	if(dialogid == DIALOG_MY_GS)
	{
		if(!response) return true;
		SetPVarInt(playerid, "ClickedGs", ReturnPlayerGasStationID(playerid, (listitem + 1)));
		ShowPlayerDialog(playerid, GS_INFO, DIALOG_STYLE_LIST, "{FF8B59}My Gas Station", "Show Information\nTrack Business", "Select", "Cancel");
		return 1;
	}
	if(dialogid == GS_INFO)
	{
		if(!response) return true;
		new gsid = GetPVarInt(playerid, "ClickedGs");
		switch(listitem)
		{
			case 0:
			{
				new line9[900];
	
				format(line9, sizeof(line9), "Gas Station ID: %d\nGas Station Owner: %s\nGas Station Name: %s\nGas Station Price: %s\nGas Station Stock: %d",
				gsid, gsData[gsid][gOwner], gsData[gsid][gName], FormatMoney(gsData[gsid][gPrice]), gsData[gsid][gsStock]);

				ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, "Gas Station Info", line9, "Close","");
			}
			case 1:
			{
				AccountData[playerid][pTrackGs] = 1;
				SetPlayerRaceCheckpoint(playerid,1, gsData[gsid][gsPosX], gsData[gsid][gsPosY], gsData[gsid][gsPosZ], 0.0, 0.0, 0.0, 3.5);
				//SetPlayerCheckpoint(playerid, bData[bid][bExtpos][0], bData[bid][bExtpos][1], bData[bid][bExtpos][2], 4.0);
				Info(playerid, "Follow the checkpoint to find your business!");
				
				//(playerid,  gsData[gsid][gsPosX], gsData[gsid][gsPosY], gsData[gsid][gsPosZ], COLOR_BLUE);
			}
		}
		return 1;
	}
	if(dialogid == GS_MENU)
	{
		if(response)
		{
			new gsid = AccountData[playerid][pInGas];
			if(gsid == -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Gas station not found!");
			switch(listitem)
			{
				case 0:
				{
					new mstr[248], lstr[512];
					format(mstr,sizeof(mstr),"Gas ID %d", gsid);
					format(lstr,sizeof(lstr),"Gas Name:\t%s\nGas Stock:\t%d\nGas Vault:\t%s", gsData[gsid][gName], gsData[gsid][gsStock], FormatMoney(gsData[gsid][gMoney]));
					ShowPlayerDialog(playerid, GS_INFO, DIALOG_STYLE_TABLIST, mstr, lstr,"Back","Close");
				}
				case 1:
				{
					new mstr[248];
					format(mstr,sizeof(mstr),"Previous name: %s\n\nEnter the business name you want\nMaximum 32 characters for business name", gsData[gsid][gName]);
					ShowPlayerDialog(playerid, GS_NAME, DIALOG_STYLE_INPUT,"Gas Name", mstr,"Done","Back");
				}
				case 2: ShowPlayerDialog(playerid, GS_VAULT, DIALOG_STYLE_LIST,"Gas Vault","Deposit\nWithdraw","Next","Back");
				case 3:
				{
					ShowGasPriceDialog(playerid, gsid);
			  	}
				case 4:
				{
					if(gsData[gsid][gsStock] > 2000)
						return Error(playerid, "This business still has enough stock.");
					if(gsData[gsid][gMoney] < 10000)
						return Error(playerid, "You need at least $10000 in your business vault to restock product.");
					gsData[gsid][gRestock] = 1;
					Info(playerid, "You have successfully requested to restock gas supply to truckers, please wait until a trucker worker serves you.");
				}
			}
		}
		return 1;
	}
	//Jewelry Store
	if(dialogid == JewelryHack_Input)
    {
        if(response)
        {
            new textCommand[50];
            if(sscanf(inputtext, "s[50]", textCommand))
                return ShowPlayerDialog(playerid, JewelryHack_Input, DIALOG_STYLE_INPUT, "{32ff24}Command", "Enter Command:", "Apply", "Cancel");

            PlayerTextDrawShow(playerid, JewelryHackPTD[playerid][7]);
            format(JewelryHack_Command, 50, "%s", textCommand);
            PlayerTextDrawSetString(playerid, JewelryHackPTD[playerid][7], JewelryHack_Command);
        }
        return 1;
    }
	if(dialogid == GS_PRICESET)
	{
		if (!response) return 1;
		new gsid = AccountData[playerid][pInGas];

		if(!Player_OwnsGas(playerid, AccountData[playerid][pInGas])) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not the owner of this gas station");

		new harga = strval(inputtext);
		if (harga < 10 || harga > 10000) return ShowTDN(playerid, NOTIFICATION_ERROR, "Gas price must be between 10 - 10,000.");

		gsData[gsid][gStockPrice] = harga;

		new query[128];
		mysql_format(g_SQL, query, sizeof(query), "UPDATE gstations SET gsprice='%d' WHERE ID='%d'", gsData[gsid][gStockPrice], gsid);
		mysql_tquery(g_SQL, query);

		GStation_Refresh(gsid);

		new msg[128];
		format(msg, sizeof(msg), "Gas price has been changed to "GREEN_E"%d", harga);
		SendClientMessage(playerid, -1, msg);
	}
	if(dialogid == GS_INFO)
	{
		if(response)
		{
			return callcmd::gsmenu(playerid, "\0");
		}
		return 1;
	}
	if(dialogid == GS_NAME)
	{
		if(response)
		{
			new gsid = AccountData[playerid][pInGas];

			if(!Player_OwnsGas(playerid, AccountData[playerid][pInGas])) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not the owner of this gas station");
			
			if (isnull(inputtext))
			{
				new mstr[512];
				format(mstr,sizeof(mstr),""RED_E"NOTE: "WHITE_E"Gas Station name cannot be empty!\n\n"WHITE_E"Previous name: %s\n\nEnter the Gas Station name you want\nMaximum 32 characters for Gas Station name", gsData[gsid][gName]);
				ShowPlayerDialog(playerid, GS_NAME, DIALOG_STYLE_INPUT,"Business Name", mstr,"Done","Back");
				return 1;
			}
			if(strlen(inputtext) > 32 || strlen(inputtext) < 5)
			{
				new mstr[512];
				format(mstr,sizeof(mstr),""RED_E"NOTE: "WHITE_E"Gas Station name must be 5 to 32 characters.\n\n"WHITE_E"Previous name: %s\n\nEnter the Gas Station name you want\nMaximum 32 characters for Gas Station name", gsData[gsid][gName]);
				ShowPlayerDialog(playerid, GS_NAME, DIALOG_STYLE_INPUT,"Gas Station Name", mstr,"Done","Back");
				return 1;
			}
			format(gsData[gsid][gName], 32, ColouredText(inputtext));

			new query[128];
			mysql_format(g_SQL, query, sizeof(query), "UPDATE gstations SET name='%s' WHERE ID='%d'", gsData[gsid][gName], gsid);
			mysql_tquery(g_SQL, query);

			GStation_Refresh(gsid);

			Info(playerid, "Gas Station name set to: \"%s\".", gsData[gsid][gName]);
		}
		else return callcmd::gsmenu(playerid, "\0");
		return 1;
	}
	if(dialogid == GS_VAULT)
	{
		if(response)
		{
			switch(listitem)
			{
				case 0:
				{
					new mstr[512];
					format(mstr,sizeof(mstr),"Your money: %s.\n\nEnter how much money you want to deposit into this Gas Station", FormatMoney(AccountData[playerid][pMoney]));
					ShowPlayerDialog(playerid, GS_DEPOSIT, DIALOG_STYLE_INPUT, "Deposit", mstr, "Deposit", "Back");
				}
				case 1:
				{
					new mstr[512];
					format(mstr,sizeof(mstr),"Business Vault: %s\n\nEnter how much money you want to withdraw from this Gas Station", FormatMoney(gsData[AccountData[playerid][pInGas]][gMoney]));
					ShowPlayerDialog(playerid, GS_WITHDRAW, DIALOG_STYLE_INPUT,"Withdraw", mstr,"Withdraw","Back");
				}
			}
		}
		return 1;
	}
	if(dialogid == GS_WITHDRAW)
	{
		if(response)
		{
			new bid = AccountData[playerid][pInGas];
			new amount = floatround(strval(inputtext));
			if(amount < 1 || amount > gsData[bid][gMoney])
				return ShowTDN(playerid, NOTIFICATION_ERROR, "Invalid amount");

			gsData[bid][gMoney] -= amount;
			
			new query[128];
			mysql_format(g_SQL, query, sizeof(query), "UPDATE gstations SET money='%d' WHERE ID='%d'", gsData[bid][gMoney], bid);
			mysql_tquery(g_SQL, query);

			GivePlayerMoney(playerid, amount);

			SendClientMessageEx(playerid, COLOR_LBLUE,"GAS STATION: "WHITE_E"You have withdrawn "GREEN_E"%s "WHITE_E"from the gas station vault.", FormatMoney(strval(inputtext)));
		}
		else
			ShowPlayerDialog(playerid, GS_VAULT, DIALOG_STYLE_LIST,"Gas Station Vault","Deposit\nWithdraw","Next","Back");
		return 1;
	}
	if(dialogid == GS_DEPOSIT)
	{
		if(response)
		{
			new bid = AccountData[playerid][pInGas];
			new amount = floatround(strval(inputtext));
			if(amount < 1 || amount > AccountData[playerid][pMoney])
				return ShowTDN(playerid, NOTIFICATION_ERROR, "Invalid amount");

			gsData[bid][gMoney] += amount;

			new query[128];
			mysql_format(g_SQL, query, sizeof(query), "UPDATE gstations SET money='%d' WHERE ID='%d'", gsData[bid][gMoney], bid);
			mysql_tquery(g_SQL, query);

			TakeMoney(playerid, amount);
			
			SendClientMessageEx(playerid, COLOR_LBLUE,"BUSINESS: "WHITE_E"You have deposited "GREEN_E"%s "WHITE_E"into the business vault.", FormatMoney(strval(inputtext)));
		}
		else
			ShowPlayerDialog(playerid, GS_VAULT, DIALOG_STYLE_LIST,"Business Vault","Deposit\nWithdraw","Next","Back");
		return 1;
	}
	if(dialogid == DIALOG_SELL_GS)
	{
		if(!response) return 1;
		new str[248];
		SetPVarInt(playerid, "SellingGs", ReturnPlayerGasStationID(playerid, (listitem + 1)));
		format(str, sizeof(str), "Are you sure you want to sell gas station ID: %d", GetPVarInt(playerid, "SellingGs"));
				
		ShowPlayerDialog(playerid, DIALOG_SELL_GS, DIALOG_STYLE_MSGBOX, "Sell Gas Station", str, "Sell", "Cancel");
	}
	if(dialogid == DIALOG_SELL_GS)
	{
		if(response)
		{
			new bid = GetPVarInt(playerid, "SellingGs"), price;
			price = gsData[bid][gPrice] / 2;
			GivePlayerMoney(playerid, price);
			Info(playerid, "You have successfully sold gas station ID (%d) for half price ("LG_E"%s"WHITE_E") of what you bought it for.", bid, FormatMoney(price));
			Gas_Reset(bid);
			GStation_Save(bid);
			GStation_Refresh(bid);
		}
		DeletePVar(playerid, "SellingGs");
		return 1;
	}
	if(dialogid == GPS_NEAREST_GSTATION)
	{
		if(response)
		{
			new id = ReturnGStationNearestID(playerid, (listitem+1));
			DisablePlayerRaceCheckpoint(playerid);
			SetPlayerRaceCheckpoint(playerid, 1, gsData[id][gsPosX], gsData[id][gsPosY], gsData[id][gsPosZ], 0.0, 0.0, 0.0, 7.0); //GPS GAS STATION
			Info(playerid, "GPS Active! Gas Station located %0.0fm away at %s has been marked", GetPlayerDistanceFromPoint(playerid, gsData[id][gsPosX], gsData[id][gsPosY], gsData[id][gsPosZ]), GetLocation(gsData[id][gsPosX], gsData[id][gsPosY], gsData[id][gsPosZ]));
		}
	}
	if(dialogid == DIALOG_BERANKAS_CODE)
	{
		if(response)
		{
			new id = g_PlayerRobbery[playerid];
			if(id == -1) return 1;

			new coderob = strval(inputtext);
			if(coderob == g_BerankasCode[id])
			{
				if(AccountData[playerid][ActivityTime] != 0) return ShowTDN(playerid, NOTIFICATION_WARNING, "You are doing something, please wait!");

				Info(playerid, "You have successfully entered the hack code!");
                
                AccountData[playerid][ActivityTime] = 1;
                pTimerOpenRobb[playerid] = SetTimerEx("OpenRobbery", 1000, true, "dd", playerid);
				ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 1, 1, 1, 1, 0, 1);
                PlayerTextDrawSetString(playerid, ProgressBar[playerid][2], "Opening Safe");
                ShowProgressBar(playerid);
			}
			else
			{
				new retry = g_RobberyTime = 30;
				SendClientMessageEx(playerid, -1, ""YELLOW"[Robbery]: "WHITE"You failed to enter the safe code, please try again in %d seconds", retry);
				DurringRobbery[playerid] = false;
				g_BerankasCode[id] = 0;
				//UpdateRobberyTextLabel(id);
			
				new Float:px, Float:py, Float:pz;
    			GetPlayerPos(playerid, px, py, pz);

				SendClientMessageToAllEx(-1, "{201EE5}POLICE:{FFFFFF} A robbery has occurred at %s. Residents please stay away from the robbery area!", GetLocation(px, py, pz));
				foreach(new i : Player) 
				{
					if (AccountData[i][pSpawned] && AccountData[i][pFaction] == FACTION_POLISI && AccountData[i][pDutyPD])
					{
						static shstr[255];
						format(shstr, sizeof(shstr), "A robbery has occurred at~n~%s", GetLocation(px, py, pz));
						//RobberyShowTD(i, shstr);
									
						SetPlayerRaceCheckpoint(i, 1, px, py, pz, 0.0, 0.0, 0.0, 5.0);
						Warning(i, "The robbery location has been marked on the blip on your map!");
					}
				}
			}
		}
	}
	if(dialogid == DIALOG_MENUMAKAN)
    {
        if(!response) return 1;

        if(AccountData[playerid][pFaction] != FACTION_PEDAGANG)
        {
            ShowTDN(playerid, NOTIFICATION_ERROR, "Only merchants can change menu prices.");
            ShowMenuMakanan(playerid);
            return 1;
        }
        if(AccountData[playerid][pFactionRank] < 6)
        {
            ShowTDN(playerid, NOTIFICATION_ERROR, "Minimum rank 5-6 to change menu prices!");
            ShowMenuMakanan(playerid);
            return 1;
        }
        switch(listitem)
        {
            case 0: ShowUbahHargaLow(playerid); 
            case 1: ShowUbahHargaMedium(playerid); 
            case 2: ShowUbahHargaHigh(playerid); 
			case 3: ShowUbahHargaSpecial(playerid);
            default:ShowMenuMakanan(playerid); 
        }
        return 1;
    }
    if(dialogid == DIALOG_UBAHHARGA_LOW)
    {
        if(!response) return 1;
        new hargabaru = strval(inputtext);
        if(hargabaru < 1)
        {
            ShowTDN(playerid, NOTIFICATION_ERROR, "Invalid price!");
            return 1;
        }
        hargalow = hargabaru;
		new query[128];
		format(query, sizeof(query), "UPDATE brankas_lounges SET hargalows='%d' WHERE id=0",hargalow);
		mysql_tquery(g_SQL, query);
		ShowTDN(playerid, NOTIFICATION_SUKSES, "Low menu price successfully changed!");
    }
    if(dialogid == DIALOG_UBAHHARGA_MEDIUM)
    {
        if(!response) return 1;
        new hargabaru = strval(inputtext);
        if(hargabaru < 1)
        {
            ShowTDN(playerid, NOTIFICATION_ERROR, "Invalid price!");
            return 1;
        }
        hargamedium = hargabaru;
		new query[128];
		format(query, sizeof(query), "UPDATE brankas_lounges SET hargamediums='%d' WHERE id=0",hargamedium);
		mysql_tquery(g_SQL, query);
		ShowTDN(playerid, NOTIFICATION_SUKSES, "Medium menu price successfully changed!");
    }
    if(dialogid == DIALOG_UBAHHARGA_HIGH)
    {
        if(!response) return 1;
        new hargabaru = strval(inputtext);
        if(hargabaru < 1)
        {
            ShowTDN(playerid, NOTIFICATION_ERROR, "Invalid price!");
            return 1;
        }
        hargahigh = hargabaru;
		new query[128];
		format(query, sizeof(query), "UPDATE brankas_lounges SET hargahighs='%d' WHERE id=0",hargahigh);
		mysql_tquery(g_SQL, query);
		ShowTDN(playerid, NOTIFICATION_SUKSES, "High menu price successfully changed!");
    }
	if(dialogid == DIALOG_UBAHHARGA_SPECIAL)
    {
        if(!response) return 1;
        new hargabaru = strval(inputtext);
        if(hargabaru < 1)
        {
            ShowTDN(playerid, NOTIFICATION_ERROR, "Invalid price!");
            return 1;
        }
        hargaspecial = hargabaru;
		new query[128];
		format(query, sizeof(query), "UPDATE brankas_lounges SET hargaspecialis='%d' WHERE id=0",hargaspecial);
		mysql_tquery(g_SQL, query);
		ShowTDN(playerid, NOTIFICATION_SUKSES, "Special menu price successfully changed!");
    }
	if(dialogid == DialogKargoRemake)
	{
		if(response)
		{
			switch(listitem)
			{
				case 0: 
				{
					new Float:px, Float:py, Float:pz, Float:pa;
					GetPlayerPos(playerid, px, py, pz);
					GetPlayerFacingAngle(playerid, pa);

					// Spawn trailer & job vehicle
					PlayerKargoVars[playerid][KargoTrailer] = CreateVehicle(584, px, py, pz, pa, -1, -1, 60000, 0);
					CreateJobVehicle(playerid, 515, px+4.0, py+4.0, pz, 316.0, -1, -1, true, false);

					PlayerKargoVars[playerid][PertaminaObject] = CreateDynamicObject(19482,0.0,0.0,-1000.0,0.0,0.0,0.0,0,0,-1,300.0,300.0);
					SetDynamicObjectMaterialText(PlayerKargoVars[playerid][PertaminaObject], 0, "{000000}PERTAMINA", 130, "Arial", 60, 1, 0, 0, 1);
					AttachDynamicObjectToVehicle(PlayerKargoVars[playerid][PertaminaObject], PlayerKargoVars[playerid][KargoTrailer], -1.085, -0.650, 0.765, 0.0, -39.799, 180.0);

					// Fuel & Engine
					new randsbensin = RandomEx(55, 100);
					VehicleCore[JobVehicle[AccountData[playerid][pJobVehicle]][Vehicle]][vCoreFuel] = randsbensin;
					SwitchVehicleEngine(JobVehicle[AccountData[playerid][pJobVehicle]][Vehicle], true);
					AttachTrailerToVehicle(PlayerKargoVars[playerid][KargoTrailer], JobVehicle[AccountData[playerid][pJobVehicle]][Vehicle]);

					// Set last checkpoint from index
					if(KargoSaveCP[playerid] >= 0 && KargoSaveCP[playerid] < MAX_KARGO)
					{
						new Float:x, Float:y, Float:z;
						GetKargoCheckpointPos(KargoSaveCP[playerid], x, y, z);
						SetPlayerRaceCheckpoint(playerid, 1, x, y, z, x, y, z, 5.0);
						KargoIndex[playerid] = 1;
					}
					if(KargoIndex[playerid] == 2)
					{
						SendClientMessageEx(playerid, -1, ""YELLOW"[i]"WHITE_E": Deliver the cargo back to "YELLOW"Tanjung Priok port. "WHITE_E"Follow the marker provided!");
						SetPlayerRaceCheckpoint(playerid, 1, -1547.1716, 125.6070, 3.5547, -1547.1716, 125.6070, 3.5547, 5.0);
						KargoIndex[playerid] = 2;
					}
					
					Info(playerid, ""GRAY"Cargo continued from last checkpoint.");
				}
				case 1:
				{
					// Reset cargo
					if(IsValidVehicle(PlayerKargoVars[playerid][KargoTrailer]))
						DestroyVehicle(PlayerKargoVars[playerid][KargoTrailer]);

					DestroyJobVehicle(playerid);

					if(IsValidDynamicObject(PlayerKargoVars[playerid][PertaminaObject]))
						DestroyDynamicObject(PlayerKargoVars[playerid][PertaminaObject]);

					PlayerKargoVars[playerid][KargoStarted] = false;
					KargoIndex[playerid] = -1;

					SendClientMessage(playerid, COLOR_YELLOW, "Cargo has been reset.");
				}
			}
		}
	}
	if(dialogid == DIALOG_CLICKPLAYER)
	{
		if(!response)
		{
			ClickPlayerID[playerid] = -1;
			ShowTDN(playerid, NOTIFICATION_INFO, "You have canceled the selection");
			return 1;
		}

		if(ClickPlayerID[playerid] == -1)
		{
			return ShowTDN(playerid, NOTIFICATION_ERROR, "You haven't selected any player!");
		}

		new targetid = ClickPlayerID[playerid];
		if(!IsPlayerConnected(targetid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is not connected to the server!");
		switch(listitem)
		{
			case 2:// spectator
			{
				if(AccountData[playerid][pAdmin] < AccountData[targetid][pAdmin]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Cannot do this to your superior Admin!");
				if(!AccountData[targetid][pSpawned]) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player has not spawned!");
				if(GetPlayerState(playerid) != PLAYER_STATE_SPECTATING)
				{
					GetPlayerPos(playerid, AccountData[playerid][pPosX], AccountData[playerid][pPosY], AccountData[playerid][pPosZ]);
					GetPlayerFacingAngle(playerid, AccountData[playerid][pPosA]);

					AccountData[playerid][pInt] = GetPlayerInterior(playerid);
					AccountData[playerid][pWorld] = GetPlayerVirtualWorld(playerid);
				}
				SetPlayerInterior(playerid, GetPlayerInterior(targetid));
				SetPlayerVirtualWorld(playerid, GetPlayerVirtualWorld(targetid));
				TogglePlayerSpectating(playerid, true);

				if(IsPlayerInAnyVehicle(targetid))
				{
					new vehid = GetPlayerVehicleID(targetid);
					PlayerSpectateVehicle(playerid, GetPlayerVehicleID(targetid));
					if(GetPlayerState(targetid) == PLAYER_STATE_DRIVER)
					{
						SendClientMessageEx(playerid, X11_ARWIN, "[AdmCmd] You are now monitoring "YELLOW"%s(%d)"ARWIN1" who is driving "YELLOW"%s(%d)", AccountData[targetid][pName], targetid, GetVehicleModelName(GetPlayerVehicleID(targetid)), vehid);
					}
					else
					{
						SendClientMessageEx(playerid, X11_ARWIN, "[AdmCmd] You are now monitoring "YELLOW"%s(%d)"ARWIN1" who is a passenger in "YELLOW"%s(%d)", AccountData[targetid][pName], targetid, GetVehicleModelName(GetPlayerVehicleID(targetid)), vehid);
					}
				}
				else
				{
					PlayerSpectatePlayer(playerid, targetid);
				}
				AccountData[targetid][playerSpectated] ++;
				AccountData[playerid][pSpec] = targetid;
				ShowSpectatorInfo(playerid, true);
				SendStaffMessage(X11_ARWIN, ""RED"%s"ARWIN1" is monitoring "YELLOW"%s(%d)", AccountData[playerid][pAdminname], AccountData[targetid][pName], targetid);
			}
			case 3:// Gethere
			{
				if(AccountData[targetid][pJail]) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is in admin jail!");
				if(AccountData[targetid][pArrest]) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is in police jail!");
				if(AccountData[playerid][pAdmin] < AccountData[targetid][pAdmin]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Cannot do this to your superior Admin!");

				SendPlayerToPlayer(targetid, playerid);
				SendClientMessageEx(playerid, X11_ARWIN, "[AdmCmd]"YELLOW" %s(%d)"ARWIN1" has been pulled to your position!", AccountData[targetid][pName], targetid);
				SendClientMessageEx(targetid, X11_ARWIN, "[AdmCmd]"RED" %s"ARWIN1" has pulled you to their position", AccountData[playerid][pAdminname]);
			}
			case 4:// Goto
			{
				SendPlayerToPlayer(playerid, targetid);
				SendClientMessageEx(playerid, X11_ARWIN, "[AdmCmd] You have teleported to "YELLOW"%s(%d)'s"ARWIN1" position", AccountData[targetid][pName], targetid);
				SendClientMessageEx(targetid, X11_ARWIN, "[AdmCmd]"RED" %s"ARWIN1" has teleported to your position", AccountData[playerid][pAdminname]);
			}
			case 5: // banned
			{
				if(AccountData[playerid][pAdmin] < 3) return ShowTDN(playerid, NOTIFICATION_ERROR, "Only level 3 and above can use this command!");
				if(AccountData[playerid][pAdmin] < AccountData[targetid][pAdmin]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Cannot do this to your superior Admin!");
				if(!IsPlayerConnected(targetid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is not connected to the server!");

				new title[100];
				format(title, sizeof(title), "Ban Time - %s(%d)", ReturnName(targetid), targetid);
				ShowPlayerDialog(playerid, DIALOG_BANNEDTIME, DIALOG_STYLE_INPUT, title, "Please enter how many days the player will be banned [enter 0 for permanent]\n"YELLOW"(Please enter the value below):", "Input", "Cancel");
			}
			case 6:// kick
			{
				if(AccountData[playerid][pAdmin] < AccountData[targetid][pAdmin]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Cannot do this to your superior Admin!");
				SendClientMessageToAllEx(X11_ARWIN, "[AdmCmd]"YELLOW" %s(%d)"ARWIN1" has been kicked from the server by "RED"%s.", AccountData[targetid][pName], targetid, AccountData[playerid][pAdminname]);
				SendClientMessageToAllEx(X11_ARWIN, "~> Reason: .");
				KickEx(targetid);
			}
			case 7: //statistics
			{
				Player_Stats(playerid, targetid);
			}
		}
	}
	if(dialogid == DIALOG_BANNEDTIME)
	{
		if(!response)
		{
			ClickPlayerID[playerid] = -1;
			ShowTDN(playerid, NOTIFICATION_INFO, "You have canceled the selection");
			return 1;
		}
		
		new time = strval(inputtext);
		if(time < 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "You cannot enter time below 0!");
		if(AccountData[playerid][pAdmin] < 2 && AccountData[playerid][pAdminGirl ]< 1)
		{
			if(time > 10 || time <= 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "You can only ban for 1 to 10 days!");
		}
		
		SetPVarInt(playerid, "BannedTime", time);
		new title[100];
		format(title, sizeof(title), "Ban Reason - %s(%d)", ReturnName(ClickPlayerID[playerid]), ClickPlayerID[playerid]);
		ShowPlayerDialog(playerid, DIALOG_BANNEDREASON, DIALOG_STYLE_INPUT, title, "Please enter the reason why this player is being banned\n"YELLOW"(Please enter below):", "Input", "Cancel");
	}
	if(dialogid == DIALOG_BANNEDREASON)
	{
		if(!response)
		{
			ClickPlayerID[playerid] = -1;
			ShowTDN(playerid, NOTIFICATION_INFO, "You have canceled the selection");
			return 1;
		}

		new time = GetPVarInt(playerid, "BannedTime");
		new banTime;

		if(strlen(inputtext) > 128)
		{
			new title[100];
			format(title, sizeof(title), "Ban Reason - %s(%d)", ReturnName(ClickPlayerID[playerid]), ClickPlayerID[playerid]);
			ShowPlayerDialog(playerid, DIALOG_BANNEDREASON, DIALOG_STYLE_INPUT, title, "Error: You cannot enter more than 128 characters!\nPlease enter the reason why this player is being banned\n"YELLOW"(Please enter below):", "Input", "Cancel");
			return 1;
		}

		new PlayerIP[16], PlayerName[32];
		GetPlayerName(ClickPlayerID[playerid], PlayerName, sizeof(PlayerName));
		GetPlayerIp(ClickPlayerID[playerid], PlayerIP, sizeof(PlayerIP));

		if(time != 0)
		{
			SendClientMessageToAllEx(X11_ARWIN, "[AdmCmd]"RED" %s"ARWIN1" has banned player"YELLOW" %s(%d)"ARWIN1" for "YELLOW"%d days", AccountData[playerid][pAdminname], PlayerName, ClickPlayerID[playerid], time);
			SendClientMessageToAllEx(X11_ARWIN, "~> Reason: %s", inputtext);

			new shstr[128];
			format(shstr, sizeof(shstr), "Banned %s for %d days with reason %s", PlayerName, time, inputtext);
			AddAdminLog(AccountData[playerid][pName], AccountData[playerid][pUCP], GetStaffRank(playerid), shstr);
		}
		else
		{
			SendClientMessageToAllEx(X11_ARWIN, "[AdmCmd]"RED" %s"ARWIN1" has "RED"Permanently"ARWIN1" banned player"YELLOW" %s(%d)", AccountData[playerid][pAdminname], PlayerName, ClickPlayerID[playerid]);
			SendClientMessageToAllEx(X11_ARWIN, "~> Reason: %s", inputtext);

			new shstr[128];
			format(shstr, sizeof(shstr), "Banned %s permanently with reason %s", PlayerName, inputtext);
			AddAdminLog(AccountData[playerid][pName], AccountData[playerid][pUCP], GetStaffRank(playerid), shstr);
		}
		if(time != 0)
		{
			banTime = gettime() + (time * 86400);
			SendClientMessageEx(ClickPlayerID[playerid], X11_ARWIN, "[AdmCmd] Your account has been banned for "YELLOW"%d days"ARWIN1" with reason: %s", time, inputtext);
		}
		else
		{
			SendClientMessageEx(ClickPlayerID[playerid], X11_ARWIN, "[AdmCmd] Your account has been "RED"Permanently "ARWIN1"banned with reason: %s", inputtext);
			banTime = time;
		}
		new query[248], date;
		date = gettime();
		mysql_format(g_SQL, query, sizeof(query), "INSERT INTO `player_bans` (`name`, `ip`, `admin`, `reason`, `ban_date`, `ban_expire`) VALUES ('%s', '%s', '%s', '%s', '%d', '%d')", AccountData[ClickPlayerID[playerid]][pUCP], PlayerIP, AccountData[playerid][pAdminname], inputtext, gettime(), banTime);
		mysql_tquery(g_SQL, query);

		mysql_format(g_SQL, query, sizeof(query), "INSERT INTO `warninglogs` SET `pID`=%d, `WarnTime`=%d, `WarnType`=3, `WarnSender`='%s', `WarnReason`='%s'", AccountData[ClickPlayerID[playerid]][pID], date, AccountData[playerid][pAdminname], inputtext);
		mysql_tquery(g_SQL, query);

		new Status[128];
		if(time != 0) {
			format(Status, sizeof(Status), "%d Days", time);
		} else {
			format(Status, sizeof(Status), "Permanent");
		}
		// format(shstr, sizeof(shstr), "**Admin:** %s\n**UCP Banned:** %s\n**Ban Duration:** %s\n**Ban Date:** %s\n**Reason:** %s", AccountData[playerid][pAdminname], AccountData[ClickPlayerID[playerid]][pUCP], Status, ReturnDate(gettime()), inputtext);
		// SendEmbedMessage("Nexus City", shstr, "Kemanan Nexus City #1", "", "", "1152229209498980392", 0xff8fd5);
		KickEx(ClickPlayerID[playerid]);

		SetPVarInt(playerid, "BannedTime", -1);
		ClickPlayerID[playerid] = -1;
	}
	if(dialogid == DIALOG_VIP_NAME)
	{
		if(!response) return 1;
		if(!AccountData[playerid][pVip]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not a VIP user!");

		if(isnull(inputtext)) return ShowPlayerDialog(playerid, DIALOG_VIP_NAME, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- VIP Name Custom",
		"Error: Cannot be empty!\nUse the format below to add colors\
		\n- (b) = Blue Color\
		\n- (p) = Pink Color\
		\n- (bl) = Black Color\
		\b- (w) = White Color\
		\n- (r) = Red Color\
		\n- (g) = Green Color\
		\n- (y) = Yellow Color\
		\n\nExample: (r)Red (y)Yellow (g)Green = Colors will be Red Yellow Green\
		\n(Enter your custom VIP name below):", "Submit", "Cancel");

		format(AccountData[playerid][pVipNameCustom], 256, ReplaceString(inputtext));
		ShowTDN(playerid, NOTIFICATION_SUKSES, "Successfully changed VIP Tag Name!");
	}
	if(dialogid == DIALOG_DISPLAYBANNED)
	{
		if(!response) return KickEx(playerid);

		KickEx(playerid);
	}
	if(dialogid == DIALOG_MIXER)
	{
		if(!response) return SelectTextDraw(playerid, X11_DEEPSKYBLUE1);
        if(isnull(inputtext)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Measurement cannot be empty!");
		if(!IsNumeric(inputtext)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Only numbers!");
		if(strval(inputtext) < 1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Measurement cannot be less than 1!");
		switch(jobs::mixer[playerid][mixerSelectCase])
		{
			case 1:
			{
                PlayerTextDrawSetString(playerid, jobs::Pmixer[playerid][5], inputtext);
				jobs::mixer[playerid][mixerConfirm][0] = strval(inputtext);
				ShowTDN(playerid, NOTIFICATION_SUKSES, "Successfully set cement measurement");
			}
			case 2:
			{
                PlayerTextDrawSetString(playerid, jobs::Pmixer[playerid][6], inputtext);
				jobs::mixer[playerid][mixerConfirm][1] = strval(inputtext);
				ShowTDN(playerid, NOTIFICATION_SUKSES, "Successfully set sand measurement");
			}
			case 3:
			{
                PlayerTextDrawSetString(playerid, jobs::Pmixer[playerid][7], inputtext);
				jobs::mixer[playerid][mixerConfirm][2] = strval(inputtext);
				ShowTDN(playerid, NOTIFICATION_SUKSES, "Successfully set gravel 1-2 measurement");
			}
			case 4:
			{
                PlayerTextDrawSetString(playerid, jobs::Pmixer[playerid][8], inputtext);
				jobs::mixer[playerid][mixerConfirm][3] = strval(inputtext);
				ShowTDN(playerid, NOTIFICATION_SUKSES, "Successfully set gravel 2-3 measurement");
			}
			case 5:
			{
                PlayerTextDrawSetString(playerid, jobs::Pmixer[playerid][9], inputtext);
				jobs::mixer[playerid][mixerConfirm][4] = strval(inputtext);
				ShowTDN(playerid, NOTIFICATION_SUKSES, "Successfully set water measurement");
			}
		}
		SelectTextDraw(playerid, X11_DEEPSKYBLUE1);
	}
    return 1;
}