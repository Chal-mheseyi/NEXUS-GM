#include <YSI\y_hooks>

new Text:eventTextdraws[21];
new Timer:haupdate[MAX_PLAYERS];    

enum 	_:E_EVENT_TEAM
{
	NONE_TEAM = 0,
	TEAM_A,
	TEAM_B
}

enum    E_EVENT 
{
    bool: eventCreated,
    bool: eventStarted,
    bool: eventOpened,
    
    eventSelectTeam,
    eventWinner,
    eventTargetScore,
    eventPrize,
    eventPrizeParticipation,
    eventTime,

    Float:eventHealth,
    Float:eventArmour,

    eventInterior,
    eventWorld,
    eventWeapon1[2],
    eventWeapon2[2],
    eventWeapon3[2],

    //Team
    eventSkin[2],
    eventTeamScore[2],
    eventScore[2],
    Float:eventSpawnX[2],
    Float:eventSpawnY[2],
    Float:eventSpawnZ[2],
    Float:eventSpawnA[2]
};

new EventData[E_EVENT];

stock IsPlayerInEvent(playerid)
{
    return EventJoin[playerid];
}

stock GiveEventWeaponToPlayer(playerid, weaponid, ammo) {
    GivePlayerWeapon(playerid, weaponid, ammo);
    return 1;
}

stock ResetEventWeapons(playerid) {
    ResetPlayerWeapons(playerid);
    AccountData[playerid][pACTime] = gettime() + 2;
    return 1;
}

stock eventCount()
{
    new count = 0;
    foreach(new i : Player) if (IsPlayerInEvent(i)) {
        count ++;
    }
    return count;
}

