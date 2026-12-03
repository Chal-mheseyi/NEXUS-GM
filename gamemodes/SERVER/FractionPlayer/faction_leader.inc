// ==============================================================
//  FACTION LEADER TOOLS + FACTION SALARY
//
//  Leader commands : /finvite /fpromote /fdemote /fkick /fkickoff
//  Everyone        : /fmembers (member list)  /fleaderhelp
//  Salary          : paid every hour from the faction money vault
// ==============================================================

// >>> EDIT THESE TABLES <<<
// Index:                    0  Pol    Gov   EMS   Trans Work  Trader Soldier
stock const FactMaxRank[8]       = {0, 15,    8,    11,   5,    6,    6,    5};   // highest rank number of each faction
stock const FactLeaderMinRank[8] = {0, 13,    6,    9,    4,    4,    4,    4};   // minimum rank allowed to invite/promote/demote/kick
stock const FactSalaryBase[8]    = {0, 15000, 15000, 15000, 10000, 10000, 10000, 12000}; // hourly salary base
stock const FactSalaryPerRank[8] = {0, 3000,  3000, 3000, 2000, 2000, 2000, 2500}; // extra hourly salary per rank number

// ---------------- helpers ----------------
Faction_IsLeader(playerid)
{
	new f = AccountData[playerid][pFaction];
	if(f < 1 || f > 7) return 0;
	return (AccountData[playerid][pFactionRank] >= FactLeaderMinRank[f]) ? 1 : 0;
}

Faction_ClearDuty(playerid)
{
	AccountData[playerid][pDutyPD] = false;
	AccountData[playerid][pDutyPemerintah] = false;
	AccountData[playerid][pDutyEms] = false;
	AccountData[playerid][pDutyBengkel] = false;
	AccountData[playerid][pDutyPedagang] = false;
	AccountData[playerid][pDutyGojek] = false;
	AccountData[playerid][pDutyTrans] = false;
	return 1;
}

Faction_IsOnDuty(playerid)
{
	switch(AccountData[playerid][pFaction])
	{
		case FACTION_POLISI: return AccountData[playerid][pDutyPD] ? 1 : 0;
		case FACTION_PEMERINTAH: return AccountData[playerid][pDutyPemerintah] ? 1 : 0;
		case FACTION_EMS: return AccountData[playerid][pDutyEms] ? 1 : 0;
		case FACTION_TRANS: return AccountData[playerid][pDutyTrans] ? 1 : 0;
		case FACTION_BENGKEL: return AccountData[playerid][pDutyBengkel] ? 1 : 0;
		case FACTION_PEDAGANG: return AccountData[playerid][pDutyPedagang] ? 1 : 0;
		case FACTION_GOJEK: return 1; // soldiers don't need duty
	}
	return 0;
}

Faction_GetVault(fid)
{
	switch(fid)
	{
		case FACTION_POLISI: return PoliceMoneyVault;
		case FACTION_PEMERINTAH: return PemerintahMoneyVault;
		case FACTION_EMS: return EMSMoneyVault;
		case FACTION_TRANS: return TransMoneyVault;
		case FACTION_BENGKEL: return BengkelMoneyVault;
		case FACTION_PEDAGANG: return RestoMoneyVault;
		case FACTION_GOJEK: return GojekMoneyVault;
	}
	return 0;
}

Faction_SetVault(fid, amount)
{
	new col[32];
	switch(fid)
	{
		case FACTION_POLISI: { PoliceMoneyVault = amount; col = "policemoneyvault"; }
		case FACTION_PEMERINTAH: { PemerintahMoneyVault = amount; col = "pemerintahmoneyvault"; }
		case FACTION_EMS: { EMSMoneyVault = amount; col = "emsmoneyvault"; }
		case FACTION_TRANS: { TransMoneyVault = amount; col = "transmoneyvault"; }
		case FACTION_BENGKEL: { BengkelMoneyVault = amount; col = "bengkelmoneyvault"; }
		case FACTION_PEDAGANG: { RestoMoneyVault = amount; col = "restomoneyvault"; }
		case FACTION_GOJEK: { GojekMoneyVault = amount; col = "gojekmoneyvault"; }
	}
	if(col[0] == EOS) return 0;

	new q[128];
	mysql_format(g_SQL, q, sizeof(q), "UPDATE `stuffs` SET `%s`=%d WHERE `ID`=0", col, amount);
	mysql_tquery(g_SQL, q);
	return 1;
}

