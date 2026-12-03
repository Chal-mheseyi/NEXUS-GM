// ============================================================
//  DMV desk (automatic services)
//  An admin places a desk NPC with /adddmv. Players press Y next to it:
//   - ID card (KTP)
//   - Driving licence SIM A / B / C after a short theory test
//   - Register a plate for one of their vehicles
//   - See their documents
//  Services are automatic only when NO faction member is on duty
//  (government for the ID card, police for licences and plates),
//  so the roleplay jobs of those factions are still needed.
//  Table: dmv_desks  (see dmv_tables.sql)
//  Include AFTER the vehicle files and the bank branch in Main.pwn.
// ============================================================
#include <YSI\y_hooks>

#define MAX_DMV_DESK            20
#define DMV_ID_PRICE            1500
#define DMV_SIM_A_PRICE         1500    // motorcycles
#define DMV_SIM_B_PRICE         2500    // cars
#define DMV_SIM_C_PRICE         4000    // trucks
#define DMV_PLATE_PRICE         2000
#define DMV_PASS_SCORE          2       // right answers needed out of 3
#define DMV_RETRY_SECONDS       120

#define DIALOG_DMV_MENU         29301
#define DIALOG_DMV_TEST         29302
#define DIALOG_DMV_PLATE        29303

enum E_DMVDESK
{
	Float:dxX,
	Float:dxY,
	Float:dxZ,
	Float:dxA,
	dxSkin,
	dxInt,
	dxWorld,
	STREAMER_TAG_ACTOR:dxActor,
	STREAMER_TAG_3D_TEXT_LABEL:dxLabel
}

new DmvDesk[MAX_DMV_DESK][E_DMVDESK],
	Iterator:DMVDESKS<MAX_DMV_DESK>;

new DmvSimType[MAX_PLAYERS],
	DmvStage[MAX_PLAYERS],
	DmvScore[MAX_PLAYERS],
	DmvQ[MAX_PLAYERS][3],
	DmvRetry[MAX_PLAYERS],
	DmvPlateList[MAX_PLAYERS][10];

new const DmvQuestion[8][80] =
{
	"The traffic light turns red. What do you do?",
	"Which side of the road do you drive on?",
	"An ambulance with a siren is behind you. You should:",
	"What must an okada rider always wear?",
	"A pedestrian is crossing at the zebra crossing. You:",
	"Using your phone while driving is:",
	"You feel sleepy while driving. The best thing to do is:",
	"Before you overtake you must:"
};

new const DmvOption[8][3][48] =
{
	{"Stop and wait", "Speed up and pass", "Blow your horn and overtake"},
	{"The left", "The right", "The middle"},
	{"Speed up", "Stop in the middle of the road", "Move aside and let it pass"},
	{"A helmet", "A big cap", "Sunglasses"},
	{"Honk and drive on", "Stop and let them cross", "Overtake quickly"},
	{"Fine on straight roads", "Fine at night", "Dangerous and not allowed"},
	{"Open the window and continue", "Stop and rest", "Drive faster to get home"},
	{"Check that the road ahead is clear", "Close your eyes", "Switch off your lights"}
};

new const DmvAnswer[8] = {0, 1, 2, 0, 1, 2, 1, 0};

// ---------------------------------------------------------------
//  Helpers
// ---------------------------------------------------------------
stock Dmv_Nearest(playerid)
{
	foreach(new i : DMVDESKS)
	{
		if(GetPlayerInterior(playerid) == DmvDesk[i][dxInt] && GetPlayerVirtualWorld(playerid) == DmvDesk[i][dxWorld]
		&& IsPlayerInRangeOfPoint(playerid, 3.0, DmvDesk[i][dxX], DmvDesk[i][dxY], DmvDesk[i][dxZ]))
		{
			return i;
		}
	}
	return -1;
}

stock Dmv_CheckNear(playerid)
{
	if(Dmv_Nearest(playerid) == -1)
	{
		ShowTDN(playerid, NOTIFICATION_ERROR, "You are too far from the desk!");
		return 0;
	}
	return 1;
}

