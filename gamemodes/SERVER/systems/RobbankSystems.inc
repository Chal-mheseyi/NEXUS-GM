#include <YSI\y_hooks>

new BankDoorObj = 0;
new BankBombObj = 0;

hook OnGameModeInit()
{
    SpawnDoorBank();
    LoadTextAreaRobbank();
    return 1;
}

forward SpawnDoorBank();
public SpawnDoorBank()
{
    if(BankDoorObj != 0) return 0;
    BankDoorObj = CreateDynamicObject(2634, 1410.341186, -1121.694946, 11.053359, -0.000004, -180.000000, 89.200256, -1, -1, -1, 300.00, 300.00); 
    CreateExplosion(1410.341186, -1121.694946, 11.053359, 12, 2.0);
    return 1;
}

stock LoadTextAreaRobbank()
{
    for(new i; i < 3; i++) Robbank_Robbed[i] = 2;
    for(new i; i < 3; i++) Robbank_TextCash[i] =  CreateDynamic3DTextLabel(""YELLOW"[Y] "WHITE"To take Bank Gold", -1, Robbank_AreaCash[i][0], Robbank_AreaCash[i][1], Robbank_AreaCash[i][2], 1.5);
    for(new i; i < 3; i++) CreateDynamic3DTextLabel(""YELLOW"[Y] "WHITE"To exchange gold", -1, Robbank_Gold[i][0], Robbank_Gold[i][1], Robbank_Gold[i][2], 1.5);
}

hook OnPlayerKeyStateChange(playerid, newkeys, oldkeys)
{
    if(PRESSED(KEY_YES)) //YES
    {
        if(GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
        {
            if(IsPlayerInRangeOfPoint(playerid, 2.5, 1409.8170,-1121.5485,10.5234))
            {
                if(Inventory_Count(playerid, "Hacking Tools") < 1)
					return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have Hacking Tools");

                if(Inventory_Count(playerid, "Bomb") < 1)
					return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have a Bomb");
                
                if(AccountData[playerid][pFamily] == -1) 
					return ShowTDN(playerid, NOTIFICATION_ERROR, "Only Family members can rob the bank!");
                
                if(RobbankColdown)
                    return ShowTDN(playerid, NOTIFICATION_ERROR, "Bank is on cooldown. Please wait a moment!");
                            
                ShowMinigamePH(playerid, "OnMinigamePHComplete", "RobbankProcces");
                return 1;
            }
        }
        for(new i; i < 3; i++) 
        {
            if(IsPlayerInRangeOfPoint(playerid, 1, Robbank_AreaCash[i][0], Robbank_AreaCash[i][1], Robbank_AreaCash[i][2]))
            {
                if(Robbank_Robbed[i] != 1) return 1;

                if(AccountData[playerid][pFamily] == -1) 
					return ShowTDN(playerid, NOTIFICATION_ERROR, "Only Family members can take gold!");

                ApplyAnimation(playerid,"CAR_CHAT","CAR_Sc4_BL",4.0,1,1,1,0,0,0);
                AccountData[playerid][ActivityTime] = 1;
				PlayerTextDrawSetString(playerid, ProgressBar[playerid][2], "TAKING BANK GOLD");
				ShowProgressBar(playerid);
                AccountData[playerid][RobbankCashTimer] = SetTimerEx("TakeCashBank", 1000, true, "ii", playerid, i);
            }
        }
        for(new i; i < 3; i++) 
        {
            if(IsPlayerInRangeOfPoint(playerid, 1, Robbank_Gold[i][0], Robbank_Gold[i][1], Robbank_Gold[i][2]))
            {
                if(AccountData[playerid][pFamily] == -1) 
					return ShowTDN(playerid, NOTIFICATION_ERROR, "Only Family members can sell Gold!");

                new total = Inventory_Count(playerid, "Gold");
                new valuepay = total*888;
                if(Inventory_Count(playerid, "Gold") < 1) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have any gold!");

                Inventory_Remove(playerid, "Gold", total);
                ShowItemBox(playerid, sprintf("Removed %dx", total), "Gold", 2784);
                AccountData[playerid][pRedMoney] += valuepay;
                Info(playerid, "You have successfully exchanged gold and received "RED"Redmoney "WHITE"worth "YELLOW"%d", valuepay);
                RemovePlayerAttachedObject(playerid, 9);
				DisablePlayerCheckpoint(playerid);
                IsCoordinatBankGold[playerid] = 0;
            }
        }
    } 
    return 1;
}

forward RobbankCash(playerid, rbID);
public RobbankCash(playerid, rbID)
{
    UpdateDynamic3DTextLabelText(Robbank_TextCash[rbID], -1, ""YELLOW"Gold "WHITE"has run out, "GRAY"Waiting to respawn");
    Robbank_Robbed[rbID] = 0; //empty

    ClearAnimations(playerid, true);
    StopLoopingAnim(playerid);
    SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);

    new rand = RandomEx(5, 10);

    if(IsCoordinatBankGold[playerid] != 1)
    {
        new randCP = random(3);
        
        switch(randCP)
        {
            case 0: SetPlayerCheckpoint(playerid, -1630.6548,-2240.2559,31.4766, 2.0);
            case 1: SetPlayerCheckpoint(playerid, -398.9006,-422.2060,16.2109, 2.0);
            case 2: SetPlayerCheckpoint(playerid, 2006.9318,2908.7336,47.8231, 2.0);
        }
    }
    SetPlayerAttachedObject(playerid, 9, 11745, 1, 0.038000, -0.099001, 0.003001, -108.399993, 17.399995, 50.399974, 0.920999, 1.393999, 1.000000);
    IsCoordinatBankGold[playerid] = 1;
    RobbankColdown = 1;
    RobbankColdownTimeLeft = 3600;

    Inventory_Add(playerid, "Gold", 2784, rand);
    ShowItemBox(playerid, sprintf("Received %dx", rand), "Gold", 2784);
    Info(playerid, "You have successfully obtained "YELLOW"%d"WHITE" gold!", rand);
    Info(playerid, "Follow the checkpoint on the map to exchange your "YELLOW"gold"WHITE"!");

    if(AccountData[playerid][RobbankCashTimer] != -1)
    {
        KillTimer(AccountData[playerid][RobbankCashTimer]);
        AccountData[playerid][RobbankCashTimer] = -1;
    }
    AccountData[playerid][ActivityTime] = 0;
    HideProgressBar(playerid);

    RobbankTimer = SetTimer("CountdownBankColdown", 1000, true);
    SetTimer("ResetTextBank", 3600000, false);
}

