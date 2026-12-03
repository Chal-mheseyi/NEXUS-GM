#include <YSI\y_hooks>

CMD:jailall(playerid, params[])
{
	if(AccountData[playerid][pAdmin] < 7)
		return PermissionError(playerid);
	
	new minutes, denda, reason[125];
	if(sscanf(params, "dds[125]", minutes, denda, reason))
		return Syntax(playerid, "/jailall [minutes] [fine] [reason]");
	
	if(minutes < 1)
		return Error(playerid, "You cannot jail for less than 1 minute!");
	
	if(denda < 0)
		return Error(playerid, "You cannot set a fine below $0");
	
	foreach(new i : Player) if (IsPlayerConnected(i) && AccountData[i][pSpawned])
	{
		if(AccountData[i][pInjured]) {
			AccountData[i][pInjured] = 0;
			AccountData[i][pInjuredTime] = 0;
		}
		AccountData[i][pJail] = true;
		AccountData[i][pJailTime] = minutes * 60;
		format(AccountData[i][pJailReason], sizeof(reason), reason);
		format(AccountData[i][pJailBy], MAX_PLAYER_NAME, AccountData[playerid][pAdminname]);
		
		TakeMoney(i, denda);
		SpawnPlayerInJail(i);

		SendClientMessageToAllEx(X11_DARKORANGE, "[AdmCmd] All online players have been jailed for %d minutes with a fine of %s by %s", minutes, FormatMoney(denda), AccountData[playerid][pAdminname]);
		SendClientMessageToAllEx(X11_DARKORANGE, "Reason ~> %s", reason);
	}

	static shstr[128];
	format(shstr, sizeof(shstr), "Using cmd /jailall to all online players for %d minutes + %s fine", minutes, FormatMoney(denda));
	AddAdminLog(AccountData[playerid][pName], AccountData[playerid][pUCP], GetStaffRank(playerid), shstr);
	return 1;
}

CMD:rall(playerid, params[])
{
	if(AccountData[playerid][pAdmin] < 7)
		return PermissionError(playerid);

	foreach(new i : Player) if (IsPlayerConnected(i)) if (AccountData[i][pAdmin] > 0 || AccountData[i][pTheStars] > 0)
	{
		AccountData[i][aReceivedReports] = 0;
	}
	mysql_tquery(g_SQL, "UPDATE `player_characters` SET `Char_AdminPoint`=0");
	SendStaffMessage(X11_ARWIN, ""RED"%s"ARWIN1" has reset all admin points", AccountData[playerid][pAdminname]);
	
	static shstr[128];
	format(shstr, sizeof(shstr), "Using cmd /rall to all administrators");
	AddAdminLog(AccountData[playerid][pName], AccountData[playerid][pUCP], GetStaffRank(playerid), shstr);
	return 1;
}

CMD:oresetharta(playerid, params[])
{
	if(AccountData[playerid][pAdmin] < 7)	
		return PermissionError(playerid);

	new playerName[24], onlinePlayerName[24];
	if(sscanf(params, "s[24]", playerName)) 
		return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/oresetharta [player name]");
	
	foreach(new i : Player) if (IsPlayerConnected(i))
	{
		GetPlayerName(i, onlinePlayerName, MAX_PLAYER_NAME);

		if(strfind(onlinePlayerName, playerName, true) != -1)
		{
			return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is currently online! use '/resetharta'");
		}
	}

	new cQuery[200];
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "SELECT `pID` FROM `player_characters` WHERE `Char_Name`='%s'", playerName);
	mysql_tquery(g_SQL, cQuery, "ResetHartaOffline", "ds", playerid, playerName);
	return 1;
}

forward ResetHartaOffline(playerid, name[]);
public ResetHartaOffline(playerid, name[])
{
	if(!cache_num_rows())
	{
		return Error(playerid, "No account found with the name "YELLOW"%s", name);
	}
	else
	{
		new dbid;
		cache_get_value_index_int(0, 0, dbid);

		mysql_tquery(g_SQL, sprintf("DELETE FROM `inventory` WHERE `ID`=%d", dbid));
		mysql_tquery(g_SQL, sprintf("DELETE FROM `player_gudang` WHERE `ID`=%d", dbid));
		mysql_tquery(g_SQL, sprintf("DELETE FROM `player_housestorage` WHERE `ID`=%d", dbid));
		mysql_tquery(g_SQL, sprintf("DELETE FROM `player_rusunstorage` WHERE `ID`=%d", dbid));
		mysql_tquery(g_SQL, sprintf("DELETE FROM `player_vehicles` WHERE `PVeh_OwnerID`=%d", dbid));
		mysql_tquery(g_SQL, sprintf("UPDATE `player_characters` SET `Char_Money`=0, `Char_BankMoney`=0, `Char_RedMoney`=0 WHERE `pID`=%d", dbid));

		SendStaffMessage(X11_ARWIN, ""RED"%s"ARWIN1" has reset all assets (offline) of account "YELLOW"%s.", AccountData[playerid][pAdminname], name);
	}
	return 1;
}