// number of faction members on duty: 0 = government, 1 = police
stock Dmv_OnDuty(type)
{
	new count;
	foreach(new i : Player)
	{
		if(!IsPlayerConnected(i)) continue;
		if(type == 0 && AccountData[i][pDutyPemerintah]) count++;
		if(type == 1 && AccountData[i][pDutyPD]) count++;
	}
	return count;
}

stock Dmv_Refresh(id)
{
	if(!Iter_Contains(DMVDESKS, id)) return 0;

	if(IsValidDynamicActor(DmvDesk[id][dxActor])) DestroyDynamicActor(DmvDesk[id][dxActor]);
	if(IsValidDynamic3DTextLabel(DmvDesk[id][dxLabel])) DestroyDynamic3DTextLabel(DmvDesk[id][dxLabel]);

	DmvDesk[id][dxActor] = CreateDynamicActor(DmvDesk[id][dxSkin], DmvDesk[id][dxX], DmvDesk[id][dxY], DmvDesk[id][dxZ], DmvDesk[id][dxA], true, 100.0, DmvDesk[id][dxWorld], DmvDesk[id][dxInt], -1, 30.0, -1, 1);
	DmvDesk[id][dxLabel] = CreateDynamic3DTextLabel(""GREEN"[Y] "WHITE"DMV Desk\nID card, driving licence, plates", -1, DmvDesk[id][dxX], DmvDesk[id][dxY], DmvDesk[id][dxZ] + 1.0, 8.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, DmvDesk[id][dxWorld], DmvDesk[id][dxInt]);
	return 1;
}

forward LoadDmvDesks();
public LoadDmvDesks()
{
	new rows = cache_num_rows(), id;
	for(new i = 0; i < rows; i++)
	{
		cache_get_value_name_int(i, "id", id);
		if(id < 0 || id >= MAX_DMV_DESK) continue;

		cache_get_value_name_float(i, "posx", DmvDesk[id][dxX]);
		cache_get_value_name_float(i, "posy", DmvDesk[id][dxY]);
		cache_get_value_name_float(i, "posz", DmvDesk[id][dxZ]);
		cache_get_value_name_float(i, "posa", DmvDesk[id][dxA]);
		cache_get_value_name_int(i, "skin", DmvDesk[id][dxSkin]);
		cache_get_value_name_int(i, "interior", DmvDesk[id][dxInt]);
		cache_get_value_name_int(i, "world", DmvDesk[id][dxWorld]);

		Iter_Add(DMVDESKS, id);
		Dmv_Refresh(id);
	}
	printf("[DMV]: Total DMV desks loaded %d", rows);
	return 1;
}

