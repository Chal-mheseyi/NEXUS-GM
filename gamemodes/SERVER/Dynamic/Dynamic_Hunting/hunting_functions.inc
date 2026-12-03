#include <YSI\y_hooks>
#define MAX_DYNAMIC_DEER (50)

enum e_hunting
{
    Float:DeerPOS[3],
    Float:DeerROT[3],

    STREAMER_TAG_OBJECT:DeerObject,
    STREAMER_TAG_AREA:HuntArea,
    STREAMER_TAG_3D_TEXT_LABEL:DeerLabel,

    DeerTime,
    DeerInterior,
    DeerWorld,
    DeerShoot,
    DeerLabelText[128]
};
new HuntData[MAX_DYNAMIC_DEER][e_hunting],
    Iterator:Hunt<MAX_DYNAMIC_DEER>;

/* Vars */
new bool: DurringHunting[MAX_PLAYERS];
new pTimerTakeDeer[MAX_PLAYERS] = {-1, ...};
new WeaponHunting = 34;

forward LoadDeer();
public LoadDeer()
{
    new id, rows = cache_num_rows();
    new Cache:Deercache;
    if(rows)
    {
        Deercache = cache_save();

        for(new i = 0; i < rows; i ++)
        {
            cache_get_value_name_int(i, "DeerID", id);

            cache_get_value_name_int(i, "DeerInterior", HuntData[id][DeerInterior]);
            cache_get_value_name_int(i, "DeerWorld", HuntData[id][DeerWorld]);
            cache_get_value_name_int(i, "DeerTime", HuntData[id][DeerTime]);

            cache_get_value_name_float(i, "DeerX", HuntData[id][DeerPOS][0]);
            cache_get_value_name_float(i, "DeerY", HuntData[id][DeerPOS][1]);
            cache_get_value_name_float(i, "DeerZ", HuntData[id][DeerPOS][2]);
            cache_get_value_name_float(i, "DeerRX", HuntData[id][DeerROT][0]);
            cache_get_value_name_float(i, "DeerRY", HuntData[id][DeerROT][1]);
            cache_get_value_name_float(i, "DeerRZ", HuntData[id][DeerROT][2]);
            
            HuntData[id][HuntArea] = CreateDynamicRectangle(-654.199951171875, -2392.10009765625, -399.199951171875, -2217.10009765625);
            HuntRefresh(id);
            Iter_Add(Hunt, id);
        }
        printf("[Dynamic Deer]: Total Deers loaded: %d", rows);

        if(cache_is_valid(Deercache))
        {
            cache_delete(Deercache);
            printf("[Dynamic Deer]: Cache successfully deleted.");
        }
        else
        {
            printf("[Dynamic Deer]: Cache invalid or already deleted.");
        }
    }
    return 1;
}

HuntRefresh(id)
{
    if(id != -1)
    {
        if(IsValidDynamicObject(HuntData[id][DeerObject]))
            DestroyDynamicObject(HuntData[id][DeerObject]);
        
        if(IsValidDynamic3DTextLabel(HuntData[id][DeerLabel]))
            DestroyDynamic3DTextLabel(HuntData[id][DeerLabel]);
        
        if(HuntData[id][DeerPOS][0] != 0.0 || HuntData[id][DeerPOS][1] != 0.0 || HuntData[id][DeerPOS][2] != 0.0)
        {
            HuntData[id][DeerObject] = CreateDynamicObject(19315, HuntData[id][DeerPOS][0], HuntData[id][DeerPOS][1], HuntData[id][DeerPOS][2], HuntData[id][DeerROT][0], HuntData[id][DeerROT][1], HuntData[id][DeerROT][2], HuntData[id][DeerWorld], HuntData[id][DeerInterior], -1, 150.0, 150.0);
            HuntData[id][DeerLabel] = CreateDynamic3DTextLabel("Deer\n"GREEN"Available", -1, HuntData[id][DeerPOS][0], HuntData[id][DeerPOS][1], HuntData[id][DeerPOS][2] + 0.8, 10.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);
        }
    }
    return 1;
}