forward CountdownBankColdown();
public CountdownBankColdown()
{
    if(RobbankColdown == 1)
    {
        RobbankColdownTimeLeft--;

        if(RobbankColdownTimeLeft <= 0)
        {
            RobbankColdown = 0;
            RobbankColdownTimeLeft = 0;
            KillTimer(RobbankTimer);
            return 1;
        }
    }
    return 1;
}

forward ResetTextBank();
public ResetTextBank()
{
    RobbankColdown = 0;
    RobbankColdownTimeLeft = 0;
    for(new i; i < 3; i++) Robbank_Robbed[i] = 2;
    for(new i; i < 3; i++) UpdateDynamic3DTextLabelText(Robbank_TextCash[i], -1, ""YELLOW"[Y] "WHITE"To take the vault money");
}

CMD:delayrobbank(playerid, params[])
{
    new title[64] = ""TCRP"Nexus City "WHITE"- Bank Robbery Delay";
    new message[128];

    if(!RobbankColdown)
    {
        format(message, sizeof(message), ""GRAY"The bank can be robbed now!");
    }
    else
    {
        new hours = RobbankColdownTimeLeft / 3600;
        new minutes = (RobbankColdownTimeLeft % 3600) / 60;
        new seconds = RobbankColdownTimeLeft % 60;
        format(message, sizeof(message), ""GRAY"The bank is on cooldown.\nRemaining time: "YELLOW"%d "WHITE"hours "YELLOW"%d "WHITE"minutes "YELLOW"%d "WHITE"seconds.", hours, minutes, seconds);
    }

    ShowPlayerDialog(playerid, DIALOG_CDROBBANK, DIALOG_STYLE_MSGBOX, title, message, "Close", "");
    return 1;
}