// ---------------------------------------------------------------
//  Admin commands
// ---------------------------------------------------------------
CMD:adddmv(playerid, params[])
{
	if(!SQL_IsCharacterLogged(playerid)) return 0;
	if(AccountData[playerid][pAdmin] < 5) return PermissionError(playerid);

	new skin = 71;
	sscanf(params, "I(71)", skin);
	if(skin < 0 || skin > 311) return Error(playerid, "Invalid skin ID (0-311).");

	new id = Iter_Free(DMVDESKS);
	if(id == -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Can't add any more DMV desks!");

	new Float:x, Float:y, Float:z, Float:a;
	GetPlayerPos(playerid, x, y, z);
	GetPlayerFacingAngle(playerid, a);

	DmvDesk[id][dxX] = x;
	DmvDesk[id][dxY] = y;
	DmvDesk[id][dxZ] = z;
	DmvDesk[id][dxA] = a;
	DmvDesk[id][dxSkin] = skin;
	DmvDesk[id][dxInt] = GetPlayerInterior(playerid);
	DmvDesk[id][dxWorld] = GetPlayerVirtualWorld(playerid);

	Iter_Add(DMVDESKS, id);
	Dmv_Refresh(id);

	new query[300];
	mysql_format(g_SQL, query, sizeof(query), "INSERT INTO `dmv_desks` (`id`,`posx`,`posy`,`posz`,`posa`,`skin`,`interior`,`world`) VALUES (%d,%f,%f,%f,%f,%d,%d,%d)", id, x, y, z, a, skin, DmvDesk[id][dxInt], DmvDesk[id][dxWorld]);
	mysql_tquery(g_SQL, query);

	SendStaffMessage(X11_ARWIN, ""RED"%s"ARWIN1" created DMV Desk ID: %d", AccountData[playerid][pAdminname], id);
	return 1;
}

CMD:removedmv(playerid, params[])
{
	if(!SQL_IsCharacterLogged(playerid)) return 0;
	if(AccountData[playerid][pAdmin] < 5) return PermissionError(playerid);

	new id;
	if(sscanf(params, "i", id)) return Syntax(playerid, "/removedmv [id]");
	if(!Iter_Contains(DMVDESKS, id)) return Error(playerid, "Invalid DMV desk ID.");

	if(IsValidDynamicActor(DmvDesk[id][dxActor])) DestroyDynamicActor(DmvDesk[id][dxActor]);
	if(IsValidDynamic3DTextLabel(DmvDesk[id][dxLabel])) DestroyDynamic3DTextLabel(DmvDesk[id][dxLabel]);
	Iter_Remove(DMVDESKS, id);

	new query[96];
	mysql_format(g_SQL, query, sizeof(query), "DELETE FROM `dmv_desks` WHERE `id`=%d", id);
	mysql_tquery(g_SQL, query);

	SendStaffMessage(X11_ARWIN, ""RED"%s"ARWIN1" removed DMV Desk ID: %d", AccountData[playerid][pAdminname], id);
	return 1;
}

CMD:gotodmv(playerid, params[])
{
	if(!SQL_IsCharacterLogged(playerid)) return 0;
	if(AccountData[playerid][pAdmin] < 5) return PermissionError(playerid);

	new id;
	if(sscanf(params, "i", id)) return Syntax(playerid, "/gotodmv [id]");
	if(!Iter_Contains(DMVDESKS, id)) return Error(playerid, "Invalid DMV desk ID.");

	SetPlayerPos(playerid, DmvDesk[id][dxX], DmvDesk[id][dxY], DmvDesk[id][dxZ] + 0.5);
	SetPlayerInterior(playerid, DmvDesk[id][dxInt]);
	SetPlayerVirtualWorld(playerid, DmvDesk[id][dxWorld]);
	return 1;
}

// ---------------------------------------------------------------
//  Menu
// ---------------------------------------------------------------
stock Dmv_ShowMenu(playerid)
{
	new str[400];
	format(str, sizeof(str), "ID Card (KTP)\t%s\nDriving Licence SIM A - motorcycle\t%s\nDriving Licence SIM B - car\t%s\nDriving Licence SIM C - truck\t%s\nRegister a vehicle plate\t%s\nMy documents\t",
	FormatMoney(DMV_ID_PRICE), FormatMoney(DMV_SIM_A_PRICE), FormatMoney(DMV_SIM_B_PRICE), FormatMoney(DMV_SIM_C_PRICE), FormatMoney(DMV_PLATE_PRICE));
	ShowPlayerDialog(playerid, DIALOG_DMV_MENU, DIALOG_STYLE_TABLIST, ""TCRP"Nexus City "WHITE"- DMV Desk", str, "Select", "Close");
	return 1;
}

hook OnPlayerKeyStateChange(playerid, newkeys, oldkeys)
{
	if((newkeys & KEY_YES) && GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
	{
		if(SQL_IsCharacterLogged(playerid) && Dmv_Nearest(playerid) != -1) Dmv_ShowMenu(playerid);
	}
	return 1;
}

hook OnPlayerDisconnect(playerid, reason)
{
	DmvStage[playerid] = 0;
	DmvScore[playerid] = 0;
	DmvRetry[playerid] = 0;
	return 1;
}

stock Dmv_SimPrice(type)
{
	switch(type)
	{
		case 1: return DMV_SIM_A_PRICE;
		case 2: return DMV_SIM_B_PRICE;
		case 3: return DMV_SIM_C_PRICE;
	}
	return 0;
}

stock Dmv_HasSim(playerid, type)
{
	switch(type)
	{
		case 1: return (AccountData[playerid][pSimA] == 1) ? 1 : 0;
		case 2: return (AccountData[playerid][pSimB] == 1) ? 1 : 0;
		case 3: return (AccountData[playerid][pSimC] == 1) ? 1 : 0;
	}
	return 0;
}

stock Dmv_ShowQuestion(playerid)
{
	new q = DmvQ[playerid][DmvStage[playerid]], str[320], title[48];
	format(str, sizeof(str), "%s\n%s\n%s\n%s", DmvQuestion[q], DmvOption[q][0], DmvOption[q][1], DmvOption[q][2]);
	format(title, sizeof(title), "DMV Theory Test (%d/3)", DmvStage[playerid] + 1);
	ShowPlayerDialog(playerid, DIALOG_DMV_TEST, DIALOG_STYLE_TABLIST_HEADERS, title, str, "Answer", "Quit");
	return 1;
}

stock Dmv_StartTest(playerid, simtype)
{
	if(!AccountData[playerid][Ktp]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You need an ID card first!");
	if(Dmv_HasSim(playerid, simtype)) return ShowTDN(playerid, NOTIFICATION_ERROR, "You already have this licence!");
	if(Dmv_OnDuty(1) > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Police officers are on duty. Ask an officer for your licence.");
	if(DmvRetry[playerid] > gettime()) return ShowTDN(playerid, NOTIFICATION_ERROR, sprintf("You failed the test. Try again in %d seconds.", DmvRetry[playerid] - gettime()));
	if(AccountData[playerid][pMoney] < Dmv_SimPrice(simtype)) return ShowTDN(playerid, NOTIFICATION_ERROR, sprintf("You need %s in cash for this licence.", FormatMoney(Dmv_SimPrice(simtype))));

	// 3 different random questions
	new a = random(8), b = random(8), c = random(8);
	while(b == a) b = random(8);
	while(c == a || c == b) c = random(8);

	DmvQ[playerid][0] = a;
	DmvQ[playerid][1] = b;
	DmvQ[playerid][2] = c;
	DmvStage[playerid] = 0;
	DmvScore[playerid] = 0;
	DmvSimType[playerid] = simtype;

	Dmv_ShowQuestion(playerid);
	return 1;
}

stock Dmv_FinishTest(playerid)
{
	new simtype = DmvSimType[playerid], price = Dmv_SimPrice(simtype);

	if(DmvScore[playerid] < DMV_PASS_SCORE)
	{
		DmvRetry[playerid] = gettime() + DMV_RETRY_SECONDS;
		ShowTDN(playerid, NOTIFICATION_ERROR, sprintf("You failed the test (%d/3). Study the road rules and try again in 2 minutes.", DmvScore[playerid]));
		return 1;
	}

	if(Dmv_HasSim(playerid, simtype)) return 1;
	if(Dmv_OnDuty(1) > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Police officers are on duty. Ask an officer for your licence.");
	if(AccountData[playerid][pMoney] < price) return ShowTDN(playerid, NOTIFICATION_ERROR, sprintf("You passed, but you need %s in cash for the licence.", FormatMoney(price)));

	TakeMoney(playerid, price);
	switch(simtype)
	{
		case 1: { AccountData[playerid][pSimA] = 1; AccountData[playerid][pSimATime] = gettime() + (30 * 86400); }
		case 2: { AccountData[playerid][pSimB] = 1; AccountData[playerid][pSimBTime] = gettime() + (30 * 86400); }
		case 3: { AccountData[playerid][pSimC] = 1; AccountData[playerid][pSimCTime] = gettime() + (30 * 86400); }
	}

	ShowTDN(playerid, NOTIFICATION_SUKSES, sprintf("You passed (%d/3)! You received SIM %s for %s.", DmvScore[playerid], (simtype == 1) ? "A" : ((simtype == 2) ? "B" : "C"), FormatMoney(price)));
	return 1;
}

stock Dmv_ShowPlates(playerid, deskid)
{
	new str[600], line[96], count;
	str = "Vehicle\tCurrent plate\n";

	foreach(new i : PvtVehicles)
	{
		if(count >= 10) break;
		if(PlayerVehicle[i][pVehOwnerID] != AccountData[playerid][pID]) continue;
		if(!IsValidVehicle(PlayerVehicle[i][pVehPhysic]) || IsABicycle(PlayerVehicle[i][pVehPhysic])) continue;
		if(PlayerVehicle[i][pVehPlateOwn] == 1) continue;

		new Float:vx, Float:vy, Float:vz;
		GetVehiclePos(PlayerVehicle[i][pVehPhysic], vx, vy, vz);
		if(floatsqroot(floatpower(vx - DmvDesk[deskid][dxX], 2.0) + floatpower(vy - DmvDesk[deskid][dxY], 2.0)) > 30.0) continue;

		DmvPlateList[playerid][count] = i;
		format(line, sizeof(line), "%s\t%s\n", GetVehicleName(PlayerVehicle[i][pVehPhysic]), PlayerVehicle[i][pVehPlate]);
		strcat(str, line, sizeof(str));
		count++;
	}

	if(!count) return ShowTDN(playerid, NOTIFICATION_ERROR, "No vehicle without a plate is parked near the desk. Bring your vehicle here first.");

	ShowPlayerDialog(playerid, DIALOG_DMV_PLATE, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Register Plate", str, "Register", "Cancel");
	return 1;
}

stock Dmv_ShowDocuments(playerid)
{
	new str[700], now = gettime();

	if(AccountData[playerid][Ktp]) format(str, sizeof(str), ""WHITE"ID card (KTP): "GREEN"yes "WHITE"(valid %d more day(s))\n", (AccountData[playerid][pKtpTime] > now) ? ((AccountData[playerid][pKtpTime] - now) / 86400) : 0);
	else format(str, sizeof(str), ""WHITE"ID card (KTP): "RED"none\n");

	new line[96];
	if(AccountData[playerid][pSimA]) format(line, sizeof(line), ""WHITE"SIM A (motorcycle): "GREEN"yes\n"); else format(line, sizeof(line), ""WHITE"SIM A (motorcycle): "RED"none\n");
	strcat(str, line, sizeof(str));
	if(AccountData[playerid][pSimB]) format(line, sizeof(line), ""WHITE"SIM B (car): "GREEN"yes\n"); else format(line, sizeof(line), ""WHITE"SIM B (car): "RED"none\n");
	strcat(str, line, sizeof(str));
	if(AccountData[playerid][pSimC]) format(line, sizeof(line), ""WHITE"SIM C (truck): "GREEN"yes\n"); else format(line, sizeof(line), ""WHITE"SIM C (truck): "RED"none\n");
	strcat(str, line, sizeof(str));

	strcat(str, "\n"YELLOW"Vehicle plates\n", sizeof(str));
	new count;
	foreach(new i : PvtVehicles)
	{
		if(count >= 8) break;
		if(PlayerVehicle[i][pVehOwnerID] != AccountData[playerid][pID]) continue;

		format(line, sizeof(line), ""WHITE"%s: %s\n", GetVehicleName(PlayerVehicle[i][pVehPhysic]), (PlayerVehicle[i][pVehPlateOwn] == 1) ? PlayerVehicle[i][pVehPlate] : "no plate");
		strcat(str, line, sizeof(str));
		count++;
	}

	ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, ""TCRP"Nexus City "WHITE"- My Documents", str, "OK", "");
	return 1;
}

hook OnDialogResponse(playerid, dialogid, response, listitem, inputtext[])
{
	if(dialogid == DIALOG_DMV_MENU)
	{
		if(!response) return 1;
		new deskid = Dmv_Nearest(playerid);
		if(deskid == -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are too far from the desk!");

		switch(listitem)
		{
			case 0: // ID card
			{
				if(AccountData[playerid][Ktp]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You already have an ID card!");
				if(Dmv_OnDuty(0) > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "A government worker is on duty. Ask them to make your ID card.");
				if(AccountData[playerid][pMoney] < DMV_ID_PRICE) return ShowTDN(playerid, NOTIFICATION_ERROR, sprintf("You need %s in cash.", FormatMoney(DMV_ID_PRICE)));

				new govShare = (DMV_ID_PRICE / 100) * 20; // 20% goes to the government vault, like at the Disnaker
				PemerintahMoneyVault += govShare;
				new icsr[200];
				mysql_format(g_SQL, icsr, sizeof(icsr), "UPDATE stuffs SET pemerintahmoneyvault=%d WHERE ID=0", PemerintahMoneyVault);
				mysql_tquery(g_SQL, icsr);

				AccountData[playerid][Ktp] = 1;
				AccountData[playerid][pKtpTime] = gettime() + (14 * 86400);
				TakeMoney(playerid, DMV_ID_PRICE);
				GenerateRandomNIK(playerid);
				ShowTDN(playerid, NOTIFICATION_SUKSES, "Your ID card has been created!");
			}
			case 1: Dmv_StartTest(playerid, 1);
			case 2: Dmv_StartTest(playerid, 2);
			case 3: Dmv_StartTest(playerid, 3);
			case 4:
			{
				if(Dmv_OnDuty(1) > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Police officers are on duty. Ask an officer to register your plate.");
				Dmv_ShowPlates(playerid, deskid);
			}
			case 5: Dmv_ShowDocuments(playerid);
		}
		return 1;
	}
	if(dialogid == DIALOG_DMV_TEST)
	{
		if(!response)
		{
			DmvStage[playerid] = 0;
			return ShowTDN(playerid, NOTIFICATION_INFO, "You left the test.");
		}
		if(!Dmv_CheckNear(playerid)) return 1;

		new q = DmvQ[playerid][DmvStage[playerid]];
		if(listitem == DmvAnswer[q]) DmvScore[playerid]++;
		DmvStage[playerid]++;

		if(DmvStage[playerid] < 3) Dmv_ShowQuestion(playerid);
		else
		{
			DmvStage[playerid] = 0;
			Dmv_FinishTest(playerid);
		}
		return 1;
	}
	if(dialogid == DIALOG_DMV_PLATE)
	{
		if(!response) return 1;
		if(!Dmv_CheckNear(playerid)) return 1;
		if(Dmv_OnDuty(1) > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Police officers are on duty. Ask an officer to register your plate.");
		if(listitem < 0 || listitem >= 10) return 1;

		new i = DmvPlateList[playerid][listitem];
		if(!Iter_Contains(PvtVehicles, i) || PlayerVehicle[i][pVehOwnerID] != AccountData[playerid][pID] || !IsValidVehicle(PlayerVehicle[i][pVehPhysic])) return ShowTDN(playerid, NOTIFICATION_ERROR, "That vehicle is not available.");
		if(PlayerVehicle[i][pVehPlateOwn] == 1) return ShowTDN(playerid, NOTIFICATION_ERROR, "That vehicle already has a plate!");
		if(AccountData[playerid][pMoney] < DMV_PLATE_PRICE) return ShowTDN(playerid, NOTIFICATION_ERROR, sprintf("A plate costs %s in cash.", FormatMoney(DMV_PLATE_PRICE)));

		TakeMoney(playerid, DMV_PLATE_PRICE);

		new xd1 = Random(sizeof(g_Alphabet)), xd2 = Random(sizeof(g_Alphabet)), xd3 = Random(sizeof(g_Alphabet));
		PlayerVehicle[i][pVehPlateOwn] = true;
		format(PlayerVehicle[i][pVehPlate], 128, "AE %d%d%d%d %s%s%s", random(10), random(10), random(10), random(10), g_Alphabet[xd1], g_Alphabet[xd2], g_Alphabet[xd3]);
		SavePlayerVehicle(i);
		RespawnVehicle(PlayerVehicle[i][pVehPhysic]);

		ShowTDN(playerid, NOTIFICATION_SUKSES, sprintf("Plate %s registered for %s.", PlayerVehicle[i][pVehPlate], FormatMoney(DMV_PLATE_PRICE)));
		return 1;
	}
	return 1;
}
