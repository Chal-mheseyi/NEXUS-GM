#include <YSI\y_hooks>

new pTimerDuringBobol[MAX_PLAYERS] = {-1, ...},
    pTimerAsuransikan[MAX_PLAYERS] = {-1, ...},
    pTimerImpound[MAX_PLAYERS] = {-1, ...},
    pTimerMakePlate[MAX_PLAYERS] = {-1, ...},
    pTimerPeleburan[MAX_PLAYERS] = {-1, ...};

new ListedSapdItem[MAX_PLAYERS][100];
new STREAMER_TAG_OBJECT:FirePeleburan[4];

enum e_policevars
{
    STREAMER_TAG_OBJECT: PoliceConeObjid,
    STREAMER_TAG_OBJECT: PoliceRoadBlockObjid,
    STREAMER_TAG_OBJECT: PoliceRanjauObjid,
    Float:PoliceRanjauPos[3]
};
new PlayerFactionPoliceVars[MAX_PLAYERS][e_policevars];

enum e_policestuff
{
    Float:PoldaGaragePOS[3],
    Float:FederalGaragePOS[3],
    Float:PoldaSpawnPOS[4],
    Float:FederalSpawnPOS[4],

    STREAMER_TAG_AREA:PoldaDuty,
    STREAMER_TAG_AREA:PoldaDesk,
    STREAMER_TAG_AREA:PoldaGun,
    STREAMER_TAG_AREA:PoldaBrankas,
    STREAMER_TAG_AREA:PoldaLocker,
    STREAMER_TAG_AREA:PoldaLockerPD,
    STREAMER_TAG_AREA:PoldaGarage,
    STREAMER_TAG_AREA:PoldaImpound,
    STREAMER_TAG_AREA:PoldaHelipad,
    
    STREAMER_TAG_AREA:FederalGarage,
    STREAMER_TAG_AREA:FederalDuty,
    STREAMER_TAG_AREA:FederalLocker,

    STREAMER_TAG_OBJECT:PoldaObject[11],
}
new PoliceStuff[e_policestuff];
new STREAMER_TAG_OBJECT: PoliceObject[MAX_PLAYERS][12];

new const PolisiRank[16][] = {
    "N/A",
    "Police Cadet",
    "Junior Constable",
    "Senior Constable",
    "Corporal",
    "Senior Corporal",
    "Police Sergeant",
    "Sergeant Major",
    "Assistant Inspector",
    "Police Inspector",
    "Assistant Superintendent",
    "Deputy Superintendent",
    "Police Superintendent",
    "Chief Superintendent",
    "Deputy Commissioner",
    "Inspector General"
};

VarsDoorPolice()
{
    PoliceStuff[PoldaDuty] = CreateDynamicSphere(659.6660,-1503.6816,20.9643, 2.0, 0, 0, -1);
    PoliceStuff[PoldaDesk] = CreateDynamicSphere(659.1224,-1519.9105,17.4683, 2.0, 0, 0, -1);
    PoliceStuff[PoldaGun] = CreateDynamicSphere(659.5682,-1493.7123,20.9623, 2.0, 0, 0, -1);
    PoliceStuff[PoldaBrankas] = CreateDynamicSphere(660.0930,-1516.5671,20.9643, 2.0, 0, 0, -1);
    PoliceStuff[PoldaLocker] = CreateDynamicSphere(662.8520,-1498.8215,20.9643, 2.0, 0, 0, -1);
    PoliceStuff[PoldaLockerPD] = CreateDynamicSphere(662.5468,-1493.5961,20.9623, 2.0, 0, 0, -1);
    PoliceStuff[PoldaGarage] = CreateDynamicSphere(1490.709350,-1801.254638,13.546895, 2.0, 0, 0, -1);
    PoliceStuff[PoldaImpound] = CreateDynamicSphere(983.5379,2474.1208,10.8549, 2.0, 0, 0, -1);
    PoliceStuff[PoldaHelipad] = CreateDynamicSphere(675.5129,-1509.8757,30.5265, 2.0, 0, 0, -1);
    PoliceStuff[FederalDuty] = CreateDynamicSphere(967.5986,2469.6765,10.9001, 2.0, 0, 0, -1);
    PoliceStuff[FederalLocker] = CreateDynamicSphere(248.4755, 1859.1525, 14.0840, 2.0, 0, 0, -1);
    PoliceStuff[FederalGarage] = CreateDynamicSphere(249.8746, 1828.6891, 17.6406, 2.0, 0, 0, -1);
}

AddedKriminal_History(playerid, otherid, string[])
{
    new query[255];
    mysql_format(g_SQL, query, sizeof(query), "INSERT INTO `criminallogs` (`OwnerID`, `Sender`, `History`, `Time`) VALUES ('%d', '%s', '%s', CURRENT_TIMESTAMP())", AccountData[otherid][pID], AccountData[playerid][pName], string);
    mysql_tquery(g_SQL, query);
    return 1;
}