CMD:resetharta(playerid, params[])
{
	if(AccountData[playerid][pAdmin] < 7) 
		return PermissionError(playerid);
	
	new otherid;
	if(sscanf(params, "u", otherid)) 
		return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/resetharta [name/playerid]");
	
	if(!IsPlayerConnected(otherid))
		return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is not connected to the server!");
	
	SetPVarInt(playerid, "ResetPlayerID", otherid);
	Dialog_Show(playerid, ResetHarta_Conf, DIALOG_STYLE_MSGBOX, sprintf("%s | %s (%d)", AccountData[otherid][pUCP], ReturnName(otherid), otherid),
	""WHITE"Are you sure you want to reset this player's assets"YELLOW" %s(%d)?\n\n"RED"NOTE:"WHITE"This action will delete all player items such as:\
	\n- Inventory\
	\n- Warehouse Storage\
	\n- House Storage\
	\n- Apartment Storage", "Reset", "Cancel", ReturnName(otherid), otherid);
	return 1;
}

Dialog:ResetHarta_Conf(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		new otherid = GetPVarInt(playerid, "ResetPlayerID");
		if(!IsPlayerConnected(otherid))
			return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is not connected to the server!");
		
		Inventory_Clear(otherid);
		TakeMoney(otherid, AccountData[otherid][pMoney]);
		AccountData[otherid][pBankMoney] -= AccountData[otherid][pBankMoney];
		mysql_tquery(g_SQL, sprintf("DELETE FROM `player_gudang` WHERE `ID`=%d", AccountData[otherid][pID]));
		mysql_tquery(g_SQL, sprintf("DELETE FROM `player_housestorage` WHERE `ID`=%d", AccountData[otherid][pID]));
		mysql_tquery(g_SQL, sprintf("DELETE FROM `player_rusunstorage` WHERE `ID`=%d", AccountData[otherid][pID]));
		mysql_tquery(g_SQL, sprintf("DELETE FROM `player_vehicles` WHERE `PVeh_OwnerID`=%d", AccountData[otherid][pID]));

		SendStaffMessage(X11_ARWIN, ""RED"%s"ARWIN1" has reset all assets of player "YELLOW"%s(%d).", AccountData[playerid][pAdminname], ReturnName(otherid), otherid);
		DeletePVar(playerid, "ResetPlayerID");
	}
	else
	{
		Info(playerid, "You have canceled resetting the player's assets");
		DeletePVar(playerid, "ResetPlayerID");
	}
	return 1;
}

alias:schedulemt("smt")
CMD:schedulemt(playerid, params[])
{
	if(AccountData[playerid][pAdmin] < 4) return PermissionError(playerid);

	new 
		option[24],
		nextParams[128];
	
	if(g_Schedule) {
		g_Schedule = 0;
		g_ScheduleTime = 0;
		return SendClientMessageToAllEx(X11_RED, "[AdmCmd] %s"ARWIN1" has cancelled the maintenance schedule.", AccountData[playerid][pAdminname]);
	}

	if(sscanf(params, "s[24]S()[128]", option, nextParams)) return Syntax(playerid, "/schedulemt [option] (hour, minute)");
	if(!strcmp(option, "hour", true))
	{
		new time;
		if(sscanf(nextParams, "d", time)) return Syntax(playerid, "/schedulemt [hour] [how many hours until maintenance [hours]]");
		if(time < 1) return Error(playerid, "Cannot be less than 1 hour!");
		
		g_Schedule = 1;
		g_ScheduleTime = gettime() + time*3600;
		SendClientMessageToAllEx(X11_RED, "[AdmCmd] "ARWIN1"Server maintenance has been scheduled for %s", ReturnDate(g_ScheduleTime));
	}
	else if(!strcmp(option, "minute", true))
	{
		new time;
		if(sscanf(nextParams, "d", time)) return Syntax(playerid, "/schedulemt [minute] [how many minutes until maintenance [minutes]]");
		if(time < 1) return Error(playerid, "Cannot be less than 1 minute!");
		
		g_Schedule = 1;
		g_ScheduleTime = gettime() + time*60;
		SendClientMessageToAllEx(X11_RED, "[AdmCmd] "ARWIN1"Server maintenance has been scheduled for %s", ReturnDate(g_ScheduleTime));
	}
	else Syntax(playerid, "/schedulemt [option] (hour, minute)");
	return 1;
}