Faction_Salary(fid, rank)
{
	if(fid < 1 || fid > 7) return 0;
	return FactSalaryBase[fid] + (rank * FactSalaryPerRank[fid]);
}

// Called every hour from the player timer
Faction_PaySalary(playerid)
{
	new fid = AccountData[playerid][pFaction];
	if(fid < 1 || fid > 7) return 0;
	if(AccountData[playerid][pFactionRank] < 1) return 0;

	if(!Faction_IsOnDuty(playerid))
		return ShowTDN(playerid, NOTIFICATION_INFO, "You were off duty, so you did not receive a faction salary.");

	new amount = Faction_Salary(fid, AccountData[playerid][pFactionRank]);
	new vault = Faction_GetVault(fid);
	if(vault < amount)
		return ShowTDN(playerid, NOTIFICATION_WARNING, "Your faction vault is too low to pay your salary!");

	Faction_SetVault(fid, vault - amount);
	GiveMoney(playerid, amount);
	ShowTDN(playerid, NOTIFICATION_SUKSES, sprintf("Faction salary received: %s", FormatMoney(amount)));
	return 1;
}

// returns 1 if playerid may manage targetid
Faction_ManageCheck(playerid, targetid)
{
	if(!Faction_IsLeader(playerid))
	{
		ShowTDN(playerid, NOTIFICATION_ERROR, "Only faction leaders can use this command!");
		return 0;
	}
	if(targetid == INVALID_PLAYER_ID || !IsPlayerConnected(targetid) || !AccountData[targetid][IsLoggedIn])
	{
		ShowTDN(playerid, NOTIFICATION_ERROR, "That player is not connected to the server!");
		return 0;
	}
	if(targetid == playerid)
	{
		ShowTDN(playerid, NOTIFICATION_ERROR, "You can't use this command on yourself!");
		return 0;
	}
	if(AccountData[targetid][pFaction] != AccountData[playerid][pFaction])
	{
		ShowTDN(playerid, NOTIFICATION_ERROR, "That player is not in your faction!");
		return 0;
	}
	if(AccountData[targetid][pFactionRank] >= AccountData[playerid][pFactionRank])
	{
		ShowTDN(playerid, NOTIFICATION_ERROR, "You can only manage members with a lower rank than yours!");
		return 0;
	}
	return 1;
}

Faction_SaveMember(playerid)
{
	new q[160];
	mysql_format(g_SQL, q, sizeof(q), "UPDATE `player_characters` SET `Char_Faction`=%d, `Char_FactionRank`=%d WHERE `pID`=%d", AccountData[playerid][pFaction], AccountData[playerid][pFactionRank], AccountData[playerid][pID]);
	mysql_tquery(g_SQL, q);
	return 1;
}

// ---------------- commands ----------------
CMD:fleaderhelp(playerid, params[])
{
	if(AccountData[playerid][pFaction] == FACTION_NONE)
		return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not part of any faction!");

	ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Faction Leader Commands",
	"Command\tDescription\n\
	/fmembers\tShow the list of faction members\n\
	"GRAY"/finvite\t"GRAY"Invite a nearby player to your faction (leaders)\n\
	/fpromote\tPromote an online member (leaders)\n\
	"GRAY"/fdemote\t"GRAY"Demote an online member (leaders)\n\
	/fkick\tRemove an online member (leaders)\n\
	"GRAY"/fkickoff\t"GRAY"Remove an offline member by character name (leaders)", "Close", "");
	return 1;
}

