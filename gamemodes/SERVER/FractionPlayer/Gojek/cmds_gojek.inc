#include <YSI\y_hooks>

ShowMenuOrderan(playerid, targetid)
{
    static frmtmenu[1218], notes[128];
    static Float:X, Float:Y, Float:Z;
    
    X = GetPVarFloat(targetid, "OrderX");
    Y = GetPVarFloat(targetid, "OrderY");
    Z = GetPVarFloat(targetid, "OrderZ");
    GetPVarString(targetid, "NotesGojek", notes, sizeof(notes));

    format(frmtmenu, sizeof(frmtmenu), ""GREEN"[Gojek]"WHITE" Order details for %s\ 
    \n- [Details] Phone No.: %s // Location: %s // Fare: %s\ 
    \n- [Menus] Fried Rice: %dx\ 
    \n- [Menus] Meatballs: %dx\ 
    \n- [Menus] Pecel Rice: %dx\ 
    \n- [Menus] Spicy Porridge: %dx\ 
    \n- [Menus] Milk: %dx\ 
    \n- [Menus] Iced Tea: %dx\ 
    \n- [Menus] Nescafe: %dx\ 
    \n- [Menus] Milo: %dx\ 
    \n- [Notes] %s\ 
    \n- [Payment] Gopay // Order ID: %d",
    ReturnName(targetid),
    AccountData[targetid][pPhone],
    GetLocation(X, Y, Z),
    FormatMoney(TotalHarga[targetid]),
    JumlahKeranjang[targetid][0],
    JumlahKeranjang[targetid][1],
    JumlahKeranjang[targetid][2],
    JumlahKeranjang[targetid][3],
    JumlahKeranjang[targetid][4],
    JumlahKeranjang[targetid][5],
    JumlahKeranjang[targetid][6],
    JumlahKeranjang[targetid][7],
    notes,
    targetid);
    ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, ""TCRP"Nexus City "WHITE"- Gojek App", frmtmenu, "Close", "");
    return 1;
}