CMD:aresetpoint(playerid, params[])
{
	if(AccountData[playerid][pAdmin] < 7) return PermissionError(playerid);

	new otherid;
	if(sscanf(params, "u", otherid)) return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/aresetpoint [name/playerid]");
	if(!IsPlayerConnected(otherid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is not connected to the server!");
	if(!AccountData[otherid][pAdmin] || !AccountData[otherid][pTheStars]) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is not an admin or The Stars member!");

	AccountData[otherid][aReceivedReports] = 0;
	SendStaffMessage(X11_ARWIN, ""RED"%s"ARWIN1" has reset admin points of "RED"%s", AccountData[playerid][pAdminname], AccountData[otherid][pAdminname]);
	return 1;
}

CMD:aresign(playerid, params[])
{
	if(AccountData[playerid][pAdmin] < 7) return PermissionError(playerid);

	new ucpname[24], cQuery[200];
	if(sscanf(params, "s[24]", ucpname)) return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/aresign [ucp name]");
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "SELECT * FROM `player_characters` WHERE `Char_UCP`='%s'", ucpname);
	mysql_tquery(g_SQL, cQuery, "ResignedStaff", "ds", playerid, ucpname);
	return 1;
}

forward ResignedStaff(playerid, ucp[]);
public ResignedStaff(playerid, ucp[])
{
	if(!cache_num_rows())
	{
		return Error(playerid, "No account found with UCP %s", ucp);
	}
	else
	{
		SendStaffMessage(X11_ARWIN, ""RED"%s"ARWIN1" has set Resign status on account UCP "YELLOW"%s", AccountData[playerid][pAdminname], ucp);

		new cQuery[200];
		mysql_format(g_SQL, cQuery, sizeof(cQuery), "UPDATE `player_characters` SET `Char_Admin`=0, `Char_AdminName`='%s' WHERE `Char_UCP`='%s'", ucp, ucp);
		mysql_tquery(g_SQL, cQuery);
	}
	return 1;
}

CMD:forceahide(playerid, params[])
{
	if(AccountData[playerid][pAdmin] < 7) return PermissionError(playerid);

	new otherid;
	if(sscanf(params, "u", otherid)) return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/forceahide [name/playerid]");
	if(otherid == INVALID_PLAYER_ID) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is not connected to the server!");
	
	if(!AccountData[otherid][pAdminHide])
	{
		AccountData[otherid][pAdminHide] = 1;
		ShowTDN(playerid, NOTIFICATION_INFO, sprintf("You have hidden admin status of %s", AccountData[otherid][pAdminname]));
	}
	else
	{
		AccountData[otherid][pAdminHide] = 0;
		ShowTDN(playerid, NOTIFICATION_INFO, sprintf("You have shown admin status of %s", AccountData[otherid][pAdminname]));
	}
	return 1;
}

task InfoScheduleMT[60000]()
{
	if(g_Schedule)
	{
		SendClientMessageToAllEx(X11_RED, "[AdmCmd]"ARWIN1" Server maintenance has been scheduled for %s", ReturnDate(g_ScheduleTime));
	}
	return 1;
}

task ScheduleMTExecute[1000]()
{
    if(g_Schedule)
	{
		if(g_ScheduleTime != 0 && g_ScheduleTime <= gettime())
		{
			SaveAll();
			SendClientMessageToAllEx(X11_RED, "[AdmCmd]"ARWIN1" Server has backed up all player and vehicle data to "DEEPSKYBLUE1"Nexus City Database");
			SendRconCommand("exit");
		}
	}
    return 1;
}

CMD:addapoint(playerid, params[])
{
	if(AccountData[playerid][pAdmin] < 7)
		return PermissionError(playerid);
	
	new otherid, value;
	if(sscanf(params, "ud", otherid, value)) return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/addapoint [name/playerid] [amount (1 - 5)]");
	if(!IsPlayerConnected(otherid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is not connected to the server!");
	if(value < 1 || value > 5) return ShowTDN(playerid, NOTIFICATION_ERROR, "Cannot be less than 1 or more than 5!");

	AccountData[otherid][aReceivedReports] += value;
	SendStaffMessage(X11_ARWIN, ""RED"%s"ARWIN1" has added admin points to "RED"%s"ARWIN1" by %d points", AccountData[playerid][pAdminname], AccountData[otherid][pAdminname], value);
	return 1;
}

CMD:deletechar(playerid, params[])
{
	if(AccountData[playerid][pAdmin] < 7)
		return PermissionError(playerid);
	
	new ucpname[24];
	if(sscanf(params, "s[24]", ucpname)) return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/deletechar [ucp name]");
	
	new query[200];
	mysql_format(g_SQL, query, sizeof(query), "SELECT `Char_Name` FROM `player_characters` WHERE `Char_UCP`='%s'", ucpname);
	mysql_tquery(g_SQL, query, "DeleteCharQuery", "ds", playerid, ucpname);
	SetPVarString(playerid, "DCharUCP", ucpname);
	return 1;
}

forward DeleteCharQuery(playerid, UCP[]);
public DeleteCharQuery(playerid, UCP[])
{
	if(!cache_num_rows())
	{
		Error(playerid, "No account found with UCP "RED"%s", UCP);
		return 1;
	}
	else
	{
		new sha[258], charname[MAX_PLAYER_NAME];
		for(new i; i < cache_num_rows(); i ++)
		{
			cache_get_value_name(i, "Char_Name", charname);
			
			format(sha, sizeof(sha), "%s%s\n", sha, charname);
		}
		Dialog_Show(playerid, DeleteCharList, DIALOG_STYLE_LIST, sprintf(""TCRP"Nexus City "WHITE"- Characters %s", UCP), sha, "Delete", "Cancel");
	}
	return 1;
}

Dialog:DeleteCharList(playerid, response, listitem, inputtext[])
{
	if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "You have canceled your selection");
	if(AccountData[playerid][pAdmin] < 7) return PermissionError(playerid);

	new frmtdel[159], ucpname[24], Cache:execute;
	GetPVarString(playerid, "DCharUCP", ucpname, sizeof(ucpname));
	mysql_format(g_SQL, frmtdel, sizeof(frmtdel), "SELECT * FROM `player_characters` WHERE `Char_UCP`='%s'", ucpname);
	execute = mysql_query(g_SQL, frmtdel, true);
	if(cache_num_rows())
	{
		new charname[MAX_PLAYER_NAME], kckstr[178], playerID;

		if(listitem >= 0 && listitem < cache_num_rows())
		{
			cache_get_value_name_int(listitem, "pID", playerID);
			cache_get_value_name(listitem, "Char_Name", charname);

			format(kckstr, sizeof(kckstr), "You have successfully deleted character:\
			\nCharacter Name: %s\
			\nUCP Name: %s\
			\nDatabase ID: %d", charname, ucpname, playerID);
			ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, ""TCRP"Nexus City "WHITE"- Delete Character", kckstr, "Close", "");

			mysql_tquery(g_SQL, sprintf("DELETE FROM `player_characters` WHERE `pID`=%d", playerID));
			mysql_tquery(g_SQL, sprintf("DELETE FROM `player_vehicles` WHERE `PVeh_OwnerID`=%d", playerID));
			mysql_tquery(g_SQL, sprintf("DELETE FROM `inventory` WHERE `ID`=%d", playerID));
			mysql_tquery(g_SQL, sprintf("DELETE FROM `contacts` WHERE `ID`=%d", playerID));
			mysql_tquery(g_SQL, sprintf("DELETE FROM `player_gudang` WHERE `ID`=%d", playerID));
			mysql_tquery(g_SQL, sprintf("DELETE FROM `player_housestorage` WHERE `ID`=%d", playerID));
			mysql_tquery(g_SQL, sprintf("DELETE FROM `player_rusunstorage` WHERE `ID`=%d", playerID));

			DeletePVar(playerid, "DCharUCP");
		}
	}
	cache_delete(execute);
	return 1;
}

CMD:adminlist(playerid, params[])
{
    if(AccountData[playerid][pAdmin] < 7) return PermissionError(playerid);

    new query[128];
    format(query, sizeof(query), "SELECT Char_Name, Char_Admin, Char_AdminName FROM player_characters WHERE Char_Admin > 0 ORDER BY Char_Admin DESC");
    mysql_tquery(g_SQL, query, "OnAdminListLoad", "i", playerid);
    return 1;
}

forward OnAdminListLoad(playerid);
public OnAdminListLoad(playerid)
{
    new rows;
    cache_get_row_count(rows);

    if(rows == 0)
        return ShowTDN(playerid, NOTIFICATION_ERROR, "No admins registered in the database.");

    new list[2048]; 
    new name[32], adminname[32], adminrank;

    for(new i = 0; i < rows; i++)
    {
        cache_get_value_name(i, "Char_Name", name);
        cache_get_value_name(i, "Char_AdminName", adminname);
        cache_get_value_name_int(i, "Char_Admin", adminrank);

        new line[96];
        format(line, sizeof(line), ""YELLOW"%s ("GRAY"%s - Rank "RED"%d)\n", name, adminname, adminrank);
        strcat(list, line, sizeof(list));
    }

    ShowPlayerDialog(playerid, AdminList, DIALOG_STYLE_LIST, ""TCRP"Nexus City "WHITE"- NexusCity Admin List", list, "Close", "");

    return 1;
}