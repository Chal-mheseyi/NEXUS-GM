// ============================================================
//  Newbie tasks (adapted for Nexus City)
//  New players earn money by doing simple things around the city.
//  Everything is detected automatically (items, bank, job, ID card,
//  playtime, visiting places) so no faction player is needed.
//  Commands: /mytasks /nexttask /newbiehelp, admin: /resetnewbietasks
//  Table: newbie_tasks  (see newbie_tasks.sql)
//  Include AFTER the business files in Main.pwn.
// ============================================================
#include <YSI\y_hooks>

#define NT_LEVELS_PER_TASK      1           // levels gained for every completed newbie task (0 = none)
#define NEWBIE_MAX_HOURS        5           // accounts with fewer playing hours than this get the tasks
#define NTASK_BONUS_REWARD      5000
#define NTASK_BONUS_FLAG        (1 << 20)
#define NTASK_ENROLLED          (1 << 21)

enum
{
	NT_PHONE,
	NT_BANK,
	NT_FOOD,
	NT_CITYHALL,
	NT_POLICE,
	NT_HOSPITAL,
	NT_SHOWROOM,
	NT_JOB,
	NT_KTP,
	NT_PLAYTIME,
	NT_COUNT
};

new const NT_Reward[NT_COUNT] =
{
	10000,   // smartphone
	5000,    // bank
	3000,    // food or drink
	5000,    // City Hall
	5000,    // Police Station
	3000,    // Hospital
	5000,    // Showroom
	10000,   // job
	15000,   // ID card
	100000    // playtime
};

new const NT_Name[NT_COUNT][] =
{
	"Buy a Smartphone",
	"Put money in your bank account",
	"Buy food or a drink",
	"Visit City Hall (ID cards)",
	"Visit the Police Station (licenses and plates)",
	"Visit the Hospital",
	"Visit the Showroom (cars)",
	"Get a job",
	"Get your ID card (KTP)",
	"Play for 1 hour"
};

new const NT_Hint[NT_COUNT][] =
{
	"Buy a Smartphone at an electronics store.",
	"Use an ATM or the GTBank teller to deposit some cash.",
	"Buy food or a drink at a shop (warung) or a fast food store.",
	"Go to City Hall.",
	"Go to the Police Station.",
	"Go to the Hospital.",
	"Go to the Showroom.",
	"Pick a job (see /jobhelp or the GPS job list) and start working.",
	"Ask a government worker at City Hall to make your ID (use /helpme if nobody is there).",
	"Just keep playing, it counts automatically."
};

// where the location tasks are (taken from the phone GPS list: if one is wrong, change it here)
new const Float:NT_Spots[NT_COUNT][3] =
{
	{398.312, -2081.667, 7.935},                        // phone
	{1402.479, -1085.068, 27.927},                        // bank
	{1310.273, -895.049, 39.628},                        // food
	{1132.141, -2037.371, 69.370},      // City Hall
	{652.903, -1464.891, 15.439},           // Police Station
	{2031.622, -1402.353, 17.269},          // Hospital
	{557.117, -1291.996, 17.242},       // Showroom
	{0.0, 0.0, 0.0},                        // job
	{0.0, 0.0, 0.0},                        // ID card
	{0.0, 0.0, 0.0}                         // playtime
};

new const NT_FoodItems[][] =
{
	"Puff Puff", "Fried Rice", "Jollof Rice", "Ofada Rice", "Yam Porridge", "Pepper Soup", "Suya", "Fried Chicken",
	"Pure Water", "Zobo", "Chapman", "Kunu", "Nescafe", "Milo", "Peak Milk"
};

new NT_Mask[MAX_PLAYERS],
	NT_Loaded[MAX_PLAYERS],
	NT_Loading[MAX_PLAYERS];

// ---------------------------------------------------------------
stock NT_Has(playerid, task)
{
	return (NT_Mask[playerid] & (1 << task)) ? 1 : 0;
}

stock NT_Count(playerid)
{
	new count;
	for(new i = 0; i < NT_COUNT; i++) if(NT_Has(playerid, i)) count++;
	return count;
}

stock NT_Active(playerid)
{
	if(!NT_Loaded[playerid]) return 0;
	if(!(NT_Mask[playerid] & NTASK_ENROLLED)) return 0;
	return (NT_Mask[playerid] & NTASK_BONUS_FLAG) ? 0 : 1;
}

stock NT_Save(playerid)
{
	new query[200];
	mysql_format(g_SQL, query, sizeof(query), "INSERT INTO `newbie_tasks` (`pID`,`mask`) VALUES (%d,%d) ON DUPLICATE KEY UPDATE `mask`=%d", AccountData[playerid][pID], NT_Mask[playerid], NT_Mask[playerid]);
	mysql_tquery(g_SQL, query);
	return 1;
}