CMD:finvite(playerid, params[])
{
	if(!Faction_IsLeader(playerid))
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Only faction leaders can invite members!");

	new targetid;
	if(sscanf(params, "u", targetid))
		return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/finvite [playerid/Name]");
	if(targetid == INVALID_PLAYER_ID || !IsPlayerConnected(targetid) || !AccountData[targetid][IsLoggedIn])
		return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is not connected to the server!");
	if(targetid == playerid)
		return ShowTDN(playerid, NOTIFICATION_ERROR, "You can't invite yourself!");
	if(!IsPlayerNearPlayer(playerid, targetid, 5.0))
		return ShowTDN(playerid, NOTIFICATION_ERROR, "That player must be near you!");
	if(AccountData[targetid][pFaction] != FACTION_NONE)
		return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is already in a faction!");
	if(AccountData[targetid][pFamily] != -1)
		return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is already in a family!");

	new fid = AccountData[playerid][pFaction];
	SetPVarInt(targetid, "FactInviteFrom", playerid);
	SetPVarInt(targetid, "FactInviteFaction", fid);

	new msg[256];
	format(msg, sizeof(msg), "%s invites you to join:\n\n%s\nStarting rank: %s\n\nDo you accept?", AccountData[playerid][pName], FactName[fid], GetFactRank(fid, 1));
	Dialog_Show(targetid, FactionInviteReply, DIALOG_STYLE_MSGBOX, ""TCRP"Nexus City "WHITE"- Faction Invitation", msg, "Accept", "Decline");

	ShowTDN(playerid, NOTIFICATION_SUKSES, "Invitation sent. Waiting for the player to answer.");
	return 1;
}

Dialog:FactionInviteReply(playerid, response, listitem, inputtext[])
{
	new from = GetPVarInt(playerid, "FactInviteFrom"), fid = GetPVarInt(playerid, "FactInviteFaction");
	DeletePVar(playerid, "FactInviteFrom");
	DeletePVar(playerid, "FactInviteFaction");
	if(fid < 1 || fid > 7) return 1;

	if(!response)
	{
		if(IsPlayerConnected(from)) ShowTDN(from, NOTIFICATION_WARNING, "The player declined your faction invitation.");
		return 1;
	}
	if(!IsPlayerConnected(from) || AccountData[from][pFaction] != fid || !Faction_IsLeader(from))
		return ShowTDN(playerid, NOTIFICATION_ERROR, "That invitation is no longer valid!");
	if(AccountData[playerid][pFaction] != FACTION_NONE || AccountData[playerid][pFamily] != -1)
		return ShowTDN(playerid, NOTIFICATION_ERROR, "You are already in a faction or family!");

	AccountData[playerid][pFaction] = fid;
	AccountData[playerid][pFactionRank] = 1;
	RefreshFactionMap(playerid);
	Faction_SaveMember(playerid);

	SendClientMessageEx(playerid, X11_ARWIN, "[Faction] You joined "YELLOW"%s"ARWIN1" as "YELLOW"%s"ARWIN1".", FactName[fid], GetFactRank(fid, 1));
	ShowTDN(from, NOTIFICATION_SUKSES, sprintf("%s joined your faction.", AccountData[playerid][pName]));
	return 1;
}

CMD:fpromote(playerid, params[])
{
	new targetid;
	if(sscanf(params, "u", targetid))
		return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/fpromote [playerid/Name]");
	if(!Faction_ManageCheck(playerid, targetid)) return 1;

	new fid = AccountData[playerid][pFaction], newrank = AccountData[targetid][pFactionRank] + 1;
	if(newrank > FactMaxRank[fid])
		return ShowTDN(playerid, NOTIFICATION_ERROR, "That member already has the highest rank!");
	if(newrank >= AccountData[playerid][pFactionRank])
		return ShowTDN(playerid, NOTIFICATION_ERROR, "You can't promote someone to your own rank or higher!");

	AccountData[targetid][pFactionRank] = newrank;
	Faction_SaveMember(targetid);

	SendClientMessageEx(targetid, X11_ARWIN, "[Faction] You were promoted to "YELLOW"%s"ARWIN1" by %s.", GetFactRank(fid, newrank), AccountData[playerid][pName]);
	ShowTDN(playerid, NOTIFICATION_SUKSES, sprintf("%s promoted to %s.", AccountData[targetid][pName], GetFactRank(fid, newrank)));
	return 1;
}

CMD:fdemote(playerid, params[])
{
	new targetid;
	if(sscanf(params, "u", targetid))
		return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/fdemote [playerid/Name]");
	if(!Faction_ManageCheck(playerid, targetid)) return 1;

	new fid = AccountData[playerid][pFaction], newrank = AccountData[targetid][pFactionRank] - 1;
	if(newrank < 1)
		return ShowTDN(playerid, NOTIFICATION_ERROR, "That member already has the lowest rank! Use /fkick to remove them.");

	AccountData[targetid][pFactionRank] = newrank;
	Faction_SaveMember(targetid);

	SendClientMessageEx(targetid, X11_ARWIN, "[Faction] You were demoted to "YELLOW"%s"ARWIN1" by %s.", GetFactRank(fid, newrank), AccountData[playerid][pName]);
	ShowTDN(playerid, NOTIFICATION_SUKSES, sprintf("%s demoted to %s.", AccountData[targetid][pName], GetFactRank(fid, newrank)));
	return 1;
}