HuntNearest(playerid)
{
    foreach(new i : Hunt) if (IsPlayerInRangeOfPoint(playerid, 2.5, HuntData[i][DeerPOS][0], HuntData[i][DeerPOS][1], HuntData[i][DeerPOS][2]))
    {
        return i;
    }
    return -1;
}

HuntSave(id)
{
    new shstr[596];
    format(shstr, sizeof(shstr), "UPDATE `hunting` SET `DeerX`=%f, `DeerY`=%f, `DeerZ`=%f, `DeerRX`=%f, `DeerRY`=%f, `DeerRZ`=%f, `DeerInterior`=%d, `DeerWorld`=%d, `DeerTime`=%d WHERE `DeerID`=%d", HuntData[id][DeerPOS][0], HuntData[id][DeerPOS][1], HuntData[id][DeerPOS][2], HuntData[id][DeerROT][0], HuntData[id][DeerROT][1], HuntData[id][DeerROT][2], HuntData[id][DeerInterior], HuntData[id][DeerWorld], HuntData[id][DeerTime],
    id);
    return mysql_tquery(g_SQL, shstr);
}

Hunt_BeingEdited(id)
{
    if(!Iter_Contains(Hunt, id)) 
        return 0;
    
    foreach(new i : Player) if (AccountData[i][EditingDeerID] == id) return 1;
    return 0;
}

