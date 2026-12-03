/* Commands Factions Stuffs */
CMD:fhelp(playerid, params[])
{
	if(AccountData[playerid][pFaction] == FACTION_NONE) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not part of any faction!");
	switch(AccountData[playerid][pFaction])
	{
		case 1: // Police
		{
			ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Police Command", 
			"Command\tDescription\n\
			/taser\tUse Taser Pistol to create stunning effect\n\
			"GRAY"/takektp\t"GRAY"To forcibly confiscate someone's ID Card\n\
			/trace\tTrack someone's location via Plate, Twitter Account, or Phone Number\n\
			"GRAY"/makeskck\t"GRAY"To create Police Clearance Certificate\n\
			/takeradio\tForcibly take someone's radio\n\
			"GRAY"/togsiren\t"GRAY"Turn on police vehicle siren\n\
			/110\tDispatch Chat\n\
			"GRAY"/fa\t"GRAY"Faction Announcement to broadcast something to the sky\n\
			/melt\tPolice melting/burning\n\
			"GRAY"/pdm\t"GRAY"Open police menu\n\
			/takegunlic\tForcibly take someone's Weapon License\n\
			"GRAY"/takesim\t"GRAY"Forcibly take someone's Driver's License\n\
			/makegunlic\tCreate Weapon License\n\
			"GRAY"/givesim\t"GRAY"Create Driver's License for someone\n\
			/giveplate\tInstall Vehicle License Plate\n\
			"GRAY"/blacklist\t"GRAY"Blacklist player from agency services\n\
			"GRAY"/takegunlic\t"GRAY"Take player's weapon license\n\
			"GRAY"/r Police Frequency 2", "Close", "");
		}
		case 2: // Government
		{
			ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Government Command",
			"Command\tDescription\n\
			/ubahnamaktp\tChange someone's ID Card name\n\
			"GRAY"/makehuntlic\t"GRAY"Create hunting license for someone\n\
			/makektp\tCreate ID Card for someone\n\
			"GRAY"/makekta\tTake player's ID Card\n\
			"GRAY"/takektp\t"GRAY"Forcibly take someone's ID Card\n\
			"GRAY"/mega\t"GRAY"Use megaphone while in a vehicle\n\
			/blacklist\tBlacklist player from agency services\n\
			"GRAY"/r Government Frequency 1\n\
			"GRAY"/listhouse\tTo extend house tax\n\
			"GRAY"/listgudang\tTo rent city warehouses to players", "Close", "");
		}
		case 3: // EMS
		{
			ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- EMS Command",
			"Command\tDescription\n\
			/makesks\tCreate Health Certificate for someone\n\
			"GRAY"/makebpjs\t"GRAY"Create BPJS (Health Insurance) for someone\n\
			/togsiren\tTurn on EMS vehicle siren\n\
			"GRAY"/blacklist\t"GRAY"Blacklist player from agency services\n\
			"GRAY"/r Government Frequency 3", "Close", "");
		}
		case 4: // Trans
		{
			ShowTDN(playerid, NOTIFICATION_INFO, "No commands available yet.");
		}
		case 5: // Workshop
		{
			ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Workshop Command",
			"Command\tDescription\n\
			/modif\tModify vehicle at modification point\n\
			"GRAY"/togsiren\t"GRAY"Turn on workshop vehicle siren\n\
			/tow\tTow a vehicle\n\
			"GRAY"/untow\t"GRAY"Release tow from vehicle\n\
			/blacklist\tBlacklist player from agency services\n\
			"GRAY"/r Government Frequency 5", "Close", "");
		}
		case 6: // Trader
		{
			ShowTDN(playerid, NOTIFICATION_INFO, "No commands available yet.");
		}
	}
	return 1;
}

CMD:fduty(playerid, params[])
{
	if(AccountData[playerid][pFaction] == FACTION_NONE) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not part of any faction!");
	if(AccountData[playerid][pFaction] == FACTION_POLISI) {
		if(!AccountData[playerid][pDutyPD]) {
			AccountData[playerid][pDutyPD] = true;
			Info(playerid, "You are now "GREEN"On Duty"WHITE" Police");
		} else {
			AccountData[playerid][pDutyPD] = false;
			Info(playerid, "You are now "RED"Off Duty"WHITE" Police");
		}
	}
	else if(AccountData[playerid][pFaction] == FACTION_PEMERINTAH) {
		if(!AccountData[playerid][pDutyPemerintah]) {
			AccountData[playerid][pDutyPemerintah] = true;
			Info(playerid, "You are now "GREEN"On Duty"WHITE" Government");
		} else {
			AccountData[playerid][pDutyPemerintah] = false;
			Info(playerid, "You are now "RED"Off Duty"WHITE" Government");
		}
	}
	else if(AccountData[playerid][pFaction] == FACTION_EMS) {
		if(!AccountData[playerid][pDutyEms]) {
			AccountData[playerid][pDutyEms] = true;
			Info(playerid, "You are now "GREEN"On Duty"WHITE" EMS");
		} else {
			AccountData[playerid][pDutyEms] = false;
			Info(playerid, "You are now "RED"Off Duty"WHITE" EMS");
		}
	}
	else if(AccountData[playerid][pFaction] == FACTION_BENGKEL) {
		if(!AccountData[playerid][pDutyBengkel]) {
			AccountData[playerid][pDutyBengkel] = true;
			Info(playerid, "You are now "GREEN"On Duty"WHITE" Workshop");
		} else {
			AccountData[playerid][pDutyBengkel] = false;
			Info(playerid, "You are now "RED"Off Duty"WHITE" Workshop");
		}
	}
	else if(AccountData[playerid][pFaction] == FACTION_PEDAGANG) {
		if(!AccountData[playerid][pDutyPedagang]) {
			AccountData[playerid][pDutyPedagang] = true;
			Info(playerid, "You are now "GREEN"On Duty"WHITE" Trader");
		} else {
			AccountData[playerid][pDutyPedagang] = false;
			Info(playerid, "You are now "RED"Off Duty"WHITE" Trader");
		}
	}
	else if(AccountData[playerid][pFaction] == FACTION_GOJEK) {
		return ShowTDN(playerid, NOTIFICATION_WARNING, "Soldiers don't need duty!");
	}
	RefreshFactionMap(playerid);
	return 1;
}