stock NT_Done(playerid, task)
{
	if(task < 0 || task >= NT_COUNT) return 0;
	if(!NT_Active(playerid) || NT_Has(playerid, task)) return 0;

	NT_Mask[playerid] |= (1 << task);
	GiveMoney(playerid, NT_Reward[task]);
	Player_AddLevels(playerid, NT_LEVELS_PER_TASK, "newbie task completed");

	ShowTDN(playerid, NOTIFICATION_SUKSES, sprintf("Task complete: %s (+%s)", NT_Name[task], FormatMoney(NT_Reward[task])));
	SendClientMessageEx(playerid, -1, ""GREEN"** Newbie task complete: "WHITE"%s. You received %s. (%d/%d)", NT_Name[task], FormatMoney(NT_Reward[task]), NT_Count(playerid), NT_COUNT);

	if(NT_Count(playerid) == NT_COUNT)
	{
		NT_Mask[playerid] |= NTASK_BONUS_FLAG;
		GiveMoney(playerid, NTASK_BONUS_REWARD);
		SendClientMessageEx(playerid, -1, ""YELLOW"** You finished ALL the newbie tasks! Bonus: %s. Welcome to Nexus City!", FormatMoney(NTASK_BONUS_REWARD));
	}

	NT_Save(playerid);
	return 1;
}

stock NT_HasFood(playerid)
{
	for(new i = 0; i < sizeof(NT_FoodItems); i++)
	{
		if(PlayerHasItem(playerid, NT_FoodItems[i])) return 1;
	}
	return 0;
}

// everything is detected here (called every few seconds)
stock NT_Check(playerid)
{
	if(!NT_Active(playerid)) return 0;

	if(!NT_Has(playerid, NT_PHONE) && PlayerHasItem(playerid, "Smartphone")) NT_Done(playerid, NT_PHONE);
	if(!NT_Has(playerid, NT_BANK) && AccountData[playerid][pBankMoney] >= 1) NT_Done(playerid, NT_BANK);
	if(!NT_Has(playerid, NT_FOOD) && NT_HasFood(playerid)) NT_Done(playerid, NT_FOOD);
	if(!NT_Has(playerid, NT_JOB) && AccountData[playerid][pJob] > 0) NT_Done(playerid, NT_JOB);
	if(!NT_Has(playerid, NT_KTP) && AccountData[playerid][Ktp] != 0) NT_Done(playerid, NT_KTP);
	if(!NT_Has(playerid, NT_PLAYTIME) && AccountData[playerid][pHours] >= 1) NT_Done(playerid, NT_PLAYTIME);

	// visiting places (outside only)
	if(GetPlayerInterior(playerid) == 0 && GetPlayerVirtualWorld(playerid) == 0)
	{
		for(new t = NT_CITYHALL; t <= NT_SHOWROOM; t++)
		{
			if(!NT_Has(playerid, t) && IsPlayerInRangeOfPoint(playerid, 25.0, NT_Spots[t][0], NT_Spots[t][1], NT_Spots[t][2])) NT_Done(playerid, t);
		}
	}
	return 1;
}

// ---------------------------------------------------------------
//  Loading
// ---------------------------------------------------------------
stock NT_Load(playerid)
{
	if(NT_Loaded[playerid] || NT_Loading[playerid]) return 0;

	NT_Loading[playerid] = 1;
	new query[120];
	mysql_format(g_SQL, query, sizeof(query), "SELECT `mask` FROM `newbie_tasks` WHERE `pID`=%d LIMIT 1", AccountData[playerid][pID]);
	mysql_tquery(g_SQL, query, "OnNewbieTasksLoaded", "i", playerid);
	return 1;
}

forward OnNewbieTasksLoaded(playerid);
public OnNewbieTasksLoaded(playerid)
{
	NT_Loading[playerid] = 0;
	if(!IsPlayerConnected(playerid)) return 1;

	if(cache_num_rows())
	{
		cache_get_value_name_int(0, "mask", NT_Mask[playerid]);
	}
	else
	{
		// first time we see this account: only new accounts get the tasks
		NT_Mask[playerid] = (AccountData[playerid][pHours] < NEWBIE_MAX_HOURS) ? NTASK_ENROLLED : 0;
		NT_Save(playerid);
	}
	NT_Loaded[playerid] = 1;

	if(NT_Active(playerid))
	{
		SendClientMessageEx(playerid, -1, ""YELLOW"** Newbie tasks: "WHITE"%d/%d done. Type "YELLOW"/mytasks "WHITE"to see them and earn money!", NT_Count(playerid), NT_COUNT);
	}
	return 1;
}

forward NT_Tick();
public NT_Tick()
{
	foreach(new i : Player)
	{
		if(!SQL_IsCharacterLogged(i)) continue;

		if(!NT_Loaded[i]) NT_Load(i);
		else NT_Check(i);
	}
	return 1;
}

hook OnGameModeInit()
{
	SetTimer("NT_Tick", 4000, true);
	return 1;
}

hook OnPlayerDisconnect(playerid, reason)
{
	NT_Mask[playerid] = 0;
	NT_Loaded[playerid] = 0;
	NT_Loading[playerid] = 0;
	return 1;
}