ShowGofoodMenu(playerid)
{
    static frmtmenu[1218];

    format(frmtmenu, sizeof(frmtmenu), "Item Name\tPrice\tCart\ 
    \nFried Rice\t$40/pcs\t%dx\ 
    \n"GRAY"Meatballs\t"GRAY"$20/pcs\t%dx\ 
    \nPecel Rice\t$35/pcs\t%dx\ 
    \n"GRAY"Spicy Porridge\t"GRAY"$30/pcs\t%dx\ 
    \nMilk\t$80/pcs\t%dx\ 
    \n"GRAY"Iced Tea\t"GRAY"$50/pcs\t%dx\ 
    \nNescafe\t$35/pcs\t%dx\ 
    \n"GRAY"Milo\t"GRAY"$30/pcs\t%dx\ 
    \nBill\t"GREEN"%s\t"WHITE"%dx\ 
    \n"GRAY"Complete Order",
    JumlahKeranjang[playerid][0],
    JumlahKeranjang[playerid][1],
    JumlahKeranjang[playerid][2],
    JumlahKeranjang[playerid][3],
    JumlahKeranjang[playerid][4],
    JumlahKeranjang[playerid][5],
    JumlahKeranjang[playerid][6],
    JumlahKeranjang[playerid][7],
    FormatMoney(TotalHarga[playerid]),
    TotalKeranjang[playerid]);
    ShowPlayerDialog(playerid, DIALOG_GOFOOD_PESAN, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Gojek App", frmtmenu, "Select", "Cancel");
    return 1;
}

/* Commands */
CMD:ag(playerid, params[])
{
    if(!IsPlayerConnected(playerid)) return false;
    if(AccountData[playerid][pFaction] != FACTION_GOJEK) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not a Gojek member!");
    if(AccountData[playerid][pInjured]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are unconscious, cannot take orders!");
    if(GetPlayerState(playerid) != PLAYER_STATE_DRIVER) return ShowTDN(playerid, NOTIFICATION_ERROR, "You must be driving a PT.Gojek Verona vehicle!");        
    if(PenumpangAvaible[playerid] != INVALID_PLAYER_ID) return ShowTDN(playerid, NOTIFICATION_ERROR, "You already have an order, finish it first!");

    new 
        orderID,
        Float:x,
        Float:y,
        Float:z
    ;

    if(sscanf(params, "i", orderID)) return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/ag [order id]");
    if(!IsPlayerConnected(orderID)) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is not connected to the server!");
    if(OrderGojek[orderID] == -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Order ID expired / already taken by another driver!");

    new Plate[125];
    foreach(new iter : PvtVehicles)
    {
        if(PlayerVehicle[iter][pVehExists])
        {
            if(PlayerVehicle[iter][pVehPhysic] == GetPlayerVehicleID(playerid))
            {
                if(PlayerVehicle[iter][pVehPlateOwn])
                {
                    format(Plate, sizeof(Plate), "%s", PlayerVehicle[iter][pVehPlate]);
                }
                else
                {
                    format(Plate, sizeof(Plate), "-");
                }
            }
        }
    }

    x = GetPVarFloat(orderID, "OrderX");
    y = GetPVarFloat(orderID, "OrderY");
    z = GetPVarFloat(orderID, "OrderZ");
    if(OrderGojek[orderID] == 1)
    {
        SetPlayerRaceCheckpoint(playerid, 2, x, y, z, x, y, z, 5.0);
        SendClientMessageEx(orderID, -1, ""GREEN"[Gojek]:"WHITE" Driver %s has accepted your order, please wait at the location", ReturnName(playerid));
        SendClientMessageEx(orderID, -1, "- [Details]: Driver Phone No.: %s // Plate: %s // Vehicle: %s", AccountData[playerid][pPhone], Plate, GetVehicleName(GetPlayerVehicleID(playerid)), PlayerVehicle[GetPlayerVehicleID(playerid)][pVehPlate]);
        SendClientMessageEx(orderID, -1, "- [Payment]: Gopay: %s", FormatMoney(TarifOngkos[orderID]));
        OrderGojek[orderID] = -1;
        
        PenumpangAvaible[playerid] = orderID;
        DriverAvaible[orderID] = playerid;
        OrderDelayTimer[orderID] = 0;
        ShowTDN(playerid, NOTIFICATION_SUKSES, sprintf("Successfully took order %s, location marked on the map!", ReturnName(orderID)));
    }
    else if(OrderGojek[orderID] == 2)
    {
        SetPlayerRaceCheckpoint(playerid, 2, x, y, z, x, y, z, 5.0);
        SendClientMessageEx(orderID, -1, ""GREEN"[Gojek]:"WHITE" Driver %s has accepted your order, please wait at the location", ReturnName(playerid));
        SendClientMessageEx(orderID, -1, "- [Details]: Driver Phone No.: %s // Plate: %s // Vehicle: %s", AccountData[playerid][pPhone], Plate, GetVehicleName(GetPlayerVehicleID(playerid)), PlayerVehicle[GetPlayerVehicleID(playerid)][pVehPlate]);
        SendClientMessageEx(orderID, -1, "- [Payment]: Gopay: %s", FormatMoney(TarifOngkos[orderID]));
        OrderGojek[orderID] = -1;
        
        PenumpangAvaible[playerid] = orderID;
        DriverAvaible[orderID] = playerid;
        OrderDelayTimer[orderID] = 0;
        ShowTDN(playerid, NOTIFICATION_SUKSES, sprintf("Successfully took order %s, location marked on the map!", ReturnName(orderID)));
    }
    else if(OrderGojek[orderID] == 3)
    {
        SetPlayerRaceCheckpoint(playerid, 2, x, y, z, x, y, z, 5.0);
        SendClientMessageEx(orderID, -1, ""GREEN"[Gojek]:"WHITE" Driver %s has accepted your order, please wait at the location", ReturnName(playerid));
        SendClientMessageEx(orderID, -1, "- [Details]: Driver Phone No.: %s // Plate: %s // Vehicle: %s", AccountData[playerid][pPhone], Plate, GetVehicleName(GetPlayerVehicleID(playerid)), PlayerVehicle[GetPlayerVehicleID(playerid)][pVehPlate]);
        
        PenumpangAvaible[playerid] = orderID;
        DriverAvaible[orderID] = playerid;
        OrderDelayTimer[orderID] = 0;
        ShowTDN(playerid, NOTIFICATION_SUKSES, sprintf("Successfully took order %s, location marked on the map!", ReturnName(orderID)));
    }
    return 1;
}

CMD:cg(playerid, params[])
{
    if(!IsPlayerConnected(playerid)) return false;
    if(AccountData[playerid][pFaction] != FACTION_GOJEK) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not a Gojek member!");
    if(!AccountData[playerid][pDutyGojek]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not on gojek duty!");

    new otherid;
    if(sscanf(params, "d", otherid)) return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/cg [order id]");
    if(!IsPlayerConnected(otherid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is not connected to the server!");
    if(DriverAvaible[otherid] != playerid) return ShowTDN(playerid, NOTIFICATION_ERROR, "That Order ID is not your customer!");
    if(OrderGojek[otherid] != 3) return ShowTDN(playerid, NOTIFICATION_ERROR, "That Order ID is not a GoFood order!");

    ShowMenuOrderan(playerid, otherid);
    return 1;
}

CMD:eg(playerid, params[])
{
    if(!IsPlayerConnected(playerid)) return false;
    if(AccountData[playerid][pFaction] != FACTION_GOJEK) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not a Gojek member!");
    if(!AccountData[playerid][pDutyGojek]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not on gojek duty!");

    new otherid;
    if(sscanf(params, "d", otherid)) return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/eg [order id]");
    if(!IsPlayerConnected(otherid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is not connected to the server!");
    if(!IsPlayerNearPlayer(playerid, otherid, 3.0)) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is not near you!");

    if(PenumpangAvaible[playerid] == otherid)
    {
        new value = TarifOngkos[otherid];

        AccountData[playerid][pSaldoGopay] += value;
        AccountData[otherid][pSaldoGopay] -= value;
        ShowTDN(playerid, NOTIFICATION_SUKSES, "You have completed the order");
        SendClientMessageEx(otherid, -1, ""GREEN"[Gojek]:"WHITE" Driver %s has completed your order, don't forget to give a rating!", ReturnName(playerid));
        SendClientMessageEx(playerid, -1, ""GREEN"[Gojek]:"WHITE" You completed the order, gopay balance increased by %s", FormatMoney(value));   
    
        PenumpangAvaible[playerid] = INVALID_PLAYER_ID;
        DriverAvaible[otherid] = INVALID_PLAYER_ID;
        OrderGojek[otherid] = -1;
        OrderDelayTimer[otherid] = 0;
        TarifOngkos[otherid] = 0;

        new icstr[125];
        mysql_format(g_SQL, icstr, sizeof(icstr), "UPDATE `player_characters` SET `Char_Gopay` = `Char_Gopay` + %d WHERE `pID`=%d", value, AccountData[playerid][pID]);
        mysql_tquery(g_SQL, icstr);

        mysql_format(g_SQL, icstr, sizeof(icstr), "UPDATE `player_characters` SET `Char_Gopay` = `Char_Gopay` - %d WHERE `pID`=%d", value, AccountData[otherid][pID]);
        mysql_tquery(g_SQL, icstr);
    } else return ShowTDN(playerid, NOTIFICATION_ERROR, "You have not taken that order!");
    return 1;
}

CMD:cgopay(playerid, params[])
{
    if(!IsPlayerConnected(playerid)) return false;
    if(AccountData[playerid][pFaction] != FACTION_GOJEK) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not a gojek member!");
    if(AccountData[playerid][pFactionRank] < 4) return ShowTDN(playerid, NOTIFICATION_ERROR, "Minimum rank Treasurer to withdraw gopay balance!");

    new customerID, value;
    if(sscanf(params, "ud", customerID, value)) return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/cgopay [playerid/Name] [amount]");
    if(!IsPlayerConnected(customerID)) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is not connected to the server!");
    if(!IsPlayerNearPlayer(playerid, customerID, 1.5)) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is not near you!");
    if(value < 1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Invalid amount!");
    if(value > AccountData[customerID][pSaldoGopay]) return ShowTDN(playerid, NOTIFICATION_ERROR, "The customer's Gopay balance is not that much!");

    AccountData[customerID][pSaldoGopay] -= value;
    GiveMoney(playerid, value);
    ShowTDN(playerid, NOTIFICATION_SUKSES, sprintf("Successfully cashed out gopay balance of ~g~%s", FormatMoney(value)));
    SendClientMessageEx(customerID, -1, ""GREEN"[Gojek]:"WHITE" Your Gopay balance: -"GREEN"%s", FormatMoney(value));

    new icsr[125];
    mysql_format(g_SQL, icsr, sizeof(icsr), "UPDATE `player_characters` SET `Char_Gopay` = `Char_Gopay` - %d WHERE `pID` = %d", value, AccountData[customerID][pID]);
    mysql_tquery(g_SQL, icsr);
    return 1;
}

/* Dialogs Response */
hook OnDialogResponse(playerid, dialogid, response, listitem, inputtext[])
{
    switch(dialogid)
    {
        case DIALOG_PESANGORIDE:
        {
            if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "You have cancelled the selection");
            
            if(isnull(inputtext))
            {
                ShowPlayerDialog(playerid, DIALOG_PESANGORIDE, DIALOG_STYLE_INPUT, ""TCRP"Nexus City"WHITE"- Gojek App",
                "ERROR: Cannot be left empty!\nHi, you are about to order GoRide. Where to today?", "Input", "Cancel");
                return 1;
            }

            if(IsNumeric(inputtext))
            {
                ShowPlayerDialog(playerid, DIALOG_PESANGORIDE, DIALOG_STYLE_INPUT, ""TCRP"Nexus City"WHITE"- Gojek App",
                "ERROR: Cannot be numeric!\nHi, you are about to order GoRide. Where to today?", "Input", "Cancel");
                return 1;
            }

            if(strlen(inputtext) < 1 || strlen(inputtext) > 128)
            {
                ShowPlayerDialog(playerid, DIALOG_PESANGORIDE, DIALOG_STYLE_INPUT, ""TCRP"Nexus City"WHITE"- Gojek App",
                "ERROR: Text cannot be less than 1 or more than 128 characters!\nHi, you are about to order GoRide. Where to today?", "Input", "Cancel");
                return 1;
            }

            strpack(AccountData[playerid][pEditingItem], inputtext, 64);
            ShowPlayerDialog(playerid, DIALOG_PESANGORIDECONF, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Gojek App",
            sprintf("Alright you want to go to %s\nPlease enter the fare offer you want to give:", inputtext), "Submit", "Cancel");
        }
        case DIALOG_PESANGORIDECONF:
        {
            if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "You have cancelled the selection");

            new shstr[256], frmtloc[128];
            
            strunpack(frmtloc, AccountData[playerid][pEditingItem]);

            if(isnull(inputtext))
            {
                format(shstr, sizeof(shstr), "Error: Cannot be left empty!\nAlright you want to go to %s\nPlease enter the fare offer you want to give:", frmtloc);
                ShowPlayerDialog(playerid, DIALOG_PESANGORIDECONF, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Gojek App",
                shstr, "Submit", "Cancel");
                return 1;
            }

            if(!IsNumeric(inputtext))
            {
                format(shstr, sizeof(shstr), "Error: Can only be numeric!\nAlright you want to go to %s\nPlease enter the fare offer you want to give:", frmtloc);
                ShowPlayerDialog(playerid, DIALOG_PESANGORIDECONF, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Gojek App",
                shstr, "Submit", "Cancel");
                return 1;
            }

            if(strval(inputtext) < 1 || strval(inputtext) > AccountData[playerid][pSaldoGopay])
            {
                format(shstr, sizeof(shstr), "Error: Invalid amount or gopay balance not enough!\nAlright you want to go to %s\nPlease enter the fare offer you want to give:", frmtloc);
                ShowPlayerDialog(playerid, DIALOG_PESANGORIDECONF, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Gojek App",
                shstr, "Submit", "Cancel");
                return 1;
            }

            static Float:x, Float:y, Float:z;
            GetPlayerPos(playerid, x, y, z);
            foreach(new i : Player) if(IsPlayerConnected(i)) if(AccountData[i][pFaction] == FACTION_GOJEK)
            {
                if(AccountData[i][pDutyGojek])
                {
                    new 
                        MapZone: zone = GetPlayerMapZone(playerid),
                        ZoneName[MAX_MAP_ZONE_NAME];
                    
                    GetMapZoneName(zone, ZoneName);
                    SendClientMessageEx(i, -1, ""GREEN"[GoRide]:"WHITE" New order in the name of %s", ReturnName(playerid));
                    SendClientMessageEx(i, -1, "- [Details] Phone No.: %s // Location: %s - Destination: %s // Fare: %s", AccountData[playerid][pPhone], ZoneName, frmtloc, FormatMoney(strval(inputtext)));
                    SendClientMessageEx(i, -1, "- [Payment] Gopay // Order ID: %d", playerid);
                    pMapCP[i] = true;
                }
            }
            OrderGojek[playerid] = 1;// Goride
            OrderDelayTimer[playerid] = 120;
            TarifOngkos[playerid] = strval(inputtext);
            SetPVarFloat(playerid, "OrderX", x);
            SetPVarFloat(playerid, "OrderY", y);
            SetPVarFloat(playerid, "OrderZ", z);
            ShowTDN(playerid, NOTIFICATION_SUKSES, "You successfully ordered GoRide");
        }
        case DIALOG_PESANGOCAR:
        {
            if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "You have cancelled the selection");

            if(isnull(inputtext))
            {
                ShowPlayerDialog(playerid, DIALOG_PESANGOCAR, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Gojek App",
                "ERROR: Cannot be left empty!\n\nHi, you are about to order GoCar. Where to today?", "Input", "Cancel");
                return 1;
            }

            if(IsNumeric(inputtext))
            {
                ShowPlayerDialog(playerid, DIALOG_PESANGOCAR, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Gojek App",
                "ERROR: Cannot be numeric!\n\nHi, you are about to order GoCar. Where to today?", "Input", "Cancel");
                return 1;
            }

            strpack(AccountData[playerid][pEditingItem], inputtext, 64);
            ShowPlayerDialog(playerid, DIALOG_PESANGOCARPENUMPANG, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Gojek App",
            "Enter the number of people who want to ride the gocar (Maximum 3 people):", "Submit", "Cancel");
        }
        case DIALOG_PESANGOCARPENUMPANG:
        {
            if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "You have cancelled the selection");

            new frmtloc[64], twsmk[255];

            if(isnull(inputtext))
            {
                ShowPlayerDialog(playerid, DIALOG_PESANGOCARPENUMPANG, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Gojek App",
                "Error: Cannot be left empty!\nEnter the number of people who want to ride the gocar (Maximum 3 people):", "Submit", "Cancel");
                return 1;
            }

            if(!IsNumeric(inputtext)) 
            {
                ShowPlayerDialog(playerid, DIALOG_PESANGOCARPENUMPANG, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Gojek App",
                "Error: Can only be numeric!\nEnter the number of people who want to ride the gocar (Maximum 3 people):", "Submit", "Cancel");
                return 1;
            }

            if(strval(inputtext) < 1 || strval(inputtext) > 3)
            {
                ShowPlayerDialog(playerid, DIALOG_PESANGOCARPENUMPANG, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Gojek App",
                "Error: Minimum 1 person and maximum 3 people!\nEnter the number of people who want to ride the gocar (Maximum 3 people):", "Submit", "Cancel");
                return 1;
            }

            strunpack(frmtloc, AccountData[playerid][pEditingItem]);
            strpack(AccountData[playerid][pEditingPenumpang], inputtext, 32);

            format(twsmk, sizeof(twsmk), "Alright you want to go to %s with %s people\nPlease enter the fare you want to offer to the driver:", frmtloc, inputtext);
            ShowPlayerDialog(playerid, DIALOG_PESANGOCARCONF, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Gojek App",
            twsmk, "Submit", "Cancel");
        }
        case DIALOG_PESANGOCARCONF:
        {
            if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "You have cancelled the selection");

            new shstr[256], frmtloc[128], passenger[128];
            
            strunpack(frmtloc, AccountData[playerid][pEditingItem]);
            strunpack(passenger, AccountData[playerid][pEditingPenumpang]);

            if(isnull(inputtext))
            {
                format(shstr, sizeof(shstr), "Error: Cannot be left empty!\nAlright you want to go to %s with %s people\nPlease enter the fare you want to offer to the driver:", frmtloc, inputtext);
                ShowPlayerDialog(playerid, DIALOG_PESANGOCARCONF, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Gojek App",
                shstr, "Submit", "Cancel");
                return 1;
            }

            if(!IsNumeric(inputtext))
            {
                format(shstr, sizeof(shstr), "Error: Can only be numeric!\nAlright you want to go to %s with %s people\nPlease enter the fare you want to offer to the driver:", frmtloc, inputtext);
                ShowPlayerDialog(playerid, DIALOG_PESANGOCARCONF, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Gojek App",
                shstr, "Submit", "Cancel");
                return 1;
            }

            if(strval(inputtext) < 1 || strval(inputtext) > AccountData[playerid][pSaldoGopay])
            {
                format(shstr, sizeof(shstr), "Error: Invalid amount or gopay balance not enough!\nAlright you want to go to %s with %s people\nPlease enter the fare you want to offer to the driver:", frmtloc, inputtext);
                ShowPlayerDialog(playerid, DIALOG_PESANGOCARCONF, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Gojek App",
                shstr, "Submit", "Cancel");
                return 1;
            }

            foreach(new i : Player) if (IsPlayerConnected(i)) if(AccountData[i][pFaction] == FACTION_GOJEK)
            {
                if(AccountData[i][pDutyGojek]) 
                {
                    new 
                        MapZone: zone = GetPlayerMapZone(playerid),
                        ZoneName[MAX_MAP_ZONE_NAME],
                        Float:x, Float:y, Float:z;
                    
                    GetPlayerPos(playerid, x, y, z);
                    GetMapZoneName(zone, ZoneName);

                    SendClientMessageEx(i, -1, ""GREEN"[GoCar]:"WHITE" New order in the name of: %s", ReturnName(playerid));
                    SendClientMessageEx(i, -1, "- [Details]: Phone No.: %s // Location: %s - Destination: %s // Fare: %s", AccountData[playerid][pPhone], ZoneName, frmtloc, FormatMoney(strval(inputtext)));
                    SendClientMessageEx(i, -1, "- [Payment]: Gopay // Passengers: %s // Order ID: %d", passenger, playerid);
                    pMapCP[i] = true;
                }
            }
            OrderGojek[playerid] = 2;
            OrderDelayTimer[playerid] = 120;

            TarifOngkos[playerid] = strval(inputtext);
            ShowTDN(playerid, NOTIFICATION_SUKSES, "You successfully ordered GoCar!");
        }
        case DIALOG_GOFOOD_PESAN:
        {
            if(!response) 
            {
                for(new i = 0; i < 8; i ++) {
                    JumlahKeranjang[playerid][i] = 0;
                    HargaKeranjang[playerid][i] = 0;
                }
                TotalHarga[playerid] = 0;
                TotalKeranjang[playerid] = 0;
                return ShowTDN(playerid, NOTIFICATION_INFO, "You have cancelled the selection");
            }

            switch(listitem)
            {
                case 0: //Fried Rice
                {
                    ShowPlayerDialog(playerid, DIALOG_PESAN_NASIGORENG, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Gojek App", "Please enter the quantity you want to buy:", "Input", "Cancel");
                }
                case 1: //Meatballs
                {
                    ShowPlayerDialog(playerid, DIALOG_PESAN_BAKSO, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Gojek App", "Please enter the quantity you want to buy:", "Input", "Cancel");
                }
                case 2: //Pecel
                {
                    ShowPlayerDialog(playerid, DIALOG_PESAN_NASIPECEL, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Gojek App", "Please enter the quantity you want to buy:", "Input", "Cancel");
                }
                case 3: //Porridge
                {
                    ShowPlayerDialog(playerid, DIALOG_PESAN_BUBUR, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Gojek App", "Please enter the quantity you want to buy:", "Input", "Cancel");
                }
                case 4: //milk
                {
                    ShowPlayerDialog(playerid, DIALOG_PESAN_SUSU, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Gojek App", "Please enter the quantity you want to buy:", "Input", "Cancel");
                }
                case 5: //ICED TEA
                {
                    ShowPlayerDialog(playerid, DIALOG_PESAN_ESTEH, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Gojek App", "Please enter the quantity you want to buy:", "Input", "Cancel");
                }
                case 6: //Coffee
                {
                    ShowPlayerDialog(playerid, DIALOG_PESAN_KOPI, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Gojek App", "Please enter the quantity you want to buy:", "Input", "Cancel");
                }
                case 7: //Choco
                {
                    ShowPlayerDialog(playerid, DIALOG_PESAN_CHOCOMATCH, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Gojek App", "Please enter the quantity you want to buy:", "Input", "Cancel");
                }
                case 8: // 
                {
                    ShowTDN(playerid, NOTIFICATION_ERROR, "Cannot be selected!");
                    ShowGofoodMenu(playerid);
                }
                case 9: // complete order
                {
                    if(TotalHarga[playerid] == 0) 
                    {
                        return ShowTDN(playerid, NOTIFICATION_ERROR, "You haven't selected any GoFood menu!");
                    }
                    
                    if(AccountData[playerid][pSaldoGopay] < TotalHarga[playerid]) 
                    {
                        for(new i = 0; i < 8; i ++) {
                            JumlahKeranjang[playerid][i] = 0;
                            HargaKeranjang[playerid][i] = 0;
                        }
                        TotalHarga[playerid] = 0;
                        TotalKeranjang[playerid] = 0;
                        return ShowTDN(playerid, NOTIFICATION_ERROR, "Your Gopay balance is not enough!");
                    }
                    
                    ShowPlayerDialog(playerid, DIALOG_PESAN_NOTES, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Gojek App", "Where should this order be delivered? (Write your note to the driver)", "Input", "Cancel");
                }
            }
        }
        case DIALOG_PESAN_NASIGORENG:
        {
            if(!response) return false;

            if(isnull(inputtext))
            {
                ShowPlayerDialog(playerid, DIALOG_PESAN_NASIGORENG, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Gojek App",
                "Error: Cannot be left empty!\nPlease enter the quantity you want to buy:", "Input", "Cancel");
                return 1;
            }

            if(!IsNumeric(inputtext))
            {
                ShowPlayerDialog(playerid, DIALOG_PESAN_NASIGORENG, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Gojek App",
                "Error: Can only be numeric!\nPlease enter the quantity you want to buy:", "Input", "Cancel");
                return 1;
            }

            if(strval(inputtext) < 1)
            {
                ShowPlayerDialog(playerid, DIALOG_PESAN_NASIGORENG, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Gojek App",
                "Error: Invalid quantity!\nPlease enter the quantity you want to buy:", "Input", "Cancel");
                return 1;
            }

            new quantity = strval(inputtext);

            JumlahKeranjang[playerid][0] = quantity;
            HargaKeranjang[playerid][0] = quantity * 40; // Quantity multiplied by price

            TotalHarga[playerid] = 0;
            TotalKeranjang[playerid] = 0;
            for (new i = 0; i < 8; i ++) {
                TotalHarga[playerid] += HargaKeranjang[playerid][i];
                TotalKeranjang[playerid] += JumlahKeranjang[playerid][i];
            }
            ShowGofoodMenu(playerid);
        }
        case DIALOG_PESAN_BAKSO:
        {
            if(!response) return false;

            if(isnull(inputtext))
            {
                ShowPlayerDialog(playerid, DIALOG_PESAN_BAKSO, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Gojek App",
                "Error: Cannot be left empty!\nPlease enter the quantity you want to buy:", "Input", "Cancel");
                return 1;
            }

            if(!IsNumeric(inputtext))
            {
                ShowPlayerDialog(playerid, DIALOG_PESAN_BAKSO, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Gojek App",
                "Error: Can only be numeric!\nPlease enter the quantity you want to buy:", "Input", "Cancel");
                return 1;
            }

            if(strval(inputtext) < 1)
            {
                ShowPlayerDialog(playerid, DIALOG_PESAN_BAKSO, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Gojek App",
                "Error: Invalid quantity!\nPlease enter the quantity you want to buy:", "Input", "Cancel");
                return 1;
            }

            new quantity = strval(inputtext);

            JumlahKeranjang[playerid][1] = quantity;
            HargaKeranjang[playerid][1] = quantity * 20; // Quantity multiplied by price
            
            TotalHarga[playerid] = 0;
            TotalKeranjang[playerid] = 0;
            for (new i = 0; i < 8; i ++) {
                TotalHarga[playerid] += HargaKeranjang[playerid][i];
                TotalKeranjang[playerid] += JumlahKeranjang[playerid][i];
            }
            ShowGofoodMenu(playerid);
        }
        case DIALOG_PESAN_NASIPECEL:
        {
            if(!response) return false;

            if(isnull(inputtext))
            {
                ShowPlayerDialog(playerid, DIALOG_PESAN_NASIPECEL, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Gojek App",
                "Error: Cannot be left empty!\nPlease enter the quantity you want to buy:", "Input", "Cancel");
                return 1;
            }

            if(!IsNumeric(inputtext))
            {
                ShowPlayerDialog(playerid, DIALOG_PESAN_NASIPECEL, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Gojek App",
                "Error: Can only be numeric!\nPlease enter the quantity you want to buy:", "Input", "Cancel");
                return 1;
            }

            if(strval(inputtext) < 1)
            {
                ShowPlayerDialog(playerid, DIALOG_PESAN_NASIPECEL, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Gojek App",
                "Error: Invalid quantity!\nPlease enter the quantity you want to buy:", "Input", "Cancel");
                return 1;
            }

            new quantity = strval(inputtext);

            JumlahKeranjang[playerid][2] = quantity;
            HargaKeranjang[playerid][2] = quantity * 35; // Quantity multiplied by price
            
            TotalHarga[playerid] = 0;
            TotalKeranjang[playerid] = 0;
            for (new i = 0; i < 8; i ++) {
                TotalHarga[playerid] += HargaKeranjang[playerid][i];
                TotalKeranjang[playerid] += JumlahKeranjang[playerid][i];
            }
            ShowGofoodMenu(playerid);
        }
        case DIALOG_PESAN_BUBUR:
        {
            if(!response) return false;

            if(isnull(inputtext))
            {
                ShowPlayerDialog(playerid, DIALOG_PESAN_BUBUR, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Gojek App",
                "Error: Cannot be left empty!\nPlease enter the quantity you want to buy:", "Input", "Cancel");
                return 1;
            }

            if(!IsNumeric(inputtext))
            {
                ShowPlayerDialog(playerid, DIALOG_PESAN_BUBUR, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Gojek App",
                "Error: Can only be numeric!\nPlease enter the quantity you want to buy:", "Input", "Cancel");
                return 1;
            }

            if(strval(inputtext) < 1)
            {
                ShowPlayerDialog(playerid, DIALOG_PESAN_BUBUR, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Gojek App",
                "Error: Invalid quantity!\nPlease enter the quantity you want to buy:", "Input", "Cancel");
                return 1;
            }

            new quantity = strval(inputtext);

            JumlahKeranjang[playerid][3] = quantity;
            HargaKeranjang[playerid][3] = quantity * 30; // Quantity multiplied by price
            
            TotalHarga[playerid] = 0;
            TotalKeranjang[playerid] = 0;
            for (new i = 0; i < 8; i ++) {
                TotalHarga[playerid] += HargaKeranjang[playerid][i];
                TotalKeranjang[playerid] += JumlahKeranjang[playerid][i];
            }
            ShowGofoodMenu(playerid);
        }
        case DIALOG_PESAN_SUSU:
        {
            if(!response) return false;

            if(isnull(inputtext))
            {
                ShowPlayerDialog(playerid, DIALOG_PESAN_SUSU, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Gojek App",
                "Error: Cannot be left empty!\nPlease enter the quantity you want to buy:", "Input", "Cancel");
                return 1;
            }

            if(!IsNumeric(inputtext))
            {
                ShowPlayerDialog(playerid, DIALOG_PESAN_SUSU, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Gojek App",
                "Error: Can only be numeric!\nPlease enter the quantity you want to buy:", "Input", "Cancel");
                return 1;
            }

            if(strval(inputtext) < 1)
            {
                ShowPlayerDialog(playerid, DIALOG_PESAN_SUSU, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Gojek App",
                "Error: Invalid quantity!\nPlease enter the quantity you want to buy:", "Input", "Cancel");
                return 1;
            }

            new quantity = strval(inputtext);

            JumlahKeranjang[playerid][4] = quantity;
            HargaKeranjang[playerid][4] = quantity * 80; // Quantity multiplied by price
            
            TotalHarga[playerid] = 0;
            TotalKeranjang[playerid] = 0;
            for (new i = 0; i < 8; i ++) {
                TotalHarga[playerid] += HargaKeranjang[playerid][i];
                TotalKeranjang[playerid] += JumlahKeranjang[playerid][i];
            }
            ShowGofoodMenu(playerid);
        }
        case DIALOG_PESAN_ESTEH:
        {
            if(!response) return false;

            if(isnull(inputtext))
            {
                ShowPlayerDialog(playerid, DIALOG_PESAN_ESTEH, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Gojek App",
                "Error: Cannot be left empty!\nPlease enter the quantity you want to buy:", "Input", "Cancel");
                return 1;
            }

            if(!IsNumeric(inputtext))
            {
                ShowPlayerDialog(playerid, DIALOG_PESAN_ESTEH, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Gojek App",
                "Error: Can only be numeric!\nPlease enter the quantity you want to buy:", "Input", "Cancel");
                return 1;
            }

            if(strval(inputtext) < 1)
            {
                ShowPlayerDialog(playerid, DIALOG_PESAN_ESTEH, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Gojek App",
                "Error: Invalid quantity!\nPlease enter the quantity you want to buy:", "Input", "Cancel");
                return 1;
            }

            new quantity = strval(inputtext);

            JumlahKeranjang[playerid][5] = quantity;
            HargaKeranjang[playerid][5] = quantity * 50; // Quantity multiplied by price
            
            TotalHarga[playerid] = 0;
            TotalKeranjang[playerid] = 0;
            for (new i = 0; i < 8; i ++) {
                TotalHarga[playerid] += HargaKeranjang[playerid][i];
                TotalKeranjang[playerid] += JumlahKeranjang[playerid][i];
            }
            ShowGofoodMenu(playerid);
        }
        case DIALOG_PESAN_KOPI:
        {
            if(!response) return false;

            if(isnull(inputtext))
            {
                ShowPlayerDialog(playerid, DIALOG_PESAN_KOPI, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Gojek App",
                "Error: Cannot be left empty!\nPlease enter the quantity you want to buy:", "Input", "Cancel");
                return 1;
            }

            if(!IsNumeric(inputtext))
            {
                ShowPlayerDialog(playerid, DIALOG_PESAN_KOPI, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Gojek App",
                "Error: Can only be numeric!\nPlease enter the quantity you want to buy:", "Input", "Cancel");
                return 1;
            }

            if(strval(inputtext) < 1)
            {
                ShowPlayerDialog(playerid, DIALOG_PESAN_KOPI, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Gojek App",
                "Error: Invalid quantity!\nPlease enter the quantity you want to buy:", "Input", "Cancel");
                return 1;
            }

            new quantity = strval(inputtext);

            JumlahKeranjang[playerid][6] = quantity;
            HargaKeranjang[playerid][6] = quantity * 35; // Quantity multiplied by price
            
            TotalHarga[playerid] = 0;
            TotalKeranjang[playerid] = 0;
            for (new i = 0; i < 8; i ++) {
                TotalHarga[playerid] += HargaKeranjang[playerid][i];
                TotalKeranjang[playerid] += JumlahKeranjang[playerid][i];
            }
            ShowGofoodMenu(playerid);
        }
        case DIALOG_PESAN_CHOCOMATCH:
        {
            if(!response) return false;

            if(isnull(inputtext))
            {
                ShowPlayerDialog(playerid, DIALOG_PESAN_CHOCOMATCH, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Gojek App",
                "Error: Cannot be left empty!\nPlease enter the quantity you want to buy:", "Input", "Cancel");
                return 1;
            }

            if(!IsNumeric(inputtext))
            {
                ShowPlayerDialog(playerid, DIALOG_PESAN_CHOCOMATCH, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Gojek App",
                "Error: Can only be numeric!\nPlease enter the quantity you want to buy:", "Input", "Cancel");
                return 1;
            }

            if(strval(inputtext) < 1)
            {
                ShowPlayerDialog(playerid, DIALOG_PESAN_CHOCOMATCH, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Gojek App",
                "Error: Invalid quantity!\nPlease enter the quantity you want to buy:", "Input", "Cancel");
                return 1;
            }

            new quantity = strval(inputtext);

            JumlahKeranjang[playerid][7] = quantity;
            HargaKeranjang[playerid][7] = quantity * 30; // Quantity multiplied by price
            
            TotalHarga[playerid] = 0;
            TotalKeranjang[playerid] = 0;
            for (new i = 0; i < 8; i ++) {
                TotalHarga[playerid] += HargaKeranjang[playerid][i];
                TotalKeranjang[playerid] += JumlahKeranjang[playerid][i];
            }
            ShowGofoodMenu(playerid);
        }
        case DIALOG_PESAN_NOTES:
        {
            if(!response)
            {
                return ShowGofoodMenu(playerid);
            }

            if(isnull(inputtext))
            {
                ShowPlayerDialog(playerid, DIALOG_PESAN_NOTES, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Gojek App",
                "Error: Cannot be left empty!\nWhere should this order be delivered? (Write your note to the driver)", "Input", "Cancel");
                return 1;
            }

            if(IsNumeric(inputtext))
            {
                ShowPlayerDialog(playerid, DIALOG_PESAN_NOTES, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Gojek App",
                "Error: Cannot be numeric!\nWhere should this order be delivered? (Write your note to the driver)", "Input", "Cancel");
                return 1;
            }

            if(strlen(inputtext) < 1 || strlen(inputtext) > 128)
            {
                ShowPlayerDialog(playerid, DIALOG_PESAN_NOTES, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Gojek App",
                "Error: Text cannot be less than 1 or more than 128 characters!\nWhere should this order be delivered? (Write your note to the driver)", "Input", "Cancel");
                return 1;
            }

            new Float:x, Float:y, Float:z;
            GetPlayerPos(playerid, x, y, z);
            foreach(new i : Player) if(IsPlayerConnected(i)) if (AccountData[i][pFaction] == FACTION_GOJEK)
            {
                if(AccountData[i][pDutyGojek])
                {
                    new 
                        MapZone: zone = GetPlayerMapZone(playerid),
                        ZoneName[MAX_MAP_ZONE_NAME];
                    
                    GetMapZoneName(zone, ZoneName);

                    SendClientMessageEx(i, -1, ""GREEN"[GoFood]:"WHITE" New order in the name of: %s", ReturnName(playerid));
                    SendClientMessageEx(i, -1, "- [Details]: Phone No.: %s // Location: %s // Fare: %s", AccountData[playerid][pPhone], ZoneName, FormatMoney(TotalHarga[playerid]));
                    SendClientMessageEx(i, -1, "- [Notes]: %s", inputtext);
                    SendClientMessageEx(i, -1, "- [Payment]: Gopay // Order ID: %d", playerid);
                    pMapCP[i] = true;
                }
            }
            OrderGojek[playerid] = 3; // Gofood
            OrderDelayTimer[playerid] = 120;
            TarifOngkos[playerid] = TotalHarga[playerid];
            SetPVarFloat(playerid, "OrderX", x);
            SetPVarFloat(playerid, "OrderY", y);
            SetPVarFloat(playerid, "OrderZ", z);
            SetPVarString(playerid, "NotesGojek", inputtext);
            ShowTDN(playerid, NOTIFICATION_SUKSES, "You successfully ordered GoFood!");
        }
    }
    return 1;
}

/*hook OnPlayerEnterRaceCP(playerid)
{
    if(PenumpangAvaible[playerid] != INVALID_PLAYER_ID)
    {
        DisablePlayerRaceCheckpoint(playerid);
    }
    return 1;
}*/

/* Timer Delay */
ptask DelayOrderGojek[1000](playerid)
{
    if(OrderDelayTimer[playerid] != 0)
    {
        OrderDelayTimer[playerid] --;
        if(!OrderDelayTimer[playerid])
        {
            OrderGojek[playerid] = -1;
            OrderDelayTimer[playerid] = 0;
            TarifOngkos[playerid] = 0;
            SetPVarFloat(playerid, "OrderX", 0.0);
            SetPVarFloat(playerid, "OrderY", 0.0);
            SetPVarFloat(playerid, "OrderZ", 0.0);
            SendClientMessageEx(playerid, -1, "[i] You can order gojek again!");
        }
    }
    return 1;
}

hook OnPlayerDisconnect(playerid, reason)
{
    foreach(new i : Player) if (IsPlayerConnected(i)) 
    {
        if(DriverAvaible[i] == playerid)
        {
            OrderGojek[i] = -1;
            DriverAvaible[i] = INVALID_PLAYER_ID;
        }
    }
    return 1;
}