CMD:ro(playerid, params[])
{
	new text[128];

	if (AccountData[playerid][pInjured])
		return ShowTDN(playerid, NOTIFICATION_ERROR, "You are unconscious!");
	
	if (AccountData[playerid][pFaction] != FACTION_POLISI)
		return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not a Police member!");

	if (!AccountData[playerid][pDutyPD])
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Can only be done while On Duty!");

	if (sscanf(params, "s[128]", text))
		return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/ro [message]");
	
	if (strlen(text) > 128)
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Maximum message characters is 128 characters!");
	
	SendFactionMessage(FACTION_POLISI, 0x8D8DFFFF, "(( %s %s: %s ))", GetFactionRank(playerid), ReturnName(playerid), text);
	return 1;
}

CMD:flare(playerid, params[])
{
	if (!AccountData[playerid][IsLoggedIn] || !AccountData[playerid][pSpawned])
		return 0;
	
	if (AccountData[playerid][pFaction] != FACTION_POLISI)	
		return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not a Police member!");
	
	if (!AccountData[playerid][pDutyPD])
		return ShowTDN(playerid, NOTIFICATION_ERROR, "You must be on police duty!");
	
	if (AccountData[playerid][pFlareActive])
		return ShowTDN(playerid, NOTIFICATION_ERROR, "You have already placed a Flare! Use '/destroyflare' first");
		
	new Float:x, Float:y, Float:z, Float:ang;
	GetPlayerPos(playerid, x, y, z);
	GetPlayerFacingAngle(playerid, ang);

	if (IsValidDynamicObject(AccountData[playerid][pFlare]))
		DestroyDynamicObject(AccountData[playerid][pFlare]);
	
	for (new i; i < MAX_PLAYERS; i ++) {
		if (IsValidDynamicMapIcon(AccountData[playerid][pFlareIcon][i])) 
			DestroyDynamicMapIcon(AccountData[playerid][pFlareIcon][i]);
	}

	AccountData[playerid][pFlare] = CreateDynamicObject(18728, x, y, z-2.0, 0, 0, ang-90);
	AccountData[playerid][pFlareActive] = true;
	SendFactionMessage(FACTION_POLISI, -1, ""LIGHTBLUE"</>"WHITE"Player "YELLOW"%s %s(%d)"WHITE" has placed a flare at "BLUEJEGE"%s", GetFactionRank(playerid), AccountData[playerid][pName], playerid, GetLocation(x, y, z));

	foreach(new i : Player) if (IsPlayerConnected(i))
	{
		AccountData[playerid][pFlareIcon][i] = CreateDynamicMapIcon(x, y, z, 0, X11_YELLOW1, GetPlayerVirtualWorld(playerid), GetPlayerInterior(playerid), i, 5000.0, MAPICON_GLOBAL, -1, 0);
	}
	return 1;
}

alias:destroyflare("unflare")
CMD:destroyflare(playerid, params[])
{
	if (AccountData[playerid][pFaction] != FACTION_POLISI)	
		return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not a Police member!");
	
	if (!AccountData[playerid][pDutyPD])
		return ShowTDN(playerid, NOTIFICATION_ERROR, "You must be on police duty!");
	
	if (!AccountData[playerid][pFlareActive])
		return ShowTDN(playerid, NOTIFICATION_ERROR, "You haven't placed a Flare before!");

	AccountData[playerid][pFlareActive] = false;
	if (IsValidDynamicObject(AccountData[playerid][pFlare])) DestroyDynamicObject(AccountData[playerid][pFlare]), AccountData[playerid][pFlare] = INVALID_STREAMER_ID;
	foreach(new i : Player) if (IsPlayerConnected(i) && AccountData[i][pFaction] == FACTION_POLISI && AccountData[i][pDutyPD]) 
	{
		if (IsValidDynamicMapIcon(AccountData[playerid][pFlareIcon][i])) DestroyDynamicMapIcon(AccountData[playerid][pFlareIcon][i]);
		AccountData[playerid][pFlareIcon][i] = INVALID_STREAMER_ID;	
	}
	SendFactionMessage(FACTION_POLISI, -1, ""LIGHTBLUE"</>"WHITE"Player "YELLOW"%s %s(%d)"WHITE" has destroyed their flare", GetFactionRank(playerid), AccountData[playerid][pName], playerid);
	return 1;
}

