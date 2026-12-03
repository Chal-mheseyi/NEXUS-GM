#include <YSI\y_hooks>

hook OnPlayerDeath(playerid, killerid, reason)
{
	if(IsPlayerInEvent(playerid))
	{
		ClearAnimations(playerid);
		if(killerid != INVALID_PLAYER_ID)
		{
			if(EventData[eventType] == TYPE_TDM)
			{
				EventData[eventScore][eventTeams[killerid]-1]++;
		
				eventTextdraw(playerid, sprintf("%s%s~w~_has_killed_by_%s%s_~w~Team_%s%s:_~g~%d", eventTeams[playerid] == TEAM_A ? ("~r~") : ("~b~"), 
					ReturnName(playerid), eventTeams[killerid] == TEAM_A ? ("~r~") : ("~b~"),
					ReturnName(killerid), eventTeams[killerid] == TEAM_A ? ("~r~") : ("~b~"),
					eventTeams[killerid] == TEAM_A ? ("A") : ("B"), EventData[eventScore][eventTeams[killerid]-1])
				);

				if(EventData[eventScore][eventTeams[killerid]-1] >= EventData[eventTarget]) 
				{
					EventData[eventWinner] = eventTeams[killerid];

					SendEventMessageAll(COLOR_CLIENT, sprintf("EVENT: "WHITE"The event has ended and "YELLOW"Team %s "WHITE"is the winner.", (eventTeams[killerid] == TEAM_A) ? ("A") : ("B")));

					foreach(new i : Player)
					{ 
						if(IsPlayerInEvent(i))
						{
							if(eventTeams[i] == EventData[eventWinner]) 
							{
								GiveMoney(i, EventData[eventWinnerPrice]);
								SendCustomMessage(i, "EVENT", "Your team won this event and received a prize of "GREEN"%s.", FormatMoney(EventData[eventWinnerPrice]));
							}
							else
							{
								GiveMoney(i, EventData[eventBonus]);
								SendCustomMessage(i, "EVENT", "You received a bonus of "GREEN"%s "WHITE"from participating in the event.", FormatMoney(EventData[eventBonus]));
							} 
							eventLeave(i);
						}
					}
					static const empty_player[E_EVENT];
					EventData = empty_player;
				}
				else 
				{
					if(GetPlayerState(playerid) == PLAYER_STATE_WASTED)
					{
						SetSpawnInfo(playerid, eventTeams[playerid], EventData[eventSkin][eventTeams[playerid]-1], EventData[eventSpawnX][eventTeams[playerid]-1], EventData[eventSpawnY][eventTeams[playerid]-1], EventData[eventSpawnZ][eventTeams[playerid]-1], 0.0, 0, 0, 0, 0, 0, 0);
					}
					eventWaitingSpawn[playerid] = 1;
				}
			}
			else if(EventData[eventType] == TYPE_DM)
			{
				eventScore_DM[killerid]++;
				SendEventMessageAll(COLOR_CLIENT, sprintf("EVENT: "WHITE"%s has been killed by "RED"%s "WHITE"score %d.", ReturnName(playerid), ReturnName(killerid), eventScore_DM[killerid]));
				if(eventScore_DM[killerid] >= EventData[eventTarget])
				{
					EventData[eventWinner] = killerid;
					SendEventMessageAll(COLOR_CLIENT, sprintf("EVENT: "WHITE"The event has ended and "YELLOW"%s "WHITE"is the winner.", ReturnName(killerid)));

					foreach(new i : Player)
					{ 
						if(IsPlayerInEvent(i))
						{
							if(i == EventData[eventWinner]){
								GiveMoney(i, EventData[eventBonus]*3);
								SendCustomMessage(i, "EVENT", "You won this event and received a prize of "GREEN"%s.", FormatMoney(EventData[eventBonus]*3));
							}
							else
							{
								GiveMoney(i, EventData[eventBonus]);
								SendCustomMessage(i, "EVENT", "You received a bonus of "GREEN"%s "WHITE"from participating in the event.", FormatMoney(EventData[eventBonus]));
							}

							eventLeave(i);
						}
					}
					static const empty_player[E_EVENT];
					EventData = empty_player;
				}
				else 
				{
					if(GetPlayerState(playerid) == PLAYER_STATE_WASTED)
					{
						SetSpawnInfo(playerid, eventTeams[playerid], AccountData[playerid][pSkin], EventData[eventSpawnX_DM], EventData[eventSpawnY_DM], EventData[eventSpawnZ_DM], 0.0, 0, 0, 0, 0, 0, 0);
					}
					eventWaitingSpawn[playerid] = 1;
				}
			}
		}	
		ResetPlayerWeapons(playerid);
	}
}

