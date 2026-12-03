DisplayFactionMenu(playerid)
{
    if (!AccountData[playerid][IsLoggedIn]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You must be logged in!");

    ShowFactionMenu(playerid);
    return 1;
}

ShowFactionMenu(playerid)
{
    if (AccountData[playerid][pFaction] == FACTION_POLISI)
    {
        new sha[600];
        strcat(sha, ""WHITE"Check License\n");
        strcat(sha, ""GRAY"Unpaid Invoice\n");
        strcat(sha, ""WHITE"Identity Card\n");
        strcat(sha, ""GRAY"Search\n");
        strcat(sha, ""WHITE"Handcuff\n");
        strcat(sha, ""GRAY"Remove Handcuff\n");
        strcat(sha, ""WHITE"Drag\n");
        strcat(sha, ""GRAY"Release Drag\n");
        strcat(sha, ""WHITE"Put in Vehicle\n");
        strcat(sha, ""GRAY"Force Remove\n");
        strcat(sha, ""WHITE"Manual Invoice\n");
        strcat(sha, ""GRAY"Jail\n");
        strcat(sha, ""WHITE"Release from Jail\n");
        strcat(sha, ""GRAY"Take Dirty Money\n");
        strcat(sha, ""WHITE"Remove Bag\n");
        strcat(sha, ""GRAY"Check Blacklist\n");
        strcat(sha, ""WHITE"Check Weapons\n");
        strcat(sha, ""WHITE"Forcibly Take Weapons\n");
        strcat(sha, ""GRAY"Criminal Record\n");
        strcat(sha, ""WHITE"Create Criminal Record\n");
        strcat(sha, ""GRAY"Delete Criminal Record\n");
        ShowPlayerDialog(playerid, DIALOG_POLICE_PANEL, DIALOG_STYLE_LIST, ""TCRP"Nexus City "WHITE"- Faction Panel (Police)", sha, "Select", "Cancel");
    }
    
    if (AccountData[playerid][pFaction] == FACTION_PEMERINTAH)
    {
        new sha[300];
        strcat(sha, ""WHITE"Identity Card\n");
        strcat(sha, ""GRAY"Unpaid Invoice\n");
        strcat(sha, ""WHITE"Manual Invoice\n");
        strcat(sha, ""GRAY"Drag\n");
        strcat(sha, ""WHITE"Release Drag\n");
        strcat(sha, ""GRAY"Handcuff\n");
        strcat(sha, ""WHITE"Remove Handcuff\n");
        strcat(sha, ""GRAY"Check Blacklist\n");
        ShowPlayerDialog(playerid, DIALOG_PEMERINTAH_PANEL, DIALOG_STYLE_LIST, ""TCRP"Nexus City "WHITE"- Faction Panel (GOV)", sha, "Select", "Cancel");
    }

    if (AccountData[playerid][pFaction] == FACTION_EMS)
    {
        new str[300];
        strcat(str, ""WHITE"Revive\n");
        strcat(str, ""GRAY"Treatment\n");
        strcat(str, ""WHITE"Drag\n");
        strcat(str, ""GRAY"Release Drag\n");
        strcat(str, ""WHITE"Handcuff\n");
        strcat(str, ""GRAY"Remove Handcuff\n");
        strcat(str, ""WHITE"Unpaid Invoice\n");
        strcat(str, ""GRAY"Manual Invoice\n");
        strcat(str, ""WHITE"Check Health\n");
        strcat(str, ""GRAY"Put Victim in Vehicle\n");
        strcat(str, ""WHITE"Drop Victim\n");
        strcat(str, ""GRAY"Check Blacklist\n");
        ShowPlayerDialog(playerid, DIALOG_EMS_PANEL, DIALOG_STYLE_LIST, ""TCRP"Nexus City "WHITE"- Faction Panel (EMS)", str, "Select", "Cancel");
    }

    if (AccountData[playerid][pFaction] == FACTION_BENGKEL)
    {
        new str[300];
        strcat(str, ""WHITE"Identity Card\n");
        strcat(str, ""GRAY"Unpaid Invoice\n");
        strcat(str, ""WHITE"Manual Invoice\n");
        strcat(str, ""GRAY"Check Blacklist\n");
        strcat(str, ""WHITE"Tie\n");
        strcat(str, ""GRAY"Untie\n");
        ShowPlayerDialog(playerid, DIALOG_BENGKEL_PANEL, DIALOG_STYLE_LIST, ""TCRP"Nexus City "WHITE"- Faction Panel (Workshop)", str, "Select", "Cancel");
    }

    if (AccountData[playerid][pFaction] == FACTION_PEDAGANG)
    {
        new str[300];
        strcat(str, ""WHITE"Unpaid Invoice\n");
        strcat(str, ""GRAY"Identity Card\n");
        strcat(str, ""WHITE"Manual Invoice\n");
        strcat(str, ""GRAY"Check Blacklist\n");
        Dialog_Show(playerid, DIALOG_PEDAGANG_PANEL, DIALOG_STYLE_LIST, ""TCRP"Nexus City "WHITE"- Faction Panel (Trader)", str, "Select", "Cancel");
    }

    if (AccountData[playerid][pFaction] == FACTION_GOJEK)
    {
        new str[400];
        strcat(str, ""WHITE"Revive\n");
        strcat(str, ""GRAY"Treatment\n");
        strcat(str, ""WHITE"Drag\n");
        strcat(str, ""GRAY"Release Drag\n");
        strcat(str, ""WHITE"Handcuff\n");
        strcat(str, ""GRAY"Remove Handcuff\n");
        strcat(str, ""WHITE"Unpaid Invoice\n");
        strcat(str, ""GRAY"Check Health\n");
        strcat(str, ""WHITE"Check Blacklist\n");
        Dialog_Show(playerid, DIALOG_TENTARA_PANEL, DIALOG_STYLE_LIST, ""TCRP"Nexus City "WHITE"- Faction Panel (Soldier)", str, "Select", "Cancel");
    }

    if (AccountData[playerid][pFamily] != -1)
    {
        new str[400];
        strcat(str, ""WHITE"Search\n");
        strcat(str, ""GRAY"Tie\n");
        strcat(str, ""WHITE"Untie\n");
        strcat(str, ""GRAY"Drag\n");
        strcat(str, ""WHITE"Release Drag\n");
        strcat(str, ""GRAY"Put in Vehicle\n");
        strcat(str, ""WHITE"Force Remove\n");
        strcat(str, ""GRAY"Bag\n");
        strcat(str, ""WHITE"Remove Bag\n");
        strcat(str, ""GRAY"Take Dirty Money\n");
        strcat(str, ""WHITE"Forcibly Take Money\n");
        strcat(str, ""GRAY"Check Weapons\n");

        ShowPlayerDialog(playerid, DIALOG_FAMILY_PANEL, DIALOG_STYLE_LIST, ""TCRP"Nexus City "WHITE" - Faction Menu (Gang)", str, "Select", "Cancel");
    }
    return 1;
}

Dialog:DialogKantongPanel(playerid, response, listitem, inputtext[])
{
    if (!response || listitem == -1) 
    {
        for (new i = 0; i < MAX_PLAYERS; i ++)
            NearestPlayer[playerid][i] = INVALID_PLAYER_ID;
        return 1;
    }
    
    new targetid = NearestPlayer[playerid][listitem];
    if (!IsPlayerConnected(targetid)) 
    {
        for (new i = 0; i < MAX_PLAYERS; i ++)
            NearestPlayer[playerid][i] = INVALID_PLAYER_ID;
        
        return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is not connected to the server!");
    }

    if (targetid != INVALID_PLAYER_ID)
    {
        AccountData[playerid][pTarget] = targetid;
        DisplayFactionMenu(playerid);
    }
    return 1;
}

Dialog:PANEL_NONE(playerid, response, listitem, inputtext[])
{
    if (!response)
    {
        ShowTDN(playerid, NOTIFICATION_INFO, "You have cancelled the selection");
        return 1;
    }

    new frmtx[255], count = 0;
    foreach(new i : Player) if (i != playerid) if (IsPlayerNearPlayer(playerid, i, 2.5))
    {
        format(frmtx, sizeof(frmtx), "%sPlayer ID: %d\n", frmtx, i);
        NearestPlayer[playerid][count ++] = i;
    }

    if (count != 0) {
        if (GetPVarInt(playerid, "OnCarry") && IsDragging[playerid] != INVALID_PLAYER_ID)
        {
            new CarryID = IsDragging[playerid];
            TogglePlayerControllable(CarryID, true);
            AccountData[CarryID][pDraggedBy] = INVALID_PLAYER_ID;
            
            IsDragging[playerid] = INVALID_PLAYER_ID;
            DeletePVar(playerid, "OnCarry");
            SendRPMeAboveHead(playerid, "Releasing the carry", X11_LIGHTGREEN);
        }
        else
            Dialog_Show(playerid, PANEL_DRAG, DIALOG_STYLE_LIST, ""TCRP"Nexus City "WHITE"- Drag/Undrag Person", frmtx, "Select", "Cancel");
    } else {
        ShowTDN(playerid, NOTIFICATION_WARNING, "There is no one around you!");
        for (new i = 0; i < MAX_PLAYERS; i ++) NearestPlayer[playerid][i] = INVALID_PLAYER_ID;
    } 
    return 1;
}

Dialog:PANEL_DRAG(playerid, response, listitem, inputtext[])
{
    if (!response)
    {
        return ShowTDN(playerid, NOTIFICATION_INFO, "You have cancelled the selection");
    }

    if (AccountData[playerid][pInjured])
    {
        return ShowTDN(playerid, NOTIFICATION_ERROR, "You cannot do this while unconscious!");
    }

    new targetid = NearestPlayer[playerid][listitem];
    if (!IsPlayerConnected(targetid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is not connected to the server!");
    if (!IsPlayerNearPlayer(playerid, targetid, 3.0)) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is not near you!");
    if (AccountData[playerid][pDraggedBy] != INVALID_PLAYER_ID) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are being carried by someone!");
    
    if (!GetPVarInt(playerid, "OnCarry") && IsDragging[playerid] == INVALID_PLAYER_ID)
    {
        Dialog_Show(targetid, PANEL_DRAGCONF, DIALOG_STYLE_MSGBOX, ""TCRP"Nexus City "WHITE"- Drag/Undrag Person",
        "Someone wants to carry you, do you agree?\nYou can release the carry with '/uncarry'", "Agree", "No");
        AccountData[targetid][pDragOffer] = playerid;
        // foreach(new i : Player) if (IsPlayerConnected(i))
        // {
        //     if (IsDragging[i] == targetid) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is being carried by someone!");
        // }

        // IsDragging[playerid] = targetid;
        // AccountData[targetid][pDraggedBy] = playerid;
        // ShowTDN(targetid, NOTIFICATION_WARNING, "Someone has carried you");
        
        // SetPVarInt(playerid, "OnCarry", 1);
    }
    return 1;
}

Dialog:PANEL_DRAGCONF(playerid, response, listitem, inputtext[])
{
    if (!response)
    {
        ShowTDN(AccountData[playerid][pDragOffer], NOTIFICATION_WARNING, "That player refused to be carried!");
        AccountData[playerid][pDragOffer] = INVALID_PLAYER_ID;
        return 1;
    }

    new CarryID = AccountData[playerid][pDragOffer];
    if (!IsPlayerConnected(CarryID) || CarryID == INVALID_PLAYER_ID) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is not connected to the server!");
    if (!IsPlayerNearPlayer(playerid, CarryID, 3.0)) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is not near you!");
    if (IsDragging[CarryID] != INVALID_PLAYER_ID) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is already carrying someone!"); 

    IsDragging[CarryID] = playerid;
    SetPVarInt(CarryID, "OnCarry", 1);

    AccountData[playerid][pDraggedBy] = CarryID;
    AccountData[playerid][pDragOffer] = INVALID_PLAYER_ID;
    ShowTDN(CarryID, NOTIFICATION_INFO, "You are carrying someone");
    ShowTDN(playerid, NOTIFICATION_SUKSES, "You have accepted the dragging request");
    return 1;
}