stock Sapd_GedelahFiture(playerid, targetid)
{
    new 
        amount[MAX_INVENTORY],
        str[512],
        string[256],
        count2 = 0;
    
    format(str, sizeof(str), "Item Name\tQuantity\n");
    forex(i, MAX_INVENTORY)
    {
        if(InventoryData[targetid][i][invExists])
        {
            strunpack(string, InventoryData[targetid][i][invItem]);
            amount[i] = InventoryData[targetid][i][invQuantity];

            if(InventoryData[targetid][i][invQuantity] > 0)
            {
                format(str, sizeof(str), "%s %s\t%d\n", str, string, amount[i]);
                ListedSapdItem[playerid][count2 ++] = i;
            }
        }
    }
    if(!count2) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player doesn't have any items!");
    Dialog_Show(playerid, SapdGeledah, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Search", str, "Select", "Cancel");
    return 1;
}

Dialog:SapdGeledah(playerid, response, listitem, inputtext[])
{
    if(AccountData[playerid][pFaction] != FACTION_POLISI) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not part of Nexus City Police!");
    if(response)
    {
        new targetid = AccountData[playerid][pTarget];
        AccountData[playerid][pListItemGudang] = ListedSapdItem[playerid][listitem];

        new 
            name[48],
            str[128];
        
        strunpack(name, InventoryData[targetid][listitem][invItem]);
        if(InventoryData[targetid][listitem][invExists])
        {
            format(str, sizeof(str), "You are about to take item:\nName: %s\nQuantity: %d\nPlease enter the amount you want to take:", name, InventoryData[targetid][listitem][invQuantity]);
            Dialog_Show(playerid, SapdTakeBarang, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Search", str, "Input", "Cancel");
        }
    }
    return 1;
}

Dialog:SapdTakeBarang(playerid, response, listitem, inputtext[])
{
    if(response)
    {
        new targetid = AccountData[playerid][pTarget];
        if(AccountData[targetid][ActivityTime] != 0) return ShowTDN(playerid, NOTIFICATION_WARNING, "That player is doing something, please wait!");
        if(AccountData[targetid][menuShowed]) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is trying to store something!");

        new 
            itemid = -1,
            string[32];
        
        itemid = AccountData[playerid][pListItemGudang];
        new model = InventoryData[targetid][itemid][invModel];
        strunpack(string, InventoryData[targetid][itemid][invItem]);

        new amount = floatround(strval(inputtext));

        if(amount < 1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Invalid Input");
        if(amount > InventoryData[targetid][itemid][invQuantity]) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player doesn't have that many items!");
        if(!strcmp(string, "Radio", true))
        {
            if(ToggleRadio[targetid] || RadioMicOn[targetid])
            {
                ToggleRadio[targetid] = false;
                RadioMicOn[targetid] = false;
                CallRemoteFunction("UpdatePlayerVoiceMicToggle", "dd", targetid, false);
                CallRemoteFunction("UpdatePlayerVoiceRadioToggle", "dd", targetid, false);
                CallRemoteFunction("AssignFreqToFSVoice", "ddd", targetid, true, 0);
                PlayerTextDrawSetString(targetid, ATRP_RadioTD[targetid][7], "0");
            }
        }
        
        Inventory_Add(playerid, string, InventoryData[targetid][itemid][invModel], amount);
        Inventory_Remove(targetid, string, amount);
        
        ShowItemBox(playerid, sprintf("Received %dx", amount), string, model);
        ShowItemBox(targetid, sprintf("Removed %dx", amount), string, model);
        SendRPMeAboveHead(playerid, "Forcibly confiscating the person's item in front", X11_PLUM1);
    }
    return 1;
}

IsPeleburanArea(playerid)
{
    if(IsPlayerInRangeOfPoint(playerid, 3.0, 2614.9568, 2831.0708, 13.7874))    
        return 1;
    
    return 0;
}

hook OnPlayerConnect(playerid)
{
    pTimerDuringBobol[playerid] = -1;
    pTimerAsuransikan[playerid] = -1;
    pTimerImpound[playerid] = -1;
    pTimerMakePlate[playerid] = -1;
    pTimerPeleburan[playerid] = -1;
    return 1;
}

hook OnPlayerDisconnect(playerid, reason)
{
    KillTimer(pTimerDuringBobol[playerid]);
    KillTimer(pTimerAsuransikan[playerid]);
    KillTimer(pTimerImpound[playerid]);
    KillTimer(pTimerMakePlate[playerid]);
    KillTimer(pTimerPeleburan[playerid]);
    pTimerDuringBobol[playerid] = -1;
    pTimerAsuransikan[playerid] = -1;
    pTimerImpound[playerid] = -1;
    pTimerMakePlate[playerid] = -1;
    pTimerPeleburan[playerid] = -1;
    DeletePVar(playerid, "PlayerHaveImpoundVeh");

    if(IsValidDynamicObject(PlayerFactionPoliceVars[playerid][PoliceConeObjid]))
    {
        DestroyDynamicObject(PlayerFactionPoliceVars[playerid][PoliceConeObjid]);
        PlayerFactionPoliceVars[playerid][PoliceConeObjid] = STREAMER_TAG_OBJECT: INVALID_STREAMER_ID;
    }
    if(IsValidDynamicObject(PlayerFactionPoliceVars[playerid][PoliceRoadBlockObjid]))
    {
        DestroyDynamicObject(PlayerFactionPoliceVars[playerid][PoliceRoadBlockObjid]);
        PlayerFactionPoliceVars[playerid][PoliceRoadBlockObjid] = STREAMER_TAG_OBJECT: INVALID_STREAMER_ID;
    }
    if(IsValidDynamicObject(PlayerFactionPoliceVars[playerid][PoliceRanjauObjid]))
    {
        DestroyDynamicObject(PlayerFactionPoliceVars[playerid][PoliceRanjauObjid]);
        PlayerFactionPoliceVars[playerid][PoliceRanjauObjid] = STREAMER_TAG_OBJECT: INVALID_STREAMER_ID;
        PlayerFactionPoliceVars[playerid][PoliceRanjauPos][0] = 0.0;
        PlayerFactionPoliceVars[playerid][PoliceRanjauPos][1] = 0.0;
        PlayerFactionPoliceVars[playerid][PoliceRanjauPos][2] = 0.0;
    }
    return 1;
}

hook OnScriptInit()
{
    CreateDynamic3DTextLabel(""YELLOW"[DROP]"WHITE"\nDrop item here to melt", -1, 2614.9568, 2831.0708, 13.7874, 10.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);
    VarsDoorPolice();
    return 1;
}

hook OnPlayerEnterDynArea(playerid, STREAMER_TAG_AREA:areaid)
{
    if(AccountData[playerid][pFaction] == FACTION_POLISI)
    {

        if(areaid == PoliceStuff[PoldaHelipad] && AccountData[playerid][pDutyPD])
        {
            ShowKey(playerid, "[Y] Police Garage");
        }

        if(areaid == PoliceStuff[PoldaLocker] && AccountData[playerid][pDutyPD])
        {
            ShowKey(playerid, "[Y] Police Locker");
        }
        if(areaid == PoliceStuff[PoldaLockerPD] && AccountData[playerid][pDutyPD])
        {
            ShowKey(playerid, "[Y] Member Weapon Locker");
        }

        if(areaid == PoliceStuff[PoldaBrankas] && AccountData[playerid][pDutyPD])
        {
            ShowKey(playerid, "[Y] Evidence Storage");
        }
        
        if(areaid == PoliceStuff[PoldaGun] && AccountData[playerid][pDutyPD])
        {
            ShowKey(playerid, "[Y] Weapon Vault");
        }

        if(areaid == PoliceStuff[FederalLocker] && AccountData[playerid][pDutyPD])
        {
            ShowKey(playerid, "[Y] Police Locker");
        }

        if(areaid == PoliceStuff[PoldaDesk] && AccountData[playerid][pDutyPD])
        {
            ShowKey(playerid, "[Y] Police Desk");
        }

        if(areaid == PoliceStuff[PoldaImpound] && AccountData[playerid][pDutyPD])
        {
            ShowKey(playerid, "[Y] Impound");
        }

        if(areaid == PoliceStuff[PoldaDuty])
        {
            if(!AccountData[playerid][pDutyPD])
            {
                ShowKey(playerid, "[Y] ~g~On Duty");
            }
            else
            {
                ShowKey(playerid, "[Y] ~r~Off Duty");
            }
        }
        
        if(areaid == PoliceStuff[FederalDuty])
        {
            if(!AccountData[playerid][pDutyPD])
            {
                ShowKey(playerid, "[Y] ~g~On Duty");
            }
            else
            {
                ShowKey(playerid, "[Y] ~r~Off Duty");
            }
        }
    }
    else 
    {
        if(areaid == PoliceStuff[PoldaImpound])
        {
            ShowKey(playerid, "[Y] Check Your Vehicles");
        }
    }
    return 1;
}

hook OnPlayerLeaveDynArea(playerid, STREAMER_TAG_AREA:areaid)
{
    if(areaid == PoliceStuff[PoldaGarage])
    {
        HideShortKey(playerid);
    }

    if(areaid == PoliceStuff[PoldaBrankas])
    {
        HideShortKey(playerid);
    }

    if(areaid == PoliceStuff[PoldaHelipad])
    {
        HideShortKey(playerid);
    }

    if(areaid == PoliceStuff[FederalGarage])
    {
        HideShortKey(playerid);
    }

    if(areaid == PoliceStuff[PoldaLocker])
    {
        HideShortKey(playerid);
    }

    if(areaid == PoliceStuff[PoldaLockerPD])
    {
        HideShortKey(playerid);
    }
    
    if(areaid == PoliceStuff[PoldaGun])
    {
        HideShortKey(playerid);
    }

    if(areaid == PoliceStuff[FederalLocker])
    {
        HideShortKey(playerid);
    }

    if(areaid == PoliceStuff[PoldaDesk])
    {
        HideShortKey(playerid);
    }

    if(areaid == PoliceStuff[PoldaImpound])
    {
        HideShortKey(playerid);
    }

    if(areaid == PoliceStuff[PoldaDuty])
    {
        HideShortKey(playerid);
    }
    
    if(areaid == PoliceStuff[FederalDuty])
    {
        HideShortKey(playerid);
    }
    return 1;
}

hook OnPlayerKeyStateChange(playerid, newkeys, oldkeys)
{
    if(newkeys & KEY_YES && GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
    {
        if(AccountData[playerid][pFaction] == FACTION_POLISI)
        {
            if(IsPlayerInDynamicArea(playerid, PoliceStuff[PoldaDuty]))
            {
                if(AccountData[playerid][pUsingUniform]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are still wearing police uniform!");
                if(!AccountData[playerid][pDutyPD])
                {
                    AccountData[playerid][pDutyPD] = true;
                    SetFactionColor(playerid);
                    AccountData[playerid][pDutyTimer] = SetTimerEx("FactDutyHour", 1000, true, "i", playerid);
                    ShowTDN(playerid, NOTIFICATION_INFO, "You are now ~g~On Duty~w~ Police");
                }
                else
                {
                    AccountData[playerid][pDutyPD] = false;
                    SetPlayerColor(playerid, COLOR_WHITE);
                    ShowTDN(playerid, NOTIFICATION_INFO, "You are now ~r~Off Duty~w~ Police");
                    //ResetPlayerWeaponsEx(playerid);
                }
                RefreshFactionMap(playerid);
            }

            if(IsPlayerInDynamicArea(playerid, PoliceStuff[FederalDuty]))
            {
                if(!AccountData[playerid][pDutyPD])
                {
                    AccountData[playerid][pDutyPD] = true;
                    AccountData[playerid][pDutyTimer] = SetTimerEx("FactDutyHour", 1000, true, "i", playerid);
                    ShowTDN(playerid, NOTIFICATION_INFO, "You are now ~g~On Duty~w~ Police");
                }
                else
                {
                    AccountData[playerid][pDutyPD] = false;
                    ShowTDN(playerid, NOTIFICATION_INFO, "You are now ~r~Off Duty~w~ Police");
                }
                RefreshFactionMap(playerid);
            }

            if(IsPlayerInDynamicArea(playerid, PoliceStuff[PoldaImpound]) && AccountData[playerid][pDutyPD])
            {
                ShowPlayerDialog(playerid, DIALOG_POLICE_IMPOUND, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Impound",
                "Enter the Player ID whose vehicles you want to check", "Submit", "Cancel");
                // Dialog_Show(playerid, DialogCekPlayerImpound, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Impound",
                // "Please enter the Player ID whose vehicles you want to check:", "Input", "Cancel");
            }

            if(IsPlayerInDynamicArea(playerid, PoliceStuff[PoldaLocker]) && AccountData[playerid][pDutyPD])
            {
                Dialog_Show(playerid, DialogLockerSapd, DIALOG_STYLE_LIST, ""TCRP"Nexus City "WHITE"- Clothes",
                "Civilian Clothes\
                \n"GRAY"Work Clothes", "Select", "Cancel");
            }

            if(IsPlayerInDynamicArea(playerid, PoliceStuff[PoldaLockerPD]) && AccountData[playerid][pDutyPD])
            {
                ShowLockerDialog(playerid);
            }

            if(IsPlayerInDynamicArea(playerid, PoliceStuff[FederalLocker]) && AccountData[playerid][pDutyPD])
            {
                Dialog_Show(playerid, DialogLockerSapd, DIALOG_STYLE_LIST, ""TCRP"Nexus City "WHITE"- Clothes",
                "Civilian Clothes\
                \n"GRAY"Work Clothes", "Select", "Cancel");
            }

           /* if(IsPlayerInRangeOfPoint(playerid, 2.5, 1490.709350,-1801.254638,13.546895) && AccountData[playerid][pDutyPD]) // Polda Garage
            {
                ShowPlayerDialog(playerid, DIALOG_POLICE_GARAGE, DIALOG_STYLE_LIST, ""TCRP"Nexus City "WHITE"- Polda Garage",
                "Take Out Vehicle\n"GRAY"Store Vehicle\nBuy Vehicle\n"GRAY"Delete Vehicle", "Select", "Cancel");
            }

            if(IsPlayerInRangeOfPoint(playerid, 2.5, 249.8746, 1828.6891, 17.6406) && AccountData[playerid][pDutyPD]) // Federal Garage
            {
                ShowPlayerDialog(playerid, DIALOG_FEDERAL_GARAGE, DIALOG_STYLE_LIST, ""TCRP"Nexus City "WHITE"- Federal Garage",
                "Take Out Vehicle\ 
                \n"GRAY"Store Vehicle\ 
                \nBuy Vehicle\ 
                \n"GRAY"Delete Vehicle", "Select", "Cancel");
            }*/

            if(IsPlayerInRangeOfPoint(playerid, 2.5, 675.5129,-1509.8757,30.5265) && AccountData[playerid][pDutyPD]) // Helipad
            {
                ShowPlayerDialog(playerid, DIALOG_POLICE_HELI_GARAGE, DIALOG_STYLE_LIST, ""TCRP"Nexus City "WHITE"- Polda Garage",
                "Take Out Vehicle\
                \n"GRAY"Store Vehicle\
                \nBuy Vehicle\
                \n"GRAY"Delete Vehicle", "Select", "Cancel");
            }

            if(IsPlayerInDynamicArea(playerid, PoliceStuff[PoldaGun]) && AccountData[playerid][pDutyPD])
            {   
                if(!AccountData[playerid][pUsingUniform]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You must change clothes first!");
                if(AccountData[playerid][pFactionRank] < 12) return ShowTDN(playerid, NOTIFICATION_ERROR, "Minimum rank BRIGJEN to access weaponry");
                Dialog_Show(playerid, BrankasPolice, DIALOG_STYLE_LIST, ""TCRP"Nexus City "WHITE"- Police Armory", "Buy Weapons", "Select", "Cancel");
            }

            if(IsPlayerInDynamicArea(playerid, PoliceStuff[PoldaDesk]))
            {
                if(AccountData[playerid][pFactionRank] < 14) return ShowTDN(playerid, NOTIFICATION_ERROR, "Minimum rank KOMJEN to access desk!");
                ShowPlayerDialog(playerid, DIALOG_POLICE_BOSDESK, DIALOG_STYLE_LIST, ""TCRP"Nexus City "WHITE"- Boss Desk",
                "Invite\
                \n"GRAY"Manage Ranks\
                \nKick\
                \n"GRAY"Financial Balance\
                \nDeposit Balance\
                \n"GRAY"Withdraw Balance", "Select", "Cancel");
            }

            if(IsPlayerInDynamicArea(playerid, PoliceStuff[PoldaBrankas]) && AccountData[playerid][pDutyPD])
            {
                if(NearPlayerOpenStorage(playerid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Nearby player is opening a vault!");
                
                AccountData[playerid][menuShowed] = true;
                ShowPlayerDialog(playerid, DIALOG_POLVAULT, DIALOG_STYLE_LIST, ""TCRP"Nexus City "WHITE"- Evidence Storage",
                "Store Evidence\n"GRAY"Take Evidence", "Select", "Cancel");
            }
        }
        else
        {
            if(IsPlayerInDynamicArea(playerid, PoliceStuff[PoldaImpound]))
            {
                ShowPlayerVehicleImpound(playerid, playerid);
            }
        }
    }
    return 1;
}

Dialog:DIALOG_TENTARA_PANEL(playerid, response, listitem, inputtext[])
{
    if(!response) return 1;
    if(AccountData[playerid][pFaction] != FACTION_GOJEK) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not a Soldier!");
    new targetid = AccountData[playerid][pTarget];
    if(!IsPlayerConnected(targetid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is not connected to the server!");
    if(!IsPlayerNearPlayer(playerid, targetid, 3.0)) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not near that player!");
    if(IsPlayerInjured(playerid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are unconscious, cannot use Panel!");
    switch(listitem)
    {
        case 0: //revive
        {
            if(!AccountData[targetid][pInjured]) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is not unconscious!");
            if(!PlayerHasItem(playerid, "Medkit")) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have a Medkit!");
            if(AccountData[playerid][EMSDuringReviving]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are currently reviving someone, please wait!");

            Inventory_Remove(playerid, "Medkit");
            SendRPMeAboveHead(playerid, "Using Medkit", X11_PLUM1);

            ApplyAnimation(playerid, "MEDIC", "CPR", 8.33, 1, 0, 0, 1, 0, 1);

            AccountData[playerid][ActivityTime] = 1;
            AccountData[playerid][EMSDuringReviving] = true;
            pTimerReviving[playerid] = SetTimerEx("EMSReviving", 1000, true, "dd", playerid, targetid);
            PlayerTextDrawSetString(playerid, ProgressBar[playerid][2], "REVIVING");
            ShowProgressBar(playerid);
        }
        case 1:// Treatment
        {   
            GetPlayerHealth(targetid, AccountData[targetid][pHealth]);
            SetPlayerHealthEx(targetid, 100.0);
            ShowTDN(playerid, NOTIFICATION_SUKSES, "Treatment Successful!");

            AccountData[targetid][pHead] = 100;
            AccountData[targetid][pPerut] = 100;
            AccountData[targetid][pRHand] = 100;
            AccountData[targetid][pLHand] = 100;
            AccountData[targetid][pRFoot] = 100;
            AccountData[targetid][pLFoot] = 100;
        }
        case 2://drag
        {
            CarryPlayerNearest(playerid, targetid);
        }
        case 3:// uncar
        {
            new oncarry = IsDragging[playerid];
            TogglePlayerControllable(oncarry, true);
            AccountData[oncarry][pDraggedBy] = INVALID_PLAYER_ID;
            IsDragging[playerid] = INVALID_PLAYER_ID;
            SendRPMeAboveHead(playerid, "Releasing the drag", X11_LIGHTGREEN);
        }
        case 4:// Handcuff
        {
            if(AccountData[targetid][pCuffed])
                return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is already handcuffed!");
            
            AccountData[targetid][pCuffed] = 1;
            SetPlayerSpecialAction(targetid, SPECIAL_ACTION_CUFFED);
            ShowTDN(targetid, NOTIFICATION_WARNING, "You have been handcuffed!");
        }
        case 5:// remove handcuff
        {
            if(!AccountData[targetid][pCuffed])
                return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is not handcuffed!");
            
            AccountData[targetid][pCuffed] = 0;
            ClearAnimations(targetid, 1);
            SetPlayerSpecialAction(targetid, SPECIAL_ACTION_NONE);
            ShowTDN(targetid, NOTIFICATION_WARNING, "Your handcuffs have been removed!");
        }
        case 6:// Unpaid Invoice
        {
            PeriksaInvoice(playerid, targetid);
        }
        case 7:// Check Health
        {
            GetBoneStatus(playerid, targetid);
        }
        case 8:// check blacklist
        {
            ShowDurringBlacklist(playerid, targetid);
        }
    }
    return 1;
}

hook OnDialogResponse(playerid, dialogid, response, listitem, inputtext[])
{
    if(dialogid == DIALOG_POLICE_PANEL)
    {
        if(!response) return 1;
        if(AccountData[playerid][pFaction] != FACTION_POLISI) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not part of Nexus City Police!");
        new targetid = AccountData[playerid][pTarget];
        if(!IsPlayerConnected(targetid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is not connected to the server!");
        if(!IsPlayerNearPlayer(playerid, targetid, 3.0)) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not near that player!");
        if(IsPlayerInjured(playerid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are unconscious, cannot use Panel!");
        switch(listitem)
        {
            case 0:
            {
                DisplayLicensi(playerid, targetid);
            }
            case 1: // Check Invoice
            {
                PeriksaInvoice(playerid, targetid);
            }
            case 2: // Identity Card
            {
                CekIdentitas(playerid, targetid);
            }
            case 3: // Search
            {
                if(IsPlayerPlayingAnimation(targetid, "ROB_BANK", "SHP_HandsUp_Scr") || AccountData[targetid][pInjured])
                {
                    Sapd_GedelahFiture(playerid, targetid);
                    SendRPMeAboveHead(playerid, "Searching the person in front", X11_PLUM1);
                    ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 3000, 1);
                }
                else return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is not raising their hands!");
            }
            case 4: // Handcuff
            {
                AccountData[targetid][pCuffed] = true;
                SetPlayerSpecialAction(targetid, SPECIAL_ACTION_CUFFED);
                SendRPMeAboveHead(playerid, "Handcuffing the person in front", X11_PLUM1);
                ShowTDN(targetid, NOTIFICATION_WARNING, "You have been handcuffed by the officer");
            }
            case 5: // Remove Handcuff
            {
                if(AccountData[targetid][pCuffed] == 1)
                {
                    AccountData[targetid][pCuffed] = 0;
                    SetPlayerSpecialAction(targetid, SPECIAL_ACTION_NONE);
                    SendRPMeAboveHead(playerid, "Removing handcuffs", X11_PLUM1);
                    ShowTDN(targetid, NOTIFICATION_WARNING, "Your handcuffs have been removed");
                }
            }
            case 6: // drag
            {
                CarryPlayerNearest(playerid, targetid);
            }
            case 7: // release drag
            {
                new oncarry = IsDragging[playerid];
                TogglePlayerControllable(oncarry, true);
                AccountData[oncarry][pDraggedBy] = INVALID_PLAYER_ID;
                IsDragging[playerid] = INVALID_PLAYER_ID;
                SendRPMeAboveHead(playerid, "Releasing the drag", X11_LIGHTGREEN);
            }
            case 8: // Put in Vehicle
            {
                new vehicleid = GetNearestVehicleToPlayer(playerid, 3.0, false);

                if(AccountData[targetid][pCuffed] != 1)	
                    return ShowTDN(playerid, NOTIFICATION_ERROR, "That person is not handcuffed!.");
                
                if(vehicleid == INVALID_VEHICLE_ID)
                    return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not near any vehicle!.");
                
                if(GetVehicleMaxSeats(vehicleid) < 2)
                    return ShowTDN(playerid, NOTIFICATION_ERROR, "You can't detain that player in this vehicle.");

                if(!IsPlayerInVehicle(targetid, vehicleid))
                {
                    new seatid = GetAvailableSeat(vehicleid, 2);

                    if(seatid == -1)
                        return ShowTDN(playerid, NOTIFICATION_ERROR, "There are no empty seats!.");

                    new
                        string[64];

                    format(string, sizeof(string), "You have been forced into a vehicle by officer %s.", ReturnName(playerid));
                    ShowTDN(targetid, NOTIFICATION_WARNING, string);
                    TogglePlayerControllable(targetid, 0);

                    PutPlayerInVehicle(targetid, vehicleid, seatid);

                    SendRPMeAboveHead(playerid, "Opening the vehicle door and putting someone inside", X11_PLUM1);
                }
            }
            case 9: // Force Remove
            {
                new vehicleid = GetNearestVehicleToPlayer(playerid, 3.0, false);

                if(IsPlayerInVehicle(targetid, vehicleid))
                {
                    TogglePlayerControllable(targetid, 1);

                    RemoveFromVehicle(targetid);
                    SendRPMeAboveHead(playerid, "Forcibly removing someone from the vehicle", X11_PLUM1);
                }
            }
            case 10: // Manual Invoice
            {
                GivePlayerInvoice(playerid, targetid);
            }
            case 11:// Jail
            {
                if(!IsPlayerInRangeOfPoint(playerid, 30.0, 296.9771, 1833.0996, 7.7340))
                    return ShowTDN(playerid, NOTIFICATION_ERROR, "You must be inside federal jail!");

                Dialog_Show(playerid, Dialog_PenjaraFederal, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Jail", "Enter the number of minutes you want to give:", "Input", "Cancel");
            }
            case 12: // release from jail
            {
                if(!AccountData[targetid][pArrest]) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is not in custody!");

                SetPlayerPositionEx(targetid, 313.5431, 1843.3695, 7.7266, 178.6274, 5000);
                SendClientMessageToAllEx(X11_LIGHTGREY, "[Federal] %s has been released from federal jail", ReturnName(targetid));
                AccountData[targetid][pArrest] = 0;
                AccountData[targetid][pArrestTime] = 0;
            }
            case 13:// Take Dirty Money
            {
                if(AccountData[targetid][pRedMoney] < 1) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player doesn't have dirty money!");
                
                AccountData[targetid][pRedMoney] = 0;
                ShowTDN(playerid, NOTIFICATION_SUKSES, "Successfully taken all dirty money");
                ShowTDN(targetid, NOTIFICATION_WARNING, "The officer has taken all your red money!");
            }
            case 14:// Remove Bag
            {
                if(AccountData[targetid][pDurringKarung])
                {
                    HideKarungTD(targetid);
                    AccountData[targetid][pDurringKarung] = false;
                    RemovePlayerAttachedObject(targetid, 9);
                    ShowTDN(targetid, NOTIFICATION_WARNING, "The Police officer removed the bag on your head");
                    ShowTDN(playerid, NOTIFICATION_SUKSES, "Successfully removed the bag");
                }
            }
            case 15:// check Blacklist
            {
                ShowDurringBlacklist(playerid, targetid);
            }
            case 16: // Check Weapons
            {
                CheckTargetWeapon(playerid, targetid);
            }
            case 17: // Forcibly Take Weapons
            {
                TakeWeaponLooting(playerid, targetid);
            }
            case 18: // Check Criminal Record
            {
                new query[200], Cache:executee;
                mysql_format(g_SQL, query, sizeof(query), "SELECT * FROM `criminallogs` WHERE `OwnerID`=%d ORDER BY `Time` ASC", AccountData[targetid][pID]);
                executee = mysql_query(g_SQL, query, true);
                if(cache_num_rows())
                {
                    new list[2500], sender[24], string[128], date[64];
                    
                    format(list, sizeof(list), "Date\tOfficer\tNote\n");
                    for(new i; i < cache_num_rows(); i ++)
                    {
                        cache_get_value_name(i, "Sender", sender);
                        cache_get_value_name(i, "History", string);
                        cache_get_value_name(i, "Time", date);

                        format(list, sizeof(list), "%s%s\t%s\t%s\n", list, date, sender, string);
                    }
                    new title[100];
                    format(title, sizeof(title), "Criminal Record - %s", AccountData[targetid][pName]);
                    ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, title, list, "Close", "");
                }
                else
                {
                    new list[208], title[100];
                    format(list, sizeof(list), "Date\tOfficer\tNote\n");
                    format(list, sizeof(list), "%sNo Criminal Record available to display for you.", list);
                    format(title, sizeof(title), "Criminal Record - %s", AccountData[targetid][pName]);
                    ShowPlayerDialog(targetid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, title, list, "Close", "");
                }
                cache_delete(executee);
            }
            case 19: // Create Criminal Record
            {
                SetPVarInt(playerid, "IDTarget", targetid);
                ShowPlayerDialog(playerid, DIALOG_ADD_HKRIMINAL, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Create Criminal Record",
                "Please enter the criminal record description to give to that person below:", "Create", "Cancel");
            }
            case 20: // Delete Criminal Record
            {
                SetPVarInt(playerid, "IDTarget", targetid);
                ShowPlayerDialog(playerid, DIALOG_REMOVE_HKRIMINAL, DIALOG_STYLE_MSGBOX, ""TCRP"Nexus City "WHITE"- Delete Criminal Record",
                "Are you sure you want to delete all criminal records they have?", "Yes", "No");
            }
        }
    }
    else if(dialogid == DIALOG_REMOVE_HKRIMINAL)
    {
        if(!response)
        {
            DeletePVar(playerid, "IDTarget");
            return 1;
        }

        if(AccountData[playerid][pFaction] != FACTION_POLISI) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not part of Nexus City Police!");
        if(IsPlayerInjured(playerid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are unconscious!");
        new targetid = GetPVarInt(playerid, "IDTarget");
        if(!IsPlayerConnected(targetid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is not connected to the server!");
        if(!IsPlayerNearPlayer(playerid, targetid, 4.0)) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is not near you!");
        
        new query[200];
        mysql_format(g_SQL, query, sizeof(query), "DELETE FROM `criminallogs` WHERE `OwnerID` = %d", AccountData[targetid][pID]);
        mysql_tquery(g_SQL, query);

        ShowTDN(playerid, NOTIFICATION_SUKSES, sprintf("Successfully deleted all Criminal Records of %s", ReturnName(targetid)));
        ShowTDN(targetid, NOTIFICATION_INFO, "All your criminal records have been successfully deleted");
        DeletePVar(playerid, "IDTarget");
    }
    else if(dialogid == DIALOG_ADD_HKRIMINAL)
    {
        if(!response)
        {
            DeletePVar(playerid, "IDTarget");
            return 1;
        }

        if(AccountData[playerid][pFaction] != FACTION_POLISI) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not part of Nexus City Police!");
        if(IsPlayerInjured(playerid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are unconscious!");
        new targetid = GetPVarInt(playerid, "IDTarget");
        if(!IsPlayerConnected(targetid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is not connected to the server!");
        if(!IsPlayerNearPlayer(playerid, targetid, 4.0)) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is not near you!");

        if(isnull(inputtext)) return ShowPlayerDialog(playerid, DIALOG_ADD_HKRIMINAL, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Create Criminal Record",
        "Error: Cannot be empty!\nPlease enter the criminal record description to give to that person below:", "Create", "Cancel");

        if(IsNumeric(inputtext)) return ShowPlayerDialog(playerid, DIALOG_ADD_HKRIMINAL, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Create Criminal Record",
        "Error: Cannot be only numbers!\nPlease enter the criminal record description to give to that person below:", "Create", "Cancel");

        if(strlen(inputtext) > 128) return ShowPlayerDialog(playerid, DIALOG_ADD_HKRIMINAL, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Create Criminal Record",
        "Error: Cannot be more than 128 characters!\nPlease enter the criminal record description to give to that person below:", "Create", "Cancel");

        AddedKriminal_History(playerid, targetid, inputtext);
        ShowTDN(playerid, NOTIFICATION_SUKSES, "Successfully created criminal record");
        ShowTDN(targetid, NOTIFICATION_INFO, "You have received a criminal record");
        DeletePVar(playerid, "IDTarget");
    }
    else if(dialogid == DIALOG_POLICE_BOSDESK)
    {
        if(!response) return 1;
        if(AccountData[playerid][pFaction] != FACTION_POLISI) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not part of Nexus City Police!");
        if(IsPlayerInjured(playerid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are unconscious!");
        switch(listitem)
        {
            case 0:// Invite
            {
                new frmxt[522], count = 0;

                foreach(new i : Player) if(i != playerid) if(IsPlayerNearPlayer(playerid, i, 1.5))
                {
                    format(frmxt, sizeof(frmxt), "%sPlayer ID: %d\n", frmxt, i);
                    NearestPlayer[playerid][count++] = i;
                }

                if(count == 0)
                {
                    PlayerPlaySound(playerid, 5206, 0.0, 0.0, 0.0);
                    return ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, ""TCRP"Nexus City "WHITE"- Invite",
                    "There is no one around you!", "Close", "");
                }

                ShowPlayerDialog(playerid, DIALOG_POLICE_INVITE, DIALOG_STYLE_LIST, ""TCRP"Nexus City "WHITE"- Invite", frmxt, "Select", "Cancel");
            }
            case 1:// Manage Ranks:
            {
                new dbquery[258];
                mysql_format(g_SQL, dbquery, sizeof(dbquery), "SELECT * FROM `player_characters` WHERE `Char_Faction` = 1 ORDER BY `Char_FactionRank` DESC");
                mysql_query(g_SQL, dbquery);

                new rows = cache_num_rows();
                if(rows)
                {
                    new fckname[64], fckrank, fcklastlogin[30], shstr[4046];

                    format(shstr, sizeof(shstr), "Name\tRank\tLast Online\n");
                    for(new i; i < rows; ++i)
                    {
                        cache_get_value_name(i, "Char_Name", fckname);
                        cache_get_value_name_int(i, "Char_FactionRank", fckrank);
                        cache_get_value_name(i, "Char_LastLogin", fcklastlogin);

                        format(shstr, sizeof(shstr), "%s%s\t%s\t%s\n", shstr, fckname, PolisiRank[fckrank], fcklastlogin);
                    }
                    ShowPlayerDialog(playerid, DIALOG_POLICESETRANK, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Set Rank", shstr, "Select", "Cancel");
                    // ShowPlayerDialogPages(playerid, "PolisiSetRank", DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Set Rank", "Select", "Cancel", 15, ""GREEN">> Next", ""ORANGE"<< Back");
                }
                else 
                {
                    PlayerPlaySound(playerid, 5206, 0.0, 0.0, 0.0);
                    return ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, ""TCRP"Nexus City "WHITE"- Set Rank", "There are no Police Members!", "Close", "");
                }
            }
            case 2://
            {
                mysql_query(g_SQL, "SELECT * FROM player_characters WHERE Char_Faction = 1 ORDER BY Char_FactionRank DESC");

                new rows = cache_num_rows();
                if(rows)
                {
                    new fckname[64], fckrank, fcklastlogin[30], shstr[4046];

                    format(shstr, sizeof(shstr), "Name\tRank\tLast Online\n");
                    for(new i; i < rows; ++i)
                    {
                        cache_get_value_name(i, "Char_Name", fckname);
                        cache_get_value_name_int(i, "Char_FactionRank", fckrank);
                        cache_get_value_name(i, "Char_LastLogin", fcklastlogin);

                        format(shstr, sizeof(shstr), "%s%s\t%s\t%s\n", shstr, fckname, PolisiRank[fckrank], fcklastlogin);
                    }
                    ShowPlayerDialog(playerid, DIALOG_POLICEKICKMEMBER, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Kick Member", shstr, "Kick", "Cancel");
                    // ShowPlayerDialogPages(playerid, "PolisiKickMember", DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Kick Member", "Kick", "Cancel", 15, ""GREEN">> Next", ""ORANGE"<< Back");
                }
                else 
                {
                    PlayerPlaySound(playerid, 5206, 0.0, 0.0, 0.0);
                    return ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, ""TCRP"Nexus City "WHITE"- Kick Member", "There are no Police Members!", "Close", "");
                }
            }
            case 3:// Financial Balance
            {
                new frmxt[255];
                format(frmxt, sizeof(frmxt), "Nexus City Police currently has a balance of:\
                \n"DARKGREEN"%s", FormatMoney(PoliceMoneyVault));
                ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, ""TCRP"Nexus City "WHITE"- Police Money", frmxt, "Close", "");
            }
            case 4:// Deposit Balance
            {
                ShowPlayerDialog(playerid, DIALOG_DEPOSIT_POLICE, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Police Deposit",
                "Please enter the deposit amount for the company balance:", "Input", "Cancel");
            }
            case 5:// Withdraw Balance
            {
                ShowPlayerDialog(playerid, DIALOG_WITHDRAW_POLICE, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Police Withdraw",
                "Please enter the withdrawal amount from the company balance:", "Input", "Cancel");
            }
        }
    }
    else if(dialogid == DIALOG_POLICE_INVITE)
    {
        static icsr[855];
        if(!response) return 1;
        if(AccountData[playerid][pFaction] != FACTION_POLISI) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not a Police member!");
        if(AccountData[playerid][pFactionRank] < 14) return ShowTDN(playerid, NOTIFICATION_ERROR, "Minimum rank KOMJEN to access Boss Desk!");

        new targetid = NearestPlayer[playerid][listitem];
        if(!IsPlayerConnected(targetid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is not connected to the server!");
        AccountData[targetid][pFaction] = FACTION_POLISI;
        AccountData[targetid][pFactionRank] = 1;
        RefreshFactionMap(targetid);
        mysql_format(g_SQL, icsr, sizeof(icsr), "UPDATE `player_characters` SET `Char_Faction` = 1, `Char_FactionRank` = 1 WHERE `pID` = %d", AccountData[targetid][pID]);
        mysql_tquery(g_SQL, icsr);
        ShowTDN(playerid, NOTIFICATION_SUKSES, sprintf("You have successfully invited %s to the faction", AccountData[targetid][pName]));
    }
    else if(dialogid == DIALOG_POLICESETRANK)
    {
        if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "You have cancelled the selection");
        if(AccountData[playerid][pFaction] != FACTION_POLISI) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not a Nexus City Police member!");
        if(AccountData[playerid][pFactionRank] < 14) return ShowTDN(playerid, NOTIFICATION_ERROR, "Minimum rank KOMJEN to access Boss Desk!");

        mysql_query(g_SQL, "SELECT * FROM `player_characters` WHERE `Char_Faction` = 1 ORDER BY `Char_FactionRank` DESC");
        new rows = cache_num_rows();
        if(rows)
        {
            cache_get_value_name_int(listitem, "pID", AccountData[playerid][pTempSQLFactMemberID]);
            cache_get_value_name_int(listitem, "Char_FactionRank", AccountData[playerid][pTempSQLFactRank]);
            if(AccountData[playerid][pID] == AccountData[playerid][pTempSQLFactMemberID]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You cannot change your own rank!");
            if(AccountData[playerid][pTempSQLFactRank] >= AccountData[playerid][pFactionRank]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Cannot manage rank above you!");
            ShowPlayerDialog(playerid, DIALOG_RANK_SET_POLISI, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Manage Rank", \
            "Please select a rank to assign (enter number only):\n\
            1. BRIPDA\n\
            2. BRIPTU\n\
            3. BRIPKA\n\
            4. AIPDA\n\
            5. AIPTU\n\
            6. IPDA\n\
            7. IPTU\n\
            8. AKP\n\
            9. KOMPOL\n\
            10. AKPB\n\
            11. KOMBES\n\
            12. BRIGJEN\n\
            13. IRJEN\n\
            14. KOMJEN\n\
            15. JENDPOL", "Set", "Cancel");
        }
    }
    else if(dialogid == DIALOG_POLICEKICKMEMBER)
    {
        if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "You have cancelled the selection");
        if(AccountData[playerid][pFaction] != FACTION_POLISI) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not a Nexus City Police member!");
        if(AccountData[playerid][pFactionRank] < 14) return ShowTDN(playerid, NOTIFICATION_ERROR, "Minimum rank KOMJEN to access Boss Desk!");

        mysql_query(g_SQL, "SELECT * FROM `player_characters` WHERE `Char_Faction` = 1 ORDER BY `Char_FactionRank` DESC");
        if(cache_num_rows())
        {
            new pidrow, fckname[64], fckrank, fcklastlogin[30], kckstr[225], icsr[128];

            cache_get_value_name_int(listitem, "pID", pidrow);
            cache_get_value_name(listitem, "Char_Name", fckname);
            cache_get_value_name_int(listitem, "Char_FactionRank", fckrank);
            cache_get_value_name(listitem, "Char_LastLogin", fcklastlogin);

            if(AccountData[playerid][pID] == AccountData[playerid][pTempSQLFactMemberID]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You cannot kick yourself!");
            if(AccountData[playerid][pTempSQLFactRank] >= AccountData[playerid][pFactionRank]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Cannot kick a rank above you!");

            /* check faction vehicles */
            new strgbg[158];
            mysql_format(g_SQL, strgbg, sizeof(strgbg), "DELETE FROM `player_vehicles` WHERE `PVeh_OwnerID`=%d AND `PVeh_Faction` = 1", pidrow);
            mysql_tquery(g_SQL, strgbg);

            foreach(new i : Player)
            {
                if(AccountData[i][IsLoggedIn] && AccountData[i][pSpawned] && pidrow == AccountData[i][pID])
                {
                    AccountData[i][pFaction] = 0;
                    AccountData[i][pFactionRank] = 0;

                    //if private vehicle exists in server and player is online, destroy physical vehicle
                    foreach(new pvid : PvtVehicles)
                    {
                        if(PlayerVehicle[pvid][pVehExists] && PlayerVehicle[pvid][pVehOwnerID] == AccountData[i][pID])
                        {
                            if(PlayerVehicle[pvid][pVehFaction] == FACTION_POLISI)
                            {
                                PlayerVehicle[pvid][pVehExists] = false;

                                if(IsValidVehicle(PlayerVehicle[pvid][pVehPhysic]))
                                {
                                    DisableVehicleSpeedCap(PlayerVehicle[pvid][pVehPhysic]);
                                    SetVehicleNeonLights(PlayerVehicle[pvid][pVehPhysic], false, PlayerVehicle[pvid][pVehNeon], 0);

                                    DestroyVehicle(PlayerVehicle[pvid][pVehPhysic]);
                                    PlayerVehicle[pvid][pVehPhysic] = INVALID_VEHICLE_ID;
                                }

                                Iter_Remove(PvtVehicles, pvid);
                            }
                        }
                    }
                    if(AccountData[i][pDutyPD])
                        AccountData[i][pDutyPD] = false;
                    if(AccountData[i][pUsingUniform])
                        AccountData[i][pUsingUniform] = false;
                    SetPlayerSkin(i, AccountData[i][pSkin]);
                    RefreshFactionMap(i);
                    ShowTDN(i, NOTIFICATION_WARNING, "You have been kicked from Nexus City Police faction!");
                }
            }
            mysql_format(g_SQL, icsr, sizeof(icsr), "UPDATE `player_characters` SET `Char_Faction`=0, `Char_FactionRank`=0, `Char_UsingUniform`=0 WHERE `pID`=%d", pidrow);
            mysql_tquery(g_SQL, icsr);
            format(kckstr, sizeof(kckstr), "You have successfully kicked member:\n\
            Name: %s\n\
            Rank: %s\n\
            Last Online: %s", fckname, PolisiRank[fckrank], fcklastlogin);
            ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, ""TCRP"Nexus City "WHITE"- Kick Member",
            kckstr, "Close", "");

            AccountData[playerid][pTempSQLFactMemberID] = -1;
            AccountData[playerid][pTempSQLFactRank] = 0;
        }
    }
    else if(dialogid == DIALOG_RANK_SET_POLISI)
    {
        if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "You have cancelled the selection");
        if(AccountData[playerid][pFaction] != FACTION_POLISI) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not a Nexus City Police member!");
        if(AccountData[playerid][pFactionRank] < 14) return ShowTDN(playerid, NOTIFICATION_ERROR, "Minimum Rank KOMJEN to access Boss Desk!");

        if(isnull(inputtext)) return ShowPlayerDialog(playerid, DIALOG_RANK_SET_POLISI, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Manage Rank", \
        "Error: Cannot be empty!\
        \nPlease select a rank to assign (enter number only):\
        \n1. BRIPDA\
        \n2. BRIPTU\
        \n3. BRIPKA\
        \n4. AIPDA\
        \n5. AIPTU\
        \n6. IPDA\
        \n7. IPTU\
        \n8. AKP\
        \n9. KOMPOL\
        \n10. AKPB\
        \n11. KOMBES\
        \n12. BRIGJEN\
        \n13. IRJEN\
        \n14. KOMJEN\
        \n15. JENDPOL", "Set", "Cancel");

        if(!IsNumeric(inputtext)) return ShowPlayerDialog(playerid, DIALOG_RANK_SET_POLISI, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Manage Rank", \
        "Error: Only numbers allowed!\
        \nPlease select a rank to assign (enter number only):\
        \n1. BRIPDA\
        \n2. BRIPTU\
        \n3. BRIPKA\
        \n4. AIPDA\
        \n5. AIPTU\
        \n6. IPDA\
        \n7. IPTU\
        \n8. AKP\
        \n9. KOMPOL\
        \n10. AKPB\
        \n11. KOMBES\
        \n12. BRIGJEN\
        \n13. IRJEN\
        \n14. KOMJEN\
        \n15. JENDPOL", "Set", "Cancel");

        if(strval(inputtext) < 1 || strval(inputtext) > AccountData[playerid][pFactionRank]) return ShowPlayerDialog(playerid, DIALOG_RANK_SET_POLISI, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Manage Rank", \
        "Error: Cannot be less than 1 or higher than your rank!\
        \nPlease select a rank to assign (enter number only):\
        \n1. BRIPDA\
        \n2. BRIPTU\
        \n3. BRIPKA\
        \n4. AIPDA\
        \n5. AIPTU\
        \n6. IPDA\
        \n7. IPTU\
        \n8. AKP\
        \n9. KOMPOL\
        \n10. AKPB\
        \n11. KOMBES\
        \n12. BRIGJEN\
        \n13. IRJEN\
        \n14. KOMJEN\
        \n15. JENDPOL", "Set", "Cancel");

        new affah[200];
        mysql_format(g_SQL, affah, sizeof(affah), "UPDATE `player_characters` SET `Char_FactionRank`=%d WHERE `pID`=%d", strval(inputtext), AccountData[playerid][pTempSQLFactMemberID]);
        mysql_tquery(g_SQL, affah);

        foreach(new i : Player)
        {
            if(IsPlayerConnected(i) && AccountData[i][IsLoggedIn] && AccountData[playerid][pTempSQLFactMemberID] == AccountData[i][pID])
            {
                AccountData[i][pFactionRank] = strval(inputtext);
                ShowTDN(i, NOTIFICATION_INFO, "Your faction rank has been changed");
            }
        }
        ShowTDN(playerid, NOTIFICATION_SUKSES, "You have successfully changed the faction rank of that player");
    }
    else if(dialogid == DIALOG_DEPOSIT_POLICE)
    {
        if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "You have cancelled the selection");
        if(AccountData[playerid][pFaction] != FACTION_POLISI) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not a Police member!");
        if(AccountData[playerid][pFactionRank] < 13) return ShowTDN(playerid, NOTIFICATION_ERROR, "Minimum rank IRJEN to access desk!");
        new depocash = strval(inputtext), frmtmny[128];
        if(depocash > AccountData[playerid][pMoney]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have that much money!");
        if(depocash < 1) return ShowTDN(playerid, NOTIFICATION_ERROR, "You cannot deposit less than $1!");
        TakeMoney(playerid, depocash);
        PoliceMoneyVault += depocash;
        mysql_format(g_SQL, frmtmny, sizeof(frmtmny), "UPDATE `stuffs` SET `policemoneyvault` = %d WHERE `ID` = 0", PoliceMoneyVault);
        mysql_tquery(g_SQL, frmtmny);
        ShowTDN(playerid, NOTIFICATION_SUKSES, sprintf("You have successfully deposited %s to Nexus City Police", FormatMoney(depocash)));
    }
    else if(dialogid == DIALOG_WITHDRAW_POLICE)
    {
        if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "You have cancelled the selection");
        if(AccountData[playerid][pFaction] != FACTION_POLISI) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not a Police member!");
        if(AccountData[playerid][pFactionRank] < 13) return ShowTDN(playerid, NOTIFICATION_ERROR, "Minimum rank IRJEN to access desk!");
        new withdrawcash = strval(inputtext), frmtmny[128];
        if(withdrawcash > PoliceMoneyVault) return ShowTDN(playerid, NOTIFICATION_ERROR, "The company doesn't have that much money!");
        if(withdrawcash < 1) return ShowTDN(playerid, NOTIFICATION_ERROR, "You cannot withdraw less than $1!");
        PoliceMoneyVault -= withdrawcash;
        GiveMoney(playerid, withdrawcash);

        mysql_format(g_SQL, frmtmny, sizeof(frmtmny), "UPDATE `stuffs` SET `policemoneyvault` = %d WHERE `ID` = 0", PoliceMoneyVault);
        mysql_tquery(g_SQL, frmtmny);

        AddFMoneyLog(AccountData[playerid][pName], AccountData[playerid][pUCP], withdrawcash, "Police");

        ShowTDN(playerid, NOTIFICATION_SUKSES, sprintf("You have successfully withdrawn %s from Nexus City Police", FormatMoney(withdrawcash)));
    }
    else if(dialogid == DIALOG_POLVAULT)
    {
        if(!response) 
        {
            AccountData[playerid][menuShowed] = false;
            return 1;
        }

        if(AccountData[playerid][pFaction] != FACTION_POLISI) 
        {
            AccountData[playerid][menuShowed] = false;   
            return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not a Police member!");
        }
        switch(listitem)
        {
            case 0: //deposit
            {
                FactionBrankas[playerid][factionBrankasID] = 0;
                FactionBrankas[playerid][factionBrankasTemp] = EOS;
                FactionBrankas[playerid][factionBrankasModel] = 0;
                FactionBrankas[playerid][factionBrankasQuant] = 0;

                new str[1218], amounts, itemname[32], tss[125];
                format(str, sizeof(str), "Item Name\tQuantity\tWeight (-/-)\n");
                mysql_format(g_SQL, tss, sizeof(tss), "SELECT * FROM `inventory` WHERE `ID`=%d", AccountData[playerid][pID]);
                mysql_query(g_SQL, tss);
                new rows = cache_num_rows();
                if(rows)
                {
                    for(new x; x < rows; ++x)
                    {
                        cache_get_value_name(x, "invItem", itemname);
                        cache_get_value_name_int(x, "invQuantity", amounts);

                        format(str, sizeof(str), "%s"RED"%s\t%d\t-\n", str, itemname, amounts);
                    }
                    ShowPlayerDialog(playerid, DIALOG_POLVAULT_DEPOSIT, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Evidence Storage", str, "Select", "Cancel");
                }
                else 
                {
                    AccountData[playerid][menuShowed] = false;
                    PlayerPlaySound(playerid, 5206, 0.0, 0.0, 0.0);
                    return ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, ""TCRP"Nexus City "WHITE"- Evidence Storage",
                    "You don't have any items to store!", "Close", "");
                }
            }
            case 1: //withdraw
            {
                if(AccountData[playerid][pFactionRank] < 14) return ShowTDN(playerid, NOTIFICATION_ERROR, "Minimum rank KOMJEN to take items from the vault");

                new str[4036], amounts, itemname[64];
                format(str, sizeof(str), "Item Name\tQuantity\tWeight (-/-)\n");
                mysql_query(g_SQL, "SELECT * FROM `polisi_brankas` WHERE `PID`=0");
                if(cache_num_rows() > 0)
                {
                    for(new x; x < cache_num_rows(); ++x)
                    {
                        cache_get_value_name(x, "Item", itemname);
                        cache_get_value_name_int(x, "Quantity", amounts);

                        format(str, sizeof(str), "%s"RED"%s\t%d\t-\n", str, itemname, amounts);
                    }
                    ShowPlayerDialog(playerid, DIALOG_POLVAULT_WITHDRAW, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Evidence Storage", str, "Select", "Cancel");
                }
                else 
                {
                    AccountData[playerid][menuShowed] = false;
                    PlayerPlaySound(playerid, 5206, 0.0, 0.0, 0.0);
                    return ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, ""TCRP"Nexus City "WHITE"- Evidence Storage",
                    "There is no evidence currently!", "Close", "");
                }
            }
        }
    }
    else if(dialogid == DIALOG_POLVAULT_DEPOSIT)
    {
        if(!response)
        {
            BrankasLastUse[playerid] = 0;
            AccountData[playerid][menuShowed] = false;
            return ShowTDN(playerid, NOTIFICATION_INFO, "You have cancelled the selection");
        }

        if(listitem == -1)
        {
            AccountData[playerid][menuShowed] = false;
            return ShowTDN(playerid, NOTIFICATION_ERROR, "You haven't selected an item!");
        }

        new tss[128];
        mysql_format(g_SQL, tss, sizeof(tss), "SELECT * FROM `inventory` WHERE `ID`=%d", AccountData[playerid][pID]);
        mysql_query(g_SQL, tss);
        if(cache_num_rows() > 0)
        {
            cache_get_value_name(listitem, "invItem", FactionBrankas[playerid][factionBrankasTemp]);
            cache_get_value_name_int(listitem, "invModel", FactionBrankas[playerid][factionBrankasModel]);
            cache_get_value_name_int(listitem, "invQuantity", FactionBrankas[playerid][factionBrankasQuant]);

            new shstr[528];
            format(shstr, sizeof(shstr), "You are about to store item:\nName: "RED"%s\nQuantity in bag: %d\nPlease enter how many items you want to store:", FactionBrankas[playerid][factionBrankasTemp], FactionBrankas[playerid][factionBrankasQuant]);
            ShowPlayerDialog(playerid, DIALOG_POLVAULT_IN, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Evidence Storage",
            shstr, "Input", "Cancel");
        }
    }
    else if(dialogid == DIALOG_POLVAULT_IN)
    {
        if(GetTickCount() - BrankasLastUse[playerid] < 2000)
        {
            AccountData[playerid][menuShowed] = false;
            ShowTDN(playerid, NOTIFICATION_ERROR, "Please wait a moment!");
            return 1;
        }
        BrankasLastUse[playerid] = GetTickCount();
        if(!response)
        {
            BrankasLastUse[playerid] = 0;
            AccountData[playerid][menuShowed] = false;
            return ShowTDN(playerid, NOTIFICATION_INFO, "You have cancelled the selection");
        }

        new shstr[512];
        if(isnull(inputtext))
        {
            AccountData[playerid][menuShowed] = true;
            format(shstr, sizeof(shstr), "You are about to store item:\nName: "RED"%s\nQuantity in bag: %d\nCannot be empty!\nPlease enter how many items you want to store:", FactionBrankas[playerid][factionBrankasTemp], FactionBrankas[playerid][factionBrankasQuant]);
            ShowPlayerDialog(playerid, DIALOG_POLVAULT_IN, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Evidence Storage",
            shstr, "Input", "Cancel");
            return 1;
        }
        
        if(!IsNumeric(inputtext))
        {
            AccountData[playerid][menuShowed] = true;
            format(shstr, sizeof(shstr), "You are about to store item:\nName: "RED"%s\nQuantity in bag: %d\nOnly numbers allowed!\nPlease enter how many items you want to store:", FactionBrankas[playerid][factionBrankasTemp], FactionBrankas[playerid][factionBrankasQuant]);
            ShowPlayerDialog(playerid, DIALOG_POLVAULT_IN, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Evidence Storage",
            shstr, "Input", "Cancel");
            return 1;
        }

        if(strval(inputtext) < 1 || strval(inputtext) > FactionBrankas[playerid][factionBrankasQuant])
        {
            AccountData[playerid][menuShowed] = true;
            format(shstr, sizeof(shstr), "You are about to store item:\nName: "RED"%s\nQuantity in bag: %d\nInvalid quantity!\nPlease enter how many items you want to store:", FactionBrankas[playerid][factionBrankasTemp], FactionBrankas[playerid][factionBrankasQuant]);
            ShowPlayerDialog(playerid, DIALOG_POLVAULT_IN, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Evidence Storage",
            shstr, "Input", "Cancel");
            return 1;
        }

        new quantity = strval(inputtext);
        Inventory_Remove(playerid, FactionBrankas[playerid][factionBrankasTemp], quantity);
        ShowItemBox(playerid, sprintf("Removed %dx", quantity), FactionBrankas[playerid][factionBrankasTemp], FactionBrankas[playerid][factionBrankasModel]);

        new invstr[1028];
        mysql_format(g_SQL, shstr, sizeof(shstr), "SELECT * FROM `polisi_brankas` WHERE `PID`=0 AND `Item` = '%s'", FactionBrankas[playerid][factionBrankasTemp]);
        mysql_query(g_SQL, shstr);

        static frmtx[178];
        format(frmtx, sizeof(frmtx), "POLICE - Storing "RED"%s with Quantity %d", FactionBrankas[playerid][factionBrankasTemp], quantity);
        AddFMoneyLog(AccountData[playerid][pName], AccountData[playerid][pUCP], quantity, frmtx);

        new rows = cache_num_rows();
        if(rows > 0)
        {
            mysql_format(g_SQL, invstr, sizeof(invstr), "UPDATE `polisi_brankas` SET `Quantity` = `Quantity` + %d WHERE `PID`=0 AND `Item`='%s'", quantity, FactionBrankas[playerid][factionBrankasTemp]);
            mysql_tquery(g_SQL, invstr, "OnPolisiDeposit", "i", playerid);
        }
        else 
        {
            mysql_format(g_SQL, invstr, sizeof(invstr), "INSERT INTO `polisi_brankas` SET `PID`=0, `Item`='%s', `Model`=%d, `Quantity`=%d", FactionBrankas[playerid][factionBrankasTemp], FactionBrankas[playerid][factionBrankasModel], quantity);
            mysql_tquery(g_SQL, invstr, "OnBengkelDeposit", "i", playerid);
        }
        AccountData[playerid][menuShowed] = false;
    }
    else if(dialogid == DIALOG_POLVAULT_WITHDRAW)
    {
        if(!response)
        {
            AccountData[playerid][menuShowed] = false;
            return ShowTDN(playerid, NOTIFICATION_INFO, "You have cancelled the selection");
        }

        if(listitem == -1)
        {
            AccountData[playerid][menuShowed] = false;
            return ShowTDN(playerid, NOTIFICATION_ERROR, "You haven't selected an item!");
        }

        new shstr[1218];
        mysql_query(g_SQL, "SELECT * FROM `polisi_brankas` WHERE `PID`=0");
        if(cache_num_rows() > 0)
        {
            cache_get_value_name_int(listitem, "ID", FactionBrankas[playerid][factionBrankasID]);
            cache_get_value_name(listitem, "Item", FactionBrankas[playerid][factionBrankasTemp]);
            cache_get_value_name_int(listitem, "Model", FactionBrankas[playerid][factionBrankasModel]);
            cache_get_value_name_int(listitem, "Quantity", FactionBrankas[playerid][factionBrankasQuant]);

            format(shstr, sizeof(shstr), "You are about to take item:\nName: %s\nQuantity stored: %d\nPlease enter how many you want to take:", FactionBrankas[playerid][factionBrankasTemp], FactionBrankas[playerid][factionBrankasQuant]);
            ShowPlayerDialog(playerid, DIALOG_POLVAULT_OUT, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Evidence Storage",
            shstr, "Input", "Cancel");
        }
        else 
        {
            AccountData[playerid][menuShowed] = false;
            ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, ""TCRP"Nexus City "WHITE"- Evidence Storage",
            "This vault is empty!", "Close", "");
        }
    }
    else if(dialogid == DIALOG_POLVAULT_OUT)
    {
        if(!response)
        {
            AccountData[playerid][menuShowed] = false;
            return 1;
        }

        new shstr[512];
        if(isnull(inputtext))
        {
            AccountData[playerid][menuShowed] = true;
            format(shstr, sizeof(shstr), "You are about to take item:\nName: %s\nQuantity stored: %d\nCannot be empty!\nPlease enter how many you want to take:", FactionBrankas[playerid][factionBrankasTemp], FactionBrankas[playerid][factionBrankasQuant]);
            ShowPlayerDialog(playerid, DIALOG_POLVAULT_OUT, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Evidence Storage",
            shstr, "Input", "Cancel");
            return 1;
        }

        if(!IsNumeric(inputtext))
        {
            AccountData[playerid][menuShowed] = true;
            format(shstr, sizeof(shstr), "You are about to take item:\nName: %s\nQuantity stored: %d\nOnly numbers allowed!\nPlease enter how many you want to take:", FactionBrankas[playerid][factionBrankasTemp], FactionBrankas[playerid][factionBrankasQuant]);
            ShowPlayerDialog(playerid, DIALOG_POLVAULT_OUT, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Evidence Storage",
            shstr, "Input", "Cancel");
            return 1;
        }

        if(strval(inputtext) < 1 || strval(inputtext) > FactionBrankas[playerid][factionBrankasQuant])
        {
            AccountData[playerid][menuShowed] = true;
            format(shstr, sizeof(shstr), "You are about to take item:\nName: %s\nQuantity stored: %d\nInvalid quantity!\nPlease enter how many you want to take:", FactionBrankas[playerid][factionBrankasTemp], FactionBrankas[playerid][factionBrankasQuant]);
            ShowPlayerDialog(playerid, DIALOG_POLVAULT_OUT, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Evidence Storage",
            shstr, "Input", "Cancel");
            return 1;
        }

        new quantity = strval(inputtext), jts[150];

        if(GetTotalWeightFloat(playerid) >= 50) return ShowTDN(playerid, NOTIFICATION_ERROR, "Your inventory is full!"), AccountData[playerid][menuShowed] = false;

        FactionBrankas[playerid][factionBrankasQuant] -= quantity;
        if(FactionBrankas[playerid][factionBrankasQuant] > 0)
        {
            mysql_format(g_SQL, jts, sizeof(jts), "UPDATE `polisi_brankas` SET `Quantity`=%d WHERE `ID`=%d", FactionBrankas[playerid][factionBrankasQuant], FactionBrankas[playerid][factionBrankasID]);
            mysql_tquery(g_SQL, jts);
        }
        else 
        {
            mysql_format(g_SQL, jts, sizeof(jts), "DELETE FROM `polisi_brankas` WHERE `ID`=%d", FactionBrankas[playerid][factionBrankasID]);
            mysql_tquery(g_SQL, jts);
        }
        Inventory_Add(playerid, FactionBrankas[playerid][factionBrankasTemp], FactionBrankas[playerid][factionBrankasModel], quantity);
        ShowItemBox(playerid, sprintf("Received %dx", quantity), FactionBrankas[playerid][factionBrankasTemp], FactionBrankas[playerid][factionBrankasModel]);

        static frmtx[178];
        format(frmtx, sizeof(frmtx), "POLICE - Taking %s with Quantity %d", FactionBrankas[playerid][factionBrankasTemp], quantity);
        AddFMoneyLog(AccountData[playerid][pName], AccountData[playerid][pUCP], quantity, frmtx);
    
        FactionBrankas[playerid][factionBrankasID] = 0;
        FactionBrankas[playerid][factionBrankasTemp] = EOS;
        FactionBrankas[playerid][factionBrankasModel] = 0;
        FactionBrankas[playerid][factionBrankasQuant] = 0;
        AccountData[playerid][menuShowed] = false;
    }
    else if(dialogid == DIALOG_POLICE_HELI_GARAGE)
    {
        if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "You have cancelled the selection!");
        if(AccountData[playerid][pFaction] != FACTION_POLISI) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not a Police member!");
        if(AccountData[playerid][pInjured]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are unconscious!");
        switch(listitem)
        {
            case 0:// Take Out Vehicle
            {
                if(CountPlayerFactVehInGarage(playerid, 8) < 1) return ShowTDN(playerid, NOTIFICATION_WARNING, "You don't have any vehicles stored in this garage!");

                new id, count = CountPlayerFactVehInGarage(playerid, 8), list[596];
                format(list,sizeof(list),"No\tVehicle Model\tLicense Plate\n");
                for(new itt = 0; itt < count; itt++)
                {
                    id = GetVehicleIDStoredFactGarage(playerid, itt, 8);
                    if(itt == count)
                    {
                        format(list, sizeof(list), "%s%d\t%s\t%s", list, itt+1, GetVehicleModelName(PlayerVehicle[id][pVehModelID]), PlayerVehicle[id][pVehPlate]);
                    } else format(list, sizeof(list), "%s%d\t%s\t%s\n", list, itt+1, GetVehicleModelName(PlayerVehicle[id][pVehModelID]), PlayerVehicle[id][pVehPlate]);
                }
                ShowPlayerDialog(playerid, DIALOG_POLICE_HELI_GARAGE_OUT, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Polda Garage", list, "Select", "Cancel");
            }
            case 1:// Store Vehicle
            {
                new carid = -1, bool: foundnearby = false;
                if((carid = Vehicle_Nearest(playerid, 10.0)) != -1)
                {
                    if(PlayerVehicle[carid][pVehOwnerID] != AccountData[playerid][pID]) return ShowTDN(playerid, NOTIFICATION_ERROR, "This vehicle is not yours!");
                    if(PlayerVehicle[carid][pVehRental] > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Rental vehicles cannot be stored in Faction garage!");
                    if(PlayerVehicle[carid][pVehFaction] != FACTION_POLISI) return ShowTDN(playerid, NOTIFICATION_ERROR, "That vehicle is not a Police vehicle!");
                    Vehicle_GetStatus(carid);
                    PlayerVehicle[carid][pVehFactStored] = 8;

                    foundnearby = true;

                    if(IsValidVehicle(PlayerVehicle[carid][pVehPhysic]))
                    {
                        DisableVehicleSpeedCap(PlayerVehicle[carid][pVehPhysic]);
                        SetVehicleNeonLights(PlayerVehicle[carid][pVehPhysic], false, PlayerVehicle[carid][pVehNeon], 0);

                        DestroyVehicle(PlayerVehicle[carid][pVehPhysic]);
                        PlayerVehicle[carid][pVehPhysic] = INVALID_VEHICLE_ID;
                    }
                }
                if(!foundnearby) return ShowTDN(playerid, NOTIFICATION_ERROR, "There is no Nexus City Police vehicle belonging to you nearby!");
            }
            case 2:// Buy Vehicle
            {
                ShowPlayerDialog(playerid, DIALOG_POLICE_HELI_BUY, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Polda Garage",
                "Model\tPrice\ 
                \nMaverick\t$15000", "Select", "Cancel");
            }
            case 3:// Delete Vehicle
            {
                new frmtdel[151];
                mysql_format(g_SQL, frmtdel, sizeof(frmtdel), "SELECT * FROM `player_vehicles` WHERE `PVeh_Faction` = 1 AND `PVeh_OwnerID` = %d", AccountData[playerid][pID]);
                mysql_query(g_SQL, frmtdel);

                new rows = cache_num_rows();
                if(rows)
                {
                    new list[522], hkvid, hkvmod;

                    format(list, sizeof(list), "Database ID\tModel\n");
                    for(new i; i < rows; ++i)
                    {
                        cache_get_value_name_int(i, "id", hkvid);
                        cache_get_value_name_int(i, "PVeh_ModelID", hkvmod);

                        format(list, sizeof(list), "%s%d\t%s\n", list, hkvid, GetVehicleModelName(hkvmod));
                    }
                    ShowPlayerDialog(playerid, DIALOG_POLICE_GARAGE_DEL, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Delete Vehicle", list, "Delete", "Cancel");
                }
                else 
                {
                    PlayerPlaySound(playerid, 5206, 0.0, 0.0, 0.0);
                    return ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, ""TCRP"Nexus City "WHITE"- Delete Vehicle", "You don't have any Police vehicles!", "Close", "");
                }
            }
        }
    }
    else if(dialogid == DIALOG_POLICE_HELI_BUY)
    {
        if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "You have cancelled the selection");
        if(AccountData[playerid][pFaction] != FACTION_POLISI) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not a Police member!");
        if(!IsPlayerInDynamicArea(playerid, PoliceStuff[PoldaHelipad])) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not at the Polda Helipad!");

        // new count = 0;
        // foreach(new carid : PvtVehicles)
        // {
        //     if(PlayerVehicle[carid][pVehExists] && PlayerVehicle[carid][pVehOwnerID] == AccountData[playerid][pID])
        //         count ++;
        // }
        // if(count >= GetPlayerVehicleLimit(playerid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Your vehicle slots are full!");

        switch(listitem)
        {
            case 0: //maverick
            {
                if(AccountData[playerid][pMoney] < 15000) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have enough money!");
                TakeMoney(playerid, 15000);
              //  VehicleFaction_Create(playerid, 497, FACTION_POLISI, 1438.036865, -1805.200561, 41.438545, 264.86, 36, 36, 15000);
                ShowTDN(playerid, NOTIFICATION_SUKSES, "Purchase successful!");
            }
        }
    }
    else if(dialogid == DIALOG_POLICE_HELI_GARAGE_OUT)
    {
        if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "You have cancelled the selection");
        if(AccountData[playerid][pFaction] != FACTION_POLISI) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not a Police member!");
        if(listitem == -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "You haven't selected a vehicle to take out!");

        new id = GetVehicleIDStoredFactGarage(playerid, listitem, 8);
        if(id == -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "You haven't selected a vehicle to take out!");

        if(!IsPlayerInDynamicArea(playerid, PoliceStuff[PoldaHelipad])) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not at the Polda Helipad!");
        if(PlayerVehicle[id][pVehOwnerID] != AccountData[playerid][pID]) return ShowTDN(playerid, NOTIFICATION_ERROR, "This vehicle is not yours!");
        PlayerVehicle[id][pVehParked] = -1;
        PlayerVehicle[id][pVehHouseGarage] = -1;
        PlayerVehicle[id][pVehHelipadGarage] = -1;
        PlayerVehicle[id][pVehFamiliesGarage] = -1;
        PlayerVehicle[id][pVehFactStored] = -1;

        PlayerVehicle[id][pVehWorld] = GetPlayerVirtualWorld(playerid);
        PlayerVehicle[id][pVehInterior] = GetPlayerInterior(playerid);

        if(PlayerVehicle[id][pVehLocked])
            PlayerVehicle[id][pVehLocked] = false;

        PlayerVehicle[id][pVehPos][0] = 675.5129;
        PlayerVehicle[id][pVehPos][1] = -1509.8757;
        PlayerVehicle[id][pVehPos][2] = 30.5265;
        PlayerVehicle[id][pVehPos][3] = 263.4117;

        OnPlayerVehicleRespawn(id);

        SetTimerEx("ForcedPlayerHopInVehicle", 1500, false, "idd", playerid, PlayerVehicle[id][pVehPhysic], 0);
    }
    else if(dialogid == DIALOG_POLICE_GARAGE)
    {
        if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "You have cancelled the selection!");
        if(AccountData[playerid][pFaction] != FACTION_POLISI) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not a Police member!");
        if(AccountData[playerid][pInjured]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are unconscious!");
        switch(listitem)
        {
            case 0:// Take Out Vehicle
            {
                if(CountPlayerFactVehInGarage(playerid, 9) < 1) return ShowTDN(playerid, NOTIFICATION_WARNING, "You don't have any vehicles stored in this garage!");

                new id, count = CountPlayerFactVehInGarage(playerid, 9), list[596];
                format(list,sizeof(list),"No\tVehicle Model\tLicense Plate\n");
                for(new itt = 0; itt < count; itt++)
                {
                    id = GetVehicleIDStoredFactGarage(playerid, itt, 9);
                    if(itt == count)
                    {
                        format(list, sizeof(list), "%s%d\t%s\t%s", list, itt+1, GetVehicleModelName(PlayerVehicle[id][pVehModelID]), PlayerVehicle[id][pVehPlate]);
                    } else format(list, sizeof(list), "%s%d\t%s\t%s\n", list, itt+1, GetVehicleModelName(PlayerVehicle[id][pVehModelID]), PlayerVehicle[id][pVehPlate]);
                }
                ShowPlayerDialog(playerid, DIALOG_POLICE_GARAGE_OUT, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Polda Garage", list, "Select", "Cancel");
            }
            case 1:// Store Vehicle
            {
                new carid = -1, bool: foundnearby = false;
                if((carid = Vehicle_Nearest(playerid, 10.0)) != -1)
                {
                    if(PlayerVehicle[carid][pVehOwnerID] != AccountData[playerid][pID]) return ShowTDN(playerid, NOTIFICATION_ERROR, "This vehicle is not yours!");
                    if(PlayerVehicle[carid][pVehRental] > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Rental vehicles cannot be stored in Faction garage!");
                    if(PlayerVehicle[carid][pVehFaction] != FACTION_POLISI) return ShowTDN(playerid, NOTIFICATION_ERROR, "That vehicle is not a Police vehicle!");
                    Vehicle_GetStatus(carid);
                    PlayerVehicle[carid][pVehFactStored] = 9;

                    foundnearby = true;

                    if(IsValidVehicle(PlayerVehicle[carid][pVehPhysic]))
                    {
                        DisableVehicleSpeedCap(PlayerVehicle[carid][pVehPhysic]);
                        SetVehicleNeonLights(PlayerVehicle[carid][pVehPhysic], false, PlayerVehicle[carid][pVehNeon], 0);

                        DestroyVehicle(PlayerVehicle[carid][pVehPhysic]);
                        PlayerVehicle[carid][pVehPhysic] = INVALID_VEHICLE_ID;
                    }
                }
                if(!foundnearby) return ShowTDN(playerid, NOTIFICATION_ERROR, "There is no Nexus City Police vehicle belonging to you nearby!");
            }
            case 2:// Buy Vehicle
            {
                ShowPlayerDialog(playerid, DIALOG_POLICE_GARAGE_BUY, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Buy Vehicle",
                "Model\tPrice\
                \nSultan Sabhara\t$5000\
                \n"GRAY"Cheetah Speed Hunter\t"GRAY"$20000\
                \nBullet Speed Hunter\t$20000\
                \n"GRAY"Sanchez Sabhara\t"GRAY"$4000\
                \nFBI Rancher\t$6000\
                \n"GRAY"Prison Van\t"GRAY"$8000\
                \nHPV 1000\t$4000\
                \n"GRAY"Patrol Car\t"GRAY"$5000\
                \nBarracuda\t$10000\
                \n"GRAY"Insurgent\t"GRAY"$7000", "Buy", "Cancel");
            }
            case 3:// Delete Vehicle
            {
                new frmtdel[151];
                mysql_format(g_SQL, frmtdel, sizeof(frmtdel), "SELECT * FROM `player_vehicles` WHERE `PVeh_Faction` = 1 AND `PVeh_OwnerID` = %d", AccountData[playerid][pID]);
                mysql_query(g_SQL, frmtdel);

                new rows = cache_num_rows();
                if(rows)
                {
                    new list[522], hkvid, hkvmod;

                    format(list, sizeof(list), "Database ID\tModel\n");
                    for(new i; i < rows; ++i)
                    {
                        cache_get_value_name_int(i, "id", hkvid);
                        cache_get_value_name_int(i, "PVeh_ModelID", hkvmod);

                        format(list, sizeof(list), "%s%d\t%s\n", list, hkvid, GetVehicleModelName(hkvmod));
                    }
                    ShowPlayerDialog(playerid, DIALOG_POLICE_GARAGE_DEL, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Delete Vehicle", list, "Delete", "Cancel");
                }
                else 
                {
                    PlayerPlaySound(playerid, 5206, 0.0, 0.0, 0.0);
                    return ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, ""TCRP"Nexus City "WHITE"- Delete Vehicle", "You don't have any Police vehicles!", "Close", "");
                }
            }
        }
    }
    else if(dialogid == DIALOG_POLICE_GARAGE_BUY)
    {
        if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "You have cancelled the selection");
        if(AccountData[playerid][pFaction] != FACTION_POLISI) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not a Police member!");
        if(!IsPlayerInDynamicArea(playerid, PoliceStuff[PoldaGarage])) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not at the Polda Garage!");

        // new count = 0;
        // foreach(new carid : PvtVehicles)
        // {
        //     if(PlayerVehicle[carid][pVehExists] && PlayerVehicle[carid][pVehOwnerID] == AccountData[playerid][pID])
        //         count ++;
        // }
        // if(count >= GetPlayerVehicleLimit(playerid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Your vehicle slots are full!");

        switch(listitem)
        {
            case 0: //sultan sabhara
            {
                if(AccountData[playerid][pMoney] < 5000) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have enough money!");
                TakeMoney(playerid, 5000);
                //VehicleFaction_Create(playerid, 560, FACTION_POLISI, PoliceStuff[PoldaSpawnPOS][0], PoliceStuff[PoldaSpawnPOS][1], PoliceStuff[PoldaSpawnPOS][2], PoliceStuff[PoldaSpawnPOS][3], 36, 36, 5000);
                ShowTDN(playerid, NOTIFICATION_SUKSES, "Purchase successful!");
            }
            case 1: // Cheetah Speed Hunter
            {   
                if(AccountData[playerid][pMoney] < 20000) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have enough money!");
                TakeMoney(playerid, 20000);
               // VehicleFaction_Create(playerid, 415, FACTION_POLISI, PoliceStuff[PoldaSpawnPOS][0], PoliceStuff[PoldaSpawnPOS][1], PoliceStuff[PoldaSpawnPOS][2], PoliceStuff[PoldaSpawnPOS][3], 1, 2, 20000);
                ShowTDN(playerid, NOTIFICATION_SUKSES, "Purchase successful!");
            }
            case 2: // Bullet Speed Hunter
            {
                if(AccountData[playerid][pMoney] < 20000) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have enough money!");
                TakeMoney(playerid, 20000);
                //VehicleFaction_Create(playerid, 541, FACTION_POLISI, PoliceStuff[PoldaSpawnPOS][0], PoliceStuff[PoldaSpawnPOS][1], PoliceStuff[PoldaSpawnPOS][2], PoliceStuff[PoldaSpawnPOS][3], 0, 0, 20000);
                ShowTDN(playerid, NOTIFICATION_SUKSES, "Purchase successful!");
            }
            case 3: //sanchez sabhara
            {
                if(AccountData[playerid][pMoney] < 4000) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have enough money!");
                TakeMoney(playerid, 4000);
                //VehicleFaction_Create(playerid, 468, FACTION_POLISI, PoliceStuff[PoldaSpawnPOS][0], PoliceStuff[PoldaSpawnPOS][1], PoliceStuff[PoldaSpawnPOS][2], PoliceStuff[PoldaSpawnPOS][3], 36, 36, 4000);
                ShowTDN(playerid, NOTIFICATION_SUKSES, "Purchase successful!");
            }
            case 4: // FBI Rancher
            {
                if(AccountData[playerid][pMoney] < 6000) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have enough money!");
                TakeMoney(playerid, 6000);
                //VehicleFaction_Create(playerid, 490, FACTION_POLISI, PoliceStuff[PoldaSpawnPOS][0], PoliceStuff[PoldaSpawnPOS][1], PoliceStuff[PoldaSpawnPOS][2], PoliceStuff[PoldaSpawnPOS][3], 36, 36, 6000);
                ShowTDN(playerid, NOTIFICATION_SUKSES, "Purchase successful!");
            }
            case 5: //Prison Van
            {
                if(AccountData[playerid][pMoney] < 8000) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have enough money!");
                TakeMoney(playerid, 8000);
                //VehicleFaction_Create(playerid, 427, FACTION_POLISI, PoliceStuff[PoldaSpawnPOS][0], PoliceStuff[PoldaSpawnPOS][1], PoliceStuff[PoldaSpawnPOS][2], PoliceStuff[PoldaSpawnPOS][3], 36, 36, 8000);
                ShowTDN(playerid, NOTIFICATION_SUKSES, "Purchase successful!");
            }
            case 6: //HPV 1000
            {
                if(AccountData[playerid][pMoney] < 4000) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have enough money!");
                TakeMoney(playerid, 4000);
               // VehicleFaction_Create(playerid, 523, FACTION_POLISI, PoliceStuff[PoldaSpawnPOS][0], PoliceStuff[PoldaSpawnPOS][1], PoliceStuff[PoldaSpawnPOS][2], PoliceStuff[PoldaSpawnPOS][3], 36, 36, 4000);
                ShowTDN(playerid, NOTIFICATION_SUKSES, "Purchase successful!");
            }
            case 7: //Patrol Car
            {
                if(AccountData[playerid][pMoney] < 5000) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have enough money!");
                TakeMoney(playerid, 5000);
               // VehicleFaction_Create(playerid, 426, FACTION_POLISI, PoliceStuff[PoldaSpawnPOS][0], PoliceStuff[PoldaSpawnPOS][1], PoliceStuff[PoldaSpawnPOS][2], PoliceStuff[PoldaSpawnPOS][3], 36, 36, 5000);
                ShowTDN(playerid, NOTIFICATION_SUKSES, "Purchase successful!");
            }
            case 8: //Barracuda
            {
                if(AccountData[playerid][pMoney] < 10000) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have enough money!");
                TakeMoney(playerid, 10000);
               // VehicleFaction_Create(playerid, 601, FACTION_POLISI, PoliceStuff[PoldaSpawnPOS][0], PoliceStuff[PoldaSpawnPOS][1], PoliceStuff[PoldaSpawnPOS][2], PoliceStuff[PoldaSpawnPOS][3], 36, 36, 10000);
                ShowTDN(playerid, NOTIFICATION_SUKSES, "Purchase successful!");
            }
            case 9: //Insurgent
            {
                if(AccountData[playerid][pMoney] < 7000) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have enough money!");
                TakeMoney(playerid, 7000);
               // VehicleFaction_Create(playerid, 528, FACTION_POLISI, PoliceStuff[PoldaSpawnPOS][0], PoliceStuff[PoldaSpawnPOS][1], PoliceStuff[PoldaSpawnPOS][2], PoliceStuff[PoldaSpawnPOS][3], 36, 36, 7000);
                ShowTDN(playerid, NOTIFICATION_SUKSES, "Purchase successful!");
            }
        }
    }
    else if(dialogid == DIALOG_FEDERAL_GARAGE_BUY)
    {
        if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "You have cancelled the selection");
        if(AccountData[playerid][pFaction] != FACTION_POLISI) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not a Police member!");
        if(!IsPlayerInDynamicArea(playerid, PoliceStuff[FederalGarage])) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not at the Federal Garage!");

        // new count = 0;
        // foreach(new carid : PvtVehicles)
        // {
        //     if(PlayerVehicle[carid][pVehExists] && PlayerVehicle[carid][pVehOwnerID] == AccountData[playerid][pID])
        //         count ++;
        // }
        // if(count >= GetPlayerVehicleLimit(playerid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Your vehicle slots are full!");

        switch(listitem)
        {
            case 0: //sultan sabhara
            {
                if(AccountData[playerid][pMoney] < 5000) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have enough money!");
                TakeMoney(playerid, 5000);
                //VehicleFaction_Create(playerid, 560, FACTION_POLISI, PoliceStuff[FederalSpawnPOS][0], PoliceStuff[FederalSpawnPOS][1], PoliceStuff[FederalSpawnPOS][2], PoliceStuff[FederalSpawnPOS][3], 36, 36, 5000);
                ShowTDN(playerid, NOTIFICATION_SUKSES, "Purchase successful!");
            }
            case 1: // Cheetah Speed Hunter
            {
                if(AccountData[playerid][pMoney] < 20000) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have enough money!");
                TakeMoney(playerid, 20000);
               // VehicleFaction_Create(playerid, 415, FACTION_POLISI, PoliceStuff[FederalSpawnPOS][0], PoliceStuff[FederalSpawnPOS][1], PoliceStuff[FederalSpawnPOS][2], PoliceStuff[FederalSpawnPOS][3], 1, 2, 20000);
                ShowTDN(playerid, NOTIFICATION_SUKSES, "Purchase successful!");
            }
            case 2: // Bullet Speed Hunter
            {
                if(AccountData[playerid][pMoney] < 20000) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have enough money!");
                TakeMoney(playerid, 20000);
                //VehicleFaction_Create(playerid, 541, FACTION_POLISI, PoliceStuff[FederalSpawnPOS][0], PoliceStuff[FederalSpawnPOS][1], PoliceStuff[FederalSpawnPOS][2], PoliceStuff[FederalSpawnPOS][3], 0, 0, 20000);
                ShowTDN(playerid, NOTIFICATION_SUKSES, "Purchase successful!");
            }
            case 3: //sanchez sabhara
            {
                if(AccountData[playerid][pMoney] < 4000) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have enough money!");
                TakeMoney(playerid, 4000);
               // VehicleFaction_Create(playerid, 468, FACTION_POLISI, PoliceStuff[FederalSpawnPOS][0], PoliceStuff[FederalSpawnPOS][1], PoliceStuff[FederalSpawnPOS][2], PoliceStuff[FederalSpawnPOS][3], 36, 36, 4000);
                ShowTDN(playerid, NOTIFICATION_SUKSES, "Purchase successful!");
            }
            case 4: // FBI Rancher
            {
                if(AccountData[playerid][pMoney] < 6000) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have enough money!");
                TakeMoney(playerid, 6000);
                //VehicleFaction_Create(playerid, 490, FACTION_POLISI, PoliceStuff[FederalSpawnPOS][0], PoliceStuff[FederalSpawnPOS][1], PoliceStuff[FederalSpawnPOS][2], PoliceStuff[FederalSpawnPOS][3], 36, 36, 6000);
                ShowTDN(playerid, NOTIFICATION_SUKSES, "Purchase successful!");
            }
            case 5: //Prison Van
            {
                if(AccountData[playerid][pMoney] < 8000) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have enough money!");
                TakeMoney(playerid, 8000);
                //VehicleFaction_Create(playerid, 427, FACTION_POLISI, PoliceStuff[FederalSpawnPOS][0], PoliceStuff[FederalSpawnPOS][1], PoliceStuff[FederalSpawnPOS][2], PoliceStuff[FederalSpawnPOS][3], 36, 36, 8000);
                ShowTDN(playerid, NOTIFICATION_SUKSES, "Purchase successful!");
            }
            case 6: //HPV 1000
            {
                if(AccountData[playerid][pMoney] < 4000) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have enough money!");
                TakeMoney(playerid, 4000);
               // VehicleFaction_Create(playerid, 523, FACTION_POLISI, PoliceStuff[FederalSpawnPOS][0], PoliceStuff[FederalSpawnPOS][1], PoliceStuff[FederalSpawnPOS][2], PoliceStuff[FederalSpawnPOS][3], 36, 36, 4000);
                ShowTDN(playerid, NOTIFICATION_SUKSES, "Purchase successful!");
            }
            case 7: //Patrol Car
            {
                if(AccountData[playerid][pMoney] < 5000) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have enough money!");
                TakeMoney(playerid, 5000);
               // VehicleFaction_Create(playerid, 426, FACTION_POLISI, PoliceStuff[FederalSpawnPOS][0], PoliceStuff[FederalSpawnPOS][1], PoliceStuff[FederalSpawnPOS][2], PoliceStuff[FederalSpawnPOS][3], 36, 36, 5000);
                ShowTDN(playerid, NOTIFICATION_SUKSES, "Purchase successful!");
            }
            case 8: //Barracuda
            {
                if(AccountData[playerid][pMoney] < 10000) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have enough money!");
                TakeMoney(playerid, 10000);
               // VehicleFaction_Create(playerid, 601, FACTION_POLISI, PoliceStuff[FederalSpawnPOS][0], PoliceStuff[FederalSpawnPOS][1], PoliceStuff[FederalSpawnPOS][2], PoliceStuff[FederalSpawnPOS][3], 36, 36, 10000);
                ShowTDN(playerid, NOTIFICATION_SUKSES, "Purchase successful!");
            }
            case 9: //Insurgent
            {
                if(AccountData[playerid][pMoney] < 7000) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have enough money!");
                TakeMoney(playerid, 7000);
                //VehicleFaction_Create(playerid, 528, FACTION_POLISI, PoliceStuff[FederalSpawnPOS][0], PoliceStuff[FederalSpawnPOS][1], PoliceStuff[FederalSpawnPOS][2], PoliceStuff[FederalSpawnPOS][3], 36, 36, 7000);
                ShowTDN(playerid, NOTIFICATION_SUKSES, "Purchase successful!");
            }
        }
    }
    else if(dialogid == DIALOG_FEDERAL_GARAGE)
    {
        if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "You have cancelled the selection!");
        if(AccountData[playerid][pFaction] != FACTION_POLISI) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not a Police member!");
        if(AccountData[playerid][pInjured]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are unconscious!");
        switch(listitem)
        {
            case 0:// Take Out Vehicle
            {
                if(CountPlayerFactVehInGarage(playerid, FACTION_POLISI) < 1) return ShowTDN(playerid, NOTIFICATION_WARNING, "You don't have any vehicles stored in this garage!");

                new id, count = CountPlayerFactVehInGarage(playerid, FACTION_POLISI), list[596];
                format(list,sizeof(list),"No\tVehicle Model\tLicense Plate\n");
                for(new itt = 0; itt < count; itt++)
                {
                    id = GetVehicleIDStoredFactGarage(playerid, itt, FACTION_POLISI);
                    if(itt == count)
                    {
                        format(list, sizeof(list), "%s%d\t%s\t%s", list, itt+1, GetVehicleModelName(PlayerVehicle[id][pVehModelID]), PlayerVehicle[id][pVehPlate]);
                    } else format(list, sizeof(list), "%s%d\t%s\t%s\n", list, itt+1, GetVehicleModelName(PlayerVehicle[id][pVehModelID]), PlayerVehicle[id][pVehPlate]);
                }
                ShowPlayerDialog(playerid, DIALOG_FEDERAL_GARAGE_OUT, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Federal Garage", list, "Select", "Cancel");
            }
            case 1:// Store Vehicle
            {
                new carid = -1, bool: foundnearby = false;
                if((carid = Vehicle_Nearest(playerid, 10.0)) != -1)
                {
                    if(PlayerVehicle[carid][pVehOwnerID] != AccountData[playerid][pID]) return ShowTDN(playerid, NOTIFICATION_ERROR, "This vehicle is not yours!");
                    if(PlayerVehicle[carid][pVehRental] > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Rental vehicles cannot be stored in Faction garage!");
                    if(PlayerVehicle[carid][pVehFaction] != FACTION_POLISI) return ShowTDN(playerid, NOTIFICATION_ERROR, "That vehicle is not a Police vehicle!");
                    Vehicle_GetStatus(carid);
                    PlayerVehicle[carid][pVehFactStored] = FACTION_POLISI;

                    foundnearby = true;

                    if(IsValidVehicle(PlayerVehicle[carid][pVehPhysic]))
                    {
                        DisableVehicleSpeedCap(PlayerVehicle[carid][pVehPhysic]);
                        SetVehicleNeonLights(PlayerVehicle[carid][pVehPhysic], false, PlayerVehicle[carid][pVehNeon], 0);

                        DestroyVehicle(PlayerVehicle[carid][pVehPhysic]);
                        PlayerVehicle[carid][pVehPhysic] = INVALID_VEHICLE_ID;
                    }
                }
                if(!foundnearby) return ShowTDN(playerid, NOTIFICATION_ERROR, "There is no Nexus City Police vehicle belonging to you nearby!");
            }
            case 2:// Buy Vehicle
            {
                ShowPlayerDialog(playerid, DIALOG_FEDERAL_GARAGE_BUY, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Buy Vehicle",
                "Model\tPrice\
                \nSultan Sabhara\t$5000\
                \n"GRAY"Cheetah Speed Hunter\t"GRAY"$20000\
                \nBullet Speed Hunter\t$20000\
                \n"GRAY"Sanchez Sabhara\t"GRAY"$4000\
                \nFBI Rancher\t$6000\
                \n"GRAY"Prison Van\t"GRAY"$8000\
                \nHPV 1000\t$4000\
                \n"GRAY"Patrol Car\t"GRAY"$5000\
                \nBarracuda\t$10000\
                \n"GRAY"Insurgent\t"GRAY"$7000", "Buy", "Cancel");
            }
            case 3:// Delete Vehicle
            {
                new frmtdel[151];
                mysql_format(g_SQL, frmtdel, sizeof(frmtdel), "SELECT * FROM `player_vehicles` WHERE `PVeh_Faction` = 1 AND `PVeh_OwnerID` = %d", AccountData[playerid][pID]);
                mysql_query(g_SQL, frmtdel);

                new rows = cache_num_rows();
                if(rows)
                {
                    new list[522], hkvid, hkvmod;

                    format(list, sizeof(list), "Database ID\tModel\n");
                    for(new i; i < rows; ++i)
                    {
                        cache_get_value_name_int(i, "id", hkvid);
                        cache_get_value_name_int(i, "PVeh_ModelID", hkvmod);

                        format(list, sizeof(list), "%s%d\t%s\n", list, hkvid, GetVehicleModelName(hkvmod));
                    }
                    ShowPlayerDialog(playerid, DIALOG_POLICE_GARAGE_DEL, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Delete Vehicle", list, "Delete", "Cancel");
                }
                else 
                {
                    PlayerPlaySound(playerid, 5206, 0.0, 0.0, 0.0);
                    return ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, ""TCRP"Nexus City "WHITE"- Delete Vehicle", "You don't have any Police vehicles!", "Close", "");
                }
            }
        }
    }
    else if(dialogid == DIALOG_POLICE_GARAGE_DEL)
    {
        if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "You have cancelled the selection");
        if(AccountData[playerid][pFaction] != FACTION_POLISI) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not a Police member!");


        new frmtdel[151], Cache:execute;
        mysql_format(g_SQL, frmtdel, sizeof(frmtdel), "SELECT * FROM `player_vehicles` WHERE `PVeh_Faction` = 1 AND `PVeh_OwnerID` = %d", AccountData[playerid][pID]);
        execute = mysql_query(g_SQL, frmtdel, true);
        new rowscount = cache_num_rows();
        if(rowscount)
        {
            new hvid, hvmod, hvprice, kckstr[225], strgbg[128];
            if(listitem >= 0 && listitem < rowscount)
            {
                cache_get_value_name_int(listitem, "id", hvid);
                cache_get_value_name_int(listitem, "PVeh_ModelID", hvmod);
                cache_get_value_name_int(listitem, "PVeh_Price", hvprice);

                format(kckstr, sizeof(kckstr), "You have successfully deleted vehicle:\n\
                Database ID: %d\n\
                Model: %s", hvid, GetVehicleModelName(hvmod));
                ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, ""TCRP"Nexus City "WHITE"- Delete Vehicle", kckstr, "Close", "");

                new pvid = GetFactionVehicleIDFromListitem(playerid, listitem, FACTION_POLISI);

                PlayerVehicle[pvid][pVehExists] = false;
                if(IsValidVehicle(PlayerVehicle[pvid][pVehPhysic]))
                {
                    DisableVehicleSpeedCap(PlayerVehicle[pvid][pVehPhysic]);
                    SetVehicleNeonLights(PlayerVehicle[pvid][pVehPhysic], false, PlayerVehicle[pvid][pVehNeon], 0);

                    DestroyVehicle(PlayerVehicle[pvid][pVehPhysic]);
                    PlayerVehicle[pvid][pVehPhysic] = INVALID_VEHICLE_ID;
                }
                GiveMoney(playerid, hvprice);
                
                mysql_format(g_SQL, strgbg, sizeof(strgbg), "DELETE FROM `player_vehicles` WHERE `id`=%d", hvid);
                mysql_tquery(g_SQL, strgbg);

                Iter_Remove(PvtVehicles, pvid);
            }
        }
        cache_delete(execute);
    }
    else if(dialogid == DIALOG_FEDERAL_GARAGE_OUT)
    {
        if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "You have cancelled the selection");
        if(AccountData[playerid][pFaction] != FACTION_POLISI) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not a Police member!");
        if(listitem == -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "You haven't selected a vehicle to take out!");

        new id = GetVehicleIDStoredFactGarage(playerid, listitem, FACTION_POLISI);
        if(id == -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "You haven't selected a vehicle to take out!");

        if(!IsPlayerInDynamicArea(playerid, PoliceStuff[FederalGarage])) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not at the Federal Garage!");
        if(PlayerVehicle[id][pVehOwnerID] != AccountData[playerid][pID]) return ShowTDN(playerid, NOTIFICATION_ERROR, "This vehicle is not yours!");
        PlayerVehicle[id][pVehParked] = -1;
        PlayerVehicle[id][pVehHouseGarage] = -1;
        PlayerVehicle[id][pVehHelipadGarage] = -1;
        PlayerVehicle[id][pVehFamiliesGarage] = -1;
        PlayerVehicle[id][pVehFactStored] = -1;

        PlayerVehicle[id][pVehWorld] = GetPlayerVirtualWorld(playerid);
        PlayerVehicle[id][pVehInterior] = GetPlayerInterior(playerid);

        if(PlayerVehicle[id][pVehLocked])
            PlayerVehicle[id][pVehLocked] = false;

        PlayerVehicle[id][pVehPos][0] = PoliceStuff[FederalSpawnPOS][0];
        PlayerVehicle[id][pVehPos][1] = PoliceStuff[FederalSpawnPOS][1];
        PlayerVehicle[id][pVehPos][2] = PoliceStuff[FederalSpawnPOS][2];
        PlayerVehicle[id][pVehPos][3] = PoliceStuff[FederalSpawnPOS][3];

        OnPlayerVehicleRespawn(id);

        SetTimerEx("ForcedPlayerHopInVehicle", 1500, false, "idd", playerid, PlayerVehicle[id][pVehPhysic], 0);
    }
    else if(dialogid == DIALOG_POLICE_GARAGE_OUT)
    {
        if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "You have cancelled the selection");
        if(AccountData[playerid][pFaction] != FACTION_POLISI) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not a Police member!");
        if(listitem == -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "You haven't selected a vehicle to take out!");

        new id = GetVehicleIDStoredFactGarage(playerid, listitem, 9);
        if(id == -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "You haven't selected a vehicle to take out!");

        if(!IsPlayerInDynamicArea(playerid, PoliceStuff[PoldaGarage])) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not at the Police Garage!");
        if(PlayerVehicle[id][pVehOwnerID] != AccountData[playerid][pID]) return ShowTDN(playerid, NOTIFICATION_ERROR, "This vehicle is not yours!");
        PlayerVehicle[id][pVehParked] = -1;
        PlayerVehicle[id][pVehHouseGarage] = -1;
        PlayerVehicle[id][pVehHelipadGarage] = -1;
        PlayerVehicle[id][pVehFamiliesGarage] = -1;
        PlayerVehicle[id][pVehFactStored] = -1;

        PlayerVehicle[id][pVehWorld] = GetPlayerVirtualWorld(playerid);
        PlayerVehicle[id][pVehInterior] = GetPlayerInterior(playerid);

        if(PlayerVehicle[id][pVehLocked])
            PlayerVehicle[id][pVehLocked] = false;

        PlayerVehicle[id][pVehPos][0] = PoliceStuff[PoldaSpawnPOS][0];
        PlayerVehicle[id][pVehPos][1] = PoliceStuff[PoldaSpawnPOS][1];
        PlayerVehicle[id][pVehPos][2] = PoliceStuff[PoldaSpawnPOS][2];
        PlayerVehicle[id][pVehPos][3] = PoliceStuff[PoldaSpawnPOS][3];
        OnPlayerVehicleRespawn(id);

        SetTimerEx("ForcedPlayerHopInVehicle", 1500, false, "idd", playerid, PlayerVehicle[id][pVehPhysic], 0);
    }
    else if(dialogid == DIALOG_POLICE_IMPOUND)
    {
        if(!response) return 1;

        if(isnull(inputtext))
        {
            ShowPlayerDialog(playerid, DIALOG_POLICE_IMPOUND, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Impound",
            "Error: Cannot be empty!\nEnter the Player ID whose vehicles you want to check", "Submit", "Cancel");
            return 1;
        }

        if(!IsNumeric(inputtext))
        {
            ShowPlayerDialog(playerid, DIALOG_POLICE_IMPOUND, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Impound",
            "Error: Only numbers allowed!\nEnter the Player ID whose vehicles you want to check", "Submit", "Cancel");
            return 1;
        }
        new targetid = strval(inputtext);
        if(!IsPlayerConnected(targetid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is not connected to the server!");
        if(!IsPlayerNearPlayer(playerid, targetid, 5.0)) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is not near you!");
        if(CountPlayerVehicleImpound(targetid) < 1) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player doesn't have any impounded vehicles!"); 
        ShowPlayerVehicleImpound(playerid, targetid);
        SetPVarInt(playerid, "PlayerHaveImpoundVeh", targetid);
    }
    else if(dialogid == DIALOG_POLICE_TAKE_IMPOUND)
    {
        if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "You have cancelled the selection");
        if(AccountData[playerid][pFaction] != FACTION_POLISI) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not a Nexus City Police member!");
        if(AccountData[playerid][pInjured]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are unconscious!");
        new vehid = ReturnVehicleIDImpounded(GetPVarInt(playerid, "PlayerHaveImpoundVeh"), listitem);

        PlayerVehicle[vehid][pVehParked] = -1;
        PlayerVehicle[vehid][pVehHouseGarage] = -1;
        PlayerVehicle[vehid][pVehHelipadGarage] = -1;
        PlayerVehicle[vehid][pVehFamiliesGarage] = -1;
        PlayerVehicle[vehid][pVehFactStored] = -1;

        PlayerVehicle[vehid][pVehWorld] = GetPlayerVirtualWorld(playerid);
        PlayerVehicle[vehid][pVehInterior] = GetPlayerInterior(playerid);

        PlayerVehicle[vehid][pVehImpounded] = false;
        PlayerVehicle[vehid][pVehImpoundDuration] = 0;
        PlayerVehicle[vehid][pVehImpoundFee] = 0;
        format(PlayerVehicle[vehid][pVehImpoundReason], 32, "N/A");

        PlayerVehicle[vehid][pVehDamage][0] = 0;
        PlayerVehicle[vehid][pVehDamage][1] = 0;
        PlayerVehicle[vehid][pVehDamage][2] = 0;
        PlayerVehicle[vehid][pVehDamage][3] = 0;

        PlayerVehicle[vehid][pVehFuel] = MAX_FUEL_FULL;
        PlayerVehicle[vehid][pVehHealth] = 1000.0;

        PlayerVehicle[vehid][pVehPos][0] = PoliceStuff[PoldaSpawnPOS][0];
        PlayerVehicle[vehid][pVehPos][1] = PoliceStuff[PoldaSpawnPOS][1];
        PlayerVehicle[vehid][pVehPos][2] = PoliceStuff[PoldaSpawnPOS][2];
        PlayerVehicle[vehid][pVehPos][3] = PoliceStuff[PoldaSpawnPOS][3];

        OnPlayerVehicleRespawn(vehid);
        Info(playerid, "Successfully released vehicle "YELLOW"%s - %s"WHITE" from impound", GetVehicleModelName(PlayerVehicle[vehid][pVehModelID]), PlayerVehicle[vehid][pVehPlate]);
        DeletePVar(playerid, "PlayerHaveImpoundVeh");

        new dbstr[200];
        mysql_format(g_SQL, dbstr, sizeof(dbstr), "UPDATE `player_vehicles` SET `PVeh_Impounded`=0, `PVeh_ImpoundedPrice`=0, `PVeh_ImpoundedTime`=0, `PVeh_ImpoundedReason`='N/A' WHERE `id`=%d", PlayerVehicle[vehid][pVehID]);
        mysql_tquery(g_SQL, dbstr);
        /*if(PlayerVehicle[vehid][pVehImpoundDuration] <= gettime())
        {
            PlayerVehicle[vehid][pVehParked] = -1;
			PlayerVehicle[vehid][pVehHouseGarage] = -1;
            PlayerVehicle[vehid][pVehHelipadGarage] = -1;
			PlayerVehicle[vehid][pVehFamiliesGarage] = -1;
			PlayerVehicle[vehid][pVehFactStored] = -1;

            PlayerVehicle[vehid][pVehWorld] = GetPlayerVirtualWorld(playerid);
            PlayerVehicle[vehid][pVehInterior] = GetPlayerInterior(playerid);

            PlayerVehicle[vehid][pVehImpounded] = false;
            PlayerVehicle[vehid][pVehImpoundDuration] = 0;
            PlayerVehicle[vehid][pVehImpoundFee] = 0;
            format(PlayerVehicle[vehid][pVehImpoundReason], 32, "N/A");

            PlayerVehicle[vehid][pVehDamage][0] = 0;
            PlayerVehicle[vehid][pVehDamage][1] = 0;
            PlayerVehicle[vehid][pVehDamage][2] = 0;
            PlayerVehicle[vehid][pVehDamage][3] = 0;

            PlayerVehicle[vehid][pVehFuel] = MAX_FUEL_FULL;
            PlayerVehicle[vehid][pVehHealth] = 1000.0;

            PlayerVehicle[vehid][pVehPos][0] = PoliceStuff[PoldaSpawnPOS][0];
            PlayerVehicle[vehid][pVehPos][1] = PoliceStuff[PoldaSpawnPOS][1];
            PlayerVehicle[vehid][pVehPos][2] = PoliceStuff[PoldaSpawnPOS][2];
            PlayerVehicle[vehid][pVehPos][3] = PoliceStuff[PoldaSpawnPOS][3];

            OnPlayerVehicleRespawn(vehid);
            Info(playerid, "Berhasil mengeluarkan kendaraan "YELLOW"%s - %s"WHITE" dari Samsat", GetVehicleModelName(PlayerVehicle[vehid][pVehModelID]), PlayerVehicle[vehid][pVehPlate]);
        
            new dbstr[200];
            mysql_format(g_SQL, dbstr, sizeof(dbstr), "UPDATE `player_vehicles` SET `PVeh_Impounded`=0, `PVeh_ImpoundedPrice`=0, `PVeh_ImpoundedTime`=0, `PVeh_ImpoundedReason`='N/A' WHERE `id`=%d", PlayerVehicle[vehid][pVehID]);
            mysql_tquery(g_SQL, dbstr);
        }
        else 
        {
            PlayerPlaySound(playerid, 1085, 0.0, 0.0, 0.0);
            ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, ""TCRP"Nexus City "WHITE"- Impound",
            "The vehicle is not yet ready to be released!", "Close", "");
        }*/
    }
    else if(dialogid == DIALOG_PDM)
    {
        if(response)
        {
            if(AccountData[playerid][pFaction] != FACTION_POLISI) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not a Nexus City Police member!");
            if(!AccountData[playerid][pDutyPD]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not ~g~On Duty");
            switch(listitem)
            {
                case 0: // Vehicle Interaction
                {
                    new vehid = GetNearestVehicleToPlayer(playerid, 4.0, false);
                    if(vehid == INVALID_VEHICLE_ID) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not near any vehicle!");
                    if(VehicleCore[vehid][vehAdmin]) return ShowTDN(playerid, NOTIFICATION_ERROR, "This is a static Admin vehicle!");

                    foreach(new i : PvtVehicles) if (PlayerVehicle[i][pVehExists] && PlayerVehicle[i][pVehPhysic] == vehid)
                    {
                        NearestVehicleID[playerid] = vehid;
                    }
                    ShowPlayerDialog(playerid, DIALOG_PDM_VEHICLE, DIALOG_STYLE_LIST, ""TCRP"Nexus City "WHITE"- Vehicle Interaction",
                    "Vehicle Information\n"GRAY"Breach Vehicle\nConfiscate Vehicle to Insurance\n"GRAY"Confiscate Vehicle to Impound", "Select", "Cancel");
                }
                case 1: // Place Object
                {
                    ShowPlayerDialog(playerid, DIALOG_PDM_OBJECT, DIALOG_STYLE_LIST, ""TCRP"Nexus City "WHITE"- Place Object",
                    "Cone\n"GRAY"Roadblock\nVehicle Spike", "Select", "Cancel");
                }
                case 2: // check detainees
                {
                    static frmxt[598], count, hours, minutes, seconds;
                    format(frmxt, sizeof(frmxt), "Detainee Name\tTime Remaining\n");
                    foreach(new i : Player) if (IsPlayerConnected(i)) if (AccountData[i][pArrest])
                    {
                        GetElapsedTime(AccountData[i][pArrestTime]--, hours, minutes, seconds);
                        format(frmxt, sizeof(frmxt), "%s"YELLOW"P%d:"WHITE" %s\t%02d Hours %02d Minutes\n", frmxt, i, AccountData[i][pName], hours, minutes);
                        count ++;
                    }
                    if(count == 0)
                        ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, ""TCRP"Nexus City "WHITE"- Detainee List", "There are no players currently serving jail time!", "Close", "");
                    else
                        ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, ""TCRP"Nexus City "WHITE"- Detainee List", frmxt, "Close", "");
                }
            }
        }
        else
        {
            ShowTDN(playerid, NOTIFICATION_INFO, "You have cancelled the selection");
        }
    }
    else if(dialogid == DIALOG_PDM_OBJECT)
    {
        if(!response) return 1;
        switch(listitem)
        {
            case 0: // cone
            {
                if(IsValidDynamicObject(PlayerFactionPoliceVars[playerid][PoliceConeObjid]))
                {
                    DestroyDynamicObject(PlayerFactionPoliceVars[playerid][PoliceConeObjid]);
                    PlayerFactionPoliceVars[playerid][PoliceConeObjid] = STREAMER_TAG_OBJECT: INVALID_STREAMER_ID;

                    SendRPMeAboveHead(playerid, "Picking up the traffic cone", X11_PLUM1);
                    return 1;
                }

                if(DestroyDynamicObject(PlayerFactionPoliceVars[playerid][PoliceConeObjid]))
                    PlayerFactionPoliceVars[playerid][PoliceConeObjid] = STREAMER_TAG_OBJECT: INVALID_STREAMER_ID;
                
                new Float:X, Float:Y, Float:Z, Float:Ang;
                GetPlayerPos(playerid, X, Y, Z);
                Ang = GetXYInFrontOfPlayer(playerid, X, Y, 3.0);
                PlayerFactionPoliceVars[playerid][PoliceConeObjid] = CreateDynamicObject(1238, X, Y, Z - 0.8, 0.0, 0.0, Ang, GetPlayerVirtualWorld(playerid), GetPlayerInterior(playerid), -1, 100.0);

                SendRPMeAboveHead(playerid, "Placing a traffic cone", X11_PLUM1);
            }
            case 1: //Roadblock
            {
                if(IsValidDynamicObject(PlayerFactionPoliceVars[playerid][PoliceRoadBlockObjid]))
                {
                    DestroyDynamicObject(PlayerFactionPoliceVars[playerid][PoliceRoadBlockObjid]);
                    PlayerFactionPoliceVars[playerid][PoliceRoadBlockObjid] = STREAMER_TAG_OBJECT: INVALID_STREAMER_ID;

                    SendRPMeAboveHead(playerid, "Picking up the roadblock", X11_PLUM1);
                    return 1;
                }

                if(DestroyDynamicObject(PlayerFactionPoliceVars[playerid][PoliceRoadBlockObjid]))
                    PlayerFactionPoliceVars[playerid][PoliceRoadBlockObjid] = STREAMER_TAG_OBJECT: INVALID_STREAMER_ID;
                
                new Float:X, Float:Y, Float:Z, Float:Ang;
                GetPlayerPos(playerid, X, Y, Z);
                Ang = GetXYInFrontOfPlayer(playerid, X, Y, 3.0);
                PlayerFactionPoliceVars[playerid][PoliceRoadBlockObjid] = CreateDynamicObject(1422, X, Y, Z - 0.8, 0.0, 0.0, Ang - 90, GetPlayerVirtualWorld(playerid), GetPlayerInterior(playerid), -1, 100.0);

                SendRPMeAboveHead(playerid, "Placing a roadblock", X11_PLUM1); 
            }
            case 2: //spike
            {
                if(IsValidDynamicObject(PlayerFactionPoliceVars[playerid][PoliceRanjauObjid]))
                {
                    DestroyDynamicObject(PlayerFactionPoliceVars[playerid][PoliceRanjauObjid]);
                    PlayerFactionPoliceVars[playerid][PoliceRanjauObjid] = STREAMER_TAG_OBJECT: INVALID_STREAMER_ID;
                    PlayerFactionPoliceVars[playerid][PoliceRanjauPos][0] = 0.0;                    
                    PlayerFactionPoliceVars[playerid][PoliceRanjauPos][1] = 0.0;
                    PlayerFactionPoliceVars[playerid][PoliceRanjauPos][2] = 0.0;

                    SendRPMeAboveHead(playerid, "Picking up the vehicle spike", X11_PLUM1);
                    return 1;
                }

                if(DestroyDynamicObject(PlayerFactionPoliceVars[playerid][PoliceRanjauObjid]))
                    PlayerFactionPoliceVars[playerid][PoliceRanjauObjid] = STREAMER_TAG_OBJECT: INVALID_STREAMER_ID;
                
                new Float:X, Float:Y, Float:Z, Float:Ang;
                GetPlayerPos(playerid, X, Y, Z);
                Ang = GetXYInFrontOfPlayer(playerid, X, Y, 3.0);
                PlayerFactionPoliceVars[playerid][PoliceRanjauObjid] = CreateDynamicObject(2899, X, Y, Z - 0.7, 0.0, 0.0, Ang, GetPlayerVirtualWorld(playerid), GetPlayerInterior(playerid), -1, 100.0);
                PlayerFactionPoliceVars[playerid][PoliceRanjauPos][0] = X;                    
                PlayerFactionPoliceVars[playerid][PoliceRanjauPos][1] = Y;
                PlayerFactionPoliceVars[playerid][PoliceRanjauPos][2] = Z - 0.7;
                
                SendRPMeAboveHead(playerid, "Placing a vehicle spike", X11_PLUM1); 
            }
        }
    }
    else if(dialogid == DIALOG_PDM_VEHICLE)
    {
        if(!response) 
        {
            ShowTDN(playerid, NOTIFICATION_INFO, "You have cancelled the selection");
            NearestVehicleID[playerid] = INVALID_VEHICLE_ID;
            return 1;
        }

        if(AccountData[playerid][pFaction] != FACTION_POLISI) 
        {
            ShowTDN(playerid, NOTIFICATION_ERROR, "You are not a Nexus City Police member!");
            NearestVehicleID[playerid] = INVALID_VEHICLE_ID;
            return 1;
        }

        if(!AccountData[playerid][pDutyPD]) 
        {
            ShowTDN(playerid, NOTIFICATION_ERROR, "You are not ~g~On Duty!");
            NearestVehicleID[playerid] = INVALID_VEHICLE_ID;
            return 1;
        }
        new vehid = NearestVehicleID[playerid];

        if(VehicleCore[vehid][vehAdmin]) 
        {
            ShowTDN(playerid, NOTIFICATION_ERROR, "This is an Admin vehicle!");
            NearestVehicleID[playerid] = INVALID_VEHICLE_ID;
            return 1;
        }

        foreach(new i : PvtVehicles) if (PlayerVehicle[i][pVehExists] && PlayerVehicle[i][pVehPhysic] == vehid)
        {
            AccountData[playerid][pTempVehID] = i;
        }
        switch(listitem)
        {
            case 0: //vehicle info
            {
                static sha[597];

                foreach(new player : Player) if (AccountData[player][IsLoggedIn])
                {
                    if(PlayerVehicle[AccountData[playerid][pTempVehID]][pVehOwnerID] == AccountData[player][pID])
                    {
                        format(sha, sizeof(sha), "Vehicle Name: %s\
                        \nLicense Plate: %s\nOwner: %s\nVehicle Status: %s", GetVehicleName(PlayerVehicle[AccountData[playerid][pTempVehID]][pVehPhysic]),
                        PlayerVehicle[AccountData[playerid][pTempVehID]][pVehPlate], AccountData[player][pName], (PlayerVehicle[AccountData[playerid][pTempVehID]][pVehRental] == -1) ? ""GREEN"Owned" : ""ORANGE"Rental");
                    }
                    ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, ""TCRP"Nexus City "WHITE"- Vehicle Information", sha, "Close", "");
                }
            }
            case 1: // Breach
            {
                if(AccountData[playerid][ActivityTime] != 0) return ShowTDN(playerid, NOTIFICATION_WARNING, "You are doing something, please wait until finished!");
                if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT) return ShowTDN(playerid, NOTIFICATION_ERROR, "You must be outside the vehicle!");
                if(!PlayerVehicle[AccountData[playerid][pTempVehID]][pVehLocked]) return ShowTDN(playerid, NOTIFICATION_ERROR, "That vehicle is not locked!");

                AccountData[playerid][ActivityTime] = 1;
                PlayerTextDrawSetString(playerid, ProgressBar[playerid][2], "BREACHING");
                ShowProgressBar(playerid);

                pTimerDuringBobol[playerid] = SetTimerEx("BreachVehicleKey", 1000, true, "dd", playerid, PlayerVehicle[AccountData[playerid][pTempVehID]][pVehPhysic]);
                ApplyAnimationEx(playerid, "BD_FIRE", "wash_up", 4.1, 1, 0, 0, 0, 0, 1);
                SendRPMeAboveHead(playerid, "Breaching the vehicle lock", X11_PLUM1);
            }
            case 2: //insurance
            {
                if(AccountData[playerid][ActivityTime] != 0) return ShowTDN(playerid, NOTIFICATION_WARNING, "You are doing something, please wait until finished!");
                if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT) return ShowTDN(playerid, NOTIFICATION_ERROR, "You must be outside the vehicle!");
                
                AccountData[playerid][ActivityTime] = 1;
                PlayerTextDrawSetString(playerid, ProgressBar[playerid][2], "CONFISCATING");
                ShowProgressBar(playerid);

                ApplyAnimationEx(playerid, "COP_AMBIENT", "Copbrowse_loop", 4.1, 1, 0, 0, 0, 0, 1);
                pTimerAsuransikan[playerid] = SetTimerEx("InsurancedVehicles", 1000, true, "dd", playerid, PlayerVehicle[AccountData[playerid][pTempVehID]][pVehPhysic]);
            }
            case 3: //Impound
            {
                ShowPlayerDialog(playerid, DIALOG_PDM_VEHICLE_IMPOUND, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Confiscate Vehicle",
                "Please enter according to the format below!\n[Confiscation duration [days]] [fine] [reason]", "Input", "Cancel");
            }
        }
    }
    else if(dialogid == DIALOG_PDM_VEHICLE_IMPOUND)
    {
        if(!response) 
        {
            ShowTDN(playerid, NOTIFICATION_INFO, "You have cancelled the selection");
            NearestVehicleID[playerid] = INVALID_VEHICLE_ID;
            return 1;
        }

        if(AccountData[playerid][pFaction] != FACTION_POLISI) 
        {
            ShowTDN(playerid, NOTIFICATION_ERROR, "You are not a Nexus City Police member!");
            NearestVehicleID[playerid] = INVALID_VEHICLE_ID;
            return 1;
        }

        if(!AccountData[playerid][pDutyPD]) 
        {
            ShowTDN(playerid, NOTIFICATION_ERROR, "You are not ~g~On Duty!");
            NearestVehicleID[playerid] = INVALID_VEHICLE_ID;
            return 1;
        }
        new vehid = NearestVehicleID[playerid];

        if(VehicleCore[vehid][vehAdmin]) 
        {
            ShowTDN(playerid, NOTIFICATION_ERROR, "This is an Admin vehicle!");
            NearestVehicleID[playerid] = INVALID_VEHICLE_ID;
            return 1;
        }
        
        if(AccountData[playerid][ActivityTime] != 0) return ShowTDN(playerid, NOTIFICATION_WARNING, "You are doing something, please wait until finished!");
        if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT) return ShowTDN(playerid, NOTIFICATION_ERROR, "You must be outside the vehicle!");

        if(isnull(inputtext)) return ShowPlayerDialog(playerid, DIALOG_PDM_VEHICLE_IMPOUND, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Confiscate Vehicle",
        "Error: Cannot be empty!\nPlease enter according to the format below!\n[Confiscation duration [days]] [fine] [reason]", "Input", "Cancel");

        new impoundtime, fee, reason[128];
        if(sscanf(inputtext, "dds[128]", impoundtime, fee, reason)) return ShowPlayerDialog(playerid, DIALOG_PDM_VEHICLE_IMPOUND, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Confiscate Vehicle",
        "Please enter according to the format below!\n[Confiscation duration [days]] [fine] [reason]", "Input", "Cancel");

        if(impoundtime < 1 || impoundtime > 30) return ShowPlayerDialog(playerid, DIALOG_PDM_VEHICLE_IMPOUND, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Confiscate Vehicle",
        "Error: Maximum time is 30 days!\nPlease enter according to the format below!\n[Confiscation duration [days]] [fine] [reason]", "Input", "Cancel");

        if(fee < 1) return ShowPlayerDialog(playerid, DIALOG_PDM_VEHICLE_IMPOUND, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Confiscate Vehicle",
        "Error: You cannot enter an amount less than $1!\nPlease enter according to the format below!\n[Confiscation duration [days]] [fine] [reason]", "Input", "Cancel");

        SetPVarString(playerid, "ImpoundReason", reason);
        SetPVarInt(playerid, "ImpoundTime", impoundtime);
        SetPVarInt(playerid, "ImpoundFee", fee);
        
        AccountData[playerid][ActivityTime] = 1;
        PlayerTextDrawSetString(playerid, ProgressBar[playerid][2], "CONFISCATING");
        ShowProgressBar(playerid);

        ApplyAnimationEx(playerid, "COP_AMBIENT", "Copbrowse_loop", 4.1, 1, 0, 0, 0, 0, 1);
        foreach(new i : PvtVehicles) if (PlayerVehicle[i][pVehPhysic] == vehid)
        {
            if(IsValidVehicle(PlayerVehicle[i][pVehPhysic]))
            {
                pTimerImpound[playerid] = SetTimerEx("ImpoundVehicles", 1000, true, "dd", playerid, PlayerVehicle[i][pVehPhysic]);
            }
        }
    }
    return 1;
}

CheckTargetWeapon(playerid, targetid)
{
    new frmtgun[596], weaponid, ammo, bool: found = false;
    format(frmtgun, sizeof(frmtgun), "Weapon\tAmmunition\n");
    for(new i = 1; i < MAX_WEAPON_SLOT; i ++) {
        GetPlayerWeaponData(targetid, i, weaponid, ammo);

        if(weaponid){
            format(frmtgun, sizeof(frmtgun), "%s%s\t%d Ammo\n", frmtgun, ReturnWeaponName(weaponid), ammo);
            found = true;
        }
    }

    if(!found)
    {
        PlayerPlaySound(playerid, 1085, 0.0, 0.0, 0.0);
        return ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, ""TCRP"Nexus City "WHITE"- Weapon Ownership",
        "That player doesn't have any weapons!", "Close", "");
    }
    ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Weapon Ownership",
    frmtgun, "Close", "");
    return 1;
}

Dialog:Dialog_PenjaraFederal(playerid, response, listitem, inputtext[])
{
    if(!response) return 1;
    if(AccountData[playerid][pFaction] != FACTION_POLISI) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not part of Nexus City Police!");
    new targetid = AccountData[playerid][pTarget];
    if(!IsPlayerConnected(targetid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is not connected to the server!");
    if(!IsPlayerNearPlayer(playerid, targetid, 3.0)) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not near that player!");
    if(IsPlayerInjured(playerid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are unconscious, cannot do this!");

    if(!IsNumeric(inputtext))
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Number format required!");

    if(strval(inputtext) < 1 || strval(inputtext) > 120)
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Minimum 1 Minute and Maximum 120 Minutes!");

    AccountData[targetid][pArrest] = 1;
    AccountData[targetid][pArrestTime] = floatround(strval(inputtext)) * 60;

    SetPlayerPosArrest(targetid, 1);
    SendClientMessageToAllEx(X11_LIGHTGREY, "[Federal] %s has been jailed for %d months.", GetRPName(targetid), strval(inputtext));
    
    return 1;
}

Dialog:BrankasPolice(playerid, response, listitem, inputtext[])
{
    if(response)
    {
        switch(listitem)
        {
            case 0:
            {
                new xjjs[512];
                format(xjjs, sizeof(xjjs), "Weapon\tAmmo\tPrice\
                \nDesert Eagle\t100\
                \n"GRAY"M4A1\t500\
                \nShotgun\t100\
                \n"GRAY"MP-5\t150\
                \nSniper\t80\
                \n"GRAY"Spas\t100");
                Dialog_Show(playerid, BRGUNPOLICE, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Police Armory", xjjs, "Buy", "Close");
            }
            case 1:// 
            {
                if(AccountData[playerid][pTaserGun]) {
                    AccountData[playerid][pTaserGun] = 0;
                }
                ResetPlayerWeaponsEx(playerid);
                ShowTDN(playerid, NOTIFICATION_SUKSES, "You have returned your Police weapons!");
            }
        }
    }
    else 
    {
        ShowTDN(playerid, NOTIFICATION_INFO, "You have cancelled the selection!");
    }
    return 1;
}

Dialog:BRGUNPOLICE(playerid, response, listitem, inputtext[])
{
    if(!response) 
        return ShowTDN(playerid, NOTIFICATION_INFO, "You have cancelled the selection!");
        
    if(GetPlayerFaction(playerid) != FACTION_POLISI) 
        return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not part of Nexus City Police!");

    new weaponid, ammo, weaponName[32];
    switch(listitem)
    {
        case 0: // Desert Eagle
        {
            weaponid = 24; // ID Deagle
            format(weaponName, sizeof(weaponName), "Desert Eagle");
        }
        case 1: // M4A1
        {
            weaponid = 31;
            format(weaponName, sizeof(weaponName), "M4A1");
        }
        case 2: // Shotgun
        {
            weaponid = 25;
            format(weaponName, sizeof(weaponName), "Shotgun");
        }
        case 3: // MP5
        {
            weaponid = 29;
            format(weaponName, sizeof(weaponName), "MP-5");
        }
        case 4: // Sniper
        {
            weaponid = 34;
            format(weaponName, sizeof(weaponName), "Sniper Rifle");
        }
        case 5: // Spas-12
        {
            weaponid = 27;
            format(weaponName, sizeof(weaponName), "Spas-12");
        }
        default: return 1;
    }
    for(new i = 0; i < 13; i++)
    {
        new w, a;
        GetPlayerWeaponData(playerid, i, w, a);
        if(w == weaponid && a > 0)
        {
            new msg[64];
            format(msg, sizeof(msg), "You still have a %s!", weaponName);
            return ShowTDN(playerid, NOTIFICATION_ERROR, msg);
        }
    }
    switch(weaponid)
    {
        case 24: ammo = 100;
        case 31: ammo = 500;
        case 25: ammo = 100;
        case 29: ammo = 150;
        case 34: ammo = 80;
        case 27: ammo = 100;
    }
    GivePlayerWeaponEx(playerid, weaponid, ammo);

    new successMsg[80];
    format(successMsg, sizeof(successMsg), "Successfully took %s from the armory!", weaponName);
    ShowTDN(playerid, NOTIFICATION_SUKSES, successMsg);

    return 1;
}

/*Dialog:BRGUNPOLICE(playerid, response, listitem, inputtext[])
{
    if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "You have cancelled the selection!");
    if(GetPlayerFaction(playerid) != FACTION_POLISI) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not part of Nexus City Police!");
    switch(listitem)
    {
        case 0:// nDesert Eagle
        {
            //new pricing = 5000;
            new weaponid = 24, ammo = 100;
            //if(GetPlayerMoney(playerid) < pricing) return ShowTDN(playerid, NOTIFICATION_ERROR, "Not enough money!");

            //TakeMoney(playerid, pricing);
            GivePlayerWeaponEx(playerid, weaponid, ammo);
            ShowTDN(playerid, NOTIFICATION_SUKSES, "Successfully took Desert Eagle!");   
        }
        case 1:// M4A1
        {
            //new pricing = 18000;
            new weaponid = 31, ammo = 500;
            //if(GetPlayerMoney(playerid) < pricing) return ShowTDN(playerid, NOTIFICATION_ERROR, "Not enough money!");

            //TakeMoney(playerid, pricing);
            GivePlayerWeaponEx(playerid, weaponid, ammo);
            ShowTDN(playerid, NOTIFICATION_SUKSES, "Successfully bought M4!");
            
            //static frmtx[178];
            //format(frmtx, sizeof(frmtx), "POLISI - Buying M4A1 for $18000");
            //AddFMoneyLog(AccountData[playerid][pName], AccountData[playerid][pUCP], 18000, frmtx);
        }
        case 2:// nShotgun
        {
            //new pricing = 7000;
            new weaponid = 25, ammo = 100;
            //if(GetPlayerMoney(playerid) < pricing) return ShowTDN(playerid, NOTIFICATION_ERROR, "Not enough money!");

            //TakeMoney(playerid, pricing);
            GivePlayerWeaponEx(playerid, weaponid, ammo);
            ShowTDN(playerid, NOTIFICATION_SUKSES, "Successfully bought Shotgun!");
            
            //static frmtx[178];
            //format(frmtx, sizeof(frmtx), "POLISI - Buying Shotgun for $7000");
            //ddFMoneyLog(AccountData[playerid][pName], AccountData[playerid][pUCP], 7000, frmtx);
        }
        case 3:// MP-5
        {
            //new pricing = 8000;
            new weaponid = 29, ammo = 150;
            //if(GetPlayerMoney(playerid) < pricing) return ShowTDN(playerid, NOTIFICATION_ERROR, "Not enough money!");

            //TakeMoney(playerid, pricing);
            GivePlayerWeaponEx(playerid, weaponid, ammo);
            ShowTDN(playerid, NOTIFICATION_SUKSES, "Successfully bought MP-5!");

            //static frmtx[178];
            //format(frmtx, sizeof(frmtx), "POLISI - Buying MP5 for $8000");
            //AddFMoneyLog(AccountData[playerid][pName], AccountData[playerid][pUCP], 8000, frmtx);
        }
        case 4:// Sniper
        {
            //new pricing = 20000;
            new weaponid = 34, ammo = 80;
            //if(GetPlayerMoney(playerid) < pricing) return ShowTDN(playerid, NOTIFICATION_ERROR, "Not enough money!");

            //TakeMoney(playerid, pricing);
            GivePlayerWeaponEx(playerid, weaponid, ammo);
            ShowTDN(playerid, NOTIFICATION_SUKSES, "Successfully bought Sniper!");

            //static frmtx[178];
            //format(frmtx, sizeof(frmtx), "POLISI - Buying Sniper for $20000");
            //AddFMoneyLog(AccountData[playerid][pName], AccountData[playerid][pUCP], 20000, frmtx);
        }
        case 5:// Spass
        {
            //new pricing = 15000;
            new weaponid = 27, ammo = 100;
            //if(GetPlayerMoney(playerid) < pricing) return ShowTDN(playerid, NOTIFICATION_ERROR, "Not enough money!");

            //TakeMoney(playerid, pricing);
            GivePlayerWeaponEx(playerid, weaponid, ammo);
            ShowTDN(playerid, NOTIFICATION_SUKSES, "Successfully bought Spass!");

            //static frmtx[178];
            //format(frmtx, sizeof(frmtx), "POLISI - Buying Spass for $15000");
            //AddFMoneyLog(AccountData[playerid][pName], AccountData[playerid][pUCP], 15000, frmtx);
        }
    }
    return 1;
}*/

Dialog:BrankasSenjataPolice(playerid, response, listitem, inputtext[])
{
    if(response)
    {
        switch(listitem)
        {
            case 0:
            {
                new weaponid = 24, ammo = 80;
                GivePlayerWeapon(playerid, weaponid, ammo);
                ShowTDN(playerid, NOTIFICATION_SUKSES, "You took a weapon from the armory");
                foreach(new i : Player) {
                    if(AccountData[i][pFaction] == 1 && IsPlayerConnected(i)) {
                        SendClientMessageEx(i, -1, ""C_POLISI"[ARMORY LOGS]"WHITE": Officer %s took %s from the Armory", GetRPName(playerid), ReturnWeaponName(weaponid));
                    }
                }
            }
            case 1:
            {
                new weaponid = 31, ammo = 150;
                GivePlayerWeapon(playerid, weaponid, ammo);
                ShowTDN(playerid, NOTIFICATION_SUKSES, "You took a weapon from the armory");
                foreach(new i : Player) {
                    if(AccountData[i][pFaction] == 1 && IsPlayerConnected(i)) {
                        SendClientMessageEx(i, -1, ""C_POLISI"[ARMORY LOGS]"WHITE": Officer %s took %s from the Armory", GetRPName(playerid), ReturnWeaponName(weaponid));
                    }
                }
            }
            case 2:
            {
                new weaponid = 25, ammo = 100;
                GivePlayerWeapon(playerid, weaponid, ammo);
                ShowTDN(playerid, NOTIFICATION_SUKSES, "You took a weapon from the armory");
                foreach(new i : Player) {
                    if(AccountData[i][pFaction] == 1 && IsPlayerConnected(i)) {
                        SendClientMessageEx(i, -1, ""C_POLISI"[ARMORY LOGS]"WHITE": Officer %s took %s from the Armory", GetRPName(playerid), ReturnWeaponName(weaponid));
                    }
                }
            }
            case 3:
            {
                new weaponid = 29, ammo = 200;
                GivePlayerWeapon(playerid, weaponid, ammo);
                ShowTDN(playerid, NOTIFICATION_SUKSES, "You took a weapon from the armory");
                foreach(new i : Player) {
                    if(AccountData[i][pFaction] == 1 && IsPlayerConnected(i)) {
                        SendClientMessageEx(i, -1, ""C_POLISI"[ARMORY LOGS]"WHITE": Officer %s took %s from the Armory", GetRPName(playerid), ReturnWeaponName(weaponid));
                    }
                }
            }
            case 4:
            {
                new weaponid = 34, ammo = 30;
                GivePlayerWeapon(playerid, weaponid, ammo);
                ShowTDN(playerid, NOTIFICATION_SUKSES, "You took a weapon from the armory");
                foreach(new i : Player) {
                    if(AccountData[i][pFaction] == 1 && IsPlayerConnected(i)) {
                        SendClientMessageEx(i, -1, ""C_POLISI"[ARMORY LOGS]"WHITE": Officer %s took %s from the Armory", GetRPName(playerid), ReturnWeaponName(weaponid));
                    }
                }
            }
            case 5://
            {
                if(!AccountData[playerid][pTaserGun])
                {
                    AccountData[playerid][pTaserGun] = 1;
                    new weaponid = 23, ammo = 20000;
                    GivePlayerWeapon(playerid, weaponid, ammo);
                    ShowTDN(playerid, NOTIFICATION_SUKSES, "You took a weapon from the armory");
                    foreach(new i : Player) {
                        if(AccountData[i][pFaction] == 1 && IsPlayerConnected(i)) {
                            SendClientMessageEx(i, -1, ""C_POLISI"[ARMORY LOGS]"WHITE": Officer %s took Taser Pistol from the Armory", GetRPName(playerid));
                        }
                    }
                }
            }
        }
    }
    else 
    {
        ShowTDN(playerid, NOTIFICATION_INFO, "You have cancelled the selection!");
    }
    return 1;
}
Dialog:DialogLockerSapd(playerid, response, listitem, inputtext[])
{
    if(!response) return 1;
    if(AccountData[playerid][pFaction] != FACTION_POLISI) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not part of Nexus City Police!");
    if(IsPlayerInjured(playerid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are unconscious, cannot change clothes!");
    switch(listitem)
    {
        case 0://
        {
            SetPlayerSkin(playerid, AccountData[playerid][pSkin]);
            AccountData[playerid][pUsingUniform] = false;
            ShowTDN(playerid, NOTIFICATION_SUKSES, "You changed to civilian clothes!");
            SetPlayerArmourEx(playerid, 0);
        }
        case 1:// 
        {
            if(AccountData[playerid][pGender] == 1) {
                Dialog_Show(playerid, Clothes_MaleSAPD, DIALOG_STYLE_LIST, ""TCRP"Nexus City "WHITE"- Work Clothes", ""WHITE"Sabhara\
                \n"GRAY"Polantas 1\n"WHITE"Polantas 2\n"GRAY"Brimob 1\n"WHITE"Brimob 2\n"GRAY"Propam\n"WHITE"General 1\
                \n"GRAY"General 2\n"WHITE"FBI\n"GRAY"Air Division\n"WHITE"Casis\n"GRAY"Police Vest", "Select", "Cancel");
            } else {
                Dialog_Show(playerid, Clothes_FemaleSAPD, DIALOG_STYLE_LIST, ""TCRP"Nexus City "WHITE"- Work Clothes", ""WHITE"Sabhara\n"GRAY"Polantas\n"WHITE"Brimob\
                \n"GRAY"Police Vest", "Select", "Cancel");
            }
        }
    }
    return 1;
}
Dialog:Clothes_MaleSAPD(playerid, response, listitem, inputtext[])
{
    if(response)
    {
        switch(listitem)
        {
            case 0: AccountData[playerid][pUniform] = 311; // sabhara
            case 1: AccountData[playerid][pUniform] = 282; // 
            case 2: AccountData[playerid][pUniform] = 284; // 
            case 3: AccountData[playerid][pUniform] = 280; // 
            case 4: AccountData[playerid][pUniform] = 285; // 
            case 5: AccountData[playerid][pUniform] = 304; // 
            case 6: AccountData[playerid][pUniform] = 283; // 
            case 7: AccountData[playerid][pUniform] = 310; // 
            case 8: AccountData[playerid][pUniform] = 286; // 
            case 9: AccountData[playerid][pUniform] = 305; // 
            case 10: AccountData[playerid][pUniform] = 303; // 
            case 11: 
            {
                if(!AccountData[playerid][pUsingUniform]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You haven't worn the uniform yet!");
                SetPlayerArmourEx(playerid, 200); //
            }
        }
        SetPlayerSkin(playerid, AccountData[playerid][pUniform]);
        AccountData[playerid][pUsingUniform] = true;
    }
    return 1;
}
Dialog:Clothes_FemaleSAPD(playerid, response, listitem, inputtext[])
{
    if(response)
    {
        switch(listitem)
        {
            case 0: AccountData[playerid][pUniform] = 309;
            case 1: AccountData[playerid][pUniform] = 306;
            case 2: AccountData[playerid][pUniform] = 307;
            case 3: 
            {
                if(!AccountData[playerid][pUsingUniform]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You haven't worn the uniform yet!");
                SetPlayerArmourEx(playerid, 200); //
            }
        }
        SetPlayerSkin(playerid, AccountData[playerid][pUniform]);
        AccountData[playerid][pUsingUniform] = true;
    }
    return 1;
}

// ----------- COMMAND FACTION POLICE -----------
CMD:melt(playerid, params[])
{
    if(!IsPlayerConnected(playerid)) return false;
    if(AccountData[playerid][pFaction] != FACTION_POLISI) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not a Police member!");
    if(AccountData[playerid][pInjured]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are unconscious!");
    if(!PlayerHasItem(playerid, "Lighter")) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have a lighter!");
    if(!IsPeleburanArea(playerid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not at the item melting area!");

    ApplyAnimation(playerid, "ped", "Jetpack_Idle", 4.1, 0, 0, 0, 1, 2500, 1);
    SendRPMeAboveHead(playerid, "Lighting a fire using his lighter", X11_PLUM1);
    pTimerPeleburan[playerid] = SetTimerEx("FireOnLebur", 3500, false, "d", playerid);
    return 1;
}

CMD:pdm(playerid, params[])
{
    if(!IsPlayerConnected(playerid)) return false;
    if(IsPlayerInjured(playerid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are unconscious!");
    if(AccountData[playerid][pFaction] != FACTION_POLISI) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not part of Nexus City Police!");
    if(!AccountData[playerid][pDutyPD]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not On Duty!");

    ShowPlayerDialog(playerid, DIALOG_PDM, DIALOG_STYLE_LIST, ""TCRP"Nexus City "WHITE"- Police Menu",
    "Vehicle Interaction\
    \n"GRAY"Place Object\
    \nDetainee List", "Select", "Cancel");
    return 1;
}

CMD:takegunlic(playerid, params[])
{
    if(AccountData[playerid][pFaction] != FACTION_POLISI) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not a Police member!");

    new otherid;
    if(sscanf(params, "u", otherid)) return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/takegunlic [name/playerid]");
    if(!IsPlayerConnected(otherid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is not connected to the server!");
    if(!IsPlayerNearPlayer(playerid, otherid, 2.0)) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is not near you!");
    if(!AccountData[otherid][pGunLic]) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player doesn't have a weapon license!");

    AccountData[otherid][pGunLic] = 0;
    AccountData[otherid][pGunLicTime] = 0;
    ShowTDN(playerid, NOTIFICATION_SUKSES, sprintf("Successfully confiscated weapon license from %s", ReturnName(otherid)));
    ShowTDN(playerid, NOTIFICATION_WARNING, sprintf("%s confiscated your weapon license", ReturnName(playerid)));
    
    new cQuery[255];
    mysql_format(g_SQL, cQuery, sizeof(cQuery), "UPDATE `player_characters` SET `Char_WeaponLic`=%d, `Char_WeaponLicTime`=%d WHERE `pID`=%d", AccountData[otherid][pGunLic], AccountData[otherid][pGunLicTime], AccountData[otherid][pID]);
    mysql_tquery(g_SQL, cQuery);
    return 1;
}

CMD:takeskck(playerid, params[])
{
    if(AccountData[playerid][pFaction] != FACTION_POLISI) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not a Nexus City Police member!");
    if(AccountData[playerid][pInjured]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are unconscious!");

    new otherid;
    if(sscanf(params, "u", otherid)) return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/takeskck [name/playerid]");
    if(!IsPlayerConnected(otherid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is not connected to the server!");
    if(!IsPlayerNearPlayer(playerid, otherid, 3.0)) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not near that player!");
    if(!AccountData[otherid][pSKCK]) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player doesn't have SKCK/Expired!");

    AccountData[otherid][pSKCK] = 0;
    AccountData[otherid][pSKCKTime] = 0;
    ShowTDN(otherid, NOTIFICATION_WARNING, sprintf("Officer %s took your SKCK.", ReturnName(playerid)));
    ShowTDN(playerid, NOTIFICATION_SUKSES, sprintf("You have successfully taken SKCK from %s", ReturnName(otherid)));
    return 1;
}

CMD:takesim(playerid, params[])
{
    if(!IsPlayerConnected(playerid)) return 0;
    if(IsPlayerInjured(playerid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are unconscious!");
    if(AccountData[playerid][pFaction] != FACTION_POLISI) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not part of Nexus City Police!");

    new otherid, sim;
    if(sscanf(params, "ud", otherid, sim))
        return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/takesim [playerid/Name] [sim]~n~1. SIM A 2.SIM B 3.SIM C");
    
    if(sim < 1 || sim > 3)
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Invalid SIM ranging from 1 to 3!");
    
    if(otherid == INVALID_PLAYER_ID)
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Player not in server or Disconnected!");
    
    if(!IsPlayerConnected(otherid))
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Player not in server or Disconnected!");

    if(!IsPlayerNearPlayer(playerid, otherid, 3.0))
        return ShowTDN(playerid, NOTIFICATION_ERROR, "You must be near that player!");

    switch(sim)
    {
        case 1:
        {
            if(AccountData[otherid][pSimA] != 1)
                return ShowTDN(playerid, NOTIFICATION_ERROR, "That player doesn't have SIM A!");
            
            AccountData[otherid][pSimA] = 0;
            AccountData[otherid][pSimATime] = 0;
            ShowTDN(playerid, NOTIFICATION_SUKSES, sprintf("You have successfully taken SIM A from %s", GetRPName(otherid)));
            ShowTDN(otherid, NOTIFICATION_INFO, sprintf("Officer %s has taken your SIM A", GetRPName(playerid)));
        }
        case 2:
        {
            if(AccountData[otherid][pSimB] != 1)
                return ShowTDN(playerid, NOTIFICATION_ERROR, "That player doesn't have SIM B!");
            
            AccountData[otherid][pSimB] = 0;
            AccountData[otherid][pSimBTime] = 0;
            ShowTDN(playerid, NOTIFICATION_SUKSES, sprintf("You have successfully taken SIM B from %s", GetRPName(otherid)));
            ShowTDN(otherid, NOTIFICATION_INFO, sprintf("Officer %s has taken your SIM B", GetRPName(playerid)));
        }
        case 3:
        {
            if(AccountData[otherid][pSimC] != 1)
                return ShowTDN(playerid, NOTIFICATION_ERROR, "That player doesn't have SIM C!");
            
            AccountData[otherid][pSimC] = 0;
            AccountData[otherid][pSimCTime] = 0;
            ShowTDN(playerid, NOTIFICATION_SUKSES, sprintf("You have successfully taken SIM C from %s", GetRPName(otherid)));
            ShowTDN(otherid, NOTIFICATION_INFO, sprintf("Officer %s has taken your SIM C", GetRPName(playerid)));
        }
    }
    return 1;
}

CMD:amakegunlic(playerid, params[])
{
    if(AccountData[playerid][pAdmin] < 6) return PermissionError(playerid);
    
    new otherid;
    if(sscanf(params, "u", otherid)) return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/makegunlic [name/playerid]");
    if(!IsPlayerConnected(otherid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is not connected to the server!");
    if(AccountData[otherid][pGunLic]) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player already has a Gun License!");

    AccountData[otherid][pGunLic] = 1;
    AccountData[otherid][pGunLicTime] = gettime() + (30 * 86400);
    Info(playerid, "Successfully created weapon license for %s", ReturnName(otherid));
    Info(otherid, "Officer %s created a weapon license for you", ReturnName(playerid));

    new cQuery[255];
    mysql_format(g_SQL, cQuery, sizeof(cQuery), "UPDATE `player_characters` SET `Char_WeaponLic`=%d, `Char_WeaponLicTime`=%d WHERE `pID`=%d", AccountData[otherid][pGunLic], AccountData[otherid][pGunLicTime], AccountData[otherid][pID]);
    mysql_tquery(g_SQL, cQuery);
    return 1;
}

CMD:makegunlic(playerid, params[])
{
    if(AccountData[playerid][pFaction] != FACTION_POLISI) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not a Police member!");
    if(AccountData[playerid][pFactionRank] < 6) return ShowTDN(playerid, NOTIFICATION_ERROR, "Minimum rank IPDA to create Weapon License!");
    
    new otherid;
    if(sscanf(params, "u", otherid)) return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/makegunlic [name/playerid]");
    if(!IsPlayerConnected(otherid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is not connected to the server!");
    if(AccountData[otherid][pGunLic]) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player already has a Gun License!");

    AccountData[otherid][pGunLic] = 1;
    AccountData[otherid][pGunLicTime] = gettime() + (30 * 86400);
    Info(playerid, "Successfully created weapon license for %s", ReturnName(otherid));
    Info(otherid, "Officer %s created a weapon license for you", ReturnName(playerid));

    new cQuery[255];
    mysql_format(g_SQL, cQuery, sizeof(cQuery), "UPDATE `player_characters` SET `Char_WeaponLic`=%d, `Char_WeaponLicTime`=%d WHERE `pID`=%d", AccountData[otherid][pGunLic], AccountData[otherid][pGunLicTime], AccountData[otherid][pID]);
    mysql_tquery(g_SQL, cQuery);
    return 1;
}

CMD:givesim(playerid, params[])
{
    if(!IsPlayerConnected(playerid)) return 0;
    if(IsPlayerInjured(playerid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are unconscious!");
    if(AccountData[playerid][pFaction] != FACTION_POLISI) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not part of Nexus City Police!");

    new otherid, sim;
    if(sscanf(params, "ud", otherid, sim))
        return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/givesim [playerid/Name] [type sim]~n~1.SIM A 2.SIM B 3.SIM C");
    
    if(sim < 1 || sim > 3)
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Invalid SIM ranging from 1 to 3!");
    
    if(otherid == INVALID_PLAYER_ID)
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Player not in server or Disconnected!");
    
    if(!IsPlayerConnected(otherid))
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Player not in server or Disconnected!");

    if(!IsPlayerNearPlayer(playerid, otherid, 3.0))
        return ShowTDN(playerid, NOTIFICATION_ERROR, "You must be near that player!");
    
    switch(sim)
    {
        case 1:
        {
            if(AccountData[otherid][pSimA] == 1)
                return ShowTDN(playerid, NOTIFICATION_ERROR, "That player already has SIM A!");

            AccountData[otherid][pSimA] = 1;
            AccountData[otherid][pSimATime] = gettime() + (30 * 86400);// 30 days / 1 month
            ShowTDN(playerid, NOTIFICATION_SUKSES, sprintf("You have given SIM A to %s", AccountData[otherid][pName]));
            ShowTDN(otherid, NOTIFICATION_INFO, sprintf("%s has given you SIM A", AccountData[playerid][pName]));
        }
        case 2:
        {
            if(AccountData[otherid][pSimB] == 1)
                return ShowTDN(playerid, NOTIFICATION_ERROR, "That player already has SIM B!");

            AccountData[otherid][pSimB] = 1;
            AccountData[otherid][pSimBTime] = gettime() + (30 * 86400);// 30 days / 1 month
            ShowTDN(playerid, NOTIFICATION_SUKSES, sprintf("You have given SIM B to %s", AccountData[otherid][pName]));
            ShowTDN(otherid, NOTIFICATION_INFO, sprintf("%s has given you SIM B", AccountData[playerid][pName]));
        }
        case 3:
        {
            if(AccountData[otherid][pSimC] == 1)
                return ShowTDN(playerid, NOTIFICATION_ERROR, "That player already has SIM C!");

            AccountData[otherid][pSimC] = 1;
            AccountData[otherid][pSimCTime] = gettime() + (30 * 86400);// 30 days / 1 month
            ShowTDN(playerid, NOTIFICATION_SUKSES, sprintf("You have given SIM C to %s", AccountData[otherid][pName]));
            ShowTDN(otherid, NOTIFICATION_INFO, sprintf("%s has given you SIM C", AccountData[playerid][pName]));
        }
    }
    return 1;
}
CMD:giveplate(playerid, params[])
{
    if(!IsPlayerConnected(playerid) && !AccountData[playerid][IsLoggedIn]) return 0;
    if(IsPlayerInjured(playerid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are unconscious, cannot install Plate!");
    if(AccountData[playerid][pFaction] != FACTION_POLISI) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not part of Nexus City Police!");
    if(AccountData[playerid][pActivityTime] != 0) return ShowTDN(playerid, NOTIFICATION_WARNING, "You are doing something, please wait until finished!");

    new vehid;
    if(sscanf(params, "d", vehid))
        return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/giveplate [VID]");

    if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT)
        return ShowTDN(playerid, NOTIFICATION_ERROR, "You must be outside the vehicle!");

    if(vehid == INVALID_VEHICLE_ID || !IsValidVehicle(vehid))
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Invalid Vehicle VID!");

    if(!IsPlayerNearVehicle(playerid, vehid, 3.5))
        return ShowTDN(playerid, NOTIFICATION_ERROR, "You must be close to that vehicle!");
    
    if(AccountData[playerid][ActivityTime] != 0) 
        return ShowTDN(playerid, NOTIFICATION_ERROR, "You are doing something, please wait!");
    
    foreach(new iterid : PvtVehicles)
    {
        if(PlayerVehicle[iterid][pVehPhysic] == vehid && IsValidVehicle(PlayerVehicle[iterid][pVehPhysic]))
        {
            if(PlayerVehicle[iterid][pVehPlateOwn] == 1) return ShowTDN(playerid, NOTIFICATION_ERROR, "That vehicle already has a License Plate installed!");

            AccountData[playerid][ActivityTime] = 1;
            pTimerMakePlate[playerid] = SetTimerEx("MakePlate", 1000, true, "dd", playerid, PlayerVehicle[iterid][pVehPhysic]);
            PlayerTextDrawSetString(playerid, ProgressBar[playerid][2], "INSTALLING PLATE");
            ApplyAnimation(playerid, "COP_AMBIENT", "Copbrowse_loop", 4.1, 1, 0, 0, 0, 0, 1);
            ShowProgressBar(playerid);
        }
    }
    return 1;
}

forward FireOnLebur(playerid);
public FireOnLebur(playerid)
{
    if(!IsPlayerConnected(playerid))
    {
        KillTimer(pTimerPeleburan[playerid]);
        pTimerPeleburan[playerid] = -1;
        for(new i = 0; i != 4; i ++) {
            DestroyDynamicObject(FirePeleburan[i]);
        }
        return 0;
    }
    ApplyAnimation(playerid, "CARRY", "crry_prtial", 4.0, 0, 0, 0, 0, 0, 1);

    FirePeleburan[0] = CreateDynamicObject(18691, 2619.182861, 2830.873046, 10.587377, 0.000000, 0.000000, 0.000000, 0, 0, -1, 200.00, 200.00); 
	FirePeleburan[1] = CreateDynamicObject(18691, 2618.001708, 2830.873046, 10.587377, 0.000000, 0.000000, 0.000000, 0, 0, -1, 200.00, 200.00); 
	FirePeleburan[2] = CreateDynamicObject(18691, 2618.371582, 2830.042236, 10.587377, 0.000000, 0.000000, 0.000000, 0, 0, -1, 200.00, 200.00); 
	FirePeleburan[3] = CreateDynamicObject(18691, 2618.371582, 2831.503662, 10.587377, 0.000000, 0.000000, 0.000000, 0, 0, -1, 200.00, 200.00);
    SetTimerEx("FireOffLebur", 10000, false, "d", playerid);
    return 1;
}
forward FireOffLebur(playerid);
public FireOffLebur(playerid)
{
    KillTimer(pTimerPeleburan[playerid]);
    pTimerPeleburan[playerid] = -1;
    for(new i = 0; i != 4; i ++) {
        DestroyDynamicObject(FirePeleburan[i]);
    }
    return 1;
}

forward ImpoundVehicles(playerid, VID);
public ImpoundVehicles(playerid, VID)
{
    if(VID == -1) return 0;

    if(!IsPlayerConnected(playerid))
    {
        KillTimer(pTimerImpound[playerid]);
        pTimerImpound[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);
        return 0;
    }

    if(GetNearestVehicleToPlayer(playerid, 3.5, false) != VID)
    {
        KillTimer(pTimerImpound[playerid]);
        pTimerImpound[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        ShowTDN(playerid, NOTIFICATION_ERROR, "You are too far from the vehicle!");
        return 0;
    }

    if(AccountData[playerid][pInjured])
    {
        KillTimer(pTimerImpound[playerid]);
        pTimerImpound[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        ShowTDN(playerid, NOTIFICATION_ERROR, "You are unconscious!");
        return 0;
    }

    if(AccountData[playerid][ActivityTime] >= 15)
    {
        KillTimer(pTimerImpound[playerid]);
        pTimerImpound[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        
        new impoundtime = GetPVarInt(playerid, "ImpoundTime");
        new fee = GetPVarInt(playerid, "ImpoundFee");
        new reason[128];
        GetPVarString(playerid, "ImpoundReason", reason, sizeof(reason));

        foreach(new i : PvtVehicles) if (PlayerVehicle[i][pVehExists] && PlayerVehicle[i][pVehPhysic] == VID)
        {
            foreach(new player : Player)
            {
                if(PlayerVehicle[i][pVehOwnerID] == AccountData[player][pID])
                {
                    SendClientMessageEx(player, X11_ORANGE1, "[IMPOUND]:"WHITE" Your vehicle has been impounded for: %d Days // Fine: %s // Reason: %s", impoundtime, FormatMoney(fee), reason);
                }
            }

            PlayerVehicle[i][pVehImpounded] = true;
            PlayerVehicle[i][pVehImpoundFee] = fee;
            PlayerVehicle[i][pVehImpoundDuration] = gettime() + (3600 * 24 * impoundtime);
            format(PlayerVehicle[i][pVehImpoundReason], sizeof(reason), reason);

            if(IsValidVehicle(PlayerVehicle[i][pVehPhysic])) DestroyVehicle(PlayerVehicle[i][pVehPhysic]);
            PlayerVehicle[i][pVehPhysic] = INVALID_VEHICLE_ID;

            new dbstr[258];
            mysql_format(g_SQL, dbstr, sizeof(dbstr), "UPDATE `player_vehicles` SET `PVeh_Impounded`=1, `PVeh_ImpoundedTime`=%d, `PVeh_ImpoundedPrice`=%d, `PVeh_ImpoundedReason`='%s' WHERE `id`=%d", PlayerVehicle[i][pVehImpoundDuration], PlayerVehicle[i][pVehImpoundFee], PlayerVehicle[i][pVehImpoundReason], PlayerVehicle[i][pVehID]);
            mysql_tquery(g_SQL, dbstr);
        }
        NearestVehicleID[playerid] = INVALID_VEHICLE_ID;
        AccountData[playerid][pTempVehID] = -1;
    }
    else
    {
        AccountData[playerid][ActivityTime] ++;

        static Float: progressvalue;
        progressvalue = AccountData[playerid][ActivityTime]*110/15;
        PlayerTextDrawTextSize(playerid, ProgressBar[playerid][1], progressvalue, 3.0);
        PlayerTextDrawShow(playerid, ProgressBar[playerid][1]);
        return 0;
    }
    return 1;
}

forward InsurancedVehicles(playerid, VID);
public InsurancedVehicles(playerid, VID)
{
    if(!IsPlayerConnected(playerid))
    {
        KillTimer(pTimerAsuransikan[playerid]);
        pTimerAsuransikan[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);
        return 0;
    }

    if(GetNearestVehicleToPlayer(playerid, 3.5, false) != VID)
    {
        KillTimer(pTimerAsuransikan[playerid]);
        pTimerAsuransikan[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        ShowTDN(playerid, NOTIFICATION_ERROR, "You are too far from the vehicle!");
        return 0;
    }

    if(AccountData[playerid][pInjured])
    {
        KillTimer(pTimerAsuransikan[playerid]);
        pTimerAsuransikan[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        ShowTDN(playerid, NOTIFICATION_ERROR, "You are unconscious!");
        return 0;
    }

    if(AccountData[playerid][ActivityTime] >= 10)
    {
        KillTimer(pTimerAsuransikan[playerid]);
        pTimerAsuransikan[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        
        foreach(new i : PvtVehicles) if (PlayerVehicle[i][pVehExists] && PlayerVehicle[i][pVehPhysic] == VID)
        {
            PlayerVehicle[i][pVehInsuranced] = true;
            if(IsValidVehicle(PlayerVehicle[i][pVehPhysic])) DestroyVehicle(PlayerVehicle[i][pVehPhysic]);
            PlayerVehicle[i][pVehPhysic] = INVALID_VEHICLE_ID;
        }
        NearestVehicleID[playerid] = INVALID_VEHICLE_ID;
        AccountData[playerid][pTempVehID] = -1;
        ShowTDN(playerid, NOTIFICATION_SUKSES, "Successfully confiscated vehicle to insurance");
    }
    else
    {
        AccountData[playerid][ActivityTime] ++;

        static Float:progressvalue;
        progressvalue = AccountData[playerid][ActivityTime] * 103/10;
        PlayerTextDrawTextSize(playerid, ProgressBar[playerid][1], progressvalue, 3.0);
        PlayerTextDrawShow(playerid, ProgressBar[playerid][1]);
        return 0;
    }
    return 1;
}

forward BreachVehicleKey(playerid, VID);
public BreachVehicleKey(playerid, VID)
{
    if(VID == -1) return 0;

    if(!IsPlayerConnected(playerid))
    {
        KillTimer(pTimerDuringBobol[playerid]);
        pTimerDuringBobol[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);
        return 0;
    }

    if(GetNearestVehicleToPlayer(playerid, 3.5, false) != VID)
    {
        ShowTDN(playerid, NOTIFICATION_ERROR, "You are too far from the vehicle!");
        KillTimer(pTimerDuringBobol[playerid]);
        pTimerDuringBobol[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        return 0;
    }

    if(AccountData[playerid][pInjured])
    {
        ShowTDN(playerid, NOTIFICATION_ERROR, "You are unconscious!");
        KillTimer(pTimerDuringBobol[playerid]);
        pTimerDuringBobol[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        return 0;
    }

    if(AccountData[playerid][ActivityTime] >= 15)
    {
        KillTimer(pTimerDuringBobol[playerid]);
        pTimerDuringBobol[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        
        foreach(new i : PvtVehicles) if (PlayerVehicle[i][pVehExists] && PlayerVehicle[i][pVehPhysic] == VID)
        {
            PlayerVehicle[i][pVehLocked] = false;
            LockVehicle(PlayerVehicle[i][pVehPhysic], false);
            ToggleVehicleLights(PlayerVehicle[i][pVehPhysic], false);
        }
        NearestVehicleID[playerid] = INVALID_VEHICLE_ID;
        AccountData[playerid][pTempVehID] = -1;
        ShowTDN(playerid, NOTIFICATION_SUKSES, "Successfully breached the vehicle lock!");
    }
    else
    {
        AccountData[playerid][ActivityTime] ++;

        static Float: progressvalue;
        progressvalue = AccountData[playerid][ActivityTime]*110/15;
        PlayerTextDrawTextSize(playerid, ProgressBar[playerid][1], progressvalue, 3.0);
        PlayerTextDrawShow(playerid, ProgressBar[playerid][1]);
        return 0;
    }
    return 1;
}

forward MakePlate(playerid, vehicleid);
public MakePlate(playerid, vehicleid)
{
    if(vehicleid == -1) return false;

    if(!IsPlayerConnected(playerid))
    {
        KillTimer(pTimerMakePlate[playerid]);
        pTimerMakePlate[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);
        return 0;
    }

    if(IsPlayerInjured(playerid))
    {
        ShowTDN(playerid, NOTIFICATION_ERROR, "You are unconscious!");
        KillTimer(pTimerMakePlate[playerid]);
        pTimerMakePlate[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        return 0;
    }

    if(GetNearestVehicleToPlayer(playerid, 3.5, false) != vehicleid)
    {
        ShowTDN(playerid, NOTIFICATION_ERROR, "You must be near the vehicle!");
        KillTimer(pTimerMakePlate[playerid]);
        pTimerMakePlate[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        return 0;
    }

    if(Inventory_Count(playerid, "Iron Plate") < 1)
    {
        ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have an Iron Plate!");
        KillTimer(pTimerMakePlate[playerid]);
        pTimerMakePlate[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        return 0;
    }

    if(AccountData[playerid][ActivityTime] >= 130)
    {
        KillTimer(pTimerMakePlate[playerid]);
        pTimerMakePlate[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);

        Inventory_Remove(playerid, "Iron Plate");
        ShowItemBox(playerid, "Removed 1x", "IRON PLATE", 3117);

        foreach(new iterid : PvtVehicles)
        {
            if(PlayerVehicle[iterid][pVehPhysic] == vehicleid && IsValidVehicle(PlayerVehicle[iterid][pVehPhysic]))
            {
                new xd1 = Random(sizeof(g_Alphabet)),
                    xd2 = Random(sizeof(g_Alphabet)),
                    xd3 = Random(sizeof(g_Alphabet));
                
                PlayerVehicle[iterid][pVehPlateOwn] = true;
                format(PlayerVehicle[iterid][pVehPlate], 128, "AE %d%d%d%d %s%s%s", random(10), random(10), random(10), random(10), g_Alphabet[xd1], g_Alphabet[xd2], g_Alphabet[xd3]);
                SavePlayerVehicle(iterid);
                
                RespawnVehicle(PlayerVehicle[iterid][pVehPhysic]);
                ShowTDN(playerid, NOTIFICATION_SUKSES, "Plate successfully installed on that vehicle!");
                foreach(new pid : Player) if(PlayerVehicle[iterid][pVehOwnerID] == AccountData[pid][pID])
                {
                    SendClientMessageEx(pid, -1, ""YELLOW"INFORMATION:"WHITE" Officer %s installed plate %s on your vehicle", ReturnName(playerid), PlayerVehicle[iterid][pVehPlate]);
                }
            }   
        }
    }
    else 
    {
        AccountData[playerid][ActivityTime] += 16.25;

        new Float: progressvalue;
        progressvalue = AccountData[playerid][ActivityTime]*110/130;
        PlayerTextDrawTextSize(playerid, ProgressBar[playerid][1], progressvalue, 3.0);
        PlayerTextDrawShow(playerid, ProgressBar[playerid][1]);
        return 0;
    }
    return 1;
}

/*DialogPages:PolisiSetRank(playerid, response, listitem, inputtext[])
{
    if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "You have cancelled the selection");
    if(AccountData[playerid][pFaction] != FACTION_POLISI) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not a Nexus City Police member!");
    if(AccountData[playerid][pFactionRank] < 14) return ShowTDN(playerid, NOTIFICATION_ERROR, "Minimum rank KOMJEN to access Boss Desk!");

    mysql_query(g_SQL, "SELECT * FROM `player_characters` WHERE `Char_Faction` = 1 ORDER BY `Char_FactionRank` DESC");
    new rows = cache_num_rows();
    if(rows)
    {
        cache_get_value_name_int(listitem, "pID", AccountData[playerid][pTempSQLFactMemberID]);
        cache_get_value_name_int(listitem, "Char_FactionRank", AccountData[playerid][pTempSQLFactRank]);
        if(AccountData[playerid][pID] == AccountData[playerid][pTempSQLFactMemberID]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You cannot change your own rank!");
        if(AccountData[playerid][pTempSQLFactRank] >= AccountData[playerid][pFactionRank]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Cannot manage rank above you!");
        ShowPlayerDialog(playerid, DIALOG_RANK_SET_POLISI, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Manage Rank", \
        "Please select a rank to assign (enter number only):\n\
        1. BRIPDA\n\
        2. BRIPTU\n\
        3. BRIPKA\n\
        4. AIPDA\n\
        5. AIPTU\n\
        6. IPDA\n\
        7. IPTU\n\
        8. AKP\n\
        9. KOMPOL\n\
        10. AKPB\n\
        11. KOMBES\n\
        12. BRIGJEN\n\
        13. IRJEN\n\
        14. KOMJEN\n\
        15. JENDPOL", "Set", "Cancel");
    }
    return 1;
}

DialogPages:PolisiKickMember(playerid, response, listitem, inputtext[])
{
    if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "You have cancelled the selection");
    if(AccountData[playerid][pFaction] != FACTION_POLISI) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not a Nexus City Police member!");
    if(AccountData[playerid][pFactionRank] < 14) return ShowTDN(playerid, NOTIFICATION_ERROR, "Minimum rank KOMJEN to access Boss Desk!");

    mysql_query(g_SQL, "SELECT * FROM `player_characters` WHERE `Char_Faction` = 1 ORDER BY `Char_FactionRank` DESC");
    if(cache_num_rows())
    {
        new pidrow, fckname[64], fckrank, fcklastlogin[30], kckstr[225], icsr[128];

        cache_get_value_name_int(listitem, "pID", pidrow);
        cache_get_value_name(listitem, "Char_Name", fckname);
        cache_get_value_name_int(listitem, "Char_FactionRank", fckrank);
        cache_get_value_name(listitem, "Char_LastLogin", fcklastlogin);

        if(AccountData[playerid][pID] == AccountData[playerid][pTempSQLFactMemberID]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You cannot kick yourself!");
        if(AccountData[playerid][pTempSQLFactRank] >= AccountData[playerid][pFactionRank]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Cannot kick rank above you!");

        // check faction vehicles
        new strgbg[158];
        mysql_format(g_SQL, strgbg, sizeof(strgbg), "DELETE FROM `player_vehicles` WHERE `PVeh_OwnerID`=%d AND `PVeh_Faction` = 1", pidrow);
        mysql_tquery(g_SQL, strgbg);

        foreach(new i : Player)
        {
            if(AccountData[i][IsLoggedIn] && AccountData[i][pSpawned] && pidrow == AccountData[i][pID])
            {
                AccountData[i][pFaction] = 0;
                AccountData[i][pFactionRank] = 0;

                //if private vehicle exists in server and player is online, destroy physical vehicle
                foreach(new pvid : PvtVehicles)
                {
                    if(PlayerVehicle[pvid][pVehExists] && PlayerVehicle[pvid][pVehOwnerID] == AccountData[i][pID])
                    {
                        if(PlayerVehicle[pvid][pVehFaction] == FACTION_POLISI)
                        {
                            PlayerVehicle[pvid][pVehExists] = false;

                            if(IsValidVehicle(PlayerVehicle[pvid][pVehPhysic]))
                            {
                                DisableVehicleSpeedCap(PlayerVehicle[pvid][pVehPhysic]);
                                SetVehicleNeonLights(PlayerVehicle[pvid][pVehPhysic], false, PlayerVehicle[pvid][pVehNeon], 0);

                                DestroyVehicle(PlayerVehicle[pvid][pVehPhysic]);
                                PlayerVehicle[pvid][pVehPhysic] = INVALID_VEHICLE_ID;
                            }

                            Iter_Remove(PvtVehicles, pvid);
                        }
                    }
                }
                if(AccountData[i][pDutyPD])
                    AccountData[i][pDutyPD] = false;
                if(AccountData[i][pUsingUniform])
					AccountData[i][pUsingUniform] = false;
				SetPlayerSkin(i, AccountData[i][pSkin]);
                RefreshFactionMap(i);
                ShowTDN(i, NOTIFICATION_WARNING, "You have been kicked from Nexus City Police faction!");
            }
        }
        mysql_format(g_SQL, icsr, sizeof(icsr), "UPDATE `player_characters` SET `Char_Faction`=0, `Char_FactionRank`=0, `Char_UsingUniform`=0 WHERE `pID`=%d", pidrow);
        mysql_tquery(g_SQL, icsr);
        format(kckstr, sizeof(kckstr), "You have successfully kicked member:\n\
        Name: %s\n\
        Rank: %s\n\
        Last Online: %s", fckname, PolisiRank[fckrank], fcklastlogin);
        ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, ""TCRP"Nexus City "WHITE"- Kick Member",
        kckstr, "Close", "");

        AccountData[playerid][pTempSQLFactMemberID] = -1;
        AccountData[playerid][pTempSQLFactRank] = 0;
    }
    return 1;
}*/

forward OnPolisiDeposit(playerid);
public OnPolisiDeposit(playerid)
{
    BrankasLastUse[playerid] = 0;
    ShowTDN(playerid, NOTIFICATION_SUKSES, "You have successfully stored the item");
    FactionBrankas[playerid][factionBrankasID] = 0;
    FactionBrankas[playerid][factionBrankasTemp] = EOS;
    FactionBrankas[playerid][factionBrankasModel] = 0;
    FactionBrankas[playerid][factionBrankasQuant] = 0;
    return 1;
}

CheckPlayerInSpike(playerid)
{
    if(GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
    {
        foreach(new i : Player) if(AccountData[i][pSpawned] && AccountData[i][IsLoggedIn])
        {
            if(PlayerFactionPoliceVars[i][PoliceRanjauObjid] && IsPlayerInRangeOfPoint(playerid, 3.5, PlayerFactionPoliceVars[i][PoliceRanjauPos][0], PlayerFactionPoliceVars[i][PoliceRanjauPos][1], PlayerFactionPoliceVars[i][PoliceRanjauPos][2]))
            {
                if(IsPlayerInAnyVehicle(playerid))
				{
					new carid = GetPlayerVehicleID(playerid);
					GetVehicleDamageStatus(carid, PlayerVehicle[carid][pVehDamage][0], PlayerVehicle[carid][pVehDamage][1], PlayerVehicle[carid][pVehDamage][2], PlayerVehicle[carid][pVehDamage][3]);
					PlayerVehicle[carid][pVehDamage][3] = encode_tires(1, 1, 1, 1);
					UpdateVehicleDamageStatus(carid, PlayerVehicle[carid][pVehDamage][0], PlayerVehicle[carid][pVehDamage][1], PlayerVehicle[carid][pVehDamage][2], PlayerVehicle[carid][pVehDamage][3]);
				}
            }
        }
    }
    return 1;
}

encode_tires(tires1, tires2, tires3, tires4) {

	return tires1 | (tires2 << 1) | (tires3 << 2) | (tires4 << 3);
}


CMD:suspect(playerid, params[])
{
    if(AccountData[playerid][pFaction] != FACTION_POLISI)
        return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not a Nexus City Police member!");
    
    if(!AccountData[playerid][pDutyPD])
        return ShowTDN(playerid, NOTIFICATION_ERROR, "You must be On Duty police to use suspect tracking!");
    
    new otherid;
    if(sscanf(params, "d", otherid))
        return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/suspect [id]");

    if(otherid == INVALID_PLAYER_ID || !IsPlayerConnected(otherid))
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Invalid suspect!");

    TrackSuspect(otherid, playerid); 
    return 1;
}