hook OnPlayerEnterRaceCP(playerid)
{
	if(IsPlayerInEvent(playerid) && EventData[eventType] == TYPE_JETPACK)
	{
		eventCheckpoint[playerid]++;

		if(eventCheckpoint[playerid] < (EventData[eventJetpackType]*16))
		{
			SetPlayerRaceCheckpoint(playerid, 4, arrJetEvent[eventCheckpoint[playerid]][jX], arrJetEvent[eventCheckpoint[playerid]][jY], 
				arrJetEvent[eventCheckpoint[playerid]][jZ], arrJetEvent[eventCheckpoint[playerid]+1][jX], arrJetEvent[eventCheckpoint[playerid]+1][jY], 
				arrJetEvent[eventCheckpoint[playerid]+1][jZ], 3
			);
		}
		
		if(eventCheckpoint[playerid] == (EventData[eventJetpackType]*16)-1)
		{
			SetPlayerRaceCheckpoint(playerid, 1, arrJetEvent[eventCheckpoint[playerid]][jX], arrJetEvent[eventCheckpoint[playerid]][jY], 
				arrJetEvent[eventCheckpoint[playerid]][jZ], 0.0, 0.0, 0.0, 3
			);
		}
		
		if(eventCheckpoint[playerid] == (EventData[eventJetpackType]*16)) 
		{
			EventData[eventWinner] = playerid;
			DisablePlayerRaceCheckpoint(playerid);

			SendEventMessageAll(COLOR_CLIENT, sprintf("EVENT: "WHITE"The "RED"Jetpack "WHITE"event has ended and the winner is "YELLOW"%s", ReturnNames(playerid, 0)));
			SendAdminMessage(X11_TOMATO_1, "AdmWarn: Jetpack event won by %s", ReturnNames(playerid, 0));

		    foreach(new i : Player) if(IsPlayerInEvent(i))
		    {
		    	if(EventData[eventWinner] == playerid)
					{
						GiveMoney(playerid, EventData[eventBonus]);
						SendCustomMessage(playerid, "EVENT", "You won the "RED"jetpack "WHITE"event.");
					}
		    	else
					{
						GiveMoney(playerid, EventData[eventBonus]);
						SendCustomMessage(playerid, "EVENT", "You received a bonus of {00FF00}%s "WHITE"from participating in the jetpack event.", FormatMoney(EventData[eventBonus]));
					}

			    eventLeave(i);
			}
			static const empty_player[E_EVENT];
		    EventData = empty_player;
		}
	}
}

hook OnPlayerSpawn(playerid)
{
	if(IsPlayerInEvent(playerid))
	{
		eventSpawn(playerid);
	}
	return 1;
}

