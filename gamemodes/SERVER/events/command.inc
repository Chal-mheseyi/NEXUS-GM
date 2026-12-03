#include <YSI\y_hooks>

CMD:event(playerid, params[])
{
	static
		option[10],
		extendstring[128];

	if(sscanf(params, "s[10]S()[128]", option, extendstring))
	{
		if(AccountData[playerid][pAdmin] > 4) 
		{
			Info(playerid, "/event [entity]");
			Info(playerid, "ENTITY : create/end/open/start/weapon/dmspawn/message");
			return 1;
		}
		else 
		{
			return Info(playerid, "/event [join/leave]");
		}
	}
	if(!strcmp(option, "message")) 
	{
		new message[128];
		if(CheckAdmin(playerid, 4))
			return PermissionError(playerid);
		
		if(!EventData[eventCreated])
			return Error(playerid, "There is no event currently running.");

		if(sscanf(extendstring, "s[128]", message))
			return Syntax(playerid, "/event message [text]");

		format(EventData[eventMessage], 128, ColouredText(message));
		SendCustomMessage(playerid, "EVENT", "%s", message);
	}
	else if(!strcmp(option, "open")) {
		if(CheckAdmin(playerid, 4))
			return PermissionError(playerid);
		if(!EventData[eventCreated])
			return Error(playerid, "There is no event currently running.");

		if(EventData[eventType] == TYPE_TDM && (EventData[eventSpawnX][0] == 0.0 || EventData[eventSpawnX][1] == 0.0))
			return Error(playerid, "Team spawn locations have not been set, use /event [spawn1/2].");

		EventData[eventOpen] = 1;
		eventMessageText[0] = "_";
		eventMessageText[1] = "_";
		eventMessageText[2] = "_";
		eventMessageText[3] = "_";
		EventData[eventTime] = 40;
		if(EventData[eventType] == TYPE_TDM) {
			SendClientMessageToAllEx(-1, ""YELLOW"EVENT: "RED"%s"WHITE" is hosting a %s Event, use '"YELLOW"/event join"WHITE"' to participate", AccountData[playerid][pAdminname], EventType(EventData[eventType]));
        	SendClientMessageToAllEx(-1, "-> Participation Prize: "GREEN"%s"WHITE" // Winning Team Prize: "GREEN"%s"WHITE" // Target Score: "YELLOW"%d", FormatMoney(EventData[eventBonus]), FormatMoney(EventData[eventWinnerPrice]), EventData[eventTarget]);
		}
		else SendClientMessageToAllEx(-1, ""YELLOW"EVENT: "RED"%s "WHITE"is hosting a %s event, use '"YELLOW"/event join "WHITE"' to participate!.", GetAdminName(playerid), EventType(EventData[eventType]));
	}
	else if(!strcmp(option, "leave")) {
		if(!EventData[eventCreated])
			return Error(playerid, "There is no event currently running.");

		if(!IsPlayerInEvent(playerid))
			return Error(playerid, "You are not in the event.");

		if(!EventData[eventStart])
			return Error(playerid, "The event has not started yet, cannot leave the event.");

		eventLeave(playerid);

        Info(playerid, "You have left the ongoing event, you will not receive any bonus from the event.");
	}
	else if(!strcmp(option, "start")) {
		if(CheckAdmin(playerid, 4))
			return PermissionError(playerid);

		if(!EventData[eventCreated])
			return Error(playerid, "There is no event currently running.");

		if(!EventData[eventOpen])
			return Error(playerid, "Open event participation first with the command "WHITE"'/event open'.");

		if(EventData[eventStart])
			return Error(playerid, "The event has already started.");

		if(!eventCount())
			return Error(playerid, "There is no one participating.");

		EventData[eventStart] = 1;
		EventData[eventOpen] = 0;
		EventData[eventTime] = 0;

		foreach(new i : Player) 
		{
			if(IsPlayerInEvent(i)) 
			{
				TogglePlayerControllable(i, 1);
				AccountData[i][pFreeze] = 0;
				SetPlayerVirtualWorld(i, EventData[eventWorld]);

				if(EventData[eventType] == TYPE_JETPACK) {
					AccountData[i][pJetpack] = 1;
					SetPlayerSpecialAction(i, SPECIAL_ACTION_USEJETPACK);
				}
			}
		}

		if(EventData[eventType] == TYPE_JETPACK)
		{
			for(new id = 4; id != 8; id++) {
				TextDrawHideForPlayer(playerid, eventTextdraws[id]);
			}
		}

		SendClientMessageToAllEx(-1, ""YELLOW"EVENT: "RED"%s "WHITE"has started the "RED"%s"WHITE" event, cannot join if not already in the event.", GetAdminName(playerid), EventType(EventData[eventType]));
	}
	else if(!strcmp(option, "join")) 
	{
		if(AccountData[playerid][pInjured])
			return Error(playerid, "You are injured.");

		if(!EventData[eventCreated] || !EventData[eventOpen])
			return Error(playerid, "There is no event currently open.");

		if(EventData[eventStart])
			return Error(playerid, "The event is currently in progress, cannot join anymore.");

		if(AccountData[playerid][pJailTime])
			return Error(playerid, "Your jail time is not over yet, cannot join the event.");

		if(IsPlayerInEvent(playerid))
			return Error(playerid, "You are already in the event.");

		//Team Selection
		ResetPlayerWeapons(playerid);
		eventJoin[playerid] = 1;
		
		GetPlayerPos(playerid, AccountData[playerid][pPosX], AccountData[playerid][pPosY], AccountData[playerid][pPosZ]);
		AccountData[playerid][pInt] = GetPlayerInterior(playerid);
		AccountData[playerid][pWorld] = GetPlayerVirtualWorld(playerid);
	
		if(EventData[eventType] == TYPE_TDM)
		{
			if(EventData[eventSelectTeam])  {
				EventData[eventSelectTeam] = 0;
				eventTeams[playerid] = TEAM_A;
				SetPlayerColor(playerid, RemoveAlpha(X11_RED));
			}
			else {
				EventData[eventSelectTeam] = 1; 
				eventTeams[playerid] = TEAM_B;
				SetPlayerColor(playerid, RemoveAlpha(COLOR_BLUE));
			}

			SetPlayerTeam(playerid, eventTeams[playerid]);

			//Event textdraw
			for(new id = 0; id != 8; id++) {
				TextDrawShowForPlayer(playerid, eventTextdraws[id]);
			}

			//New event data
			eventSpawn(playerid);
			TogglePlayerControllable(playerid, 0);
			SetPlayerVirtualWorld(playerid, (playerid+1));

			eventTextdraw(playerid, sprintf("%s%s~w~_joined_the_event_as_team_%s", eventTeams[playerid] == TEAM_A ? ("~r~") : ("~b~"), ReturnName(playerid), eventTeams[playerid] == TEAM_A ? ("~r~A") : ("~b~B")));
			SendCustomMessage(playerid, "EVENT", "You have joined the event as team %s"WHITE", You will see other players when the event starts.", eventTeams[playerid] == TEAM_A ? (""RED"A") : ("{0049FF}B"));
		}
		else if(EventData[eventType] == TYPE_DM)
		{
			eventTeams[playerid] = NO_TEAM;
			SetPlayerTeam(playerid, eventTeams[playerid]);
			eventSpawn(playerid);
			TogglePlayerControllable(playerid, 0);
			SetPlayerVirtualWorld(playerid, (playerid+1));

			SendCustomMessage(playerid, "EVENT", "You have joined the event"WHITE", You will see other players when the event starts.");
		}
		else if(EventData[eventType] == TYPE_JETPACK)
		{
			SetPlayerSkin(playerid, 5);

			SetPlayerInterior(playerid, EventData[eventInt]);
			SetPlayerVirtualWorld(playerid, (EventData[eventWorld]+playerid));
			SetPlayerColor(playerid, RemoveAlpha(COLOR_ORANGE));

			for(new id = 4; id != 8; id++) {
				TextDrawShowForPlayer(playerid, eventTextdraws[id]);
			}

			eventTextdraw(playerid, sprintf("~y~%s~w~_joined_the_~r~jetpack_event", ReturnName(playerid)));
			SendCustomMessage(playerid, "EVENT", "You have joined the jetpack event, You will see other players when the event starts.");

			eventCheckpoint[playerid] = ((EventData[eventJetpackType]*16)-16);

			switch(EventData[eventJetpackType])
			{
				case 1: SetPlayerPos(playerid, 726.0457,-1460.6995,22.2109); 
				case 2: SetPlayerPos(playerid, -1513.5300,-397.7400,7.0781);
				case 3: SetPlayerPos(playerid, 1748.9951,2318.4055,22.8222);
			}
			
			SetCameraBehindPlayer(playerid);
			TogglePlayerControllable(playerid, false);
			AccountData[playerid][pFreeze] = 1;

			SetPlayerRaceCheckpoint(playerid, 4, arrJetEvent[eventCheckpoint[playerid]][jX], arrJetEvent[eventCheckpoint[playerid]][jY], 
				arrJetEvent[eventCheckpoint[playerid]][jZ], arrJetEvent[eventCheckpoint[playerid]+1][jX], arrJetEvent[eventCheckpoint[playerid]+1][jY], 
				arrJetEvent[eventCheckpoint[playerid]+1][jZ], 3
			);
		}
		SendCustomMessage(playerid, "EVENT","%s.", EventData[eventMessage]);
	}
	else if(!strcmp(option, "create")) {
		if(CheckAdmin(playerid, 4))
			return PermissionError(playerid);

		if(EventData[eventStart])
			return Error(playerid, "The event is already in progress.");

		if(GetPVarInt(playerid, "EventTDM")) {
			DialogTDMShow(playerid);
		}
        else Dialog_Show(playerid, eventType, DIALOG_STYLE_LIST, ""TCRP"Nexus City "WHITE"- Event Type", "Team Deathmatch\n"GRAY"Jetpack Race\nDeathMatch", "Select", "Cancel");
	}
	else if(!strcmp(option, "end")) {
		if(CheckAdmin(playerid, 4))
			return PermissionError(playerid);

		static const empty_player[E_EVENT];
	    EventData = empty_player;

	    SendEventMessageAll(-1, sprintf(""YELLOW"EVENT: "RED"%s"WHITE" has stopped the ongoing event.", GetAdminName(playerid)));
	    Info(playerid, "You have stopped the event.");
		SetPVarInt(playerid, "EventTDM", 0);

	    for(new id = 0; id != 8; id++) {
	    TextDrawHideForPlayer(playerid, eventTextdraws[id]);
		}
	    
	    foreach(new i : Player) 
		{
			if(IsPlayerInEvent(i)) 
			{
				eventLeave(i);
			}
		}
	}
	/*else if(!strcmp(option, "tdmspawn1")) {
		if(CheckAdmin(playerid, 4))
			return PermissionError(playerid);

		if(!EventData[eventCreated])
			return Error(playerid, "There is no event currently running.");

		GetPlayerPos(playerid, EventData[eventSpawnX][0], EventData[eventSpawnY][0], EventData[eventSpawnZ][0]);
		GetPlayerFacingAngle(playerid, EventData[eventSpawnA][0]);
		Info(playerid, "You have set the spawn for "RED"Team A");
	}
	else if(!strcmp(option, "tdmspawn2")) {
		if(CheckAdmin(playerid, 4))
			return PermissionError(playerid);

		if(!EventData[eventCreated])
			return Error(playerid, "There is no event currently running.");

		GetPlayerPos(playerid, EventData[eventSpawnX][1], EventData[eventSpawnY][1], EventData[eventSpawnZ][1]);
		GetPlayerFacingAngle(playerid, EventData[eventSpawnA][1]);
		Info(playerid, "You have set the spawn for {0049FF}Team B");
	}*/
	else if(!strcmp(option, "dmspawn")) {
		if(CheckAdmin(playerid, 4))
			return PermissionError(playerid);

		if(!EventData[eventCreated])
			return Error(playerid, "There is no event currently running.");

		GetPlayerPos(playerid, EventData[eventSpawnX_DM], EventData[eventSpawnY_DM], EventData[eventSpawnZ_DM]);
		Info(playerid, "You have set the spawn for the DM Event");
	}
	else if(!strcmp(option, "weapon")) {
		if(CheckAdmin(playerid, 4))
			return PermissionError(playerid);

		if(!EventData[eventCreated])
			return Error(playerid, "There is no event currently running.");

		Dialog_Show(playerid, eventWeapon, DIALOG_STYLE_LIST, "Event Weapon", "Weapon 1: %s - %d\nWeapon 2: %s - %d\nWeapon 3: %s - %d", "Edit", "Close", 
			ReturnWeaponName(EventData[eventWeapons][0]),
			EventData[eventAmmo][0],
			ReturnWeaponName(EventData[eventWeapons][1]),
			EventData[eventAmmo][1],
			ReturnWeaponName(EventData[eventWeapons][2]),
			EventData[eventAmmo][2]
		);
	}
	return 1;
}