CMD:adddeer(playerid, params[])
{
    if(!SQL_IsCharacterLogged(playerid))
        return 0;
    
    if(AccountData[playerid][pAdmin] < 6) return PermissionError(playerid);

    new 
        id = Iter_Free(Hunt),
        Float:X,
        Float:Y,
        Float:Z,
        twsmk[596];
    
    if(id == -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Cannot add more deer!");
    GetPlayerPos(playerid, X, Y, Z);

    HuntData[id][DeerPOS][0] = X;
    HuntData[id][DeerPOS][1] = Y;
    HuntData[id][DeerPOS][2] = Z;
    HuntData[id][DeerROT][0] = HuntData[id][DeerROT][1] = HuntData[id][DeerROT][2] = 0.0;
    HuntData[id][DeerInterior] = GetPlayerInterior(playerid);
    HuntData[id][DeerWorld] = GetPlayerVirtualWorld(playerid);
    HuntData[id][DeerTime] = 0;
    HuntData[id][DeerShoot] = 0;

    HuntRefresh(id);
    Iter_Add(Hunt, id);

    mysql_format(g_SQL, twsmk, sizeof(twsmk), "INSERT INTO `hunting` SET `DeerID`=%d, `DeerX`=%f, `DeerY`=%f, `DeerZ`=%f, `DeerRX`=%f, `DeerRY`=%f, `DeerRZ`=%f, \
    `DeerInterior`=%d, `DeerWorld`=%d, `DeerTime`=%d", id, HuntData[id][DeerPOS][0], HuntData[id][DeerPOS][1], HuntData[id][DeerPOS][2], HuntData[id][DeerROT][0],
    HuntData[id][DeerROT][1], HuntData[id][DeerROT][2], HuntData[id][DeerInterior], HuntData[id][DeerWorld],HuntData[id][DeerTime]);
    mysql_tquery(g_SQL, twsmk, "OnDeerCreated", "dd", playerid, id);
    return 1;
}

CMD:editdeer(playerid, params[])
{
    if(!SQL_IsCharacterLogged(playerid))
        return 0;
    
    if(AccountData[playerid][pAdmin] < 6) return PermissionError(playerid);
    if(AccountData[playerid][EditingDeerID] != -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are still editing a Deer!");
    
    new 
        id
    ;
    if(sscanf(params, "d", id)) return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/edithunt [deer id]");
    if(!Iter_Contains(Hunt, id)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Deer ID does not exist!");
    if(id < 0 || id > MAX_DYNAMIC_DEER) return ShowTDN(playerid, NOTIFICATION_ERROR, "Invalid Deer ID!");
    if(!IsPlayerInRangeOfPoint(playerid, 15.0, HuntData[id][DeerPOS][0], HuntData[id][DeerPOS][1], HuntData[id][DeerPOS][2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not near the dynamic deer!");
    AccountData[playerid][EditingDeerID] = id;
    EditDynamicObject(playerid, HuntData[id][DeerObject]);
    return 1;
}

CMD:removedeer(playerid, params[])
{
    if(!SQL_IsCharacterLogged(playerid))
        return 0;
    
    if(AccountData[playerid][pAdmin] < 5) return PermissionError(playerid);

    new id, icsr[255];
    if(sscanf(params, "d", id)) return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/removehunt [id]");
    if(!Iter_Contains(Hunt, id)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Deer ID does not exist!");
    if(id < 0 || id > MAX_DYNAMIC_DEER) return ShowTDN(playerid, NOTIFICATION_ERROR, "Invalid Deer ID!");
    if(Hunt_BeingEdited(id)) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are in edit mode!");

    HuntData[id][DeerPOS][0] = HuntData[id][DeerPOS][1] = HuntData[id][DeerPOS][2] = 0.0;
    HuntData[id][DeerROT][0] = HuntData[id][DeerROT][1] = HuntData[id][DeerROT][2] = 0.0;
    HuntData[id][DeerInterior] = HuntData[id][DeerWorld] = 0;
    HuntData[id][DeerTime] = 0;

    HuntRefresh(id);
    Iter_Remove(Hunt, id);

    SendStaffMessage(X11_ARWIN, ""RED"%s"ARWIN1" has deleted Dynamic Hunt ID: %d", GetAdminName(playerid), id);
    mysql_format(g_SQL, icsr, sizeof(icsr), "DELETE FROM `hunting` WHERE `DeerID`=%d", id);
    mysql_tquery(g_SQL, icsr);
    return 1;
}

CMD:gotodeer(playerid, params[])
{
    if(!SQL_IsCharacterLogged(playerid))
        return 0;
    
    if(AccountData[playerid][pAdmin] < 1) return PermissionError(playerid);

    new id;
    if(sscanf(params, "d", id)) return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/gotodeer [id]");
    if(!Iter_Contains(Hunt, id)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Deer ID does not exist!");
    if(id < 0 || id >= MAX_DYNAMIC_DEER) return ShowTDN(playerid, NOTIFICATION_ERROR, "Invalid Deer ID!");

    SendStaffMessage(X11_ARWIN, ""RED"%s"ARWIN1" teleported to Dynamic Deer ID: %d.", GetAdminName(playerid), id);
    SetPlayerPos(playerid, HuntData[id][DeerPOS][0], HuntData[id][DeerPOS][1] + 0.2, HuntData[id][DeerPOS][2]);
    AccountData[playerid][pInHouse] = -1;
    AccountData[playerid][pInRusun] = -1;
    AccountData[playerid][pInDoor] = -1;
    AccountData[playerid][pInBiz] = -1;
    AccountData[playerid][pInFamily] = -1;
    return 1;
}

forward OnDeerCreated(playerid, id);
public OnDeerCreated(playerid, id)
{
    SendStaffMessage(X11_ARWIN, ""RED"%s"ARWIN1" has created Dynamic Deer ID: %d.", GetAdminName(playerid), id);
    HuntSave(id);
    return 1;
}

/* Commands */
CMD:hunt(playerid, params[])
{
    if(!IsPlayerInDynamicArea(playerid, HuntingArea[Hunting])) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not in the hunting zone!");

    if(!DurringHunting[playerid]) // make sure player is not already in hunting mode
    {
        DurringHunting[playerid] = true;

        // Give them hunting weapon
        GivePlayerWeapon(playerid, WeaponHunting, 100);

        ShowTDN(playerid, NOTIFICATION_SUKSES, "You have successfully entered hunting mode");
    }
    else ShowTDN(playerid, NOTIFICATION_ERROR, "You are already in hunting mode!");
    return 1;
}

/* Hooks */
hook OnPlayerConnected(playerid)
{
    DurringHunting[playerid] = false;
    pTimerTakeDeer[playerid] = -1;
    return 1;
}

hook OnPlayerDisconnect(playerid, reason)
{
    if(DurringHunting[playerid]) {
        RemovePlayerWeapon(playerid, WeaponHunting);
    }
    KillTimer(pTimerTakeDeer[playerid]);
    DurringHunting[playerid] = false;
    pTimerTakeDeer[playerid] = -1;
    return 1;
}

hook OnPlayerEnterDynArea(playerid, STREAMER_TAG_AREA:areaid)
{
    if(!DurringHunting[playerid])
    {
        if(areaid == HuntingArea[Hunting])
        {
            SendClientMessageEx(playerid, -1, "[i] You have entered the Hunting Zone, use "YELLOW"'/hunt'"WHITE" to hunt");
        }
    }
    return 1;
}

hook OnPlayerLeaveDynArea(playerid, STREAMER_TAG_AREA:areaid)
{
    if(areaid == HuntingArea[Hunting])
    {
        if(DurringHunting[playerid])
        {
            DurringHunting[playerid] = false;
            RemovePlayerWeapon(playerid, WeaponHunting);
            SendClientMessageEx(playerid, -1, "[i] You left the hunting zone and automatically exited hunting mode");
        }
    }
    return 1;
}

hook OnPlayerKeyStateChange(playerid, newkeys, oldkeys)
{
    if(newkeys & KEY_YES && GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
    {
        new id = HuntNearest(playerid);
        if(id > -1) 
        {
            if(IsPlayerInRangeOfPoint(playerid, 1.5, HuntData[id][DeerPOS][0], HuntData[id][DeerPOS][1], HuntData[id][DeerPOS][2]))
            {
                if(HuntData[id][DeerShoot])
                {
                    if(HuntData[id][DeerTime] != 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "This deer has already been butchered by someone");
                    if(GetPlayerWeapon(playerid) != 4) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not holding a knife!");
                    if(AccountData[playerid][ActivityTime] != 0) return ShowTDN(playerid, NOTIFICATION_WARNING, "You are doing something, please wait!");

                    AccountData[playerid][ActivityTime] = 1;
                    HuntData[id][DeerTime] = 1;
                    pTimerTakeDeer[playerid] = SetTimerEx("ProcessDeer", 1000, true, "d", playerid);
                    PlayerTextDrawSetString(playerid, ProgressBar[playerid][2], "BUTCHERING DEER");
                    ShowProgressBar(playerid);
                    ApplyAnimation(playerid, "BOMBER", "BOM_Plant", 4.1, 1, 0, 0, 0, 0, 1);
                }
            }
        }

        if(IsPlayerInRangeOfPoint(playerid, 2.5, -1692.5179, -88.5486, 3.5670))
        {
            static shstr[522];
            format(shstr, sizeof(shstr), "Name\tQuantity\tSell Price\
            \nMeat\t%dx\t$15\
            \n"GRAY"Horn\t"GRAY"%dx\t"GRAY"$20\
            \nLeather\t%dx\t$20",
            Inventory_Count(playerid, "Daging"), Inventory_Count(playerid, "Tanduk"), Inventory_Count(playerid, "Kulit"));

            ShowPlayerDialog(playerid, DIALOG_HUNTING_SELL, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Sell Hunt Results",
            shstr, "Sell", "Cancel");
        }
    }
    return 1;
}

hook OnPlayerShootDynObject(playerid, weaponid, objectid, Float:x, Float:y, Float:z)
{
    for(new id = 0; id < MAX_DYNAMIC_DEER; id ++)
    {
        if(DurringHunting[playerid] && GetPlayerWeapon(playerid) == 34 && HuntData[id][DeerObject] == objectid)
        {
            if(HuntData[id][DeerTime] != 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "This deer is already dead!");

            HuntData[id][DeerShoot] = 1;
            SetDynamicObjectRot(HuntData[id][DeerObject], HuntData[id][DeerROT][0] + 90.0, HuntData[id][DeerROT][1], HuntData[id][DeerROT][2] - 0.5);
            UpdateDynamic3DTextLabelText(HuntData[id][DeerLabel], -1, "Deer\n"YELLOW"Shot\n"WHITE"Press "GREEN"Y"WHITE" to butcher the meat");
        }
    }
    return 1;
}

hook OnPlayerGiveDamage(playerid, damagedid, Float:amount, weaponid, bodypart)
{
    if(DurringHunting[playerid] && IsPlayerInDynamicArea(playerid, HuntingArea[Hunting]))
    {
        if(damagedid != INVALID_PLAYER_ID && weaponid == WeaponHunting)
        {
            static Float:health, Float:am;
            GetPlayerArmour(damagedid, am);
            GetPlayerHealth(damagedid, health);

            SetPlayerArmourEx(damagedid, am);
            SetPlayerHealthEx(damagedid, health);
            ShowTDN(playerid, NOTIFICATION_ERROR, "You are not allowed to shoot other players!");
            SetPlayerArmedWeapon(playerid, 0);
            return 0;
        }
    }
    return 1;
}

hook OnDialogResponse(playerid, dialogid, response, listitem, inputtext[])
{
    switch(dialogid)
    {
        case DIALOG_HUNTING_SELL:
        {
            if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "You have canceled the selection");
            if(!IsPlayerInRangeOfPoint(playerid, 2.5, -1692.5179, -88.5486, 3.5670)) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not at the hunting sell location!");
            switch(listitem)
            {
                case 0: //meat
                {
                    if(!PlayerHasItem(playerid, "Daging")) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have any meat to sell!");
                    
                    new value = Inventory_Count(playerid, "Daging");
                    GiveMoney(playerid, (value*15));
                    Inventory_Remove(playerid, "Daging", value);
                    ShowItemBox(playerid, sprintf("Received %sx", FormatMoney((value*15))), "Money", 1212);
                    SendClientMessageEx(playerid, -1, "[i] You sold "YELLOW"%dx"WHITE" meat for "GREEN"%s", value, FormatMoney((value*15)));
                }
                case 1: // horn
                {
                    if(!PlayerHasItem(playerid, "Tanduk")) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have any horns to sell!");
                    
                    new value = Inventory_Count(playerid, "Tanduk");
                    GiveMoney(playerid, (value*20));
                    Inventory_Remove(playerid, "Tanduk", value);
                    ShowItemBox(playerid, sprintf("Received %sx", FormatMoney((value*20))), "Money", 1212);
                    SendClientMessageEx(playerid, -1, "[i] You sold "YELLOW"%dx"WHITE" horns for "GREEN"%s", value, FormatMoney((value*20)));
                }
                case 2: // Leather
                {
                    if(!PlayerHasItem(playerid, "Kulit")) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have any leather to sell!");
                    
                    new value = Inventory_Count(playerid, "Kulit");
                    GiveMoney(playerid, (value*20));
                    Inventory_Remove(playerid, "Kulit", value);
                    ShowItemBox(playerid, sprintf("Received %sx", FormatMoney((value*20))), "Money", 1212);
                    SendClientMessageEx(playerid, -1, "[i] You sold "YELLOW"%dx"WHITE" leather for "GREEN"%s", value, FormatMoney((value*20)));
                }
            }
        }
    }
    return 1;
}

task HuntingUpdate[1000]()
{
    new hours, minutes, seconds, icsr[128];
    new timeText[64];

    foreach (new i : Hunt)
    {
        if (HuntData[i][DeerTime] == 0) 
            continue; // Skip if DeerTime is already 0

        HuntData[i][DeerTime]--;

        if (HuntData[i][DeerTime] == 0)
        {
            HuntData[i][DeerShoot] = 0;
            HuntData[i][DeerTime] = 0;

            // Update label only if it changes
            UpdateDynamic3DTextLabelText(HuntData[i][DeerLabel], -1, "Deer\n"GREEN"Available");
            HuntRefresh(i);

            // Update to database only when DeerTime actually changes
            mysql_format(g_SQL, icsr, sizeof(icsr), "UPDATE `hunting` SET `DeerTime`=0 WHERE `DeerID`=%d", i);
            mysql_tquery(g_SQL, icsr);
        }
        else
        {
            GetElapsedTime(HuntData[i][DeerTime], hours, minutes, seconds);

            // Format string only when needed
            format(timeText, sizeof(timeText), "Deer\n"RED"Unavailable\n"GREEN"%02d:%02d", minutes, seconds);

            // Update label only if time text changes
            if (strcmp(timeText, HuntData[i][DeerLabelText], false) != 0)
            {
                UpdateDynamic3DTextLabelText(HuntData[i][DeerLabel], -1, timeText);
                format(HuntData[i][DeerLabelText], 128, timeText);
            }
        }
    }
    return 1;
}



/* Functions */
forward ProcessDeer(playerid);
public ProcessDeer(playerid)
{
    new id = HuntNearest(playerid);
    if(id == -1) return 0;

    if(!IsPlayerConnected(playerid))
    {
        KillTimer(pTimerTakeDeer[playerid]);
        pTimerTakeDeer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);
        return 0;
    }

    if(!IsPlayerInRangeOfPoint(playerid, 2.0, HuntData[id][DeerPOS][0], HuntData[id][DeerPOS][1], HuntData[id][DeerPOS][2]))
    {
        ShowTDN(playerid, NOTIFICATION_ERROR, "You are not near the deer!");
        KillTimer(pTimerTakeDeer[playerid]);
        pTimerTakeDeer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);
        
        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        return 0;
    }

    if(GetTotalWeightFloat(playerid) >= 50)
    {
        ShowTDN(playerid, NOTIFICATION_ERROR, "Your inventory is full!");
        KillTimer(pTimerTakeDeer[playerid]);
        pTimerTakeDeer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);
        
        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        return 0;
    }

    if(GetPlayerWeapon(playerid) != 4)
    {
        ShowTDN(playerid, NOTIFICATION_ERROR, "You are not holding a knife!");
        KillTimer(pTimerTakeDeer[playerid]);
        pTimerTakeDeer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);
        
        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        return 0;
    }

    if(AccountData[playerid][pInjured])
    {
        ShowTDN(playerid, NOTIFICATION_ERROR, "You passed out while butchering the deer!");
        KillTimer(pTimerTakeDeer[playerid]);
        pTimerTakeDeer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);
        
        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        return 0;
    }

    if(AccountData[playerid][ActivityTime] >= 10)
    {
        KillTimer(pTimerTakeDeer[playerid]);
        pTimerTakeDeer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);
        
        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);

        new rand = RandomEx(1, 10);
        switch(rand)
        {
            case 0..2:
            {
                Inventory_Add(playerid, "Daging", 2806);
                ShowItemBox(playerid, "Received 1x", "Meat", 2806);
            }
            case 3..5:
            {
                Inventory_Add(playerid, "Kulit", 19560);
                ShowItemBox(playerid, "Received 1x", "Leather", 19560);
            }
            case 6..8:
            {
                Inventory_Add(playerid, "Tanduk", 6865);
                ShowItemBox(playerid, "Received 1x", "Horn", 6865);
            }
            case 9..10:
            {
                new randkulit = RandomEx(1, 5);
                Inventory_Add(playerid, "Kulit", 19560, randkulit);
                ShowItemBox(playerid, sprintf("Received %dx", randkulit), "Leather", 19560);
            }
        }
        GivePlayerXP(playerid, DEFAULT_XP);
        HuntData[id][DeerTime] = 120;
        HuntSave(id);
    }
    else 
    {
        AccountData[playerid][ActivityTime] ++;

        new Float:progressvalue;
        progressvalue = AccountData[playerid][ActivityTime] * 103/10;
        PlayerTextDrawTextSize(playerid, ProgressBar[playerid][1], progressvalue, 3.0);
        PlayerTextDrawShow(playerid, ProgressBar[playerid][1]);
        return 0;
    }
    return 1;
}