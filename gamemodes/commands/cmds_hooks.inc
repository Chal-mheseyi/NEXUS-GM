#include <YSI\y_hooks>
hook OnPlayerDisconnect(playerid, reason)
{
    if(AccountData[playerid][pTempVehID] != INVALID_VEHICLE_ID)
    {
        new vehicleid = AccountData[playerid][pTempVehID];
        if(AccountData[playerid][menuShowed] && IsBagasiOpened[vehicleid])
        {
            IsBagasiOpened[vehicleid] = false;
            SwitchVehicleBoot(vehicleid, false);
        }
    }

    if (GetPVarInt(playerid, "PlayerInTrunk") && TrunkVehEntered[AccountData[playerid][pTempVehID]] == playerid)
    {
        new vehicleid = AccountData[playerid][pTempVehID];
        new driver = GetVehicleDriver(vehicleid);
        if (driver != INVALID_PLAYER_ID) Info(driver, "The passenger in the trunk has left the server.");
        TrunkVehEntered[vehicleid] = INVALID_PLAYER_ID;
        DeletePVar(playerid, "PlayerInTrunk");
    }
    return 1;
}

hook OnDialogResponse(playerid, dialogid, response, listitem, inputtext[])
{
    if(dialogid == DIALOG_BAGASI)
    {
        if(AccountData[playerid][pTempVehID] == -1)
        {
            AccountData[playerid][menuShowed] = false;
            return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not checking any trunk!");
        }
        new vehid = AccountData[playerid][pTempVehID];

        if(!response)
        {
            IsBagasiOpened[vehid] = false;
            AccountData[playerid][menuShowed] = false; 
            SwitchVehicleBoot(PlayerVehicle[vehid][pVehPhysic], false);
            return 1;
        }

        switch(listitem)
        {
            case 0: //deposit
            {
                VehicleBagasi[playerid][vehiclebagasiID] = 0;
                VehicleBagasi[playerid][vehiclebagasiTemp] = EOS;
                VehicleBagasi[playerid][vehiclebagasiModel] = 0;
                VehicleBagasi[playerid][vehiclebagasiQuant] = 0;
                
                new str[1218], amounts, itemname[32], tss[128], Cache:execute;
                format(str, sizeof(str), "Item Name\tQuantity\tWeight (%.3f/30kg)\n", PlayerVehicle[vehid][pVehCapacity]);
                mysql_format(g_SQL, tss, sizeof(tss), "SELECT * FROM `inventory` WHERE `ID`=%d", AccountData[playerid][pID]);
                execute = mysql_query(g_SQL, tss, true);
                new rows = cache_num_rows();
                if(rows)
                {
                    for(new x; x < rows; ++x)
                    {
                        cache_get_value_name(x, "invItem", itemname);
                        cache_get_value_name_int(x, "invQuantity", amounts);
                        format(str, sizeof(str), "%s%s\t%d\t-\n", str, itemname, amounts);
                    }
                    ShowPlayerDialog(playerid, DIALOG_BAGASI_DEPOSIT, DIALOG_STYLE_TABLIST_HEADERS, sprintf("Trunk %s", PlayerVehicle[vehid][pVehPlate]), str, "Store", "Cancel");
                }
                else 
                {
                    AccountData[playerid][menuShowed] = false;
                    IsBagasiOpened[vehid] = false;
                    PlayerPlaySound(playerid, 5206, 0.0, 0.0, 0.0);
                    SwitchVehicleBoot(PlayerVehicle[vehid][pVehPhysic], false);
                    return ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, sprintf("Trunk %s", PlayerVehicle[vehid][pVehPlate]),
                    "You don't have any items to store!", "Close", "");
                }

                cache_delete(execute);
            }
            case 1: //withdraw
            {
                Vehicle_ShowBagasi(playerid, vehid);
            }
        }
    }
    else if(dialogid == DIALOG_BAGASI_DEPOSIT)
    {
        if(AccountData[playerid][pTempVehID] == -1)
        {
            AccountData[playerid][menuShowed] = false;
            return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not checking any trunk!");
        }
        new vehid = AccountData[playerid][pTempVehID];

        if(!response)
        {
            IsBagasiOpened[vehid] = false;
            AccountData[playerid][menuShowed] = false;
            SwitchVehicleBoot(PlayerVehicle[vehid][pVehPhysic], false);
            return 1;
        }

        if(listitem == -1)
        {
            IsBagasiOpened[vehid] = false;
            AccountData[playerid][menuShowed] = false;
            return ShowTDN(playerid, NOTIFICATION_ERROR, "You haven't selected an item!");
        }

        new tss[188], Cache:execute;
        mysql_format(g_SQL, tss, sizeof(tss), "SELECT * FROM `inventory` WHERE `ID`=%d", AccountData[playerid][pID]);
        execute = mysql_query(g_SQL, tss, true);
        if(cache_num_rows() > 0)
        {
            if(listitem >= 0 && listitem < cache_num_rows())
            {
                cache_get_value_name(listitem, "invItem", VehicleBagasi[playerid][vehiclebagasiTemp]);
                cache_get_value_name_int(listitem, "invModel", VehicleBagasi[playerid][vehiclebagasiModel]);
                cache_get_value_name_int(listitem, "invQuantity", VehicleBagasi[playerid][vehiclebagasiQuant]);

                new shstr[528];
                format(shstr, sizeof(shstr), "You are about to store item:\nName: %s\nQuantity in bag: %d\nPlease enter how many you want to put into the trunk:", VehicleBagasi[playerid][vehiclebagasiTemp], VehicleBagasi[playerid][vehiclebagasiQuant]);
                ShowPlayerDialog(playerid, DIALOG_BAGASI_IN, DIALOG_STYLE_INPUT, sprintf("Trunk %s", PlayerVehicle[vehid][pVehPlate]),
                shstr, "Input", "Cancel");
            }
        }

        cache_delete(execute);
    }
    else if(dialogid == DIALOG_BAGASI_IN)
    {
        new vehid = AccountData[playerid][pTempVehID];
        if(GetTickCount() - BagasiLastUse[playerid] < 2000)
        {
            AccountData[playerid][menuShowed] = false;
            IsBagasiOpened[vehid] = false;
            ShowTDN(playerid, NOTIFICATION_ERROR, "Please wait a moment!");
            return 1;
        }
        BagasiLastUse[playerid] = GetTickCount();
        if(AccountData[playerid][pTempVehID] == -1)
        {
            BagasiLastUse[playerid] = 0;
            AccountData[playerid][menuShowed] = false;
            return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not checking any trunk!");
        }

        if(!response)
        {
            BagasiLastUse[playerid] = 0;
            IsBagasiOpened[vehid] = false;
            AccountData[playerid][menuShowed] = false;
            SwitchVehicleBoot(PlayerVehicle[vehid][pVehPhysic], false);
            return 1;
        }

        if(AccountData[playerid][ActivityTime] != 0)
        {
            BagasiLastUse[playerid] = 0;
            IsBagasiOpened[vehid] = false;
            AccountData[playerid][menuShowed] = false;
            AccountData[playerid][pTempVehID] = -1;
            return ShowTDN(playerid, NOTIFICATION_WARNING, "You are doing something, wait until the progress is finished!");
        }

        new shstr[512];
        if(isnull(inputtext))
        {
            IsBagasiOpened[vehid] = true;
            AccountData[playerid][menuShowed] = true;
            format(shstr, sizeof(shstr), "You are about to store item:\nName: %s\nQuantity in bag: %d\nCannot be empty!\nPlease enter how many you want to put into the trunk:", VehicleBagasi[playerid][vehiclebagasiTemp], VehicleBagasi[playerid][vehiclebagasiQuant]);
            ShowPlayerDialog(playerid, DIALOG_BAGASI_IN, DIALOG_STYLE_INPUT, sprintf("Trunk %s", PlayerVehicle[vehid][pVehPlate]),
            shstr, "Input", "Cancel");
            return 1;
        }

        if(!IsNumeric(inputtext))
        {
            IsBagasiOpened[vehid] = true;
            AccountData[playerid][menuShowed] = true;
            format(shstr, sizeof(shstr), "You are about to store item:\nName: %s\nQuantity in bag: %d\nOnly numbers allowed!\nPlease enter how many you want to put into the trunk:", VehicleBagasi[playerid][vehiclebagasiTemp], VehicleBagasi[playerid][vehiclebagasiQuant]);
            ShowPlayerDialog(playerid, DIALOG_BAGASI_IN, DIALOG_STYLE_INPUT, sprintf("Trunk %s", PlayerVehicle[vehid][pVehPlate]),
            shstr, "Input", "Cancel");
            return 1;
        }

        if(strval(inputtext) < 1 || strval(inputtext) > VehicleBagasi[playerid][vehiclebagasiQuant])
        {
            IsBagasiOpened[vehid] = true;
            AccountData[playerid][menuShowed] = true;
            format(shstr, sizeof(shstr), "You are about to store item:\nName: %s\nQuantity in bag: %d\nInvalid quantity!\nPlease enter how many you want to put into the trunk:", VehicleBagasi[playerid][vehiclebagasiTemp], VehicleBagasi[playerid][vehiclebagasiQuant]);
            ShowPlayerDialog(playerid, DIALOG_BAGASI_IN, DIALOG_STYLE_INPUT, sprintf("Trunk %s", PlayerVehicle[vehid][pVehPlate]),
            shstr, "Input", "Cancel");
            return 1;
        }

        new quantity = strval(inputtext);

        if(PlayerVehicle[vehid][pVehWeight] >= PlayerVehicle[vehid][pVehCapacity])
        {
            IsBagasiOpened[vehid] = false;
            AccountData[playerid][menuShowed] = false;
            return ShowTDN(playerid, NOTIFICATION_ERROR, "Your trunk is full!");
        }

        SwitchVehicleBoot(PlayerVehicle[vehid][pVehPhysic], false);
        Inventory_Remove(playerid, VehicleBagasi[playerid][vehiclebagasiTemp], quantity);
        ShowItemBox(playerid, sprintf("Removed %dx", quantity), VehicleBagasi[playerid][vehiclebagasiTemp], VehicleBagasi[playerid][vehiclebagasiModel]);
        
        AddCapacityVehicle(vehid, VehicleBagasi[playerid][vehiclebagasiTemp], quantity);
        new invstr[1028], Cache:execute;
        mysql_format(g_SQL, shstr, sizeof(shstr), "SELECT * FROM `vehicle_bagasi` WHERE `vID`=%d AND `Item`='%s'", PlayerVehicle[vehid][pVehID], VehicleBagasi[playerid][vehiclebagasiTemp]);
        execute = mysql_query(g_SQL, shstr, true);
        new rows = cache_num_rows();
        if(rows > 0)
        {
            mysql_format(g_SQL, invstr, sizeof(invstr), "UPDATE `vehicle_bagasi` SET `Quantity` = `Quantity` + %d WHERE `vID` = %d AND `Item` = '%s'", quantity, PlayerVehicle[vehid][pVehID], VehicleBagasi[playerid][vehiclebagasiTemp]);
            mysql_tquery(g_SQL, invstr, "OnBagasiDeposit", "i", playerid);
        }
        else 
        {
            mysql_format(g_SQL, invstr, sizeof(invstr), "INSERT INTO `vehicle_bagasi` SET `vID`=%d, `Item`='%s', `Model`=%d, `Quantity`=%d", PlayerVehicle[vehid][pVehID], VehicleBagasi[playerid][vehiclebagasiTemp], VehicleBagasi[playerid][vehiclebagasiModel], quantity);
            mysql_tquery(g_SQL, invstr, "OnBagasiDeposit", "i", playerid);
        }
        
        IsBagasiOpened[vehid] = false;
        cache_delete(execute);
    }
    else if(dialogid == DIALOG_BAGASI_WITHDRAW)
    {
        if(AccountData[playerid][pTempVehID] == -1)
        {
            AccountData[playerid][menuShowed] = false;
            return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not checking any trunk!");
        }
        new vehid = AccountData[playerid][pTempVehID];

        if(!response)
        {
            IsBagasiOpened[vehid] = false;
            AccountData[playerid][menuShowed] = false;
            SwitchVehicleBoot(PlayerVehicle[vehid][pVehPhysic], false);
            return 1;
        }

        if(listitem == -1)
        {
            IsBagasiOpened[vehid] = false;
            AccountData[playerid][menuShowed] = false;
            return ShowTDN(playerid, NOTIFICATION_ERROR, "You haven't selected an item!");
        }

        new tss[100], Cache:execute;
        mysql_format(g_SQL, tss, sizeof(tss), "SELECT * FROM `vehicle_bagasi` WHERE `vID`=%d", PlayerVehicle[vehid][pVehID]);
        execute = mysql_query(g_SQL, tss, true);
        if(cache_num_rows() > 0)
        {
            if(listitem >= 0 && listitem < cache_num_rows())
            {
                cache_get_value_name_int(listitem, "ID", VehicleBagasi[playerid][vehiclebagasiID]);
                cache_get_value_name(listitem, "Item", VehicleBagasi[playerid][vehiclebagasiTemp]);
                cache_get_value_name_int(listitem, "Model", VehicleBagasi[playerid][vehiclebagasiModel]);
                cache_get_value_name_int(listitem, "Quantity", VehicleBagasi[playerid][vehiclebagasiQuant]);

                new shstr[512];
                format(shstr, sizeof(shstr), "You are about to take item:\nName: %s\nQuantity in trunk: %d\nPlease enter how many you want to take from the trunk:", VehicleBagasi[playerid][vehiclebagasiTemp], VehicleBagasi[playerid][vehiclebagasiQuant]);
                ShowPlayerDialog(playerid, DIALOG_BAGASI_OUT, DIALOG_STYLE_INPUT, sprintf("Trunk %s", PlayerVehicle[vehid][pVehPlate]),
                shstr, "Input", "Cancel");
            }
        }
        cache_delete(execute);
    }
    else if(dialogid == DIALOG_BAGASI_OUT)
    {
        if(AccountData[playerid][pTempVehID] == -1)
        {
            AccountData[playerid][menuShowed] = false;
            return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not checking any trunk!");
        }
        new vehid = AccountData[playerid][pTempVehID];

        if(!response)
        {
            IsBagasiOpened[vehid] = false;
            AccountData[playerid][menuShowed] = false;
            SwitchVehicleBoot(PlayerVehicle[vehid][pVehPhysic], false);
            return 1;
        }

        if(!IsValidVehicle(PlayerVehicle[vehid][pVehPhysic]))
        {
            IsBagasiOpened[vehid] = false;
            AccountData[playerid][menuShowed] = false;
            VehicleBagasi[playerid][vehiclebagasiID] = 0;
            VehicleBagasi[playerid][vehiclebagasiTemp] = EOS;
            VehicleBagasi[playerid][vehiclebagasiModel] = 0;
            VehicleBagasi[playerid][vehiclebagasiQuant] = 0;
            ShowTDN(playerid, NOTIFICATION_ERROR, "That vehicle is not valid!");
            return 1;
        }

        if(GetNearestVehicle(playerid) != PlayerVehicle[vehid][pVehPhysic])
        {
            IsBagasiOpened[vehid] = false;
            AccountData[playerid][menuShowed] = false;
            VehicleBagasi[playerid][vehiclebagasiID] = 0;
            VehicleBagasi[playerid][vehiclebagasiTemp] = EOS;
            VehicleBagasi[playerid][vehiclebagasiModel] = 0;
            VehicleBagasi[playerid][vehiclebagasiQuant] = 0;
            ShowTDN(playerid, NOTIFICATION_ERROR, "You must be near the trunk!");
            return 1;
        }

        new shstr[512];
        if(isnull(inputtext))
        {
            IsBagasiOpened[vehid] = true;
            AccountData[playerid][menuShowed] = true;
            format(shstr, sizeof(shstr), "You are about to take item:\nName: %s\nQuantity in trunk: %d\nCannot be empty!\nPlease enter how many you want to take from the trunk:", VehicleBagasi[playerid][vehiclebagasiTemp], VehicleBagasi[playerid][vehiclebagasiQuant]);
            ShowPlayerDialog(playerid, DIALOG_BAGASI_OUT, DIALOG_STYLE_INPUT, sprintf("Trunk %s", PlayerVehicle[vehid][pVehPlate]),
            shstr, "Input", "Cancel");
            return 1;
        }

        if(!IsNumeric(inputtext))
        {
            IsBagasiOpened[vehid] = true;
            AccountData[playerid][menuShowed] = true;
            format(shstr, sizeof(shstr), "You are about to take item:\nName: %s\nQuantity in trunk: %d\nOnly numbers allowed!\nPlease enter how many you want to take from the trunk:", VehicleBagasi[playerid][vehiclebagasiTemp], VehicleBagasi[playerid][vehiclebagasiQuant]);
            ShowPlayerDialog(playerid, DIALOG_BAGASI_OUT, DIALOG_STYLE_INPUT, sprintf("Trunk %s", PlayerVehicle[vehid][pVehPlate]),
            shstr, "Input", "Cancel");
            return 1;
        }

        if(strval(inputtext) < 1 || strval(inputtext) > VehicleBagasi[playerid][vehiclebagasiQuant])
        {
            IsBagasiOpened[vehid] = true;
            AccountData[playerid][menuShowed] = true;
            format(shstr, sizeof(shstr), "You are about to take item:\nName: %s\nQuantity in trunk: %d\nInvalid quantity!\nPlease enter how many you want to take from the trunk:", VehicleBagasi[playerid][vehiclebagasiTemp], VehicleBagasi[playerid][vehiclebagasiQuant]);
            ShowPlayerDialog(playerid, DIALOG_BAGASI_OUT, DIALOG_STYLE_INPUT, sprintf("Trunk %s", PlayerVehicle[vehid][pVehPlate]),
            shstr, "Input", "Cancel");
            return 1;
        }
        new quantity = strval(inputtext), jts[150];

        if(GetTotalWeightFloat(playerid) >= 50) 
        {
            IsBagasiOpened[vehid] = false;
            AccountData[playerid][menuShowed] = false;   
            return ShowTDN(playerid, NOTIFICATION_ERROR, "Your inventory is full!");
        }

        if(Inventory_Items(playerid) >= MAX_INVENTORY) 
        {
            IsBagasiOpened[vehid] = false;
            AccountData[playerid][menuShowed] = false;   
            return ShowTDN(playerid, NOTIFICATION_ERROR, "Your inventory is full!");
        }

        VehicleBagasi[playerid][vehiclebagasiQuant] -= quantity;
        if(VehicleBagasi[playerid][vehiclebagasiQuant] > 0)
        {
            mysql_format(g_SQL, jts, sizeof(jts), "UPDATE `vehicle_bagasi` SET `Quantity`=%d WHERE `ID`=%d", VehicleBagasi[playerid][vehiclebagasiQuant], VehicleBagasi[playerid][vehiclebagasiID]);
            mysql_tquery(g_SQL, jts);
        }
        else 
        {
            mysql_format(g_SQL, jts, sizeof(jts), "DELETE FROM `vehicle_bagasi` WHERE `ID`=%d", VehicleBagasi[playerid][vehiclebagasiID]);
            mysql_tquery(g_SQL, jts);
        }
        SwitchVehicleBoot(PlayerVehicle[vehid][pVehPhysic], false);
        Inventory_Add(playerid, VehicleBagasi[playerid][vehiclebagasiTemp], VehicleBagasi[playerid][vehiclebagasiModel], quantity);
        ShowItemBox(playerid, sprintf("Received %dx", quantity), VehicleBagasi[playerid][vehiclebagasiTemp], VehicleBagasi[playerid][vehiclebagasiModel]);
        ReduceCapacityVehicle(vehid, VehicleBagasi[playerid][vehiclebagasiTemp], quantity);

        IsBagasiOpened[vehid] = false;
        AccountData[playerid][menuShowed] = false;
        VehicleBagasi[playerid][vehiclebagasiID] = 0;
        VehicleBagasi[playerid][vehiclebagasiTemp] = EOS;
        VehicleBagasi[playerid][vehiclebagasiModel] = 0;
        VehicleBagasi[playerid][vehiclebagasiQuant] = 0;
    }
    if(dialogid == DIALOG_VHOLSTER)
    {
        if(!response)
        {
            SwitchVehicleBoot(PlayerVehicle[AccountData[playerid][pTempVehID]][pVehPhysic], false);
            NearestVehicleID[playerid] = INVALID_VEHICLE_ID;
            AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
            return 1;
        }
        if(response)
        {
            switch(listitem)
            {
                case 0: //store
                {
                    if(NearestVehicleID[playerid] == PlayerVehicle[AccountData[playerid][pTempVehID]][pVehPhysic])
                    {
                        new 
                            weaponid = GetPlayerWeaponEx(playerid),
                            ammo = GetPlayerAmmoEx(playerid);
                        
                        if(!weaponid)
                            return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not holding a weapon!");

                        if(!PlayerVehicle[AccountData[playerid][pTempVehID]][pVehWeapon][0])
                        {
                            PlayerVehicle[AccountData[playerid][pTempVehID]][pVehWeapon][0] = weaponid;
                            PlayerVehicle[AccountData[playerid][pTempVehID]][pVehAmmo][0] += ammo;
                        }
                        else if(!PlayerVehicle[AccountData[playerid][pTempVehID]][pVehWeapon][1])
                        {
                            PlayerVehicle[AccountData[playerid][pTempVehID]][pVehWeapon][1] = weaponid;
                            PlayerVehicle[AccountData[playerid][pTempVehID]][pVehAmmo][1] += ammo;
                        }
                        else if(!PlayerVehicle[AccountData[playerid][pTempVehID]][pVehWeapon][2])
                        {
                            PlayerVehicle[AccountData[playerid][pTempVehID]][pVehWeapon][2] = weaponid;
                            PlayerVehicle[AccountData[playerid][pTempVehID]][pVehAmmo][2] += ammo;
                        }
                        else 
                        {
                            SwitchVehicleBoot(PlayerVehicle[AccountData[playerid][pTempVehID]][pVehPhysic], false);
                            return ShowTDN(playerid, NOTIFICATION_ERROR, "This vehicle's holster is full!");
                        }

                        ResetWeapon(playerid, weaponid);
                        ShowTDN(playerid, NOTIFICATION_SUKSES, sprintf("Successfully stored %s in the trunk", ReturnWeaponName(weaponid)));
                        SwitchVehicleBoot(PlayerVehicle[AccountData[playerid][pTempVehID]][pVehPhysic], false);
                        SavePlayerVehicle(AccountData[playerid][pTempVehID]);
                        SavePlayerWeapon(playerid);
                    }
                    NearestVehicleID[playerid] = INVALID_VEHICLE_ID;
                    AccountData[playerid][pTempVehID] = -1;
                    return 1;
                }
                case 1: //take
                {
                    if(NearestVehicleID[playerid] == PlayerVehicle[AccountData[playerid][pTempVehID]][pVehPhysic])
                    {
                        new xjjs[528], count;
                        format(xjjs, sizeof(xjjs), "#\tWeapon\tAmmo\n");
                        for(new id; id < 3; id ++)
                        {
                            if(PlayerVehicle[AccountData[playerid][pTempVehID]][pVehWeapon][id])
                            {
                                format(xjjs, sizeof(xjjs), "%s"GREEN"%d\t"GREEN"%s\t"GREEN"%d\n", xjjs, id, ReturnWeaponName(PlayerVehicle[AccountData[playerid][pTempVehID]][pVehWeapon][id]), PlayerVehicle[AccountData[playerid][pTempVehID]][pVehAmmo][id]);
                                ListHolster[playerid][count++] = id;
                            }
                        }
                        if(!count)
                        {
                            SwitchVehicleBoot(PlayerVehicle[AccountData[playerid][pTempVehID]][pVehPhysic], false);
                            ShowTDN(playerid, NOTIFICATION_ERROR, "This vehicle's holster is empty!"); 
                            return 1;
                        }
                        ShowPlayerDialog(playerid, DIALOG_VHOLSTER_WITHDRAW, DIALOG_STYLE_TABLIST_HEADERS, sprintf("Holster %s", PlayerVehicle[AccountData[playerid][pTempVehID]][pVehPlate]), xjjs, "Take", "Cancel");
                    }
                }
            }
        }
    }
    else if(dialogid == DIALOG_VHOLSTER_WITHDRAW)
    {
        new id = ListHolster[playerid][listitem];
        if(!response)
        {
            SwitchVehicleBoot(NearestVehicleID[playerid], false);
            NearestVehicleID[playerid] = INVALID_VEHICLE_ID;
            AccountData[playerid][pTempVehID] = -1;
            return 1;
        }

        if(NearestVehicleID[playerid] == PlayerVehicle[AccountData[playerid][pTempVehID]][pVehPhysic])
        {
            if(PlayerVehicle[AccountData[playerid][pTempVehID]][pVehWeapon][id] != 0)
            {
                GivePlayerWeaponEx(playerid, PlayerVehicle[AccountData[playerid][pTempVehID]][pVehWeapon][id], PlayerVehicle[AccountData[playerid][pTempVehID]][pVehAmmo][id]);

                ShowTDN(playerid, NOTIFICATION_SUKSES, sprintf("Successfully took %s with %d ammo", ReturnWeaponName(PlayerVehicle[AccountData[playerid][pTempVehID]][pVehWeapon][id]), PlayerVehicle[AccountData[playerid][pTempVehID]][pVehAmmo][id]));

                PlayerVehicle[AccountData[playerid][pTempVehID]][pVehWeapon][id] = 0;
                PlayerVehicle[AccountData[playerid][pTempVehID]][pVehAmmo][id] = 0;
                SavePlayerVehicle(AccountData[playerid][pTempVehID]);
                SavePlayerWeapon(playerid);
            }
            SwitchVehicleBoot(PlayerVehicle[AccountData[playerid][pTempVehID]][pVehPhysic], false);
            NearestVehicleID[playerid] = INVALID_VEHICLE_ID;
            AccountData[playerid][pTempVehID] = -1;
            return 1;
        }
    }
    else if(dialogid == DIALOG_PLAYER_MENU)
    {
        if(!response) return 1;
        switch(listitem)
        {
            case 0: // view id card
            {
                if(!AccountData[playerid][Ktp]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have an ID Card!");
                ShowKTPTD(playerid);
            }
            case 1: // Show ID Card
            {
                if(!AccountData[playerid][Ktp]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have an ID Card!");
                foreach(new i : Player) if (IsPlayerConnected(i)) if (i != playerid)
                {
                    if(IsPlayerNearPlayer(playerid, i, 3.0))
                    {
                        PlayerTextDrawSetPreviewModel(i, ktpTextdraws[i][29], AccountData[playerid][pSkin]);
                        PlayerTextDrawShow(i, ktpTextdraws[i][29]);
                        ShowMyKTPTD(playerid, i);
                    }
                }
            }
            case 2: // View Driver's License
            {
                DisplayLicensi(playerid, playerid);
            }
            case 3: // Show Driver's License
            {
                foreach(new i : Player) if (IsPlayerConnected(i)) if (i != playerid)
                {
                    if(IsPlayerNearPlayer(playerid, i, 3.0))
                    {
                        DisplayLicensi(i, playerid);
                    }
                }
            }
            case 4: // View SKWB
            {
                if (!AccountData[playerid][pSKWB]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have a SKWB!");

                DisplaySKWB(playerid, playerid);
            }
            case 5: // show SKWB
            {
                if(!AccountData[playerid][pSKWB]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have a SKWB!");
                
                foreach(new i : Player) if (IsPlayerConnected(i))
                {
                    if(IsPlayerNearPlayer(playerid, i, 3.0))
                    {
                        DisplaySKWB(playerid, i);
                    }
                }
            }
        }
    }
    else if(dialogid == DIALOG_PLAYER_DOKUMENT)
    {
        if(!response) return 1;
        switch(listitem)
        {
            case 0: //view bpjs
            {
                if(!AccountData[playerid][pBPJS]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have BPJS/Expired!");
                DisplayBPJS(playerid, playerid);
            }
            case 1: //show bpjs
            {
                if(!AccountData[playerid][pBPJS]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have BPJS/Expired!");
                foreach(new i : Player) if (IsPlayerConnected(i)) if (i != playerid)
                {   
                    if(IsPlayerNearPlayer(playerid, i, 3.0))
                    {
                        DisplayBPJS(i, playerid);
                    }
                }
            }
            case 2: //view skck
            {
                if(!AccountData[playerid][pSKCK]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have SKCK/Expired!");
                DisplaySKCK(playerid, playerid);
            }
            case 3: //show skck
            {
                if(!AccountData[playerid][pSKCK]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have SKCK/Expired!");
                foreach(new i : Player) if (IsPlayerConnected(i)) if (i != playerid)
                {   
                    if(IsPlayerNearPlayer(playerid, i, 3.0))
                    {
                        DisplaySKCK(i, playerid);
                    }
                }
            }
            case 4: //view sks
            {
                if(!AccountData[playerid][pSKS]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have a Health Certificate/Expired!");
                DisplaySKS(playerid, playerid);
            }
            case 5: //show sks
            {
                if(!AccountData[playerid][pSKS]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have a Health Certificate/Expired!");
                foreach(new i : Player) if (IsPlayerConnected(i)) if (i != playerid)
                {   
                    if(IsPlayerNearPlayer(playerid, i, 3.0))
                    {
                        DisplaySKS(i, playerid);
                    }
                }
            }
        }
    }
    else if(dialogid == DIALOG_VEHICLE_MENU)
    {
        if(!response) 
        {
            NearestVehicleID[playerid] = INVALID_VEHICLE_ID;
            return 1;
        }

        new vehid = NearestVehicleID[playerid];
        if(SidejobVehicles(vehid) || VehicleCore[vehid][vehAdmin]) return ShowTDN(playerid, NOTIFICATION_ERROR, "That vehicle is static/sidejob!");
        switch(listitem)
        {
            case 0: //lock
            {
                foreach(new iterpv : PvtVehicles)
                {
                    if(PlayerVehicle[iterpv][pVehExists])
                    {
                        if(PlayerVehicle[iterpv][pVehPhysic] == vehid)
                        {
                            if(PlayerVehicle[iterpv][pVehOwnerID] != AccountData[playerid][pID])
                            {
                                NearestVehicleID[playerid] = INVALID_VEHICLE_ID;
                                return ShowTDN(playerid, NOTIFICATION_ERROR, "This vehicle is not yours!");
                            }

                            PlayerPlaySound(playerid, 1147, 0.0, 0.0, 0.0);
                            PlayerVehicle[iterpv][pVehLocked] = !(PlayerVehicle[iterpv][pVehLocked]);
                            
                            PlayerPlayNearbySound(playerid, SOUND_LOCK_CAR_DOOR);
                            LockVehicle(PlayerVehicle[iterpv][pVehPhysic], PlayerVehicle[iterpv][pVehLocked]);
                            ToggleVehicleLights(PlayerVehicle[iterpv][pVehPhysic], PlayerVehicle[iterpv][pVehLocked]);
                            GameTextForPlayer(playerid, sprintf("~w~%s %s", GetVehicleName(PlayerVehicle[iterpv][pVehPhysic]), PlayerVehicle[iterpv][pVehLocked] ? ("~r~Locked") : ("~g~Unlocked")), 4000, 4);
                            return 1;
                        }
                    }
                }

                if(AccountData[playerid][pJobVehicle] != 0)
                {
                    if(vehid == JobVehicle[AccountData[playerid][pJobVehicle]][Vehicle])
                    {
                        PlayerPlaySound(playerid, 1147, 0.0, 0.0, 0.0);
                        JobVehicle[AccountData[playerid][pJobVehicle]][Locked] = !(JobVehicle[AccountData[playerid][pJobVehicle]][Locked]);

                        PlayerPlayNearbySound(playerid, SOUND_LOCK_CAR_DOOR);
                        LockVehicle(JobVehicle[AccountData[playerid][pJobVehicle]][Vehicle], JobVehicle[AccountData[playerid][pJobVehicle]][Locked]);
                        ToggleVehicleLights(JobVehicle[AccountData[playerid][pJobVehicle]][Vehicle], JobVehicle[AccountData[playerid][pJobVehicle]][Locked]);
                        GameTextForPlayer(playerid, sprintf("~w~%s %s", GetVehicleName(JobVehicle[AccountData[playerid][pJobVehicle]][Vehicle]), JobVehicle[AccountData[playerid][pJobVehicle]][Locked] ? ("~r~Locked") : ("~g~Unlocked")), 4000, 4);
                    }
                    return 1;
                }

                if(PlayerElectricJob[playerid][ElectricVehicle] == vehid)
                {
                    PlayerPlaySound(playerid, 1147, 0.0, 0.0, 0.0);
                    PlayerElectricJob[playerid][ElectricLocked] = !(PlayerElectricJob[playerid][ElectricLocked]);

                    PlayerPlayNearbySound(playerid, SOUND_LOCK_CAR_DOOR);
                    LockVehicle(PlayerElectricJob[playerid][ElectricVehicle], PlayerElectricJob[playerid][ElectricLocked]);
                    ToggleVehicleLights(PlayerElectricJob[playerid][ElectricVehicle], PlayerElectricJob[playerid][ElectricLocked]);
                    GameTextForPlayer(playerid, sprintf("~w~%s %s", GetVehicleName(PlayerElectricJob[playerid][ElectricVehicle]), PlayerElectricJob[playerid][ElectricLocked] ? ("~r~Locked") : ("~g~Unlocked")), 4000, 4);
                    return 1;
                }
            }
            case 1: //lights
            {
                if(!IsEngineVehicle(vehid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "That vehicle is not an engine vehicle!");

                new lightstatus = GetLightStatus(vehid);
                foreach(new i : PvtVehicles)
                {
                    if(vehid == PlayerVehicle[i][pVehPhysic])
                    {
                        if(lightstatus)
                        {
                            if(PlayerVehicle[i][pVehNeon] > 0)
                            {
                                SetVehicleNeonLights(PlayerVehicle[i][pVehPhysic], false, PlayerVehicle[i][pVehNeon], 0);
                            }
                        }
                        else 
                        {
                            if(PlayerVehicle[i][pVehNeon] > 0)
                            {
                                SetVehicleNeonLights(PlayerVehicle[i][pVehPhysic], true, PlayerVehicle[i][pVehNeon], 0);
                            }
                        }
                    }
                }
                // turn off or on lights according to status
                SwitchVehicleLight(vehid, !lightstatus);
            }
            case 2: //hood
            {
                static Float:x, Float:y, Float:z;
                GetVehicleHood(vehid, x, y, z);

                if(!IsPlayerInRangeOfPoint(playerid, 2.0, x, y, z)) return ShowTDN(playerid, NOTIFICATION_ERROR, "You must be near the hood!");
                if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT) return ShowTDN(playerid, NOTIFICATION_ERROR, "You must be outside the vehicle!");
                switch (GetHoodStatus(vehid))
                {
                    case false:
                    {
                        SwitchVehicleBonnet(vehid, true);
                    }
                    case true:
                    {
                        SwitchVehicleBonnet(vehid, false);
                    }
                }
            }
            case 3: // trunk
            {
                static Float:x, Float:y, Float:z;
                GetVehicleBoot(vehid, x, y, z);

                if(!IsPlayerInRangeOfPoint(playerid, 2.0, x, y, z)) return ShowTDN(playerid, NOTIFICATION_ERROR, "You must be near the trunk!");
                if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT) return ShowTDN(playerid, NOTIFICATION_ERROR, "You must be outside the vehicle!");
                switch (GetTrunkStatus(vehid))
                {
                    case false:
                    {
                        SwitchVehicleBoot(vehid, true);
                    }
                    case true:
                    {
                        SwitchVehicleBoot(vehid, false);
                    }
                }
            }
            case 4: //trunk storage
            {
                static Float:x, Float:y, Float:z;
                GetVehicleBoot(vehid, x, y, z);

                if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT) return ShowTDN(playerid, NOTIFICATION_ERROR, "You must get out of the vehicle!");
                if(IsABike(vehid) || !IsAVehicleStorage(vehid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "This vehicle does not have a trunk!");
                if(AccountData[playerid][ActivityTime] != 0) return ShowTDN(playerid, NOTIFICATION_WARNING, "You are doing something, wait until the progress is finished!");
                if(!IsPlayerInRangeOfPoint(playerid, 1.8, x, y, z)) return ShowTDN(playerid, NOTIFICATION_ERROR, "You must be near the trunk!");
                
                foreach(new carid : PvtVehicles)
                {
                    if(vehid == PlayerVehicle[carid][pVehPhysic]) 
                    {
                        if(PlayerVehicle[carid][pVehLocked]) return ShowTDN(playerid, NOTIFICATION_ERROR, "That vehicle is locked!");
                        if(IsBagasiOpened[carid]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Someone is checking this trunk!");

                        IsBagasiOpened[carid] = true;
                        AccountData[playerid][menuShowed] = true;
                        AccountData[playerid][pTempVehID] = carid;
                        SwitchVehicleBoot(PlayerVehicle[carid][pVehPhysic], true);
                        SendRPMeAboveHead(playerid, "Opening the vehicle trunk", X11_PLUM1);
                        ShowPlayerDialog(playerid, DIALOG_BAGASI, DIALOG_STYLE_LIST, sprintf("Trunk %s", PlayerVehicle[carid][pVehPlate]), "Store Item\n"GRAY"Take Item", "Select", "Cancel");
                    }
                }
            }
            case 5: // Holster
            {
                static Float:x, Float:y, Float:z;
                GetVehicleBoot(vehid, x, y, z);
                if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT) return ShowTDN(playerid, NOTIFICATION_ERROR, "You must be outside the vehicle!");
                if(IsABike(vehid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "This vehicle does not have a trunk!");
                if(!IsPlayerInRangeOfPoint(playerid, 1.8, x, y, z)) return ShowTDN(playerid, NOTIFICATION_ERROR, "You must be near the trunk!");

                foreach(new carid : PvtVehicles)
                {
                    if(vehid == PlayerVehicle[carid][pVehPhysic])
                    {
                        if(PlayerVehicle[carid][pVehLocked]) return ShowTDN(playerid, NOTIFICATION_ERROR, "This vehicle is locked!");

                        AccountData[playerid][pTempVehID] = carid;
                        SwitchVehicleBoot(vehid, true);
                        ShowPlayerDialog(playerid, DIALOG_VHOLSTER, DIALOG_STYLE_LIST, sprintf("Holster %s", PlayerVehicle[carid][pVehPlate]), "Store Weapon\n"GRAY"Take Weapon", "Select", "Cancel");
                    }
                }
            }
            case 6: // Enter Trunk
            {
                static Float:x, Float:y, Float:z;
                GetVehicleBoot(vehid, x, y, z);
                if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT) return ShowTDN(playerid, NOTIFICATION_ERROR, "You must be outside the vehicle!");
                if(IsABike(vehid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "This vehicle does not have a trunk!");
                if(!IsPlayerInRangeOfPoint(playerid, 1.8, x, y, z)) return ShowTDN(playerid, NOTIFICATION_ERROR, "You must be near the trunk!");
                if(TrunkVehEntered[vehid] != INVALID_PLAYER_ID) return ShowTDN(playerid, NOTIFICATION_ERROR, "Someone is already in the trunk! (Max 1)");

                foreach(new carid : PvtVehicles)
                {
                    if(vehid == PlayerVehicle[carid][pVehPhysic])
                    {
                        if(PlayerVehicle[carid][pVehLocked]) 
                            return ShowTDN(playerid, NOTIFICATION_ERROR, "This vehicle is locked!");
                    }
                }

                TogglePlayerSpectating(playerid, true);
                PlayerSpectateVehicle(playerid, vehid);
                TrunkVehEntered[vehid] = playerid;
                
                AccountData[playerid][pTempVehID] = vehid;
                Info(playerid, "You entered the trunk of "YELLOW"%s"WHITE" use '"YELLOW"/exittrunk"WHITE"' to exit", GetVehicleName(vehid));
                SetPVarInt(playerid, "PlayerInTrunk", 1);
            }
        }
    }
    else if(dialogid == DIALOG_CHANGE_PASSWORD)
    {
        if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "You cancelled the password change for your account!");
        if(isnull(inputtext)) return ShowPlayerDialog(playerid, DIALOG_CHANGE_PASSWORD, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Change Password", 
        "Error: Cannot be empty!\nPlease enter the new password you want to apply:", "Change", "Cancel");

        if(IsNumeric(inputtext)) return ShowPlayerDialog(playerid, DIALOG_CHANGE_PASSWORD, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Change Password", 
        "Error: Cannot be only numbers!\nPlease enter the new password you want to apply:", "Change", "Cancel");

        if(strlen(inputtext) < 7 || strlen(inputtext) > 24) return ShowPlayerDialog(playerid, DIALOG_CHANGE_PASSWORD, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Change Password", 
        "Error: Cannot be less than 7 characters or more than 24 characters!\nPlease enter the new password you want to apply:", "Change", "Cancel");

        for (new i = 0; i < 16; i++) AccountData[playerid][pSalt][i] = random(94) + 33;
		SHA256_PassHash(inputtext, AccountData[playerid][pSalt], AccountData[playerid][pPassword], 65);

        new query[255];
        mysql_format(g_SQL, query, sizeof(query), "UPDATE `playerucp` SET `password`='%s', `salt`='%e' WHERE `ucp`='%s'", AccountData[playerid][pPassword], AccountData[playerid][pSalt], AccountData[playerid][pUCP]);
        mysql_tquery(g_SQL, query);
        ShowTDN(playerid, NOTIFICATION_INFO, sprintf("You have successfully changed your password. New Password "YELLOW"(%s)", inputtext));
    }
    /*else if(dialogid == DIALOG_MODSHOP)
    {
        if(response)
        {
            switch(listitem)
            {
                case 0:
				{   
					ShowPlayerSelectionMenu(playerid, MODEL_SELECTION_Transfender, "MODSHOP:", transfender, sizeof(transfender));
				}
				case 1:
				{   
					ShowPlayerSelectionMenu(playerid, MODEL_SELECTION_Waa, "MODSHOP:", waa, sizeof(waa));
			    }
				case 2:
				{   
					ShowPlayerSelectionMenu(playerid, MODEL_SELECTION_Loco, "MODSHOP:", loco, sizeof(loco));
			    }
				case 3:
				{
				    if(AccountData[playerid][pVip] < 2) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not a VIP user!");
				    static 
				        vehicle;
				    
				    vehicle = Vehicle_Nearest(playerid);
				    if(vehicle != INVALID_VEHICLE_ID) 
				    {
				    	Vehicle_TextAdd(playerid, vehicle, 18661, OBJECT_TYPE_TEXT);
				    	return 1;
				    } 
				    else ShowTDN(playerid, NOTIFICATION_ERROR, "Invalid vehicle id.");
				    
				}
				case 4:
				{
				    if(AccountData[playerid][pVip] < 2) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not a VIP user!");
				    static 
				        vehicle;
				    
				    vehicle = Vehicle_Nearest(playerid);
				    if(vehicle != INVALID_VEHICLE_ID) 
				    {
				    	Vehicle_SpotLightAdd(playerid, vehicle, 19281, OBJECT_TYPE_LIGHT);
				    	return 1;
				    } 
				    else ShowTDN(playerid, NOTIFICATION_ERROR, "Invalid vehicle id.");
				}
            }
        }
    }*/
    return 1;
}

AddCapacityVehicle(vehicleid, const item[], quantity)
{
    if(!strcmp(item, "Fried Rice"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.01;
    }
    else if(!strcmp(item, "Nescafe"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.01;
    }
    else if(!strcmp(item, "Batu Kotor"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.030;
    }
    else if(!strcmp(item, "Jollof Rice"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.01;
    }
    else if(!strcmp(item, "Kanabis"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.01;
    }
    else if(!strcmp(item, "Batu Bersih"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.030;
    }
    else if(!strcmp(item, "Pure Water"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.01;
    }
    else if(!strcmp(item, "Besi"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.01;
    }
    else if(!strcmp(item, "Tembaga"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.01;
    }
    else if(!strcmp(item, "Berlian"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.25;
    }
    else if(!strcmp(item, "Emas"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.10;
    }
    else if(!strcmp(item, "Gold"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.10;
    }
    else if(!strcmp(item, "Smartphone"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.25;
    }
    else if(!strcmp(item, "Radio"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.15;
    }
    else if(!strcmp(item, "Kayu"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.06;
    }
    else if(!strcmp(item, "Kayu Potongan"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.05;
    }
    else if(!strcmp(item, "Kayu Kemas"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.08;
    }
    else if(!strcmp(item, "Marijuana"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.02;
    }
    else if(!strcmp(item, "Benang"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.01;
    }
    else if(!strcmp(item, "Kain"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.04;
    }
    else if(!strcmp(item, "Pakaian"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.04;
    }
    else if(!strcmp(item, "Bandage"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.02;
    }
    else if(!strcmp(item, "Medkit"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.05;
    }
    else if(!strcmp(item, "Alprazolam"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.01;
    }
    else if(!strcmp(item, "Ayam Hidup"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.15;
    }
    else if(!strcmp(item, "Ayam Potong"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.10;
    }
    else if(!strcmp(item, "Ayam Kemas"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.05;
    }
    else if(!strcmp(item, "Food Waste"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.005;
    }
    else if(!strcmp(item, "Kevlar"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.90;
    }
    else if(!strcmp(item, "Botol"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.01;
    }
    else if(!strcmp(item, "Petrol"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.50;
    }
    else if(!strcmp(item, "Pure Oil"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.50;
    }
    else if(!strcmp(item, "GAS"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.60;
    }
    else if(!strcmp(item, "Ikan"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.02;
    }
    else if(!strcmp(item, "Rokok"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.01;
    }
    else if(!strcmp(item, "Pancingan"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.08;
    }
    else if(!strcmp(item, "Umpan"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.02;
    }
    else if(!strcmp(item, "Hiu"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.90;
    }
    else if(!strcmp(item, "Penyu"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.80;
    }
    else if(!strcmp(item, "Ikan Tawar"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.03;
    }
    else if(!strcmp(item, "Jerigen"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.25;
    }
    else if(!strcmp(item, "Tools Kit"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.30;
    }
    else if(!strcmp(item, "Repair Kit"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.35;
    }
    else if(!strcmp(item, "Linggis"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.05;
    }
    else if(!strcmp(item, "Hacking Tools"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.05;
    }
    else if(!strcmp(item, "Kunci T"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.05;
    }
    else if(!strcmp(item, "Ofada Rice"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.01;
    }
    else if(!strcmp(item, "Yam Porridge"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.01;
    }
    else if(!strcmp(item, "Zobo"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.01;
    }
    else if(!strcmp(item, "Kunu"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.01;
    }
    else if(!strcmp(item, "Boombox"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.20;
    }
    else if(!strcmp(item, "Api Unggun"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.10;
    }
    else if(!strcmp(item, "Suya"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.01;
    }
    else if(!strcmp(item, "Pepper Soup"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.01;
    }
    else if(!strcmp(item, "Milo"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.01;
    }
    else if(!strcmp(item, "Chapman"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.01;
    }
    else if(!strcmp(item, "Susu Murni"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.02;
    }
    else if(!strcmp(item, "Susu Olahan"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.01;
    }
    else if(!strcmp(item, "Peak Milk"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.01;
    }
    else if(!strcmp(item, "Cabe"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.01;
    }
    else if(!strcmp(item, "Padi"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.01;
    }
    else if(!strcmp(item, "Garam Kristal"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.006;
    }
    else if(!strcmp(item, "Tebu"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.01;
    }
    else if(!strcmp(item, "Beras"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.04;
    }
    else if(!strcmp(item, "Sambal"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.02;
    }
    else if(!strcmp(item, "Gula"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.01;
    }
    else if(!strcmp(item, "Garam"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.01;
    }
    else if(!strcmp(item, "Daging"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.02;
    }
    else if(!strcmp(item, "Daging Ikan Tawar"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.02;
    }
    else if(!strcmp(item, "Fried Chicken"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.02;
    }
    else if(!strcmp(item, "Daging Hiu"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.09;
    }
    else if(!strcmp(item, "Tanduk"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.03;
    }
    else if(!strcmp(item, "Kulit"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.01;
    }
    else if(!strcmp(item, "Bulu"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.01;
    }
    else if(!strcmp(item, "Boxmats"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.04;
    }
    else if(!strcmp(item, "Baja"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.05;
    }
    else if(!strcmp(item, "Material"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.025;
    }
    else if(!strcmp(item, "Kaca"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.015;
    }
    else if(!strcmp(item, "Karet"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.006;
    }
    else if(!strcmp(item, "Plastik"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.005;
    }
    else if(!strcmp(item, "Alumunium"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.010;
    }
    else if(!strcmp(item, "Backpack"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.50;
    }
    else if(!strcmp(item, "Masker"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.005;
    }
    else if(!strcmp(item, "Plat Besi"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.025;
    }
    else if(!strcmp(item, "Korek Api"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.010;
    }
    else if(!strcmp(item, "Bibit Padi"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.015;
    }
    else if(!strcmp(item, "Bibit Tebu"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.015;
    }
    else if(!strcmp(item, "Bibit Cabe"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.015;
    }
    else if(!strcmp(item, "Pilox"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.005;
    }
    else if(!strcmp(item, "Uranium ACD"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.020;
    }
    else if(!strcmp(item, "Uranium"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.010;
    }
    else if(!strcmp(item, "Senter"))
    {
        PlayerVehicle[vehicleid][pVehWeight] += quantity*0.006;
    }
    new sctr[596];
    mysql_format(g_SQL, sctr, sizeof(sctr), "UPDATE `player_vehicles` SET `PVeh_Weigh`=%f WHERE `id`=%d", PlayerVehicle[vehicleid][pVehWeight], PlayerVehicle[vehicleid][pVehID]);
    mysql_tquery(g_SQL, sctr);
    return 1;
}

ReduceCapacityVehicle(vehicleid, const item[], quantity)
{
    if(!strcmp(item, "Fried Rice"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.01;
    }
    else if(!strcmp(item, "Nescafe"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.01;
    }
    else if(!strcmp(item, "Batu Kotor"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.030;
    }
    else if(!strcmp(item, "Jollof Rice"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.01;
    }
    else if(!strcmp(item, "Kanabis"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.01;
    }
    else if(!strcmp(item, "Batu Bersih"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.030;
    }
    else if(!strcmp(item, "Pure Water"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.01;
    }
    else if(!strcmp(item, "Besi"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.01;
    }
    else if(!strcmp(item, "Tembaga"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.01;
    }
    else if(!strcmp(item, "Berlian"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.25;
    }
    else if(!strcmp(item, "Emas"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.10;
    }
    else if(!strcmp(item, "Gold"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.10;
    }
    else if(!strcmp(item, "Smartphone"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.25;
    }
    else if(!strcmp(item, "Radio"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.15;
    }
    else if(!strcmp(item, "Kayu"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.06;
    }
    else if(!strcmp(item, "Kayu Potongan"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.05;
    }
    else if(!strcmp(item, "Kayu Kemas"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.08;
    }
    else if(!strcmp(item, "Marijuana"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.02;
    }
    else if(!strcmp(item, "Benang"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.01;
    }
    else if(!strcmp(item, "Kain"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.04;
    }
    else if(!strcmp(item, "Pakaian"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.04;
    }
    else if(!strcmp(item, "Bandage"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.02;
    }
    else if(!strcmp(item, "Medkit"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.05;
    }
    else if(!strcmp(item, "Alprazolam"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.01;
    }
    else if(!strcmp(item, "Ayam Hidup"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.15;
    }
    else if(!strcmp(item, "Ayam Potong"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.10;
    }
    else if(!strcmp(item, "Ayam Kemas"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.05;
    }
    else if(!strcmp(item, "Food Waste"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.005;
    }
    else if(!strcmp(item, "Kevlar"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.90;
    }
    else if(!strcmp(item, "Botol"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.01;
    }
    else if(!strcmp(item, "Petrol"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.50;
    }
    else if(!strcmp(item, "Pure Oil"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.50;
    }
    else if(!strcmp(item, "GAS"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.60;
    }
    else if(!strcmp(item, "Ikan"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.02;
    }
    else if(!strcmp(item, "Rokok"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.01;
    }
    else if(!strcmp(item, "Pancingan"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.08;
    }
    else if(!strcmp(item, "Umpan"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.02;
    }
    else if(!strcmp(item, "Hiu"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.90;
    }
    else if(!strcmp(item, "Penyu"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.80;
    }
    else if(!strcmp(item, "Ikan Tawar"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.03;
    }
    else if(!strcmp(item, "Jerigen"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.25;
    }
    else if(!strcmp(item, "Tools Kit"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.30;
    }
    else if(!strcmp(item, "Repair Kit"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.35;
    }
    else if(!strcmp(item, "Linggis"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.05;
    }
    else if(!strcmp(item, "Hacking Tools"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.05;
    }
    else if(!strcmp(item, "Kunci T"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.05;
    }
    else if(!strcmp(item, "Ofada Rice"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.01;
    }
    else if(!strcmp(item, "Yam Porridge"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.01;
    }
    else if(!strcmp(item, "Zobo"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.01;
    }
    else if(!strcmp(item, "Kunu"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.01;
    }
    else if(!strcmp(item, "Boombox"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.20;
    }
    else if(!strcmp(item, "Api Unggun"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.10;
    }
    else if(!strcmp(item, "Suya"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.01;
    }
    else if(!strcmp(item, "Pepper Soup"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.01;
    }
    else if(!strcmp(item, "Milo"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.01;
    }
    else if(!strcmp(item, "Chapman"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.01;
    }
    else if(!strcmp(item, "Susu Murni"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.02;
    }
    else if(!strcmp(item, "Susu Olahan"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.01;
    }
    else if(!strcmp(item, "Peak Milk"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.01;
    }
    else if(!strcmp(item, "Cabe"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.01;
    }
    else if(!strcmp(item, "Padi"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.01;
    }
    else if(!strcmp(item, "Garam Kristal"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.006;
    }
    else if(!strcmp(item, "Tebu"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.01;
    }
    else if(!strcmp(item, "Beras"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.04;
    }
    else if(!strcmp(item, "Sambal"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.02;
    }
    else if(!strcmp(item, "Gula"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.01;
    }
    else if(!strcmp(item, "Garam"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.01;
    }
    else if(!strcmp(item, "Daging"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.02;
    }
    else if(!strcmp(item, "Daging Ikan Tawar"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.02;
    }
    else if(!strcmp(item, "Fried Chicken"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.02;
    }
    else if(!strcmp(item, "Daging Hiu"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.09;
    }
    else if(!strcmp(item, "Tanduk"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.03;
    }
    else if(!strcmp(item, "Kulit"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.01;
    }
    else if(!strcmp(item, "Bulu"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.01;
    }
    else if(!strcmp(item, "Boxmats"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.04;
    }
    else if(!strcmp(item, "Baja"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.05;
    }
    else if(!strcmp(item, "Material"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.025;
    }
    else if(!strcmp(item, "Kaca"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.015;
    }
    else if(!strcmp(item, "Karet"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.006;
    }
    else if(!strcmp(item, "Plastik"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.005;
    }
    else if(!strcmp(item, "Alumunium"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.010;
    }
    else if(!strcmp(item, "Backpack"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.50;
    }
    else if(!strcmp(item, "Masker"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.005;
    }
    else if(!strcmp(item, "Plat Besi"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.025;
    }
    else if(!strcmp(item, "Korek Api"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.010;
    }
    else if(!strcmp(item, "Bibit Padi"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.015;
    }
    else if(!strcmp(item, "Bibit Tebu"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.015;
    }
    else if(!strcmp(item, "Bibit Cabe"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.015;
    }
    else if(!strcmp(item, "Pilox"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.005;
    }
    else if(!strcmp(item, "Uranium ACD"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.020;
    }
    else if(!strcmp(item, "Uranium"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.010;
    }
    else if(!strcmp(item, "Senter"))
    {
        PlayerVehicle[vehicleid][pVehWeight] -= quantity*0.006;
    }

    if(PlayerVehicle[vehicleid][pVehWeight] < 0) {
        PlayerVehicle[vehicleid][pVehWeight] = 0;}
    new sctr[596];
    mysql_format(g_SQL, sctr, sizeof(sctr), "UPDATE `player_vehicles` SET `PVeh_Weigh`=%f WHERE `id`=%d", PlayerVehicle[vehicleid][pVehWeight], PlayerVehicle[vehicleid][pVehID]);
    mysql_tquery(g_SQL, sctr);
    return 1;
}