CMD:fkick(playerid, params[])
{
	new targetid;
	if(sscanf(params, "u", targetid))
		return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/fkick [playerid/Name]");
	if(!Faction_ManageCheck(playerid, targetid)) return 1;

	new fid = AccountData[playerid][pFaction];
	AccountData[targetid][pFaction] = FACTION_NONE;
	AccountData[targetid][pFactionRank] = 0;
	Faction_ClearDuty(targetid);
	RefreshFactionMap(targetid);
	Faction_SaveMember(targetid);

	SendClientMessageEx(targetid, X11_ARWIN, "[Faction] You were removed from "YELLOW"%s"ARWIN1" by %s.", FactName[fid], AccountData[playerid][pName]);
	ShowTDN(playerid, NOTIFICATION_SUKSES, sprintf("%s was removed from your faction.", AccountData[targetid][pName]));
	return 1;
}

CMD:fkickoff(playerid, params[])
{
	if(!Faction_IsLeader(playerid))
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Only faction leaders can use this command!");

	new name[MAX_PLAYER_NAME];
	if(sscanf(params, "s[24]", name))
		return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/fkickoff [exact character name]");

	foreach(new i : Player)
	{
		if(!strcmp(AccountData[i][pName], name, true))
			return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is online. Use /fkick instead!");
	}

	new query[256];
	mysql_format(g_SQL, query, sizeof(query), "UPDATE `player_characters` SET `Char_Faction`=0, `Char_FactionRank`=0 WHERE `Char_Name`='%e' AND `Char_Faction`=%d AND `Char_FactionRank`<%d", name, AccountData[playerid][pFaction], AccountData[playerid][pFactionRank]);
	mysql_tquery(g_SQL, query, "Faction_OnKickOffline", "ds", playerid, name);
	return 1;
}

forward Faction_OnKickOffline(playerid, const name[]);
public Faction_OnKickOffline(playerid, const name[])
{
	if(!IsPlayerConnected(playerid)) return 1;
	if(cache_affected_rows() > 0)
		ShowTDN(playerid, NOTIFICATION_SUKSES, sprintf("%s was removed from your faction.", name));
	else
		ShowTDN(playerid, NOTIFICATION_ERROR, "No member with that name was found (or their rank is not lower than yours).");
	return 1;
}

CMD:fmembers(playerid, params[])
{
	if(AccountData[playerid][pFaction] == FACTION_NONE)
		return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not part of any faction!");

	new query[256];
	mysql_format(g_SQL, query, sizeof(query), "SELECT `Char_Name`, `Char_FactionRank`, `Char_Online` FROM `player_characters` WHERE `Char_Faction`=%d ORDER BY `Char_FactionRank` DESC LIMIT 50", AccountData[playerid][pFaction]);
	mysql_tquery(g_SQL, query, "Faction_ShowMembers", "dd", playerid, AccountData[playerid][pFaction]);
	return 1;
}

forward Faction_ShowMembers(playerid, fid);
public Faction_ShowMembers(playerid, fid)
{
	if(!IsPlayerConnected(playerid)) return 1;

	new rows = cache_num_rows();
	if(!rows) return ShowTDN(playerid, NOTIFICATION_ERROR, "No members found!");

	new str[2400], line[128], mname[MAX_PLAYER_NAME], mrank, monline, online = 0;
	strcat(str, "Name\tRank\tStatus\n");
	for(new i = 0; i < rows; i ++)
	{
		cache_get_value_name(i, "Char_Name", mname);
		cache_get_value_name_int(i, "Char_FactionRank", mrank);
		cache_get_value_name_int(i, "Char_Online", monline);
		if(monline == 1) online ++;

		format(line, sizeof(line), "%s\t%s\t%s\n", mname, GetFactRank(fid, mrank), (monline == 1) ? ""GREEN"Online" : ""RED"Offline");
		strcat(str, line);
	}

	new title[96];
	format(title, sizeof(title), ""TCRP"Nexus City "WHITE"- %s (%d/%d online)", FactName[fid], online, rows);
	ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, title, str, "Close", "");
	return 1;
}