hook OnScriptInit()
{
    eventTextdraws[0] = TextDrawCreate(503.306, 147.999, "box");
    TextDrawLetterSize(eventTextdraws[0], 0.000, 8.594);
    TextDrawTextSize(eventTextdraws[0], 631.395, 0.000);
    TextDrawAlignment(eventTextdraws[0], 1);
    TextDrawColor(eventTextdraws[0], -1);
    TextDrawUseBox(eventTextdraws[0], 1);
    TextDrawBoxColor(eventTextdraws[0], 189);
    TextDrawSetShadow(eventTextdraws[0], 0);
    TextDrawSetOutline(eventTextdraws[0], 0);
    TextDrawBackgroundColor(eventTextdraws[0], 255);
    TextDrawFont(eventTextdraws[0], 1);
    TextDrawSetProportional(eventTextdraws[0], 1);

    eventTextdraws[1] = TextDrawCreate(567.464, 150.716, "- tdm event score -");
    TextDrawLetterSize(eventTextdraws[1], 0.251, 1.349);
    TextDrawTextSize(eventTextdraws[1], 0.000, 123.000);
    TextDrawAlignment(eventTextdraws[1], 2);
    TextDrawColor(eventTextdraws[1], -1061109505);
    TextDrawUseBox(eventTextdraws[1], 1);
    TextDrawBoxColor(eventTextdraws[1], -260013825);
    TextDrawSetShadow(eventTextdraws[1], 0);
    TextDrawSetOutline(eventTextdraws[1], 1);
    TextDrawBackgroundColor(eventTextdraws[1], 255);
    TextDrawFont(eventTextdraws[1], 3);
    TextDrawSetProportional(eventTextdraws[1], 1);

    eventTextdraws[2] = TextDrawCreate(565.522, 166.834, "Target:_250");
    TextDrawLetterSize(eventTextdraws[2], 0.296, 1.732);
    TextDrawAlignment(eventTextdraws[2], 2);
    TextDrawColor(eventTextdraws[2], -1061109505);
    TextDrawSetShadow(eventTextdraws[2], 0);
    TextDrawSetOutline(eventTextdraws[2], 1);
    TextDrawBackgroundColor(eventTextdraws[2], 255);
    TextDrawFont(eventTextdraws[2], 3);
    TextDrawSetProportional(eventTextdraws[2], 1);

    eventTextdraws[3] = TextDrawCreate(505.045, 190.785, "Team_A:_0");
    TextDrawLetterSize(eventTextdraws[3], 0.270, 1.399);
    TextDrawAlignment(eventTextdraws[3], 1);
    TextDrawColor(eventTextdraws[3], -16777023);
    TextDrawSetShadow(eventTextdraws[3], 0);
    TextDrawSetOutline(eventTextdraws[3], 1);
    TextDrawBackgroundColor(eventTextdraws[3], 255);
    TextDrawFont(eventTextdraws[3], 1);
    TextDrawSetProportional(eventTextdraws[3], 1);

    eventTextdraws[4] = TextDrawCreate(635.461, 332.133, "_");
    TextDrawLetterSize(eventTextdraws[4], 0.203, 1.174);
    TextDrawAlignment(eventTextdraws[4], 3);
    TextDrawColor(eventTextdraws[4], -1);
    TextDrawSetShadow(eventTextdraws[4], 0);
    TextDrawSetOutline(eventTextdraws[4], 1);
    TextDrawBackgroundColor(eventTextdraws[4], 255);
    TextDrawFont(eventTextdraws[4], 1);
    TextDrawSetProportional(eventTextdraws[4], 1);

    eventTextdraws[5] = TextDrawCreate(635.461, 343.133, "_");
    TextDrawLetterSize(eventTextdraws[5], 0.203, 1.174);
    TextDrawAlignment(eventTextdraws[5], 3);
    TextDrawColor(eventTextdraws[5], -1);
    TextDrawSetShadow(eventTextdraws[5], 0);
    TextDrawSetOutline(eventTextdraws[5], 1);
    TextDrawBackgroundColor(eventTextdraws[5], 255);
    TextDrawFont(eventTextdraws[5], 1);
    TextDrawSetProportional(eventTextdraws[5], 1);

    eventTextdraws[6] = TextDrawCreate(635.461, 354.133, "_");
    TextDrawLetterSize(eventTextdraws[6], 0.203, 1.174);
    TextDrawAlignment(eventTextdraws[6], 3);
    TextDrawColor(eventTextdraws[6], -1);
    TextDrawSetShadow(eventTextdraws[6], 0);
    TextDrawSetOutline(eventTextdraws[6], 1);
    TextDrawBackgroundColor(eventTextdraws[6], 255);
    TextDrawFont(eventTextdraws[6], 1);
    TextDrawSetProportional(eventTextdraws[6], 1);

    eventTextdraws[7] = TextDrawCreate(635.461, 365.133, "_");
    TextDrawLetterSize(eventTextdraws[7], 0.203, 1.174);
    TextDrawAlignment(eventTextdraws[7], 3);
    TextDrawColor(eventTextdraws[7], -1);
    TextDrawSetShadow(eventTextdraws[7], 0);
    TextDrawSetOutline(eventTextdraws[7], 1);
    TextDrawBackgroundColor(eventTextdraws[7], 255);
    TextDrawFont(eventTextdraws[7], 1);
    TextDrawSetProportional(eventTextdraws[7], 1);
    return 1;
}