stock EventDialogShow(playerid)
{
    new 
        list[1026],
        statuspos1[128],
        statuspos2[128];
    
    if(EventData[eventSpawnX][0] != 0.0 || EventData[eventSpawnY][0] != 0.0 || EventData[eventSpawnZ][0] != 0.0) {
        statuspos1 = ""GREEN"Ready";
    } else {
        statuspos1 = ""RED"Unassigned";
    }
    
    if(EventData[eventSpawnX][1] != 0.0 || EventData[eventSpawnY][1] != 0.0 || EventData[eventSpawnZ][1] != 0.0) {
        statuspos2 = ""GREEN"Ready";
    } else {
        statuspos2 = ""RED"Unassigned";
    }
    
    format(list, sizeof(list), "Implementation\tStatus\n");
    format(list, sizeof(list), "%sRed Team Skin\t%d\n", list, EventData[eventSkin][0]);
    format(list, sizeof(list), "%sRed Team spawn point\t%s\n", list, statuspos1);
    format(list, sizeof(list), "%sRed Team Weapon #1\t%s\n", list, ReturnWeaponName(EventData[eventWeapon1][0]));
    format(list, sizeof(list), "%sRed Team Weapon #2\t%s\n", list, ReturnWeaponName(EventData[eventWeapon2][0]));
    format(list, sizeof(list), "%sRed Team Weapon #3\t%s\n", list, ReturnWeaponName(EventData[eventWeapon3][0]));
    format(list, sizeof(list), "%sBlue Team Skin\t%d\n", list, EventData[eventSkin][1]);
    format(list, sizeof(list), "%sBlue Team spawn point\t%s\n", list, statuspos2);
    format(list, sizeof(list), "%sBlue Team Weapon #1\t%s\n", list, ReturnWeaponName(EventData[eventWeapon1][1]));
    format(list, sizeof(list), "%sBlue Team Weapon #2\t%s\n", list, ReturnWeaponName(EventData[eventWeapon2][1]));
    format(list, sizeof(list), "%sBlue Team Weapon #3\t%s\n", list, ReturnWeaponName(EventData[eventWeapon3][1]));
    format(list, sizeof(list), "%sArena WWID\t%d\n", list, EventData[eventWorld]);
    format(list, sizeof(list), "%sArena Interior\t%d\n", list, EventData[eventInterior]);
    format(list, sizeof(list), "%sTime limitation (minutes)\t%d minute(s)\n", list, EventData[eventTime]);
    format(list, sizeof(list), "%sTarget Score\t%d\n", list, EventData[eventTargetScore]);
    format(list, sizeof(list), "%sHealth Event\t%.2f\n", list, EventData[eventHealth]);
    format(list, sizeof(list), "%sArmour Event\t%.2f\n", list, EventData[eventArmour]);
    format(list, sizeof(list), "%sParticipation Prize\t"GREEN"%s\n", list, FormatMoney(EventData[eventPrizeParticipation]));
    format(list, sizeof(list), "%sWinner Prize\t"GREEN"%s\n", list, FormatMoney(EventData[eventPrize]));
    ShowPlayerDialog(playerid, DIALOG_EVENT_SETTING, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- TDM Event Creator", list, "Setup", "Cancel");
    return 1;
}

stock eventTextdraw(playerid)
{
    if(IsPlayerInEvent(playerid)) 
    {
        TextDrawSetString(eventTextdraws[18], sprintf("%d", EventData[eventTargetScore]));
        TextDrawSetString(eventTextdraws[19], sprintf("%d", EventData[eventScore][0]));
        TextDrawSetString(eventTextdraws[20], sprintf("%d", EventData[eventScore][1]));

        TextDrawShowForPlayer(playerid, eventTextdraws[18]);
        TextDrawShowForPlayer(playerid, eventTextdraws[19]);
        TextDrawShowForPlayer(playerid, eventTextdraws[20]);       
    }
    return 1;
}

timer eventSpawnProp[500](playerid)
{
    if(AccountData[playerid][IsLoggedIn] && IsPlayerInEvent(playerid))
    {
        SetPlayerHealth(playerid, EventData[eventHealth]);
        SetPlayerArmour(playerid, EventData[eventArmour]);
    }
}

forward eventSpawnTimer(playerid);
public eventSpawnTimer(playerid)
{
    SetPlayerVirtualWorld(playerid, EventData[eventWorld]);
    TogglePlayerControllable(playerid, 1);
    GameTextForPlayer(playerid, "~g~Start", 2000, 6);

    EventWaitingSpawn[playerid] = 0;
    EventSpawn(playerid);
    return 1;
}

stock EventSpawn(playerid)
{
    if(IsPlayerInEvent(playerid))
    {
        Player_ToggleEventAntiCheat(playerid, false);
        SetPlayerPos(playerid, EventData[eventSpawnX][EventTeam[playerid] - 1], EventData[eventSpawnY][EventTeam[playerid] - 1], EventData[eventSpawnZ][EventTeam[playerid] - 1]);
        SetPlayerFacingAngle(playerid, EventData[eventSpawnA][EventTeam[playerid] - 1]);
        SetCameraBehindPlayer(playerid);

        SetPlayerSkin(playerid, EventData[eventSkin][EventTeam[playerid] - 1]);

        SetPlayerInterior(playerid, EventData[eventInterior]);
        SetPlayerVirtualWorld(playerid, EventData[eventWorld]);

        if(EventTeam[playerid] == TEAM_A) {
            SetPlayerColor(playerid, RemoveAlpha(X11_RED));
            GiveEventWeaponToPlayer(playerid, EventData[eventWeapon1][0], 600);
            GiveEventWeaponToPlayer(playerid, EventData[eventWeapon2][0], 600);
            GiveEventWeaponToPlayer(playerid, EventData[eventWeapon3][0], 600);
        } else {
            SetPlayerColor(playerid, RemoveAlpha(COLOR_BLUE));
            GiveEventWeaponToPlayer(playerid, EventData[eventWeapon1][1], 600);
            GiveEventWeaponToPlayer(playerid, EventData[eventWeapon2][1], 600);
            GiveEventWeaponToPlayer(playerid, EventData[eventWeapon3][1], 600);
        }

        haupdate[playerid] = defer eventSpawnProp[500](playerid);

        if(EventWaitingSpawn[playerid])
        {
            SetPlayerVirtualWorld(playerid, (playerid+1));
            TogglePlayerControllable(playerid, 0);
            SetPlayerPos(playerid, EventData[eventSpawnX][EventTeam[playerid] - 1], EventData[eventSpawnY][EventTeam[playerid] - 1], EventData[eventSpawnZ][EventTeam[playerid] - 1]);
            SetTimerEx("eventSpawnTimer", 3000, false, "d", playerid);
        }
    }
    return 1;
}

EventLeave(playerid)
{
    EventTeam[playerid] = NONE_TEAM;
    ResetEventWeapons(playerid);

    EventJoin[playerid] = false;

    for(new id = 0; id != 21; id ++) {
        TextDrawHideForPlayer(playerid, eventTextdraws[id]);
    }
    
    SetPlayerTeam(playerid, NO_TEAM);
    SetPlayerInterior(playerid, AccountData[playerid][pInt]);
    SetPlayerVirtualWorld(playerid, AccountData[playerid][pWorld]);

    if(GetPlayerState(playerid) == PLAYER_STATE_WASTED)
    {
        SetSpawnInfo(playerid, NO_TEAM, AccountData[playerid][pSkin], AccountData[playerid][pPosX], AccountData[playerid][pPosY], AccountData[playerid][pPosZ], 0.0, 0, 0, 0, 0, 0, 0);
    }
    SetPlayerPositionEx(playerid, AccountData[playerid][pPosX], AccountData[playerid][pPosY], AccountData[playerid][pPosZ], AccountData[playerid][pPosA], 2000);

    SetPlayerHealth(playerid, AccountData[playerid][pHealth]);
    SetPlayerArmour(playerid, AccountData[playerid][pArmour]);

    if(AccountData[playerid][pUsingUniform]) 
    {
        SetPlayerSkin(playerid, AccountData[playerid][pUniform]);
    }
    else 
    {
        SetPlayerSkin(playerid, AccountData[playerid][pSkin]);
    }
    SetPlayerColor(playerid, COLOR_WHITE);
    Player_ToggleEventAntiCheat(playerid, true);
    SetTimerEx("TimersSpawn", 7000, false, "d", playerid);
    return 1;
}

hook OnPlayerConnect(playerid)
{
    EventJoin[playerid] = 0;
    EventTeam[playerid] = 0;
    return 1;
}

// hook OnPlayerDisconnect(playerid)
// {
//     if(IsPlayerInEvent(playerid))
//     {
//         ResetEventWeapons(playerid);
//         EventJoin[playerid] = 0;
//         EventData[eventArmour] = 0;
//         SetPlayerArmour(playerid, EventData[eventArmour]);
//     }
//     return 1;
// }

hook OnGameModeInit()
{
    eventTextdraws[0] = TextDrawCreate(226.000, 16.000, "LD_BEAT:chit");
    TextDrawTextSize(eventTextdraws[0], 14.000, 18.000);
    TextDrawAlignment(eventTextdraws[0], 1);
    TextDrawColor(eventTextdraws[0], -16776961);
    TextDrawSetShadow(eventTextdraws[0], 0);
    TextDrawSetOutline(eventTextdraws[0], 0);
    TextDrawBackgroundColor(eventTextdraws[0], 255);
    TextDrawFont(eventTextdraws[0], 4);
    TextDrawSetProportional(eventTextdraws[0], 1);

    eventTextdraws[1] = TextDrawCreate(234.000, 19.000, "LD_BUM:blkdot");
    TextDrawTextSize(eventTextdraws[1], 37.000, 23.000);
    TextDrawAlignment(eventTextdraws[1], 1);
    TextDrawColor(eventTextdraws[1], -16776961);
    TextDrawSetShadow(eventTextdraws[1], 0);
    TextDrawSetOutline(eventTextdraws[1], 0);
    TextDrawBackgroundColor(eventTextdraws[1], 255);
    TextDrawFont(eventTextdraws[1], 4);
    TextDrawSetProportional(eventTextdraws[1], 1);

    eventTextdraws[2] = TextDrawCreate(264.000, 16.000, "LD_BEAT:chit");
    TextDrawTextSize(eventTextdraws[2], 14.000, 18.000);
    TextDrawAlignment(eventTextdraws[2], 1);
    TextDrawColor(eventTextdraws[2], -16776961);
    TextDrawSetShadow(eventTextdraws[2], 0);
    TextDrawSetOutline(eventTextdraws[2], 0);
    TextDrawBackgroundColor(eventTextdraws[2], 255);
    TextDrawFont(eventTextdraws[2], 4);
    TextDrawSetProportional(eventTextdraws[2], 1);

    eventTextdraws[3] = TextDrawCreate(264.000, 27.000, "LD_BEAT:chit");
    TextDrawTextSize(eventTextdraws[3], 14.000, 18.000);
    TextDrawAlignment(eventTextdraws[3], 1);
    TextDrawColor(eventTextdraws[3], -16776961);
    TextDrawSetShadow(eventTextdraws[3], 0);
    TextDrawSetOutline(eventTextdraws[3], 0);
    TextDrawBackgroundColor(eventTextdraws[3], 255);
    TextDrawFont(eventTextdraws[3], 4);
    TextDrawSetProportional(eventTextdraws[3], 1);

    eventTextdraws[4] = TextDrawCreate(226.000, 27.000, "LD_BEAT:chit");
    TextDrawTextSize(eventTextdraws[4], 14.000, 18.000);
    TextDrawAlignment(eventTextdraws[4], 1);
    TextDrawColor(eventTextdraws[4], -16776961);
    TextDrawSetShadow(eventTextdraws[4], 0);
    TextDrawSetOutline(eventTextdraws[4], 0);
    TextDrawBackgroundColor(eventTextdraws[4], 255);
    TextDrawFont(eventTextdraws[4], 4);
    TextDrawSetProportional(eventTextdraws[4], 1);

    eventTextdraws[5] = TextDrawCreate(228.000, 25.000, "LD_BUM:blkdot");
    TextDrawTextSize(eventTextdraws[5], 48.000, 12.000);
    TextDrawAlignment(eventTextdraws[5], 1);
    TextDrawColor(eventTextdraws[5], -16776961);
    TextDrawSetShadow(eventTextdraws[5], 0);
    TextDrawSetOutline(eventTextdraws[5], 0);
    TextDrawBackgroundColor(eventTextdraws[5], 255);
    TextDrawFont(eventTextdraws[5], 4);
    TextDrawSetProportional(eventTextdraws[5], 1);

    eventTextdraws[6] = TextDrawCreate(282.000, 4.000, "LD_BEAT:chit");
    TextDrawTextSize(eventTextdraws[6], 14.000, 18.000);
    TextDrawAlignment(eventTextdraws[6], 1);
    TextDrawColor(eventTextdraws[6], 255);
    TextDrawSetShadow(eventTextdraws[6], 0);
    TextDrawSetOutline(eventTextdraws[6], 0);
    TextDrawBackgroundColor(eventTextdraws[6], 255);
    TextDrawFont(eventTextdraws[6], 4);
    TextDrawSetProportional(eventTextdraws[6], 1);

    eventTextdraws[7] = TextDrawCreate(290.000, 7.000, "LD_BUM:blkdot");
    TextDrawTextSize(eventTextdraws[7], 37.000, 23.000);
    TextDrawAlignment(eventTextdraws[7], 1);
    TextDrawColor(eventTextdraws[7], 255);
    TextDrawSetShadow(eventTextdraws[7], 0);
    TextDrawSetOutline(eventTextdraws[7], 0);
    TextDrawBackgroundColor(eventTextdraws[7], 255);
    TextDrawFont(eventTextdraws[7], 4);
    TextDrawSetProportional(eventTextdraws[7], 1);

    eventTextdraws[8] = TextDrawCreate(320.000, 4.000, "LD_BEAT:chit");
    TextDrawTextSize(eventTextdraws[8], 14.000, 18.000);
    TextDrawAlignment(eventTextdraws[8], 1);
    TextDrawColor(eventTextdraws[8], 255);
    TextDrawSetShadow(eventTextdraws[8], 0);
    TextDrawSetOutline(eventTextdraws[8], 0);
    TextDrawBackgroundColor(eventTextdraws[8], 255);
    TextDrawFont(eventTextdraws[8], 4);
    TextDrawSetProportional(eventTextdraws[8], 1);

    eventTextdraws[9] = TextDrawCreate(320.000, 15.000, "LD_BEAT:chit");
    TextDrawTextSize(eventTextdraws[9], 14.000, 18.000);
    TextDrawAlignment(eventTextdraws[9], 1);
    TextDrawColor(eventTextdraws[9], 255);
    TextDrawSetShadow(eventTextdraws[9], 0);
    TextDrawSetOutline(eventTextdraws[9], 0);
    TextDrawBackgroundColor(eventTextdraws[9], 255);
    TextDrawFont(eventTextdraws[9], 4);
    TextDrawSetProportional(eventTextdraws[9], 1);

    eventTextdraws[10] = TextDrawCreate(282.000, 15.000, "LD_BEAT:chit");
    TextDrawTextSize(eventTextdraws[10], 14.000, 18.000);
    TextDrawAlignment(eventTextdraws[10], 1);
    TextDrawColor(eventTextdraws[10], 255);
    TextDrawSetShadow(eventTextdraws[10], 0);
    TextDrawSetOutline(eventTextdraws[10], 0);
    TextDrawBackgroundColor(eventTextdraws[10], 255);
    TextDrawFont(eventTextdraws[10], 4);
    TextDrawSetProportional(eventTextdraws[10], 1);

    eventTextdraws[11] = TextDrawCreate(284.000, 13.000, "LD_BUM:blkdot");
    TextDrawTextSize(eventTextdraws[11], 48.000, 12.000);
    TextDrawAlignment(eventTextdraws[11], 1);
    TextDrawColor(eventTextdraws[11], 255);
    TextDrawSetShadow(eventTextdraws[11], 0);
    TextDrawSetOutline(eventTextdraws[11], 0);
    TextDrawBackgroundColor(eventTextdraws[11], 255);
    TextDrawFont(eventTextdraws[11], 4);
    TextDrawSetProportional(eventTextdraws[11], 1);

    eventTextdraws[12] = TextDrawCreate(337.000, 16.000, "LD_BEAT:chit");
    TextDrawTextSize(eventTextdraws[12], 14.000, 18.000);
    TextDrawAlignment(eventTextdraws[12], 1);
    TextDrawColor(eventTextdraws[12], 1097458175);
    TextDrawSetShadow(eventTextdraws[12], 0);
    TextDrawSetOutline(eventTextdraws[12], 0);
    TextDrawBackgroundColor(eventTextdraws[12], 255);
    TextDrawFont(eventTextdraws[12], 4);
    TextDrawSetProportional(eventTextdraws[12], 1);

    eventTextdraws[13] = TextDrawCreate(345.000, 19.000, "LD_BUM:blkdot");
    TextDrawTextSize(eventTextdraws[13], 37.000, 23.000);
    TextDrawAlignment(eventTextdraws[13], 1);
    TextDrawColor(eventTextdraws[13], 1097458175);
    TextDrawSetShadow(eventTextdraws[13], 0);
    TextDrawSetOutline(eventTextdraws[13], 0);
    TextDrawBackgroundColor(eventTextdraws[13], 255);
    TextDrawFont(eventTextdraws[13], 4);
    TextDrawSetProportional(eventTextdraws[13], 1);

    eventTextdraws[14] = TextDrawCreate(375.000, 16.000, "LD_BEAT:chit");
    TextDrawTextSize(eventTextdraws[14], 14.000, 18.000);
    TextDrawAlignment(eventTextdraws[14], 1);
    TextDrawColor(eventTextdraws[14], 1097458175);
    TextDrawSetShadow(eventTextdraws[14], 0);
    TextDrawSetOutline(eventTextdraws[14], 0);
    TextDrawBackgroundColor(eventTextdraws[14], 255);
    TextDrawFont(eventTextdraws[14], 4);
    TextDrawSetProportional(eventTextdraws[14], 1);

    eventTextdraws[15] = TextDrawCreate(375.000, 27.000, "LD_BEAT:chit");
    TextDrawTextSize(eventTextdraws[15], 14.000, 18.000);
    TextDrawAlignment(eventTextdraws[15], 1);
    TextDrawColor(eventTextdraws[15], 1097458175);
    TextDrawSetShadow(eventTextdraws[15], 0);
    TextDrawSetOutline(eventTextdraws[15], 0);
    TextDrawBackgroundColor(eventTextdraws[15], 255);
    TextDrawFont(eventTextdraws[15], 4);
    TextDrawSetProportional(eventTextdraws[15], 1);

    eventTextdraws[16] = TextDrawCreate(337.000, 27.000, "LD_BEAT:chit");
    TextDrawTextSize(eventTextdraws[16], 14.000, 18.000);
    TextDrawAlignment(eventTextdraws[16], 1);
    TextDrawColor(eventTextdraws[16], 1097458175);
    TextDrawSetShadow(eventTextdraws[16], 0);
    TextDrawSetOutline(eventTextdraws[16], 0);
    TextDrawBackgroundColor(eventTextdraws[16], 255);
    TextDrawFont(eventTextdraws[16], 4);
    TextDrawSetProportional(eventTextdraws[16], 1);

    eventTextdraws[17] = TextDrawCreate(339.000, 25.000, "LD_BUM:blkdot");
    TextDrawTextSize(eventTextdraws[17], 48.000, 12.000);
    TextDrawAlignment(eventTextdraws[17], 1);
    TextDrawColor(eventTextdraws[17], 1097458175);
    TextDrawSetShadow(eventTextdraws[17], 0);
    TextDrawSetOutline(eventTextdraws[17], 0);
    TextDrawBackgroundColor(eventTextdraws[17], 255);
    TextDrawFont(eventTextdraws[17], 4);
    TextDrawSetProportional(eventTextdraws[17], 1);

    eventTextdraws[18] = TextDrawCreate(309.000, 11.000, "50");
    TextDrawLetterSize(eventTextdraws[18], 0.300, 1.500);
    TextDrawAlignment(eventTextdraws[18], 2);
    TextDrawColor(eventTextdraws[18], -1);
    TextDrawSetShadow(eventTextdraws[18], 1);
    TextDrawSetOutline(eventTextdraws[18], 1);
    TextDrawBackgroundColor(eventTextdraws[18], 150);
    TextDrawFont(eventTextdraws[18], 3);
    TextDrawSetProportional(eventTextdraws[18], 1);

    eventTextdraws[19] = TextDrawCreate(253.000, 23.000, "50");
    TextDrawLetterSize(eventTextdraws[19], 0.300, 1.500);
    TextDrawAlignment(eventTextdraws[19], 2);
    TextDrawColor(eventTextdraws[19], -1);
    TextDrawSetShadow(eventTextdraws[19], 1);
    TextDrawSetOutline(eventTextdraws[19], 1);
    TextDrawBackgroundColor(eventTextdraws[19], 150);
    TextDrawFont(eventTextdraws[19], 3);
    TextDrawSetProportional(eventTextdraws[19], 1);

    eventTextdraws[20] = TextDrawCreate(364.000, 23.000, "50");
    TextDrawLetterSize(eventTextdraws[20], 0.300, 1.500);
    TextDrawAlignment(eventTextdraws[20], 2);
    TextDrawColor(eventTextdraws[20], -1);
    TextDrawSetShadow(eventTextdraws[20], 1);
    TextDrawSetOutline(eventTextdraws[20], 1);
    TextDrawBackgroundColor(eventTextdraws[20], 150);
    TextDrawFont(eventTextdraws[20], 3);
    TextDrawSetProportional(eventTextdraws[20], 1);
}

hook OnPlayerDeath(playerid, killerid, reason)
{
    if(IsPlayerInEvent(playerid))
    {
        ClearAnimations(playerid);
        if(killerid != INVALID_PLAYER_ID)
        {
            EventData[eventScore][EventTeam[killerid] - 1]++;

            eventTextdraw(playerid);

            if(EventData[eventScore][EventTeam[killerid] - 1] >= EventData[eventTargetScore]) 
            {
                EventData[eventWinner] = EventTeam[killerid];

                SendClientMessageToAllEx(-1, ""YELLOW"[Event]:"WHITE" The event has ended and Team %s "WHITE"is the winner.", (EventTeam[killerid] == TEAM_A) ? ""RED"Red" : ""BLUE"Blue");

                foreach(new i : Player)  
                {
                    if(IsPlayerInEvent(i))
                    {
                        if(EventTeam[i] == EventData[eventWinner])
                        {
                            GiveMoney(i, EventData[eventPrize]);
                            SendClientMessageEx(i, -1, ""YELLOW"[Event]:"WHITE" Your team won this event and received a prize of "GREEN"%s.", FormatMoney(EventData[eventPrize]));
                        }
                        else 
                        {
                            GiveMoney(i, EventData[eventPrizeParticipation]);
                            SendClientMessageEx(i, -1, ""YELLOW"[Event]:"WHITE" You received an event participation prize of "GREEN"%s"WHITE" for participating.", FormatMoney(EventData[eventPrizeParticipation]));
                        }
                        EventLeave(i);
                    }
                }
                static const empty_player[E_EVENT];
                EventData = empty_player;
            }
            else 
            {
                if(GetPlayerState(playerid) == PLAYER_STATE_WASTED)
                {
                    SetSpawnInfo(playerid, EventTeam[playerid], EventData[eventSkin][EventTeam[playerid] - 1], EventData[eventSpawnX][EventTeam[playerid] - 1], EventData[eventSpawnY][EventTeam[playerid] - 1], EventData[eventSpawnZ][EventTeam[playerid] - 1], 0.0, 0, 0, 0, 0, 0, 0);
                }
                EventWaitingSpawn[playerid] = 1;
            }
        }
    }
    return 1;
}

CMD:event(playerid, params[])
{
    static 
        option[10],
        extendstring[128];
    
    if(sscanf(params, "s[10]S()[128]", option, extendstring))
    {
        if(AccountData[playerid][pAdmin] > 3) 
        {
            SendClientMessageEx(playerid, -1, "/event [entinity]");
            SendClientMessageEx(playerid, -1, ""YELLOW"-> "WHITE"create/end/open/start/setup");
            return 1;
        }
        else
        {
            SendClientMessageEx(playerid, -1, "/event [join/leave]");
            return 1;
        }
    }
    if(!strcmp(option, "create"))
    {
        if(CheckAdmin(playerid, 3)) return PermissionError(playerid);
        if(EventData[eventCreated]) return ShowTDN(playerid, NOTIFICATION_ERROR, "An event has already been created!");
        if(EventData[eventStarted]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Event is currently ongoing!");
        
        EventData[eventCreated] = true;
        ShowTDN(playerid, NOTIFICATION_SUKSES, "Successfully created event");
    }
    else if(!strcmp(option, "leave"))
    {
        if(!EventData[eventCreated]) return ShowTDN(playerid, NOTIFICATION_ERROR, "There is no event running right now!");
        if(!IsPlayerInEvent(playerid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not inside the Event!");
        if(!EventData[eventStarted]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Event hasn't started yet, cannot leave the event!");

        EventLeave(playerid);
        SendClientMessageEx(playerid, -1, ""YELLOW"[Event]:"WHITE" You have left the ongoing event, you get nothing from the event.");
    }
    else if(!strcmp(option, "start"))
    {
        if(CheckAdmin(playerid, 3)) return PermissionError(playerid);
        if(!EventData[eventCreated]) return ShowTDN(playerid, NOTIFICATION_ERROR, "There is no event running right now!");
        if(!EventData[eventOpened]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Open event participation first with ~y~/event open!");
        if(EventData[eventStarted]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Event has already started!");
        if(!eventCount()) return ShowTDN(playerid, NOTIFICATION_ERROR, "There is no one participating!");

        EventData[eventStarted] = true;
        EventData[eventOpened] = false;

        foreach(new i : Player) if (IsPlayerInEvent(i)) {
            TogglePlayerControllable(i, 1);
            SetPlayerVirtualWorld(i, EventData[eventWorld]);
            GameTextForPlayer(i, "~g~Start", 2500, 6);
        }

        SendClientMessageToAllEx(-1, ""YELLOW"[Event]:"WHITE" "RED"%s"WHITE" has started the TDM event, cannot join anymore for those who haven't entered the event.", GetAdminName(playerid));
    }
    else if(!strcmp(option, "end"))
    {
        if(CheckAdmin(playerid, 3)) return PermissionError(playerid);
        
        static const empty_player[E_EVENT];
        EventData = empty_player;

        SendClientMessageToAllEx(-1, ""YELLOW"[Event]:"WHITE" %s has stopped the ongoing event", GetAdminName(playerid));
        ShowTDN(playerid, NOTIFICATION_SUKSES, "Successfully stopped the event!");

        foreach(new i : Player) {
            if(IsPlayerInEvent(i)) {
                for(new id = 0; id != 21; id ++) {
                    TextDrawHideForPlayer(i, eventTextdraws[id]);
                }
                EventLeave(i);
            }
        }
    }
    else if(!strcmp(option, "join"))
    {
        if(AccountData[playerid][ActivityTime] != 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are doing something, wait until it's finished!");
        if(AccountData[playerid][pInjured]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are injured, cannot join the event!");
        if(!EventData[eventCreated] || !EventData[eventOpened]) return ShowTDN(playerid, NOTIFICATION_ERROR, "There is no event currently running!");
        if(AccountData[playerid][pJailTime] || AccountData[playerid][pArrestTime]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You still have jail time!");
        if(IsPlayerInEvent(playerid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are already inside the event!");

        if(AccountData[playerid][pTaserGun]) AccountData[playerid][pTaserGun] = 0;
        
        // UpdatePlayerData(playerid);
        ResetPlayerWeapons(playerid);
        EventJoin[playerid] = 1;

        for(new id = 0; id != 21; id ++) {
            TextDrawShowForPlayer(playerid, eventTextdraws[id]);
            TextDrawSetString(eventTextdraws[18], sprintf("%d", EventData[eventTargetScore]));
            TextDrawSetString(eventTextdraws[19], sprintf("%d", EventData[eventScore][0]));
            TextDrawSetString(eventTextdraws[20], sprintf("%d", EventData[eventScore][1]));
            
            TextDrawShowForPlayer(playerid, eventTextdraws[18]);
            TextDrawShowForPlayer(playerid, eventTextdraws[19]);
            TextDrawShowForPlayer(playerid, eventTextdraws[20]);
        }

        GetPlayerPos(playerid, AccountData[playerid][pPosX], AccountData[playerid][pPosY], AccountData[playerid][pPosZ]);
        GetPlayerFacingAngle(playerid, AccountData[playerid][pPosA]);

        AccountData[playerid][pInt] = GetPlayerInterior(playerid);
        AccountData[playerid][pWorld] = GetPlayerVirtualWorld(playerid);

        if(EventData[eventSelectTeam]) {
            EventData[eventSelectTeam] = 0;
            EventTeam[playerid] = TEAM_A;
            SetPlayerColor(playerid, RemoveAlpha(X11_RED));
        } else {
            EventData[eventSelectTeam] = 1;
            EventTeam[playerid] = TEAM_B;
            SetPlayerColor(playerid, RemoveAlpha(COLOR_BLUE));
        }

        SetPlayerTeam(playerid, EventTeam[playerid]);

        EventSpawn(playerid);
        TogglePlayerControllable(playerid, 0);
        SetPlayerVirtualWorld(playerid, (playerid+1));

        SendClientMessageEx(playerid, -1, ""YELLOW"[Event]:"WHITE" You are joined as Team %s"WHITE", you will see other players when the event starts.", EventTeam[playerid] == TEAM_A ? ""RED"Red" : ""BLUE"Blue");
    }
    else if(!strcmp(option, "setup"))
    {
        if(CheckAdmin(playerid, 3)) return PermissionError(playerid);
        if(!EventData[eventCreated]) return ShowTDN(playerid, NOTIFICATION_ERROR, "There is no event being created!");
        if(EventData[eventStarted]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Event is currently ongoing!");

        EventDialogShow(playerid);
    }
    else if(!strcmp(option, "open"))
    {
        if(CheckAdmin(playerid, 3)) return PermissionError(playerid);
        if(!EventData[eventCreated]) return ShowTDN(playerid, NOTIFICATION_ERROR, "There is no event running right now!");
        if(!EventData[eventHealth]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Event health must be set up!");
        if(!EventData[eventPrize]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Event Prize must be set up!");
        if(!EventData[eventPrizeParticipation]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Event Participation Prize must be set up!");
        
        EventData[eventOpened] = true;
        SendClientMessageToAllEx(-1, ""YELLOW"[Event]:"WHITE" Team Deathmatch will start soon, use '"RED"/event join"WHITE"' to participate");
        SendClientMessageToAllEx(-1, "-> Participation Prize: "GREEN"%s"WHITE" // Winning Team Prize: "GREEN"%s"WHITE" // Target Score: "YELLOW"%d", FormatMoney(EventData[eventPrizeParticipation]), FormatMoney(EventData[eventPrize]), EventData[eventTargetScore]);
    }
    return 1;
}

hook OnDialogResponse(playerid, dialogid, response, listitem, inputtext[])
{
    switch(dialogid)
    {
        case DIALOG_EVENT_SETTING:
        {
            if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "You have cancelled the selection");
            if(CheckAdmin(playerid, 3)) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not authorized to set this!");
            switch(listitem)
            {
                case 0://Red Team Skin
                {
                    ShowPlayerDialog(playerid, DIALOG_EVENT_REDSKIN, DIALOG_STYLE_INPUT, "TDM Event Creator - Red Skin", "Please enter the skin ID for the red team below:", "Setup", "Cancel");
                }
                case 1:// Red Team position
                {
                    GetPlayerPos(playerid, EventData[eventSpawnX][0], EventData[eventSpawnY][0], EventData[eventSpawnZ][0]);
                    GetPlayerFacingAngle(playerid, EventData[eventSpawnA][0]);
                    SendClientMessageEx(playerid, -1, ""YELLOW"[Event]:"WHITE" You have successfully set the spawn position for the "RED"Red"WHITE" team");
                }
                case 2:// Red Team Weapon 1
                {
                    ShowPlayerDialog(playerid, DIALOG_EVENT_REDWEAP1, DIALOG_STYLE_INPUT, "TDM Event Creator - Red Weapon 1", "Please enter the weapon ID for the red team below:", "Set", "Cancel");
                }
                case 3:// Red Team Weapon 2
                {
                    ShowPlayerDialog(playerid, DIALOG_EVENT_REDWEAP2, DIALOG_STYLE_INPUT, "TDM Event Creator - Red Weapon 2", "Please enter the weapon ID for the red team below:", "Set", "Cancel");
                }
                case 4:// Red Team Weapon 3
                {
                    ShowPlayerDialog(playerid, DIALOG_EVENT_REDWEAP3, DIALOG_STYLE_INPUT, "TDM Event Creator - Red Weapon 3", "Please enter the weapon ID for the red team below:", "Set", "Cancel");
                }
                case 5:// Blue Team Skin
                {
                    ShowPlayerDialog(playerid, DIALOG_EVENT_BLUESKIN, DIALOG_STYLE_INPUT, "TDM Event Creator - Blue Skin", "Please enter the skin ID for the blue team below:", "Setup", "Cancel");  
                }
                case 6:// Blue Team position
                {
                    GetPlayerPos(playerid, EventData[eventSpawnX][1], EventData[eventSpawnY][1], EventData[eventSpawnZ][1]);
                    GetPlayerFacingAngle(playerid, EventData[eventSpawnA][1]);
                    SendClientMessageEx(playerid, -1, ""YELLOW"[Event]:"WHITE" You have successfully set the spawn position for the "BLUE"Blue"WHITE" team");
                }
                case 7:// Blue Team Weapon 1
                {
                    ShowPlayerDialog(playerid, DIALOG_EVENT_BLUEWEAP1, DIALOG_STYLE_INPUT, "TDM Event Creator - Blue Weapon 1", "Please enter the weapon ID for the blue team below:", "Set", "Cancel");
                }
                case 8:// Blue Team Weapon 2
                {
                    ShowPlayerDialog(playerid, DIALOG_EVENT_BLUEWEAP2, DIALOG_STYLE_INPUT, "TDM Event Creator - Blue Weapon 2", "Please enter the weapon ID for the blue team below:", "Set", "Cancel");
                }
                case 9:// Blue Team Weapon 3
                {
                    ShowPlayerDialog(playerid, DIALOG_EVENT_BLUEWEAP3, DIALOG_STYLE_INPUT, "TDM Event Creator - Blue Weapon 3", "Please enter the weapon ID for the blue team below:", "Set", "Cancel");
                }
                case 10:// Arena WWID
                {
                    ShowPlayerDialog(playerid, DIALOG_EVENT_WWID, DIALOG_STYLE_INPUT, "TDM Event Creator - Arena WWID", "Please enter the World ID for the area you want to set below:", "Set", "Cancel");
                }
                case 11:// Arena Interior
                {
                    ShowPlayerDialog(playerid, DIALOG_EVENT_INTID, DIALOG_STYLE_INPUT, "TDM Event Creator - Arena Interior", "Please enter the Interior ID for the area you want to set below:", "Set", "Cancel");
                }
                case 12:// Limitation Minutes
                {
                    ShowPlayerDialog(playerid, DIALOG_EVENT_TIME, DIALOG_STYLE_INPUT, "TDM Event Creator - Limit Minutes", "Please enter the Time Limit (Minutes) for the Event below:", "Set", "Cancel");
                }
                case 13:// Target Score
                {
                    ShowPlayerDialog(playerid, DIALOG_EVENT_TARGETSCORE, DIALOG_STYLE_INPUT, "TDM Event Creator - Target Score", "Please enter the target score for the event below:", "Set", "Cancel");
                }
                case 14:// Health
                {
                    ShowPlayerDialog(playerid, DIALOG_EVENT_HEALTH, DIALOG_STYLE_INPUT, "TDM Event Creator - Health Event", "Please enter the health amount for the event below:", "Set", "Cancel");
                }
                case 15:// Armour
                {
                    ShowPlayerDialog(playerid, DIALOG_EVENT_ARMOUR, DIALOG_STYLE_INPUT, "TDM Event Creator - Armour Event", "Please enter the armour amount for the event below:", "Set", "Cancel");
                }
                case 16:// Partisi Prize
                {
                    ShowPlayerDialog(playerid, DIALOG_EVENT_PARTICIPRIZE, DIALOG_STYLE_INPUT, "TDM Event Creator - Participation Prize", "Please enter the prize for people participating in the event below:", "Set", "Cancel");
                }
                case 17:// Team Prize
                {
                    ShowPlayerDialog(playerid, DIALOG_EVENT_PRIZE, DIALOG_STYLE_INPUT, "TDM Event Creator - Prize Pool", "Please enter the prize for the team that wins the event below:", "Set", "Cancel");
                }
            }
        }
        case DIALOG_EVENT_REDSKIN:
        {
            if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "You have cancelled the selection");
            if(CheckAdmin(playerid, 3)) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not authorized to set this!");
            
            if(!IsNumeric(inputtext)) return ShowPlayerDialog(playerid, DIALOG_EVENT_REDSKIN, DIALOG_STYLE_INPUT, "TDM Event Creator - Red Skin", 
            "Error: Only numbers can be entered!\nPlease enter the skin ID for the red team below:", "Setup", "Cancel");
            
            if(!IsNumeric(inputtext)) return ShowPlayerDialog(playerid, DIALOG_EVENT_REDSKIN, DIALOG_STYLE_INPUT, "TDM Event Creator - Red Skin", 
            "Error: Cannot be left empty!\nPlease enter the skin ID for the red team below:", "Setup", "Cancel");

            if(strval(inputtext) < 1 || strval(inputtext) > 299) return ShowPlayerDialog(playerid, DIALOG_EVENT_REDSKIN, DIALOG_STYLE_INPUT, "TDM Event Creator - Red Skin", 
            "Error: Skin ID ranges from 1 - 299!\nPlease enter the skin ID for the red team below:", "Setup", "Cancel");

            EventData[eventSkin][0] = strval(inputtext);
            ShowTDN(playerid, NOTIFICATION_SUKSES, "Successfully set up Red Team skin!");
        }
        case DIALOG_EVENT_REDWEAP1:
        {
            if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "You have cancelled the selection");
            if(CheckAdmin(playerid, 3)) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not authorized to set this!");

            if(!IsNumeric(inputtext)) return ShowPlayerDialog(playerid, DIALOG_EVENT_REDWEAP1, DIALOG_STYLE_INPUT, "TDM Event Creator - Red Weapon 1", 
            "Error: Only numbers can be entered!\nPlease enter the weapon ID for the red team below:", "Set", "Cancel");
            
            if(isnull(inputtext)) return ShowPlayerDialog(playerid, DIALOG_EVENT_REDWEAP1, DIALOG_STYLE_INPUT, "TDM Event Creator - Red Weapon 1", 
            "Error: Cannot be left empty!\nPlease enter the weapon ID for the red team below:", "Set", "Cancel");
        
            if(strval(inputtext) < 0 || strval(inputtext) > 37) return ShowPlayerDialog(playerid, DIALOG_EVENT_REDWEAP1, DIALOG_STYLE_INPUT, "TDM Event Creator - Red Weapon 1", 
            "Error: Weapon ID ranges from 0 - 37!\nPlease enter the weapon ID for the red team below:", "Set", "Cancel");

            EventData[eventWeapon1][0] = strval(inputtext);
            ShowTDN(playerid, NOTIFICATION_SUKSES, "Successfully set up weapon 1 for Red Team!");
        }
        case DIALOG_EVENT_REDWEAP2:
        {
            if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "You have cancelled the selection");
            if(CheckAdmin(playerid, 3)) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not authorized to set this!");

            if(!IsNumeric(inputtext)) return ShowPlayerDialog(playerid, DIALOG_EVENT_REDWEAP1, DIALOG_STYLE_INPUT, "TDM Event Creator - Red Weapon 1", 
            "Error: Only numbers can be entered!\nPlease enter the weapon ID for the red team below:", "Set", "Cancel");
            
            if(isnull(inputtext)) return ShowPlayerDialog(playerid, DIALOG_EVENT_REDWEAP1, DIALOG_STYLE_INPUT, "TDM Event Creator - Red Weapon 1", 
            "Error: Cannot be left empty!\nPlease enter the weapon ID for the red team below:", "Set", "Cancel");
        
            if(strval(inputtext) < 0 || strval(inputtext) > 37) return ShowPlayerDialog(playerid, DIALOG_EVENT_REDWEAP1, DIALOG_STYLE_INPUT, "TDM Event Creator - Red Weapon 1", 
            "Error: Weapon ID ranges from 0 - 37!\nPlease enter the weapon ID for the red team below:", "Set", "Cancel");

            EventData[eventWeapon2][0] = strval(inputtext);
            ShowTDN(playerid, NOTIFICATION_SUKSES, "Successfully set up weapon 2 for Red Team!");
        }
        case DIALOG_EVENT_REDWEAP3:
        {
            if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "You have cancelled the selection");
            if(CheckAdmin(playerid, 3)) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not authorized to set this!");

            if(!IsNumeric(inputtext)) return ShowPlayerDialog(playerid, DIALOG_EVENT_REDWEAP1, DIALOG_STYLE_INPUT, "TDM Event Creator - Red Weapon 1", 
            "Error: Only numbers can be entered!\nPlease enter the weapon ID for the red team below:", "Set", "Cancel");
            
            if(isnull(inputtext)) return ShowPlayerDialog(playerid, DIALOG_EVENT_REDWEAP1, DIALOG_STYLE_INPUT, "TDM Event Creator - Red Weapon 1", 
            "Error: Cannot be left empty!\nPlease enter the weapon ID for the red team below:", "Set", "Cancel");
        
            if(strval(inputtext) < 0 || strval(inputtext) > 37) return ShowPlayerDialog(playerid, DIALOG_EVENT_REDWEAP1, DIALOG_STYLE_INPUT, "TDM Event Creator - Red Weapon 1", 
            "Error: Weapon ID ranges from 0 - 37!\nPlease enter the weapon ID for the red team below:", "Set", "Cancel");

            EventData[eventWeapon3][0] = strval(inputtext);
            ShowTDN(playerid, NOTIFICATION_SUKSES, "Successfully set up weapon 3 for Red Team!");
        }
        case DIALOG_EVENT_BLUESKIN:
        {
            if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "You have cancelled the selection");
            if(CheckAdmin(playerid, 3)) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not authorized to set this!");
            
            if(!IsNumeric(inputtext)) return ShowPlayerDialog(playerid, DIALOG_EVENT_BLUESKIN, DIALOG_STYLE_INPUT, "TDM Event Creator - Blue Skin", 
            "Error: Only numbers can be entered!\nPlease enter the skin ID for the blue team below:", "Setup", "Cancel");
            
            if(!IsNumeric(inputtext)) return ShowPlayerDialog(playerid, DIALOG_EVENT_BLUESKIN, DIALOG_STYLE_INPUT, "TDM Event Creator - Blue Skin", 
            "Error: Cannot be left empty!\nPlease enter the skin ID for the blue team below:", "Setup", "Cancel");

            if(strval(inputtext) < 1 || strval(inputtext) > 299) return ShowPlayerDialog(playerid, DIALOG_EVENT_BLUESKIN, DIALOG_STYLE_INPUT, "TDM Event Creator - Blue Skin", 
            "Error: Skin ID ranges from 1 - 299!\nPlease enter the skin ID for the blue team below:", "Setup", "Cancel");

            EventData[eventSkin][1] = strval(inputtext);
            ShowTDN(playerid, NOTIFICATION_SUKSES, "Successfully set up Blue Team skin!");
        }
        case DIALOG_EVENT_BLUEWEAP1:
        {
            if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "You have cancelled the selection");
            if(CheckAdmin(playerid, 3)) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not authorized to set this!");

            if(!IsNumeric(inputtext)) return ShowPlayerDialog(playerid, DIALOG_EVENT_BLUEWEAP1, DIALOG_STYLE_INPUT, "TDM Event Creator - Blue Weapon 1", 
            "Error: Only numbers can be entered!\nPlease enter the weapon ID for the blue team below:", "Set", "Cancel");
            
            if(isnull(inputtext)) return ShowPlayerDialog(playerid, DIALOG_EVENT_BLUEWEAP1, DIALOG_STYLE_INPUT, "TDM Event Creator - Blue Weapon 1", 
            "Error: Cannot be left empty!\nPlease enter the weapon ID for the blue team below:", "Set", "Cancel");
        
            if(strval(inputtext) < 0 || strval(inputtext) > 37) return ShowPlayerDialog(playerid, DIALOG_EVENT_BLUEWEAP1, DIALOG_STYLE_INPUT, "TDM Event Creator - Blue Weapon 1", 
            "Error: Weapon ID ranges from 0 - 37!\nPlease enter the weapon ID for the blue team below:", "Set", "Cancel");

            EventData[eventWeapon1][1] = strval(inputtext);
            ShowTDN(playerid, NOTIFICATION_SUKSES, "Successfully set up weapon 1 for Blue Team!");
        }
        case DIALOG_EVENT_BLUEWEAP2:
        {
            if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "You have cancelled the selection");
            if(CheckAdmin(playerid, 3)) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not authorized to set this!");

            if(!IsNumeric(inputtext)) return ShowPlayerDialog(playerid, DIALOG_EVENT_BLUEWEAP1, DIALOG_STYLE_INPUT, "TDM Event Creator - Blue Weapon 1", 
            "Error: Only numbers can be entered!\nPlease enter the weapon ID for the blue team below:", "Set", "Cancel");
            
            if(isnull(inputtext)) return ShowPlayerDialog(playerid, DIALOG_EVENT_BLUEWEAP1, DIALOG_STYLE_INPUT, "TDM Event Creator - Blue Weapon 1", 
            "Error: Cannot be left empty!\nPlease enter the weapon ID for the blue team below:", "Set", "Cancel");
        
            if(strval(inputtext) < 0 || strval(inputtext) > 37) return ShowPlayerDialog(playerid, DIALOG_EVENT_BLUEWEAP1, DIALOG_STYLE_INPUT, "TDM Event Creator - Blue Weapon 1", 
            "Error: Weapon ID ranges from 0 - 37!\nPlease enter the weapon ID for the blue team below:", "Set", "Cancel");

            EventData[eventWeapon2][1] = strval(inputtext);
            ShowTDN(playerid, NOTIFICATION_SUKSES, "Successfully set up weapon 2 for Blue Team!");
        }
        case DIALOG_EVENT_BLUEWEAP3:
        {
            if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "You have cancelled the selection");
            if(CheckAdmin(playerid, 3)) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not authorized to set this!");

            if(!IsNumeric(inputtext)) return ShowPlayerDialog(playerid, DIALOG_EVENT_BLUEWEAP1, DIALOG_STYLE_INPUT, "TDM Event Creator - Blue Weapon 1", 
            "Error: Only numbers can be entered!\nPlease enter the weapon ID for the blue team below:", "Set", "Cancel");
            
            if(isnull(inputtext)) return ShowPlayerDialog(playerid, DIALOG_EVENT_BLUEWEAP1, DIALOG_STYLE_INPUT, "TDM Event Creator - Blue Weapon 1", 
            "Error: Cannot be left empty!\nPlease enter the weapon ID for the blue team below:", "Set", "Cancel");
        
            if(strval(inputtext) < 0 || strval(inputtext) > 37) return ShowPlayerDialog(playerid, DIALOG_EVENT_BLUEWEAP1, DIALOG_STYLE_INPUT, "TDM Event Creator - Blue Weapon 1", 
            "Error: Weapon ID ranges from 0 - 37!\nPlease enter the weapon ID for the blue team below:", "Set", "Cancel");

            EventData[eventWeapon3][1] = strval(inputtext);
            ShowTDN(playerid, NOTIFICATION_SUKSES, "Successfully set up weapon 3 for Blue Team!");
        }
        case DIALOG_EVENT_WWID:
        {
            if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "You have cancelled the selection");
            if(CheckAdmin(playerid, 3)) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not authorized to set this!");

            if(isnull(inputtext)) return ShowPlayerDialog(playerid, DIALOG_EVENT_WWID, DIALOG_STYLE_INPUT, "TDM Event Creator - Arena WWID", 
            "Error: Cannot be left empty!\nPlease enter the World ID for the area you want to set below:", "Set", "Cancel");

            if(!IsNumeric(inputtext)) return ShowPlayerDialog(playerid, DIALOG_EVENT_WWID, DIALOG_STYLE_INPUT, "TDM Event Creator - Arena WWID", 
            "Error: Only numbers can be entered!\nPlease enter the World ID for the area you want to set below:", "Set", "Cancel");

            if(strval(inputtext) < 0) return ShowPlayerDialog(playerid, DIALOG_EVENT_WWID, DIALOG_STYLE_INPUT, "TDM Event Creator - Arena WWID", 
            "Error: WWID cannot be less than 0!\nPlease enter the World ID for the area you want to set below:", "Set", "Cancel");

            EventData[eventWorld] = strval(inputtext);
            ShowTDN(playerid, NOTIFICATION_SUKSES, "Successfully set up Arena WWID!");
        }
        case DIALOG_EVENT_INTID:
        {
            if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "You have cancelled the selection");
            if(CheckAdmin(playerid, 3)) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not authorized to set this!");

            if(isnull(inputtext)) return ShowPlayerDialog(playerid, DIALOG_EVENT_INTID, DIALOG_STYLE_INPUT, "TDM Event Creator - Arena Interior", 
            "Error: Cannot be left empty!\nPlease enter the World ID for the area you want to set below:", "Set", "Cancel");

            if(!IsNumeric(inputtext)) return ShowPlayerDialog(playerid, DIALOG_EVENT_INTID, DIALOG_STYLE_INPUT, "TDM Event Creator - Arena Interior", 
            "Error: Only numbers can be entered!\nPlease enter the World ID for the area you want to set below:", "Set", "Cancel");

            if(strval(inputtext) < 0) return ShowPlayerDialog(playerid, DIALOG_EVENT_INTID, DIALOG_STYLE_INPUT, "TDM Event Creator - Arena Interior", 
            "Error: Interior cannot be less than 0!\nPlease enter the World ID for the area you want to set below:", "Set", "Cancel");

            EventData[eventInterior] = strval(inputtext);
            ShowTDN(playerid, NOTIFICATION_SUKSES, "Successfully set up Arena Interior!");
        }
        case DIALOG_EVENT_TIME:
        {
            if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "You have cancelled the selection");
            if(CheckAdmin(playerid, 3)) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not authorized to set this!");

            if(isnull(inputtext)) return ShowPlayerDialog(playerid, DIALOG_EVENT_TIME, DIALOG_STYLE_INPUT, "TDM Event Creator - Limit Minutes", 
            "Error: Cannot be left empty!\nPlease enter the Time Limit (Minutes) for the Event below:", "Set", "Cancel");
            
            if(!IsNumeric(inputtext)) return ShowPlayerDialog(playerid, DIALOG_EVENT_TIME, DIALOG_STYLE_INPUT, "TDM Event Creator - Limit Minutes", 
            "Error: Only numbers can be entered!\nPlease enter the Time Limit (Minutes) for the Event below:", "Set", "Cancel");
        
            if(strval(inputtext) < 1 || strval(inputtext) >= 60) return ShowPlayerDialog(playerid, DIALOG_EVENT_TIME, DIALOG_STYLE_INPUT, "TDM Event Creator - Limit Minutes", 
            "Error: Time cannot be less than 1 or more than 60 minutes!\nPlease enter the Time Limit (Minutes) for the Event below:", "Set", "Cancel");
        
            EventData[eventTime] = strval(inputtext) * 60;
            ShowTDN(playerid, NOTIFICATION_SUKSES, "Successfully set up Event Time Limit!");
        }
        case DIALOG_EVENT_TARGETSCORE:
        {
            if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "You have cancelled the selection");
            if(CheckAdmin(playerid, 3)) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not authorized to set this!");

            if(isnull(inputtext)) return ShowPlayerDialog(playerid, DIALOG_EVENT_TARGETSCORE, DIALOG_STYLE_INPUT, "TDM Event Creator - Target Score", 
            "Error: Cannot be left empty!\nPlease enter the target score for the event below:", "Set", "Cancel");

            if(!IsNumeric(inputtext)) return ShowPlayerDialog(playerid, DIALOG_EVENT_TARGETSCORE, DIALOG_STYLE_INPUT, "TDM Event Creator - Target Score", 
            "Error: Only numbers can be entered!\nPlease enter the target score for the event below:", "Set", "Cancel");

            if(strval(inputtext) < 10) return ShowPlayerDialog(playerid, DIALOG_EVENT_TARGETSCORE, DIALOG_STYLE_INPUT, "TDM Event Creator - Target Score", 
            "Error: Score cannot be less than 10!\nPlease enter the target score for the event below:", "Set", "Cancel");

            EventData[eventTargetScore] = strval(inputtext);
            ShowTDN(playerid, NOTIFICATION_SUKSES, "Successfully set up Target Score!");
        }
        case DIALOG_EVENT_HEALTH:
        {
            if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "You have cancelled the selection");
            if(CheckAdmin(playerid, 3)) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not authorized to set this!");

            if(isnull(inputtext)) return ShowPlayerDialog(playerid, DIALOG_EVENT_HEALTH, DIALOG_STYLE_INPUT, "TDM Event Creator - Health Event", 
            "Error: Cannot be left empty!\nPlease enter the health amount for the event below:", "Set", "Cancel");

            if(!IsNumeric(inputtext)) return ShowPlayerDialog(playerid, DIALOG_EVENT_HEALTH, DIALOG_STYLE_INPUT, "TDM Event Creator - Health Event", 
            "Error: Only numbers can be entered!\nPlease enter the health amount for the event below:", "Set", "Cancel");

            if(strval(inputtext) < 1 || strval(inputtext) > 150) return ShowPlayerDialog(playerid, DIALOG_EVENT_HEALTH, DIALOG_STYLE_INPUT, "TDM Event Creator - Health Event", 
            "Error: Health cannot be below 1 or more than 150!\nPlease enter the health amount for the event below:", "Set", "Cancel");

            EventData[eventHealth] = strval(inputtext);
            SendClientMessageEx(playerid, -1, ""YELLOW"[Event]:"WHITE" Successfully set health for this event to "GREEN"%d.00", strval(inputtext));
        }
        case DIALOG_EVENT_ARMOUR:
        {
            if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "You have cancelled the selection");
            if(CheckAdmin(playerid, 3)) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not authorized to set this!");

            if(isnull(inputtext)) return ShowPlayerDialog(playerid, DIALOG_EVENT_ARMOUR, DIALOG_STYLE_INPUT, "TDM Event Creator - Armour Event", 
            "Error: Cannot be left empty!\nPlease enter the armour amount for the event below:", "Set", "Cancel");

            if(!IsNumeric(inputtext)) return ShowPlayerDialog(playerid, DIALOG_EVENT_ARMOUR, DIALOG_STYLE_INPUT, "TDM Event Creator - Armour Event", 
            "Error: Only numbers can be entered!\nPlease enter the armour amount for the event below:", "Set", "Cancel");

            if(strval(inputtext) < 1 || strval(inputtext) > 99) return ShowPlayerDialog(playerid, DIALOG_EVENT_ARMOUR, DIALOG_STYLE_INPUT, "TDM Event Creator - Armour Event", 
            "Error: Armour cannot be below 1 or more than 99!\nPlease enter the armour amount for the event below:", "Set", "Cancel");

            EventData[eventArmour] = strval(inputtext);
            SendClientMessageEx(playerid, -1, ""YELLOW"[Event]:"WHITE" Successfully set Armour for this event to "GREEN"%d.00", strval(inputtext));
        }
        case DIALOG_EVENT_PARTICIPRIZE:
        {
            if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "You have cancelled the selection");
            if(CheckAdmin(playerid, 3)) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not authorized to set this!");

            if(isnull(inputtext)) return ShowPlayerDialog(playerid, DIALOG_EVENT_PARTICIPRIZE, DIALOG_STYLE_INPUT, "TDM Event Creator - Participation Prize", 
            "Error: Cannot be left empty!\nPlease enter the prize for people participating in the event below:", "Set", "Cancel");

            if(!IsNumeric(inputtext)) return ShowPlayerDialog(playerid, DIALOG_EVENT_PARTICIPRIZE, DIALOG_STYLE_INPUT, "TDM Event Creator - Participation Prize", 
            "Error: Only numbers can be entered!\nPlease enter the prize for people participating in the event below:", "Set", "Cancel");

            if(strval(inputtext) < 1) return ShowPlayerDialog(playerid, DIALOG_EVENT_PARTICIPRIZE, DIALOG_STYLE_INPUT, "TDM Event Creator - Participation Prize", 
            "Error: Prize cannot be less than $1!\nPlease enter the prize for people participating in the event below:", "Set", "Cancel");

            EventData[eventPrizeParticipation] = strval(inputtext);
            ShowTDN(playerid, NOTIFICATION_SUKSES, "Successfully set up Participation Prize!");
        }
        case DIALOG_EVENT_PRIZE:
        {
            if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "You have cancelled the selection");
            if(CheckAdmin(playerid, 3)) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not authorized to set this!");

            if(isnull(inputtext)) return ShowPlayerDialog(playerid, DIALOG_EVENT_PRIZE, DIALOG_STYLE_INPUT, "TDM Event Creator - Prize Pool", 
            "Error: Cannot be left empty!\nPlease enter the prize for the team that wins the event below:", "Set", "Cancel");

            if(!IsNumeric(inputtext)) return ShowPlayerDialog(playerid, DIALOG_EVENT_PRIZE, DIALOG_STYLE_INPUT, "TDM Event Creator - Prize Pool", 
            "Error: Only numbers can be entered!\nPlease enter the prize for the team that wins the event below:", "Set", "Cancel");
        
            if(strval(inputtext) < 1) return ShowPlayerDialog(playerid, DIALOG_EVENT_PRIZE, DIALOG_STYLE_INPUT, "TDM Event Creator - Prize Pool", 
            "Error: Prize cannot be less than $1!\nPlease enter the prize for the team that wins the event below:", "Set", "Cancel");

            EventData[eventPrize] = strval(inputtext);
            ShowTDN(playerid, NOTIFICATION_SUKSES, "Successfully set up Event Prize!");
        }
    }
    return 1;
}

task EventTimeLimit[1000]()
{
    if(EventData[eventStarted])
    {
        if(EventData[eventTime] > 0)
        {
            EventData[eventTime] --;
            if(!EventData[eventTime])
            {
                foreach(new i : Player) 
                {
                    if(IsPlayerInEvent(i)) 
                    {
                        EventLeave(i);
                        EventJoin[i] = 0;
                        for(new id = 0; id != 21; id ++) {
                            TextDrawHideForPlayer(i, eventTextdraws[id]);
                        }
                        SendClientMessageEx(i, -1, ""YELLOW"[Event]:"WHITE" The event time limit has expired. The event is disbanded!");
                    }
                    static const empty_player[E_EVENT];
                    EventData = empty_player;
                }
            }
        }
    }
    return 1;
}