// ---------------------------------------------------------------
//  Commands
// ---------------------------------------------------------------
CMD:mytasks(playerid, params[])
{
	if(!SQL_IsCharacterLogged(playerid)) return 0;
	if(!NT_Loaded[playerid]) return Error(playerid, "Your tasks are still loading, try again in a moment.");
	if(!(NT_Mask[playerid] & NTASK_ENROLLED)) return Error(playerid, "Newbie tasks are only for new accounts.");

	new list[1024], line[160], status[32];
	list = "Task\tReward\tStatus\n";

	for(new i = 0; i < NT_COUNT; i++)
	{
		if(NT_Has(playerid, i)) status = ""GREEN"Done";
		else status = ""YELLOW"To do";

		format(line, sizeof(line), ""WHITE"%s\t"GREEN"%s\t%s\n", NT_Name[i], FormatMoney(NT_Reward[i]), status);
		strcat(list, line, sizeof(list));
	}

	format(line, sizeof(line), ""WHITE"Bonus for finishing everything\t"GREEN"%s\t%s", FormatMoney(NTASK_BONUS_REWARD), (NT_Mask[playerid] & NTASK_BONUS_FLAG) ? (""GREEN"Claimed") : ("{AAAAAA}Finish all tasks"));
	strcat(list, line, sizeof(list));

	new caption[48];
	format(caption, sizeof(caption), "Newbie Tasks (%d/%d)", NT_Count(playerid), NT_COUNT);
	ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, caption, list, "Close", "");

	SendClientMessageEx(playerid, -1, ""YELLOW"Tip: "WHITE"type /nexttask for a hint and a map marker to your next task.");
	return 1;
}

CMD:nexttask(playerid, params[])
{
	if(!SQL_IsCharacterLogged(playerid)) return 0;
	if(!NT_Active(playerid)) return Error(playerid, "You have no newbie tasks left.");

	for(new t = 0; t < NT_COUNT; t++)
	{
		if(NT_Has(playerid, t)) continue;

		SendClientMessageEx(playerid, -1, ""YELLOW"** Next task: "WHITE"%s", NT_Name[t]);
		SendClientMessageEx(playerid, -1, ""WHITE"%s", NT_Hint[t]);

		if(NT_Spots[t][0] != 0.0 || NT_Spots[t][1] != 0.0)
		{
			SetPlayerRaceCheckpoint(playerid, 1, NT_Spots[t][0], NT_Spots[t][1], NT_Spots[t][2], NT_Spots[t][0], NT_Spots[t][1], NT_Spots[t][2], 5.0);
			SendClientMessageEx(playerid, -1, ""WHITE"The place is marked with a checkpoint on your map.");
		}
		return 1;
	}
	return 1;
}

CMD:newbiehelp(playerid, params[])
{
	if(!SQL_IsCharacterLogged(playerid)) return 0;

	new list[900];
	list = ""YELLOW"Newbie tasks\n";
	strcat(list, ""WHITE"/mytasks "GRAY"- see your tasks and rewards\n", sizeof(list));
	strcat(list, ""WHITE"/nexttask "GRAY"- hint + map marker for your next task\n\n", sizeof(list));
	strcat(list, ""YELLOW"Money and daily life\n", sizeof(list));
	strcat(list, ""WHITE"/buy "GRAY"- buy things at a shop counter\n", sizeof(list));
	strcat(list, ""WHITE"/battery, /chargephone "GRAY"- phone battery\n", sizeof(list));
	strcat(list, ""WHITE"/meter, /buyunits "GRAY"- your house light meter\n", sizeof(list));
	strcat(list, ""WHITE"/nepa "GRAY"- is there light?\n\n", sizeof(list));
	strcat(list, ""YELLOW"Help\n", sizeof(list));
	strcat(list, ""WHITE"/helpme "GRAY"- ask for help\n", sizeof(list));
	strcat(list, ""WHITE"/report "GRAY"- report a player to admins", sizeof(list));

	ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, "Newbie Help", list, "Close", "");
	return 1;
}

CMD:resetnewbietasks(playerid, params[])
{
	if(!SQL_IsCharacterLogged(playerid)) return 0;
	if(AccountData[playerid][pAdmin] < 5) return PermissionError(playerid);

	new targetid;
	if(sscanf(params, "u", targetid)) return Syntax(playerid, "/resetnewbietasks [playerid/name]");
	if(targetid == INVALID_PLAYER_ID || !SQL_IsCharacterLogged(targetid)) return Error(playerid, "Invalid player.");

	NT_Mask[targetid] = NTASK_ENROLLED;
	NT_Loaded[targetid] = 1;
	NT_Save(targetid);

	SendClientMessageEx(playerid, -1, "You reset the newbie tasks of player ID %d.", targetid);
	SendClientMessageEx(targetid, -1, "Your newbie tasks were reset by an admin. Type /mytasks.");
	return 1;
}