CMD:taser(playerid, params[])
{
	if(!SQL_IsCharacterLogged(playerid))
		return 0;
	
	if(AccountData[playerid][pFaction] != FACTION_POLISI) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not a Police member!");
	if(!AccountData[playerid][pDutyPD]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not On Duty!");
	if(!PlayerTaserOn[playerid])
	{
		UpdateWeapons(playerid);
		GivePlayerWeapon(playerid, WEAPON_SILENCED, 10);
		GameTextForPlayer(playerid, "~w~TASER~n~~g~ON", 2500, 6);

		PlayerTaserOn[playerid] = true;
	}
	else 
	{
		SetWeapons(playerid);
		GameTextForPlayer(playerid, "~w~TASER~n~~r~OFF", 2500, 6);
		PlayerTaserOn[playerid] = false;
	}
	return 1;
}

CMD:makekta(playerid, params[])
{
	if(AccountData[playerid][pFaction] == FACTION_POLISI)
	{
		if(AccountData[playerid][pFactionRank] < 11) return ShowTDN(playerid, NOTIFICATION_ERROR, "Minimum rank KOMBES to access this!");
	}
	else if(AccountData[playerid][pFaction] == FACTION_PEMERINTAH)
	{
		if(AccountData[playerid][pFactionRank] < 7) return ShowTDN(playerid, NOTIFICATION_ERROR, "Minimum rank Deputy Governor to access this!");
	}
	else if(AccountData[playerid][pFaction] == FACTION_EMS)
	{
		if(AccountData[playerid][pFactionRank] < 7) return ShowTDN(playerid, NOTIFICATION_ERROR, "Minimum rank SEKBEN to access this!");
	}
	else return ShowTDN(playerid, NOTIFICATION_ERROR, "Only for Police, EMS, and Government!");

	new otherid;
	if(sscanf(params, "u", otherid)) return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/makekta [name/playerid]");
	if(!IsPlayerConnected(otherid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is not connected to the server!");
	if(!IsPlayerNearPlayer(playerid, otherid, 3.0)) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not near that player!");
	if(Inventory_Items(otherid) >= 20) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player no longer has inventory slots!");

	Inventory_Add(otherid, "KTA", 1581);
	ShowItemBox(otherid, "Received 1x", "KTA", 1581);
	ShowTDN(playerid, NOTIFICATION_SUKSES, "Successfully created Member ID Card for someone");
	SendRPMeAboveHead(playerid, "Giving Member ID Card to someone", X11_PLUM1);
	return 1;
}

CMD:takektp(playerid, params[])
{
	if(!IsPlayerConnected(playerid)) return false;
	if(GetPlayerFaction(playerid) != FACTION_POLISI && GetPlayerFaction(playerid) != FACTION_PEMERINTAH) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not police or government!");
	new 
		otherid
	;
	if(sscanf(params, "u", otherid)) return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/takektp [playerid/Name]");
	if(otherid == INVALID_PLAYER_ID) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is not connected to the server!");
	if(!IsPlayerNearPlayer(playerid, otherid, 3.0)) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not near that player");
	if(!AccountData[otherid][Ktp]) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player does not have an ID Card!");
	if(otherid == playerid) return ShowTDN(playerid, NOTIFICATION_ERROR, "Cannot take your own ID Card!");

	AccountData[otherid][Ktp] = 0;
	SendRPMeAboveHead(playerid, "Forcibly taking someone's ID Card", X11_PLUM);
	ShowTDN(otherid, NOTIFICATION_WARNING, "Your ID Card has been confiscated!");
	ShowTDN(playerid, NOTIFICATION_SUKSES, "Successfully confiscated ID Card!");
	return 1;
}

CMD:trace(playerid, params[])
{
	if(!AccountData[playerid][pSpawned])
		return 0;
	
	if(AccountData[playerid][pFaction] != FACTION_POLISI)
		return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not a Police member!");
	
	if(AccountData[playerid][pTraceTime] > gettime())
		return ShowTDN(playerid, NOTIFICATION_WARNING, sprintf("You have already done a trace, wait %d seconds to trace again", AccountData[playerid][pTraceTime] - gettime()));
	
	new type, strings[128];
	if(sscanf(params, "ds[128]", type, strings)) return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/trace [1. Phone Number | 2. Vehicle Plate] [Phone Number/Vehicle Plate]");
	if(type < 1 || type > 2) return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/trace [1. Phone Number | 2. Vehicle Plate] [Phone Number/Vehicle Plate]");
	switch(type)
	{
		case 1: // Phone
		{
			static Float:x, Float:y, Float:z, bool: find;
			foreach(new i : Player)
			{
				if(IsPlayerConnected(i) && PlayerHasItem(i, "Smartphone"))
				{
					if(!strcmp(AccountData[i][pPhone], strings, false))
					{
						GetPlayerPos(i, x, y, z);

						SendClientMessageEx(playerid, -1, ""YELLOW"INFORMATION:"WHITE" Name: "YELLOW"%s", ReturnName(i));
						SendClientMessageEx(playerid, -1, ""WHITE"- Phone Number: "YELLOW"%s", strings);
						SendClientMessageEx(playerid, -1, ""WHITE"- Gender: "YELLOW"%s", (AccountData[i][pGender]) ? ("Male") : ("Female"));
						SendClientMessageEx(playerid, -1, ""WHITE"- Date of Birth: "YELLOW"%s", AccountData[i][pAge]);
						SendClientMessageEx(playerid, -1, ""WHITE"- Current Phone Location: "YELLOW"%s", GetLocation(x, y, z));

						ShowTDN(playerid, NOTIFICATION_INFO, "Location marked on map!");
						
						SetPlayerRaceCheckpoint(playerid, 1, x, y, z, x, y, z, 5.0);
						pMapCP[playerid] = true;
						AccountData[playerid][pTraceTime] = gettime() + 180;
						find = true;
					}
				}
			}
			if(!find) return ShowTDN(playerid, NOTIFICATION_ERROR, "Phone number is inactive/incorrect!");
		}
		case 2: // Vehicle Plate
		{
			static Float:x, Float:y, Float:z, bool: find;
			foreach(new iterid : PvtVehicles)
			{
				if(IsValidVehicle(PlayerVehicle[iterid][pVehPhysic]))
				{
					if(!strcmp(strings, PlayerVehicle[iterid][pVehPlate]))
					{
						GetVehiclePos(PlayerVehicle[iterid][pVehPhysic], x, y, z);
						SendClientMessageEx(playerid, -1, ""YELLOW"INFORMATION:"WHITE" Vehicle Type: "YELLOW"%s", GetVehicleModelName(PlayerVehicle[iterid][pVehModelID]));
						foreach(new pid : Player) if(PlayerVehicle[iterid][pVehOwnerID] == AccountData[pid][pID]){
							SendClientMessageEx(playerid, -1, ""WHITE"- Owner: "YELLOW"%s", ReturnName(pid));
						}
						SendClientMessageEx(playerid, -1, ""WHITE"- Vehicle Plate: "YELLOW"%s"WHITE" - ("RED_E"Permanent"WHITE")", PlayerVehicle[iterid][pVehPlate]);
						SendClientMessageEx(playerid, -1, ""WHITE"- Current Vehicle Location: "YELLOW"%s", GetLocation(x, y, z));
						ShowTDN(playerid, NOTIFICATION_INFO, "Follow the marker on the map!");
						SetPlayerRaceCheckpoint(playerid, 1, x, y, z, x, y, z, 5.0);
						pMapCP[playerid] = true;
						AccountData[playerid][pTraceTime] = gettime() + 180;
						find = true;
					}
				}
			}
			if(!find) return ShowTDN(playerid, NOTIFICATION_ERROR, "There is no such plate in the city database!");
		}
	}
	return 1;
}

// CMD:trace(playerid, params[])
// {
// 	if(!IsPlayerConnected(playerid)) return 1;

// 	if(AccountData[playerid][pTraceTime] > gettime())
// 		return ShowTDN(playerid, NOTIFICATION_WARNING, sprintf("You have already done a trace, wait %d seconds to trace again", AccountData[playerid][pTraceTime] - gettime()));

// 	if(GetPlayerFaction(playerid) != FACTION_POLISI)
// 		return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not part of the Police!");
	
// 	Dialog_Show(playerid, DialogTrace, DIALOG_STYLE_LIST, ""TCRP"Nexus City "WHITE"- Tracking", ""WHITE"Trace Phone Number\n"GRAY"Trace Vehicle Plate\n"WHITE"Trace Twitter Account", "Select", "Cancel");
// 	return 1;
// }

Dialog:DialogTrace(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;
	switch(listitem)
	{
		case 0:// phone number
		{
			Dialog_Show(playerid, TrackNoPhone, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Track Phone", "Please enter a valid phone number\nExample: 55261, 02521\n"YELLOW"(Please enter in the box below):", "Track", "Cancel");
		}
		case 1:// Plate Number
		{
			Dialog_Show(playerid, TrackPlateNomor, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Track Plate", "Please enter a valid vehicle plate number\nExample: VR 5233 BOS, VR 2122 DAN\n"YELLOW"(Please enter in the box below):", "Track", "Cancel");
		}
		case 2:// Twitter Account
		{
			Dialog_Show(playerid, TrackAkunTwitter, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Track Social Media", "Please enter the Twitter account username you want to trace\n"YELLOW"(Enter below with a valid Username):", "Track", "Cancel");
		}
	}
	return 1;
}
Dialog:TrackAkunTwitter(playerid, response, listitem, inputtext[])
{
	if(!response) return false;
	if(isnull(inputtext))
		return Dialog_Show(playerid, TrackAkunTwitter, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Track Social Media", "ERROR: Cannot be empty!\nPlease enter the Twitter account username you want to trace\n"YELLOW"(Enter below with a valid Username):", "Track", "Cancel");

	static 
		Float:fX,
		Float:fY,
		Float:fZ;
	
	new bool: find;
	foreach(new pid : Player) {
		if(IsPlayerConnected(pid)) {
			if(PlayerHasItem(pid, "Smartphone")){
				if(!strcmp(inputtext, AccountData[pid][TwitterName])){
					GetPlayerPos(pid, fX, fY, fZ);

					SendClientMessageEx(playerid, -1, ""YELLOW"INFORMATION:"WHITE" Twitter Account: "YELLOW"%s", AccountData[pid][TwitterName]);
					SendClientMessageEx(playerid, -1, ""WHITE"- Phone Number: "YELLOW"%s", AccountData[pid][pPhone]);
					SendClientMessageEx(playerid, -1, ""WHITE"- Gender: "YELLOW"%s", (AccountData[pid][pGender]) ? ("Male") : ("Female"));
					SendClientMessageEx(playerid, -1, ""WHITE"- Date of Birth: "YELLOW"%s", AccountData[pid][pAge]);
					SendClientMessageEx(playerid, -1, ""WHITE"- Current Phone Location: "YELLOW"%s", GetLocation(fX, fY, fZ));

					ShowTDN(playerid, NOTIFICATION_INFO, "Location marked on map!");
					SetPlayerRaceCheckpoint(playerid, 1, fX, fY, fZ, fX, fY, fZ, 5.0);
					pMapCP[playerid] = true;
					AccountData[playerid][pTraceTime] = gettime() + 180;
					find = true;
				}
			}
		}
	}
	if(!find) return ShowTDN(playerid, NOTIFICATION_ERROR, "Twitter account not found!");
	return 1;
}

Dialog:TrackNoPhone(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;
	if(isnull(inputtext))
		return Dialog_Show(playerid, TrackNoPhone, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Track Phone", "Please enter a valid phone number\nExample: 55261, 02521\n"YELLOW"(Please enter in the box below):", "Track", "Cancel");
	
	static 
		Float:fX,
		Float:fY,
		Float:fZ;
	
	new bool: find;
	foreach(new pid : Player) {
		if(IsPlayerConnected(pid)) {
			if(PlayerHasItem(pid, "Smartphone")){
				if(!strcmp(AccountData[pid][pPhone], inputtext, false)){
					GetPlayerPos(pid, fX, fY, fZ);

					SendClientMessageEx(playerid, -1, ""YELLOW"INFORMATION:"WHITE" Name: "YELLOW"%s", ReturnName(pid));
					SendClientMessageEx(playerid, -1, ""WHITE"- Phone Number: "YELLOW"%s", inputtext);
					SendClientMessageEx(playerid, -1, ""WHITE"- Gender: "YELLOW"%s", (AccountData[pid][pGender]) ? ("Male") : ("Female"));
					SendClientMessageEx(playerid, -1, ""WHITE"- Date of Birth: "YELLOW"%s", AccountData[pid][pAge]);
					SendClientMessageEx(playerid, -1, ""WHITE"- Current Phone Location: "YELLOW"%s", GetLocation(fX, fY, fZ));

					ShowTDN(playerid, NOTIFICATION_INFO, "Location marked on map!");
					SetPlayerRaceCheckpoint(playerid, 1, fX, fY, fZ, fX, fY, fZ, 5.0);
					pMapCP[playerid] = true;
					AccountData[playerid][pTraceTime] = gettime() + 180;
					find = true;
				}
			}
		}
	}
	if(!find) return ShowTDN(playerid, NOTIFICATION_ERROR, "Phone number is inactive/incorrect!");
	return 1;
}

Dialog:TrackPlateNomor(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;
	if(isnull(inputtext) || IsNumeric(inputtext))
		return Dialog_Show(playerid, TrackPlateNomor, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Track Plate", "Please enter a valid vehicle plate number\nExample: VR 5233 BOS, VR 2122 DAN\n"YELLOW"(Please enter in the box below):", "Track", "Cancel");
	
	static 
		Float:fX,
		Float:fY,
		Float:fZ;
	
	new bool: find;
	foreach(new iterid : PvtVehicles)
	{
		if(IsValidVehicle(PlayerVehicle[iterid][pVehPhysic]))
		{
			if(!strcmp(inputtext, PlayerVehicle[iterid][pVehPlate]))
			{
				GetVehiclePos(PlayerVehicle[iterid][pVehPhysic], fX, fY, fZ);

				SendClientMessageEx(playerid, -1, ""YELLOW"INFORMATION:"WHITE" Vehicle Type: "YELLOW"%s", GetVehicleModelName(PlayerVehicle[iterid][pVehModelID]));
				foreach(new pid : Player) if(PlayerVehicle[iterid][pVehOwnerID] == AccountData[pid][pID]){
					SendClientMessageEx(playerid, -1, ""WHITE"- Owner: "YELLOW"%s", ReturnName(pid));
				}
				SendClientMessageEx(playerid, -1, ""WHITE"- Vehicle Plate: "YELLOW"%s"WHITE" - ("RED_E"Permanent"WHITE")", PlayerVehicle[iterid][pVehPlate]);
				SendClientMessageEx(playerid, -1, ""WHITE"- Current Vehicle Location: "YELLOW"%s", GetLocation(fX, fY, fZ));
				ShowTDN(playerid, NOTIFICATION_INFO, "Follow the marker on the map!");
				SetPlayerRaceCheckpoint(playerid, 1, fX, fY, fZ, fX, fY, fZ, 5.0);
				pMapCP[playerid] = true;
				AccountData[playerid][pTraceTime] = gettime() + 180;
				find = true;
			}
		}
	}
	if(!find) return ShowTDN(playerid, NOTIFICATION_ERROR, "There is no such plate in the city database!");
	return 1;
}
CMD:makesks(playerid, params[])
{
	if(AccountData[playerid][pFaction] != FACTION_EMS)
		return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not part of Nexus City EMS Partners!");
	
	new otherid, reason[128];
	if(sscanf(params, "us[128]", otherid, reason)) return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/makesks [playerid/Name] [Description]");
	if(!IsPlayerConnected(otherid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is not connected to the server!");
	if(!IsPlayerNearPlayer(playerid, otherid, 3.0)) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not near that player!");
	
	format(AccountData[otherid][pSKSNameDoc], 32, GetRPName(playerid));
	format(AccountData[otherid][pSKSReason], 128, reason);
	format(AccountData[otherid][pSKSRankDoc], 128, GetFactionRank(playerid));
	AccountData[otherid][pSKS] = 1;
	AccountData[otherid][pSKSTime] = gettime() + (3600 * 24 * 7); // 1 Week

	ShowTDN(playerid, NOTIFICATION_SUKSES, sprintf("Successfully created Health Certificate for %s", GetRPName(otherid)));
	ShowTDN(otherid, NOTIFICATION_INFO, sprintf("%s has created a Health Certificate for you", GetRPName(playerid)));
	return 1;
}

CMD:makebpjs(playerid, params[])
{
	if(AccountData[playerid][pFaction] != FACTION_EMS)
		return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not part of Nexus City EMS Partners!");

	new otherid, level[128];
	if(sscanf(params, "us[128]", otherid, level)) return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/makebpjs [name/playerid] [faskes]");
	if(!IsPlayerConnected(otherid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is not connected to the server!");
	if(!IsPlayerNearPlayer(playerid, otherid, 3.0)) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not near that player!");

	format(AccountData[otherid][pBPJSLevel], 128, level);
	AccountData[otherid][pBPJS] = 1;
	AccountData[otherid][pBPJSTime] = gettime() + (14 * 86400); // 2 Weeks

	ShowTDN(playerid, NOTIFICATION_SUKSES, sprintf("Successfully created BPJS Card for %s", GetRPName(otherid)));
	ShowTDN(otherid, NOTIFICATION_INFO, sprintf("%s has created a BPJS Card for you", GetRPName(playerid)));
	return 1;
}

CMD:makeskck(playerid, params[])
{
	if(AccountData[playerid][pFaction] != FACTION_POLISI) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not part of Nexus City Police!");

	new otherid, reason[128];
	if(sscanf(params, "us[128]", otherid, reason)) return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/makeskck [playerid/Name] [Description]");
	if(!IsPlayerConnected(otherid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is not connected to the server!");
	if(!IsPlayerNearPlayer(playerid, otherid, 3.0)) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not near that player!");

	format(AccountData[otherid][pSKCKNamePol], 32, GetRPName(playerid));
	format(AccountData[otherid][pSKCKReason], 128, reason);
	format(AccountData[otherid][pSKCKRankPol], 128, GetFactionRank(playerid));
	AccountData[otherid][pSKCK] = 1;
	AccountData[otherid][pSKCKTime] = gettime() + (3600 * 24 * 5); // 5 Days

	ShowTDN(playerid, NOTIFICATION_SUKSES, sprintf("Successfully created SKCK for %s", GetRPName(otherid)));
	ShowTDN(otherid, NOTIFICATION_INFO, sprintf("%s has created an SKCK for you", GetRPName(playerid)));
	return 1;
}

/*CMD:takeradio(playerid, params[])
{
	if(!IsPlayerConnected(playerid) || !AccountData[playerid][IsLoggedIn]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You must be connected to the server!");
	if(AccountData[playerid][pFaction] != FACTION_POLISI) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not part of Nexus City Police!");
	if(IsPlayerInjured(playerid) == 1) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are unconscious!");

	new otherid;
	if(sscanf(params, "u", otherid))
		return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/takeradio [playerid/Name]");
	
	if(AccountData[otherid][pRadio] != 1) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player does not have a Radio!");
	if(otherid == INVALID_PLAYER_ID || !IsPlayerConnected(otherid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is not connected to the server!");
	if(!IsPlayerNearPlayer(playerid, otherid, 5.0)) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is not near you!");

	AccountData[otherid][pRadio] = 0;
	ShowTDN(playerid, NOTIFICATION_INFO, sprintf("Successfully confiscated radio from %s", ReturnName(otherid)));
	ShowTDN(otherid, NOTIFICATION_WARNING, sprintf("Officer %s has confiscated your radio", ReturnName(playerid)));
	
	new query[255];
	mysql_format(g_SQL, query, sizeof(query), "UPDATE `player_characters` SET `Char_Radio`=0 WHERE `pID`=%d", AccountData[otherid][pID]);
	mysql_tquery(g_SQL, query);
	return 1;
}*/

CMD:togsiren(playerid, params[]) 
{
	new 
		vehicle_index,
		vehicleid = GetPlayerVehicleID(playerid),
		action,
		nextParams[128];
	
	if(AccountData[playerid][pFaction] != FACTION_POLISI && AccountData[playerid][pFaction] != FACTION_EMS && AccountData[playerid][pFaction] != FACTION_BENGKEL)
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Only Police, Workshop, and EMS Partners can use Sirens!");
	
	if(GetPlayerState(playerid) != PLAYER_STATE_DRIVER)
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Must be in the driver's position to use the siren!");
	
	if((vehicle_index = Vehicle_ReturnID(vehicleid)) != RETURN_INVALID_VEHICLE_ID)
	{
		if(PlayerVehicle[vehicle_index][pVehFaction] != FACTION_POLISI && PlayerVehicle[vehicle_index][pVehFaction] != FACTION_EMS && PlayerVehicle[vehicle_index][pVehFaction] != FACTION_BENGKEL)
			return ShowTDN(playerid, NOTIFICATION_ERROR, "This is not a vehicle that can use sirens!");
		
		if(PlayerVehicle[vehicle_index][pVehOwnerID] != AccountData[playerid][pID]) 
			return ShowTDN(playerid, NOTIFICATION_ERROR, "This vehicle does not belong to you!");
	}

	if(sscanf(params, "k<VehicleSiren>S()[128]", action, nextParams))
	{
		ShowTDN(playerid, NOTIFICATION_SYNTAX, "/togsiren [entity]~n~roof, dashboard, mid, off");
		return 1;
	}
	switch(action)
	{
		case 1: //roof
		{
			if(!PlayerVehicle[vehicle_index][vehSirenOn])
			{
				static
					Float:fSize[3],
					Float:fSeat[3];

				GetVehicleModelInfo(GetVehicleModel(vehicleid), VEHICLE_MODEL_INFO_SIZE, fSize[0], fSize[1], fSize[2]);
				GetVehicleModelInfo(GetVehicleModel(vehicleid), VEHICLE_MODEL_INFO_FRONTSEAT, fSeat[0], fSeat[1], fSeat[2]);

				PlayerVehicle[vehicle_index][vehSirenObject] = CreateDynamicObject(18646, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0);
				AttachDynamicObjectToVehicle(PlayerVehicle[vehicle_index][vehSirenObject], vehicleid, -fSeat[0], fSeat[1], fSize[2] / 2.0, 0.0, 0.0, 0.0);
				PlayerVehicle[vehicle_index][vehSirenOn] = true;
				SendClientMessageEx(playerid, X11_GREEN, "[SIREN]"WHITE" Portable Siren "GREEN"Enabled");
			}
			else ShowTDN(playerid, NOTIFICATION_ERROR, "Turn off the siren first!");
		}
		case 2: //dashboard
		{
			if(!PlayerVehicle[vehicle_index][vehSirenOn])
			{
				static
					Float:fSize[3],
					Float:fSeat[3];

				GetVehicleModelInfo(GetVehicleModel(vehicleid), VEHICLE_MODEL_INFO_SIZE, fSize[0], fSize[1], fSize[2]);
				GetVehicleModelInfo(GetVehicleModel(vehicleid), VEHICLE_MODEL_INFO_FRONTSEAT, fSeat[0], fSeat[1], fSeat[2]);

				PlayerVehicle[vehicle_index][vehSirenObject] = CreateDynamicObject(18646, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0);
				AttachDynamicObjectToVehicle(PlayerVehicle[vehicle_index][vehSirenObject], vehicleid, -fSeat[0] / 10.0, fSeat[1] + 0.7, fSize[2] / 4.0, 0.0, 0.0, 0.0);
				PlayerVehicle[vehicle_index][vehSirenOn] = true;
				SendClientMessageEx(playerid, X11_GREEN, "[SIREN]"WHITE" Portable Siren "GREEN"Enabled");
			}
			else ShowTDN(playerid, NOTIFICATION_ERROR, "Turn off the siren first!");
		}
		case 3: //mid
		{
			if(!PlayerVehicle[vehicle_index][vehSirenOn])
			{
				static
					Float:fSize[3],
					Float:fSeat[3];

				GetVehicleModelInfo(GetVehicleModel(vehicleid), VEHICLE_MODEL_INFO_SIZE, fSize[0], fSize[1], fSize[2]);
				GetVehicleModelInfo(GetVehicleModel(vehicleid), VEHICLE_MODEL_INFO_FRONTSEAT, fSeat[0], fSeat[1], fSeat[2]);

				PlayerVehicle[vehicle_index][vehSirenObject] = CreateDynamicObject(18646, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0);
				AttachDynamicObjectToVehicle(PlayerVehicle[vehicle_index][vehSirenObject], vehicleid, -fSeat[0] / 10.0, fSeat[1] / 7.0, fSize[2] / 2.0, 0.0, 0.0, 0.0);
				PlayerVehicle[vehicle_index][vehSirenOn] = true;
				SendClientMessageEx(playerid, X11_GREEN, "[SIREN]"WHITE" Portable Siren "GREEN"Enabled");
			}
			else ShowTDN(playerid, NOTIFICATION_ERROR, "Turn off the siren first!");
		}
		case 4:
		{
			if(IsValidDynamicObject(PlayerVehicle[vehicle_index][vehSirenObject]))
				DestroyDynamicObject(PlayerVehicle[vehicle_index][vehSirenObject]);
			
			PlayerVehicle[vehicle_index][vehSirenObject] = INVALID_STREAMER_ID;
			PlayerVehicle[vehicle_index][vehSirenOn] = 0;
			SendClientMessageEx(playerid, X11_GREEN, "[SIREN]:"WHITE" Portable Siren "RED"Disabled");
		}
	}
	return 1;
}

CMD:111(playerid, params[])
{
	new minsty[512];
	if(AccountData[playerid][pFaction] != FACTION_EMS) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not part of Nexus City EMS!");
	new string[128];
	if(sscanf(params, "s[128]", string)) return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/111 [message]");
	
	format(minsty, sizeof(minsty), "{AED9DA}EMS | %s %s"WHITE": %s", GetFactionRank(playerid), ReturnName(playerid), params);
	SendFactionMessage(FACTION_EMS, -1, minsty);
	return 1;
}

CMD:110(playerid, params[])
{
	new minsty[512];
	if(!AccountData[playerid][IsLoggedIn]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You must be connected to the server!");
	if(AccountData[playerid][pFaction] != FACTION_POLISI) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not part of Nexus City Police!");
	if(!AccountData[playerid][pDutyPD]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not On Duty police!");
	new string[128];
	if(sscanf(params, "s[128]", string)) return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/110 [message]");
	
	format(minsty, sizeof(minsty), "{201ee5}%s %s"WHITE": %s", GetFactionRank(playerid), ReturnName(playerid), params);
	SendFactionMessage(FACTION_POLISI, -1, minsty);
	return 1;
}

CMD:mega(playerid, params[])
{
	if(!AccountData[playerid][IsLoggedIn])
		return ShowTDN(playerid, NOTIFICATION_ERROR, "You must be connected to the server!");

	if(AccountData[playerid][pFaction] == FACTION_NONE)
		return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not part of any Faction!");
	
	if(isnull(params))
		return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/mega [message]");

	if(AccountData[playerid][pFaction] == FACTION_POLISI)
	{
		static lstr[1024];
		format(lstr, sizeof(lstr), "{201ee5} POLICE MEGAPHONE | %s: "BLUE"%s", ReturnName(playerid), params);
		SendClientMessageToAllEx(-1, lstr);
	}
	if(AccountData[playerid][pFaction] == FACTION_PEMERINTAH)
	{
		static lstr[1024];
		format(lstr, sizeof(lstr), "{1cecca}GOVERNMENT MEGAPHONE | %s: "BLUE"%s", ReturnName(playerid), params);
		SendClientMessageToAllEx(-1, lstr);
	}
	if(AccountData[playerid][pFaction] == FACTION_EMS)
	{
		static lstr[1024];
		format(lstr, sizeof(lstr), "{ff0000}EMS MEGAPHONE | %s: "BLUE"%s", ReturnName(playerid), params);
		SendClientMessageToAllEx(-1, lstr);
	}
	if(AccountData[playerid][pFaction] == FACTION_TRANS)
	{
		static lstr[1024];
		format(lstr, sizeof(lstr), ""YELLOW"TRANS MEGAPHONE | %s: "BLUE"%s", ReturnName(playerid), params);
		SendClientMessageToAllEx(-1, lstr);
	}
	if(AccountData[playerid][pFaction] == FACTION_BENGKEL)
	{
		static lstr[1024];
		format(lstr, sizeof(lstr), "{f20f7e}WORKSHOP MEGAPHONE | %s: "BLUE"%s", ReturnName(playerid), params);
		SendClientMessageToAllEx(-1, lstr);
	}
	if(AccountData[playerid][pFaction] == FACTION_PEDAGANG)
	{
		static lstr[1024];
		format(lstr, sizeof(lstr), "{f38b03}RESTO MEGAPHONE | %s: "BLUE"%s", ReturnName(playerid), params);
		SendClientMessageToAllEx(-1, lstr);
	}
	if(AccountData[playerid][pFaction] == FACTION_GOJEK)
	{
		static lstr[1024];
		format(lstr, sizeof(lstr), "SOLDIER MEGAPHONE | %s: "BLUE"%s", ReturnName(playerid), params);
		SendClientMessageToAllEx(X11_DARKGREEN, lstr);
	}
	return 1;
}

CMD:fa(playerid, params[])
{
	if(!AccountData[playerid][IsLoggedIn])
		return ShowTDN(playerid, NOTIFICATION_ERROR, "You must be connected to the server!");

	if(AccountData[playerid][pFaction] == FACTION_NONE)
		return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not part of any Faction!");
	
	if(isnull(params))
		return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/fa [message]");

	if(AccountData[playerid][pFaction] == FACTION_POLISI)
	{
		static lstr[1024];
		format(lstr, sizeof(lstr), "{201ee5}POLICE | %s: "WHITE"%s", ReturnName(playerid), params);
		SendClientMessageToAllEx(-1, lstr);
	}
	if(AccountData[playerid][pFaction] == FACTION_PEMERINTAH)
	{
		static lstr[1024];
		format(lstr, sizeof(lstr), "{1cecca}GOVERNMENT | %s: "WHITE"%s", ReturnName(playerid), params);
		SendClientMessageToAllEx(-1, lstr);
	}
	if(AccountData[playerid][pFaction] == FACTION_EMS)
	{
		static lstr[1024];
		format(lstr, sizeof(lstr), "{ff0000}EMS | %s: "WHITE"%s", ReturnName(playerid), params);
		SendClientMessageToAllEx(-1, lstr);
	}
	if(AccountData[playerid][pFaction] == FACTION_TRANS)
	{
		static lstr[1024];
		format(lstr, sizeof(lstr), ""YELLOW"TRANS | %s: "WHITE"%s", ReturnName(playerid), params);
		SendClientMessageToAllEx(-1, lstr);
	}
	if(AccountData[playerid][pFaction] == FACTION_BENGKEL)
	{
		static lstr[1024];
		format(lstr, sizeof(lstr), "{f20f7e}WORKSHOP | %s: "WHITE"%s", ReturnName(playerid), params);
		SendClientMessageToAllEx(-1, lstr);
	}
	if(AccountData[playerid][pFaction] == FACTION_PEDAGANG)
	{
		static lstr[1024];
		format(lstr, sizeof(lstr), "{f38b03}RESTO | %s: "WHITE"%s", ReturnName(playerid), params);
		SendClientMessageToAllEx(-1, lstr);
	}
	if(AccountData[playerid][pFaction] == FACTION_GOJEK)
	{
		static lstr[1024];
		format(lstr, sizeof(lstr), "SOLDIER | %s: "WHITE"%s", ReturnName(playerid), params);
		SendClientMessageToAllEx(X11_DARKGREEN, lstr);
	}
	return 1;
}

CMD:listhouse(playerid, params[])
{
    if(!AccountData[playerid][pDutyPemerintah])
        return ShowTDN(playerid, NOTIFICATION_ERROR, "You must be on Government duty!");

    if(AccountData[playerid][pFaction] == FACTION_PEMERINTAH &&
       AccountData[playerid][pFactionRank] < 6)
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Minimum rank Deputy Governor to access this!");

    new dialogtext[16384];
    dialogtext[0] = EOS;

    new idx = 0;
    foreach(new houseid : House)
    {
        if(HouseData[houseid][hsOwnerID] != 0)
        {
            new string[512];

            new Float:x = HouseData[houseid][hsExtPos][0];
            new Float:y = HouseData[houseid][hsExtPos][1];
            new Float:z = HouseData[houseid][hsExtPos][2];

            new tax;
            switch(HouseData[houseid][hsType])
            {
                case 1: tax = 1000;
                case 2: tax = 1800;
                case 3: tax = 2500;
                case 4, 99: tax = 3600;
                default: tax = 4100;
            }

            new locationString[64];
            if(x == 0.0 && y == 0.0 && z == 0.0)
                format(locationString, sizeof locationString, "Location Unknown");
            else
                format(locationString, sizeof locationString, "%s", GetLocation(x, y, z));

            format(string, sizeof string,
                "[ID: "YELLOW"%d"GRAY"] %s | Type: %s | Owner: %s | Tax: "GREEN"%d\n",
                houseid,
                locationString,
                GetTypeHouseName(houseid),
                HouseData[houseid][hsOwner],
                tax
            );

            if(strlen(dialogtext) + strlen(string) < sizeof dialogtext)
            {
                strcat(dialogtext, string);
                PlayerHouseList[playerid][idx++] = houseid;
            }
        }
    }

    if(idx == 0)
    {
        format(dialogtext, sizeof dialogtext, "There are no citizen houses at this time!");
        PlayerHouseList[playerid][0] = -1;
    }

    ShowPlayerDialog(playerid, DIALOG_PERPANJANG_HOUSE, DIALOG_STYLE_LIST,
        ""TCRP"Nexus City "WHITE"- Citizen Houses",
        dialogtext,
        "Select",
        "Cancel"
    );

    if(!IsPlayerInAnyVehicle(playerid))
    {
        SetPlayerAttachedObject(playerid, 9, 19786, 5, 0.183, 0.049, -0.113 -66.7, -23.8, -116.7, 0.131, 0.136, 0.142);
        ApplyAnimation(playerid, "INT_SHOP", "shop_loop", 4.1, true, false, false, true, 0, true);
    }
    return 1;
}