#include <YSI\y_hooks>

hook OnGameModeInit()
{
    CreateDynamic3DTextLabel(""GREEN"[Y]"WHITE" Access Disnaker", -1, 1424.4442,1546.4249,3010.8323, 15.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);
    CreateDynamic3DTextLabel(""GREEN"[Y]"WHITE" Food Price Menu", -1, 319.2026,-1848.7046,5.1282, 15.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);
    CreateDynamic3DTextLabel(""GREEN"[Y]"WHITE" Create ID Card", -1, 1376.7292, 1573.6344, 17.0003, 10.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);
    return 1;
}

Dialog:DISNAKER_MENU(playerid, response, listitem, inputtext[])
{
    if(response)
    {
        if(!IsPlayerInRangeOfPoint(playerid, 2.0, 1424.4442,1546.4249,3010.8323)) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not at the Disnaker area!");
        switch(listitem)
        {
            case 0: // Take Job
            {
                new string[666], countpenambang, countpenebang, countbus, countayam, countpenjahit, countminyak, countnelayan, countpemerah, countpetani, countkargo, countrecycler, countmixer;
                foreach(new i : Player) 
                {
                    if(IsPlayerConnected(i) && GetPlayerJob(i) == JOB_MINER) {
                        countpenambang++;
                    }
                    if(IsPlayerConnected(i) && GetPlayerJob(i) == JOB_LUMBERJACK) {
                        countpenebang++;
                    }
                    if(IsPlayerConnected(i) && GetPlayerJob(i) == JOB_BUS) {
                        countbus++;
                    }
                    if(IsPlayerConnected(i) && GetPlayerJob(i) == JOB_BUTCHER) {
                        countayam++;
                    }
                    if(IsPlayerConnected(i) && GetPlayerJob(i) == JOB_TAILOR) {
                        countpenjahit++;
                    }
                    if(IsPlayerConnected(i) && GetPlayerJob(i) == JOB_OILMAN) {
                        countminyak++;
                    }
                    if(IsPlayerConnected(i) && GetPlayerJob(i) == JOB_FISHERMAN) {
                        countnelayan++;
                    }
                    if(IsPlayerConnected(i) && GetPlayerJob(i) == JOB_MILKER) {
                        countpemerah++;
                    }
                    if(IsPlayerConnected(i) && GetPlayerJob(i) == JOB_FARMER) {
                        countpetani++;
                    }
                    if(IsPlayerConnected(i) && GetPlayerJob(i) == JOB_KARGO) {
                        countkargo++;
                    }
                    if(IsPlayerConnected(i) && GetPlayerJob(i) == JOB_RECYCLER) {
                        countrecycler++;
                    }
                    if(IsPlayerConnected(i) && GetPlayerJob(i) == JOB_DRIVER_MIXERS) {
                        countmixer++;
                    }
                }
                format(string, sizeof(string), "Job\tWorkers\
                \nMiner\t"YELLOW"%d People\
                \n"GRAY"Lumberjack\t"YELLOW"%d People\
                \nBus Driver\t"YELLOW"%d People\
                \n"GRAY"Butcher\t"YELLOW"%d People\
                \nTailor\t"YELLOW"%d People\
                \n"GRAY"Oil Worker\t"YELLOW"%d People\
                \nFisherman\t"YELLOW"%d People\
                \n"GRAY"Milker\t"YELLOW"%d People\
                \nFarmer\t"YELLOW"%d People\
                \n"GRAY"Cargo\t"YELLOW"%d People\
                \nRecycler\t"YELLOW"%d People\
                \nMixer Driver\t"YELLOW"%d People", 
                countpenambang, 
                countpenebang, 
                countbus, 
                countayam, 
                countpenjahit, 
                countminyak, 
                countnelayan, 
                countpemerah, 
                countpetani, 
                countkargo, 
                countrecycler,
                countmixer);
                ShowPlayerDialog(playerid, DIALOG_DISNAKER, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Disnaker", string, "Select", "Cancel");
            }
            case 1: // Create ID Card
            {
                if(AccountData[playerid][Ktp]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You already have an ID Card!");
                if(AccountData[playerid][pMoney] < 1500) return ShowTDN(playerid, NOTIFICATION_ERROR, "You need $1500 to create an ID Card!");
                
                new count = 0, price = 1500;
                foreach(new i : Player) if(IsPlayerConnected(i))
                {
                    if(AccountData[i][pDutyPemerintah]) count++;
                }
                if(count >= 1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Cannot auto-create ID Card when Government is on duty!"); 
                
                new govShare = (price / 100) * 20; // 20% of price
                PemerintahMoneyVault += govShare;

                new icsr[200];
                mysql_format(g_SQL, icsr, sizeof(icsr), "UPDATE stuffs SET pemerintahmoneyvault=%d WHERE ID=0", PemerintahMoneyVault);
                mysql_tquery(g_SQL, icsr);

                AccountData[playerid][Ktp] = 1;
                AccountData[playerid][pKtpTime] = gettime() + (14 * 86400); // 30 Days
                TakeMoney(playerid, price);
                GenerateRandomNIK(playerid);
                ShowTDN(playerid, NOTIFICATION_SUKSES, "Successfully created ID Card!");
            }
            case 2:
            {
                if(GetHousesPaytax(playerid) <= 0)
					return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have any houses");
                
				new id, count = GetHousesPaytax(playerid), mission[2024], lstr[3024];

                new price;
                switch(HouseData[id][hsType])
                {
                    case 1: price = 2000;  // Standard
                    case 2: price = 4000;  // Medium
                    case 3: price = 6000;  // Modern
                    case 4, 99: price = 8000; // Mansion
                    default: price = 2000; // safe fallback
                }
					
				strcat(mission,"ID\tType\tLocation\tExpired\tTax\n",sizeof(mission));
				Loop(itt, (count + 1), 1)
				{
					id = ReturnHousesPaytaxID(playerid, itt);

					if(itt == count)
					{
						format(lstr,sizeof(lstr), "%d\t%s\t%s\t%s\t%d\n", id, GetTypeHouseName(id), GetLocation(HouseData[id][hsExtPos][0], HouseData[id][hsExtPos][1], HouseData[id][hsExtPos][2]), ReturnTimelapse(gettime(), HouseData[id][hVisit]), price);
					}
					else format(lstr,sizeof(lstr), "%d\t%s\t%s\t%s\t%d\n", id, GetLocation(HouseData[id][hsExtPos][0], HouseData[id][hsExtPos][1], HouseData[id][hsExtPos][2]), ReturnTimelapse(gettime(), HouseData[id][hVisit]), price);	
					strcat(mission,lstr,sizeof(mission));
				}
				ShowPlayerDialog(playerid, DIALOG_PAYTAX_HOUSE, DIALOG_STYLE_TABLIST_HEADERS,"House Tax",mission,"Select","Cancel");
            }
            case 3: // Rent Warehouse via Disnaker without Iter_Begin
            {
                new count = 0;
                foreach(new i : Player) if(IsPlayerConnected(i))
                {
                    if(AccountData[i][pDutyPemerintah]) count++;
                }
                if(count >= 1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Cannot auto-rent warehouse when Government is on duty!"); 

                static list[4096];
                list[0] = '\0';

                new found = 0;
                for(new id = 0; id < MAX_DYNAMIC_GUDANG; id++)
                {
                    if(!Iter_Contains(Gudang, id)) continue;

                    static tmp[256];
                    format(tmp, sizeof(tmp), "%s\t"GREEN"%s / month\n", GudangData[id][gudangName], FormatMoney(GudangData[id][gudangPrice]));
                    strcat(list, tmp, sizeof(list));

                    found++;
                }
                if(found == 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "No warehouses available!");

                AccountData[playerid][pTempValue] = -1; // not selected yet
                ShowPlayerDialog(playerid, DIALOG_GUDANG_BUY, DIALOG_STYLE_LIST, ""TCRP"Nexus City "WHITE"- Select Warehouse",list, "Select", "Cancel");
            }
        }
    }
    else Info(playerid, "You have cancelled the selection");
    return 1;
}

hook OnPlayerKeyStateChange(playerid, newkeys, oldkeys)
{
    if(newkeys & KEY_YES && GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
    {
        if(IsPlayerInRangeOfPoint(playerid, 2.0, 1424.4442,1546.4249,3010.8323))
        {
            Dialog_Show(playerid, DISNAKER_MENU, DIALOG_STYLE_LIST, ""TCRP"Nexus City "WHITE"- Disnaker Menu",
            "Take Job\n"GRAY"Create ID Card\n"GRAY"House Tax\n"GRAY"Rent Warehouse", "Select", "Cancel");
        }
    }
    return 1;
}
hook OnDialogResponse(playerid, dialogid, response, listitem, inputtext[])
{
    switch(dialogid)
    {
        case DIALOG_DISNAKER:
        {
            if(!response) return 1;
            switch(listitem)
            {
                case 0:// 
                {
                    UnloadVarsPlayerJob(playerid);
                    AccountData[playerid][pJob] = JOB_MINER;
                    ShowTDN(playerid, NOTIFICATION_SUKSES, "You have successfully taken the job as a Miner!");
                    MinerJobStuffs(playerid);
                }
                case 1:// 
                {
                    UnloadVarsPlayerJob(playerid);
                    AccountData[playerid][pJob] = JOB_LUMBERJACK;
                    ShowTDN(playerid, NOTIFICATION_SUKSES, "You have successfully taken the job as a Lumberjack!");
                    LoadVarsLumber(playerid);
                    
                }
                case 2:// 
                {
                    UnloadVarsPlayerJob(playerid);
                    AccountData[playerid][pJob] = JOB_BUS;
                    ShowTDN(playerid, NOTIFICATION_SUKSES, "You have successfully taken the job as a Bus Driver!");
                    LoadVarsBus(playerid);
                }
                case 3:// 
                {
                    UnloadVarsPlayerJob(playerid);
                    AccountData[playerid][pJob] = JOB_BUTCHER;
                    ShowTDN(playerid, NOTIFICATION_SUKSES, "You have successfully taken the job as a Butcher!");
                    LoadVarsButcher(playerid);
                }
                case 4://
                {
                    UnloadVarsPlayerJob(playerid);
                    AccountData[playerid][pJob] = JOB_TAILOR;
                    ShowTDN(playerid, NOTIFICATION_SUKSES, "You have successfully taken the job as a Tailor!");
                    LoadVarsTailor(playerid);
                }
                case 5:// 
                {
                    UnloadVarsPlayerJob(playerid);
                    AccountData[playerid][pJob] = JOB_OILMAN;
                    ShowTDN(playerid, NOTIFICATION_SUKSES, "You have successfully taken the job as an Oil Worker!");
                    LoadVarsOilman(playerid);
                }
                case 6:// 
                {
                    UnloadVarsPlayerJob(playerid);
                    AccountData[playerid][pJob] = JOB_FISHERMAN;
                    ShowTDN(playerid, NOTIFICATION_SUKSES, "You have successfully taken the job as a Fisherman!");
                    LoadVarsFisherman(playerid);
                }
                case 7://
                {
                    UnloadVarsPlayerJob(playerid);
                    AccountData[playerid][pJob] = JOB_MILKER;
                    ShowTDN(playerid, NOTIFICATION_SUKSES, "You have successfully taken the job as a Milker!");
                    LoadVarsMilker(playerid);
                }
                case 8:// 
                {
                    UnloadVarsPlayerJob(playerid);
                    AccountData[playerid][pJob] = JOB_FARMER;
                    ShowTDN(playerid, NOTIFICATION_SUKSES, "You have successfully taken the job as a Farmer!");
                    LoadVarsFarmer(playerid);
                }
                case 9://
                {
                    UnloadVarsPlayerJob(playerid);
                    AccountData[playerid][pJob] = JOB_KARGO;
                    ShowTDN(playerid, NOTIFICATION_SUKSES, "You have successfully taken the Cargo job!");
                    LoadVarsKargo(playerid);
                }
                case 10://
                {
                    UnloadVarsPlayerJob(playerid);
                    AccountData[playerid][pJob] = JOB_RECYCLER;
                    ShowTDN(playerid, NOTIFICATION_SUKSES, "You have successfully taken the job as a Recycler!");
                    LoadVarsDaur(playerid);
                }
                case 11:
                {
                    UnloadVarsPlayerJob(playerid);
                    AccountData[playerid][pJob] = JOB_DRIVER_MIXERS;
                    ShowTDN(playerid, NOTIFICATION_SUKSES, "You have successfully taken the job as a Mixer Driver!");
                }
                case 12:// 
                {
                    UnloadVarsPlayerJob(playerid);
                    AccountData[playerid][pJob] = JOB_NONE;
                    ShowTDN(playerid, NOTIFICATION_SUKSES, "You are now unemployed!");
                }
                case 13://
                {
                    ShowTDN(playerid, NOTIFICATION_WARNING, "Currently under maintenance!");
                    // UnloadVarsPlayerJob(playerid);
                    // AccountData[playerid][pJob] = JOB_TRASHMASTER;
                    // ShowTDN(playerid, NOTIFICATION_SUKSES, "You have successfully taken the job as a Trash Collector!");
                    // LoadVarsTrashmaster(playerid);
                }
            }
        }
        case DIALOG_PAYTAX_HOUSE:
        {
            if(response)
            {
                new id = ReturnHousesPaytaxID(playerid, (listitem + 1));
                new price;

                switch(HouseData[id][hsType])
                {
                    case 1: price = 2000;  // Standard
                    case 2: price = 4000;  // Medium
                    case 3: price = 6000;  // Modern
                    case 4, 99: price = 8000; // Mansion
                    default: price = 2000;
                }

                if(AccountData[playerid][pMoney] < price)
                {
                    ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have enough money to pay house tax");
                }

                new count = 0;
                foreach(new i : Player) if(IsPlayerConnected(i))
                {
                    if(AccountData[i][pDutyPemerintah]) count++;
                }
                if(count >= 1)
                    return ShowTDN(playerid, NOTIFICATION_ERROR, "Cannot pay tax when Government is on duty!");

                HouseData[id][hVisit] = gettime() + (86400 * 14);
                HouseRefresh(id);
                HouseSave(id);

                TakeMoney(playerid, price);
                new govShare = (price / 100) * 20; // 20% of price
                PemerintahMoneyVault += govShare;

                new icsr[200];
                mysql_format(g_SQL, icsr, sizeof(icsr), "UPDATE stuffs SET pemerintahmoneyvault=%d WHERE ID=0", PemerintahMoneyVault);
                mysql_tquery(g_SQL, icsr);

                Info(playerid, "You have paid house tax for %s (ID: %d) for 14 days with a price of "GREEN_E"$%d"WHITE_E".", GetLocation(HouseData[id][hsExtPos][0], HouseData[id][hsExtPos][1], HouseData[id][hsExtPos][2]), id, price);
            }
            return 1;
        }
    }
    return 1;
}