forward TakeCashBank(playerid, rbID);
public TakeCashBank(playerid, rbID)
{
    if(!IsPlayerConnected(playerid))
    {
        KillTimer(AccountData[playerid][RobbankCashTimer]);
        AccountData[playerid][RobbankCashTimer] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);
        return 0;
    }
    if(!IsPlayerInRangeOfPoint(playerid, 3.0, Robbank_AreaCash[rbID][0], Robbank_AreaCash[rbID][1], Robbank_AreaCash[rbID][2]))
    {
        KillTimer(AccountData[playerid][RobbankCashTimer]);
        AccountData[playerid][RobbankCashTimer] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);
        Info(playerid, "Gold collection process canceled because you left the bank area!");
        return 0;
    }

    if(Robbank_Robbed[rbID] != 1)
    {
        KillTimer(AccountData[playerid][RobbankCashTimer]);
        AccountData[playerid][RobbankCashTimer] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);
        return 0;
    }

    if(AccountData[playerid][ActivityTime] >= 20) // 15 seconds total
    {
        KillTimer(AccountData[playerid][RobbankCashTimer]);
        AccountData[playerid][RobbankCashTimer] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        RobbankCash(playerid, rbID);
    }
    else
    {
        AccountData[playerid][ActivityTime]++;
        
        static Float:progressvalue;
        progressvalue = AccountData[playerid][ActivityTime] * 110.0 / 20.0;
        PlayerTextDrawTextSize(playerid, ProgressBar[playerid][1], progressvalue, 3.0);
        PlayerTextDrawShow(playerid, ProgressBar[playerid][1]);
        return 0;
    }
    return 1;
}

forward ProccesExplodeBank(playerid);
public ProccesExplodeBank(playerid)
{
    if(!IsPlayerConnected(playerid))
    {
        KillTimer(pTimerRobbank[playerid]);
        pTimerRobbank[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);
        BankDoorObj = 0;
        return 0;
    }
    if(AccountData[playerid][pInjured])
    {
        ShowTDN(playerid, NOTIFICATION_ERROR, "You are injured!");
        KillTimer(pTimerRobbank[playerid]);
        pTimerRobbank[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);
        BankDoorObj = 0;

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
    }
    if(AccountData[playerid][ActivityTime] >= 10)
    {
        KillTimer(pTimerRobbank[playerid]);
        pTimerRobbank[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);

        Info(playerid, "Successfully planted the bomb at the gate. The bank will explode in 5 seconds!");
        BankBombObj = CreateDynamicObject(1636, 1410.09, -1121.7, 11.4834, 0, 0, -89, -1, -1, -1, 300.00, 300.00); 
        SetTimerEx("ExplodeBankDoor", 5000, false, "i", playerid);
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

forward ExplodeBankDoor(playerid);
public ExplodeBankDoor(playerid)
{
    if(BankDoorObj != 0)
    {
        new Float:ox, Float:oy, Float:oz;
        GetDynamicObjectPos(BankDoorObj, ox, oy, oz);

        DestroyDynamicObject(BankBombObj);
        DestroyDynamicObject(BankDoorObj);
        BankDoorObj = 0;

        CreateExplosion(ox, oy, oz, 12, 0.0);          // center
        CreateExplosion(ox+1.5, oy, oz, 14, 0.0);      // right side
        CreateExplosion(ox-1.5, oy, oz, 14, 0.0);      // left side
        CreateExplosion(ox, oy+1.5, oz, 12, 0.0);      // front
        CreateExplosion(ox, oy-1.5, oz, 14, 0.0);      // back
        CreateExplosion(ox+0.8, oy+0.8, oz, 12, 0.0);  // corner
        CreateExplosion(ox-0.8, oy-0.8, oz, 14, 0.0);  // corner
        CreateExplosion(ox+0.5, oy-0.5, oz, 12, 0.0);  // small variation

        Info(playerid, "The door has been blown open, quickly take all the money from the vault!");
        SendClientMessageToAll(-1, "{db7b00}============ ATTENTION ============");
		SendClientMessageToAll(-1, "A major Bank Robbery has occurred at "TCRP"NexusCity"); 
		SendClientMessageToAll(-1, "{db1700}Note: {ffffff}All citizens are advised to stay away from the robbery location!"); 
		SendClientMessageToAll(-1, "{db7b00}===================================");
        
        for(new i = 0; i < 3; i++) Robbank_Robbed[i] = 1; // broken
        SetTimer("SpawnDoorBank", 3600000, false);
    }
    return 1;
}