#include <YSI\y_hooks>

forward ProcessEsTeh(playerid);
public ProcessEsTeh(playerid)
{
    if(!IsPlayerConnected(playerid))
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);
        return 0;
    }

    if((!IsValidDynamicArea(Pedagang_Stuff[PdgCooking]) && !IsValidDynamicArea(Pedagang_Stuff[PdgCookingEms])))
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        return 0;
    }

    if((!IsPlayerInDynamicArea(playerid, Pedagang_Stuff[PdgCooking]) && !IsPlayerInDynamicArea(playerid, Pedagang_Stuff[PdgCookingEms])))
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        return 0;
    }

    if(AccountData[playerid][pInjured])
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        return 0;
    }

    if(Inventory_Count(playerid, "Gula") < 10)
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        ShowTDN(playerid, NOTIFICATION_ERROR, "Gula tidak cukup, (Min: 10)");
        return 0;
    }

    if(Inventory_Count(playerid, "Pure Water") < 10)
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        ShowTDN(playerid, NOTIFICATION_ERROR, "Pure Water tidak cukup, (Min: 10)");
        return 0;
    }

    if(GetTotalWeightFloat(playerid) > 50)
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        ShowTDN(playerid, NOTIFICATION_ERROR, "Inventory Anda Penuh");
        return 0;
    }

    if(AccountData[playerid][ActivityTime] >= 3)
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);

        Inventory_Remove(playerid, "Gula", 10);
        Inventory_Remove(playerid, "Pure Water", 10);
        Inventory_Add(playerid, "Zobo", 1546, 10);
        ShowItemBox(playerid, "Received 10x", "Zobo", 1546);
    }
    else 
    {
        AccountData[playerid][ActivityTime]  ++;

        new Float: progressvalue;
        progressvalue = AccountData[playerid][ActivityTime] * 103/3;
        PlayerTextDrawTextSize(playerid, ProgressBar[playerid][1], progressvalue, 3.0);
        PlayerTextDrawShow(playerid, ProgressBar[playerid][1]);
        return 0;
    }
    return 1;
}

forward ProccesEsJeruk(playerid);
public ProccesEsJeruk(playerid)
{
    if(!IsPlayerConnected(playerid))
    {
        KillTimer(pCookingTimer[playerid]);
        pCookingTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);
        return 0;
    }
    if(AccountData[playerid][pInjured])
    {
        KillTimer(pCookingTimer[playerid]);
        pCookingTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        return 0;
    }
    if(Inventory_Count(playerid, "Gula") < 5)
    {
        KillTimer(pCookingTimer[playerid]);
        pCookingTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        ShowTDN(playerid, NOTIFICATION_ERROR, "Gula tidak cukup, (Min: 5)");
        return 0;
    }

    if(Inventory_Count(playerid, "Pure Water") < 5)
    {
        KillTimer(pCookingTimer[playerid]);
        pCookingTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        ShowTDN(playerid, NOTIFICATION_ERROR, "Pure Water tidak cukup, (Min: 5)");
        return 0;
    }

    if(AccountData[playerid][ActivityTime] >= 10)
    {
        KillTimer(pCookingTimer[playerid]);
        pCookingTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);

        Inventory_Remove(playerid, "Gula", 5);
        Inventory_Remove(playerid, "Pure Water", 5);
        AccountData[playerid][pThirst] += 15;
        Info(playerid, "Anda berhasil membuat jus jeruk lalu meminum nya");
    }
    else 
    {
        AccountData[playerid][ActivityTime]  ++;

        new Float: progressvalue;
        progressvalue = AccountData[playerid][ActivityTime] * 103/10;
        PlayerTextDrawTextSize(playerid, ProgressBar[playerid][1], progressvalue, 3.0);
        PlayerTextDrawShow(playerid, ProgressBar[playerid][1]);
        return 0;
    }
    return 1;
}

forward ProccesNasiPecelAl(playerid);
public ProccesNasiPecelAl(playerid)
{
    if(!IsPlayerConnected(playerid))
    {
        KillTimer(pCookingTimer[playerid]);
        pCookingTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);
        return 0;
    }

    if(AccountData[playerid][pInjured])
    {
        KillTimer(pCookingTimer[playerid]);
        pCookingTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        return 0;
    }

    if(Inventory_Count(playerid, "Ikan") < 5)
    {
        KillTimer(pCookingTimer[playerid]);
        pCookingTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        ShowTDN(playerid, NOTIFICATION_ERROR, "Ikan tidak cukup, (Min: 5)");
        return 0;
    }

    if(Inventory_Count(playerid, "Beras") < 5)
    {
        KillTimer(pCookingTimer[playerid]);
        pCookingTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        ShowTDN(playerid, NOTIFICATION_ERROR, "Beras tidak cukup, (Min: 5)");
        return 0;
    }

    if(Inventory_Count(playerid, "Sambal") < 5)
    {
        KillTimer(pCookingTimer[playerid]);
        pCookingTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        ShowTDN(playerid, NOTIFICATION_ERROR, "Sambal tidak cukup, (Min: 5)");
        return 0;
    }

    if(AccountData[playerid][ActivityTime] >= 10)
    {
        KillTimer(pCookingTimer[playerid]);
        pCookingTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);

        Inventory_Remove(playerid, "Beras", 5);
        Inventory_Remove(playerid, "Ikan", 5);
        Inventory_Remove(playerid, "Sambal", 5);
        AccountData[playerid][pHunger] += 10;
        Info(playerid, "You successfully cooked Ofada Rice and ate it!");
    }
    else 
    {
        AccountData[playerid][ActivityTime]  ++;

        new Float: progressvalue;
        progressvalue = AccountData[playerid][ActivityTime] * 103/10;
        PlayerTextDrawTextSize(playerid, ProgressBar[playerid][1], progressvalue, 3.0);
        PlayerTextDrawShow(playerid, ProgressBar[playerid][1]);
        return 0;
    }
    return 1;
}


forward ProcessNasiGoreng(playerid);
public ProcessNasiGoreng(playerid)
{
    if(!IsPlayerConnected(playerid))
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);
        return 0;
    }

    if((!IsValidDynamicArea(Pedagang_Stuff[PdgCooking]) && !IsValidDynamicArea(Pedagang_Stuff[PdgCookingEms])))
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        return 0;
    }

    if((!IsPlayerInDynamicArea(playerid, Pedagang_Stuff[PdgCooking]) && !IsPlayerInDynamicArea(playerid, Pedagang_Stuff[PdgCookingEms])))
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        return 0;
    }

    if(AccountData[playerid][pInjured])
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        return 0;
    }

    if(Inventory_Count(playerid, "Beras") < 10)
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        ShowTDN(playerid, NOTIFICATION_ERROR, "Beras tidak cukup, (Min: 10)");
        return 0;
    }

    if(Inventory_Count(playerid, "Sambal") < 10)
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        ShowTDN(playerid, NOTIFICATION_ERROR, "Sambal tidak cukup, (Min: 10)");
        return 0;
    }

    if(Inventory_Count(playerid, "Garam") < 10)
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        ShowTDN(playerid, NOTIFICATION_ERROR, "Garam tidak cukup, (Min: 10)");
        return 0;
    }

    if(GetTotalWeightFloat(playerid) > 50)
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        ShowTDN(playerid, NOTIFICATION_ERROR, "Inventory Anda Penuh");
        return 0;
    }

    if(AccountData[playerid][ActivityTime] >= 3)
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);

        Inventory_Remove(playerid, "Beras", 10);
        Inventory_Remove(playerid, "Garam", 10);
        Inventory_Remove(playerid, "Sambal", 10);
        Inventory_Add(playerid, "Fried Rice", 2355, 10);
        ShowItemBox(playerid, "Received 10x", "Fried Rice", 2355);
    }
    else 
    {
        AccountData[playerid][ActivityTime]  ++;

        new Float: progressvalue;
        progressvalue = AccountData[playerid][ActivityTime] * 103/3;
        PlayerTextDrawTextSize(playerid, ProgressBar[playerid][1], progressvalue, 3.0);
        PlayerTextDrawShow(playerid, ProgressBar[playerid][1]);
        return 0;
    }
    return 1;
}

forward ProcessBakso(playerid);
public ProcessBakso(playerid)
{
    if(!IsPlayerConnected(playerid))
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);
        return 0;
    }

    if((!IsValidDynamicArea(Pedagang_Stuff[PdgCooking]) && !IsValidDynamicArea(Pedagang_Stuff[PdgCookingEms])))
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        return 0;
    }

    if((!IsPlayerInDynamicArea(playerid, Pedagang_Stuff[PdgCooking]) && !IsPlayerInDynamicArea(playerid, Pedagang_Stuff[PdgCookingEms])))
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        return 0;
    }

    if(AccountData[playerid][pInjured])
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        return 0;
    }

    if(Inventory_Count(playerid, "Ikan") < 10)
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        ShowTDN(playerid, NOTIFICATION_ERROR, "Ikan tidak cukup, (Min: 10)");
        return 0;
    }

    if(Inventory_Count(playerid, "Sambal") < 10)
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        ShowTDN(playerid, NOTIFICATION_ERROR, "Sambal tidak cukup, (Min: 10)");
        return 0;
    }

    if(Inventory_Count(playerid, "Garam") < 10)
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        ShowTDN(playerid, NOTIFICATION_ERROR, "Garam tidak cukup, (Min: 10)");
        return 0;
    }

    if(GetTotalWeightFloat(playerid) > 50)
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        ShowTDN(playerid, NOTIFICATION_ERROR, "Inventory Anda Penuh");
        return 0;
    }

    if(AccountData[playerid][ActivityTime] >= 3)
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);

        Inventory_Remove(playerid, "Ikan", 10);
        Inventory_Remove(playerid, "Garam", 10);
        Inventory_Remove(playerid, "Sambal", 10);
        Inventory_Add(playerid, "Pepper Soup", 19567, 10);
        ShowItemBox(playerid, "Received 10x", "Pepper Soup", 19567);
    }
    else 
    {
        AccountData[playerid][ActivityTime]  ++;

        new Float: progressvalue;
        progressvalue = AccountData[playerid][ActivityTime] * 103/3;
        PlayerTextDrawTextSize(playerid, ProgressBar[playerid][1], progressvalue, 3.0);
        PlayerTextDrawShow(playerid, ProgressBar[playerid][1]);
        return 0;
    }
    return 1;
}

forward ProcessNasiPecel(playerid);
public ProcessNasiPecel(playerid)
{
    if(!IsPlayerConnected(playerid))
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);
        return 0;
    }

    if((!IsValidDynamicArea(Pedagang_Stuff[PdgCooking]) && !IsValidDynamicArea(Pedagang_Stuff[PdgCookingEms])))
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        return 0;
    }

    if((!IsPlayerInDynamicArea(playerid, Pedagang_Stuff[PdgCooking]) && !IsPlayerInDynamicArea(playerid, Pedagang_Stuff[PdgCookingEms])))
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        return 0;
    }

    if(AccountData[playerid][pInjured])
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        return 0;
    }

    if(Inventory_Count(playerid, "Ikan") < 10)
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        ShowTDN(playerid, NOTIFICATION_ERROR, "Ikan tidak cukup, (Min: 10)");
        return 0;
    }

    if(Inventory_Count(playerid, "Beras") < 10)
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        ShowTDN(playerid, NOTIFICATION_ERROR, "Beras tidak cukup, (Min: 10)");
        return 0;
    }

    if(Inventory_Count(playerid, "Sambal") < 10)
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        ShowTDN(playerid, NOTIFICATION_ERROR, "Sambal tidak cukup, (Min: 10)");
        return 0;
    }

    if(GetTotalWeightFloat(playerid) > 50)
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        ShowTDN(playerid, NOTIFICATION_ERROR, "Inventory Anda Penuh");
        return 0;
    }

    if(AccountData[playerid][ActivityTime] >= 3)
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);

        Inventory_Remove(playerid, "Beras", 10);
        Inventory_Remove(playerid, "Ikan", 10);
        Inventory_Remove(playerid, "Sambal", 10);
        Inventory_Add(playerid, "Ofada Rice", 2355, 10);
        ShowItemBox(playerid, "Received 10x", "Ofada Rice", 19567);
    }
    else 
    {
        AccountData[playerid][ActivityTime]  ++;

        new Float: progressvalue;
        progressvalue = AccountData[playerid][ActivityTime] * 103/3;
        PlayerTextDrawTextSize(playerid, ProgressBar[playerid][1], progressvalue, 3.0);
        PlayerTextDrawShow(playerid, ProgressBar[playerid][1]);
        return 0;
    }
    return 1;
}

forward ProcessSusuFresh(playerid);
public ProcessSusuFresh(playerid)
{
    if(!IsPlayerConnected(playerid))
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);
        return 0;
    }

    if((!IsValidDynamicArea(Pedagang_Stuff[PdgCooking]) && !IsValidDynamicArea(Pedagang_Stuff[PdgCookingEms])))
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        return 0;
    }

    if((!IsPlayerInDynamicArea(playerid, Pedagang_Stuff[PdgCooking]) && !IsPlayerInDynamicArea(playerid, Pedagang_Stuff[PdgCookingEms])))
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        return 0;
    }

    if(AccountData[playerid][pInjured])
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        return 0;
    }

    if(Inventory_Count(playerid, "Gula") < 10)
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        ShowTDN(playerid, NOTIFICATION_ERROR, "Gula tidak cukup, (Min: 10)");
        return 0;
    }

    if(Inventory_Count(playerid, "Susu Olahan") < 10)
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        ShowTDN(playerid, NOTIFICATION_ERROR, "Susu Olahan tidak cukup, (Min: 10)");
        return 0;
    }

    if(GetTotalWeightFloat(playerid) > 50)
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        ShowTDN(playerid, NOTIFICATION_ERROR, "Inventory Anda Penuh");
        return 0;
    }

    if(AccountData[playerid][ActivityTime] >= 3)
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);

        Inventory_Remove(playerid, "Gula", 10);
        Inventory_Remove(playerid, "Susu Olahan", 10);
        Inventory_Add(playerid, "Peak Milk", 19569, 10);
        ShowItemBox(playerid, "Received 10x", "Peak Milk", 19569);
    }
    else 
    {
        AccountData[playerid][ActivityTime]  ++;

        new Float: progressvalue;
        progressvalue = AccountData[playerid][ActivityTime] * 103/3;
        PlayerTextDrawTextSize(playerid, ProgressBar[playerid][1], progressvalue, 3.0);
        PlayerTextDrawShow(playerid, ProgressBar[playerid][1]);
        return 0;
    }
    return 1;
}

forward ProcessBurdas(playerid);
public ProcessBurdas(playerid)
{
    if(!IsPlayerConnected(playerid))
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);
        return 0;
    }

    if((!IsValidDynamicArea(Pedagang_Stuff[PdgCooking]) && !IsValidDynamicArea(Pedagang_Stuff[PdgCookingEms])))
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        return 0;
    }

    if((!IsPlayerInDynamicArea(playerid, Pedagang_Stuff[PdgCooking]) && !IsPlayerInDynamicArea(playerid, Pedagang_Stuff[PdgCookingEms])))
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        return 0;
    }

    if(AccountData[playerid][pInjured])
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        return 0;
    }

    if(Inventory_Count(playerid, "Sambal") < 10)
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        ShowTDN(playerid, NOTIFICATION_ERROR, "Sambal tidak cukup, (Min: 10)");
        return 0;
    }

    if(Inventory_Count(playerid, "Ayam Kemas") < 10)
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        ShowTDN(playerid, NOTIFICATION_ERROR, "Ayam Kemas tidak cukup, (Min: 10)");
        return 0;
    }

    if(Inventory_Count(playerid, "Beras") < 10)
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        ShowTDN(playerid, NOTIFICATION_ERROR, "Beras tidak cukup, (Min: 10)");
        return 0;
    }

    if(GetTotalWeightFloat(playerid) > 50)
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        ShowTDN(playerid, NOTIFICATION_ERROR, "Inventory Anda Penuh");
        return 0;
    }

    if(AccountData[playerid][ActivityTime] >= 3)
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);

        Inventory_Remove(playerid, "Beras", 10);
        Inventory_Remove(playerid, "Sambal", 10);
        Inventory_Remove(playerid, "Ayam Kemas", 10);
        Inventory_Add(playerid, "Yam Porridge", 19568, 10);
        ShowItemBox(playerid, "Received 10x", "Yam Porridge", 19568);
    }
    else 
    {
        AccountData[playerid][ActivityTime]  ++;

        new Float: progressvalue;
        progressvalue = AccountData[playerid][ActivityTime] * 103/3;
        PlayerTextDrawTextSize(playerid, ProgressBar[playerid][1], progressvalue, 3.0);
        PlayerTextDrawShow(playerid, ProgressBar[playerid][1]);
        return 0;
    }
    return 1;
}

forward ProcessKopiKenangan(playerid);
public ProcessKopiKenangan(playerid)
{
    if(!IsPlayerConnected(playerid))
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);
        return 0;
    }

    if((!IsValidDynamicArea(Pedagang_Stuff[PdgCooking]) && !IsValidDynamicArea(Pedagang_Stuff[PdgCookingEms])))
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        return 0;
    }

    if((!IsPlayerInDynamicArea(playerid, Pedagang_Stuff[PdgCooking]) && !IsPlayerInDynamicArea(playerid, Pedagang_Stuff[PdgCookingEms])))
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        return 0;
    }

    if(AccountData[playerid][pInjured])
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        return 0;
    }

    if(Inventory_Count(playerid, "Gula") < 10)
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        ShowTDN(playerid, NOTIFICATION_ERROR, "Gula tidak cukup, (Min: 10)");
        return 0;
    }

    if(Inventory_Count(playerid, "Pure Water") < 10)
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        ShowTDN(playerid, NOTIFICATION_ERROR, "Pure Water tidak cukup, (Min: 10)");
        return 0;
    }

    if(GetTotalWeightFloat(playerid) > 50)
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        ShowTDN(playerid, NOTIFICATION_ERROR, "Inventory Anda Penuh");
        return 0;
    }

    if(AccountData[playerid][ActivityTime] >= 3)
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);

        Inventory_Remove(playerid, "Pure Water", 10);
        Inventory_Remove(playerid, "Gula", 10);
        Inventory_Add(playerid, "Nescafe", 19835, 10);
        ShowItemBox(playerid, "Received 10x", "Nescafe", 19835);
    }
    else 
    {
        AccountData[playerid][ActivityTime]  ++;

        new Float: progressvalue;
        progressvalue = AccountData[playerid][ActivityTime] * 103/3;
        PlayerTextDrawTextSize(playerid, ProgressBar[playerid][1], progressvalue, 3.0);
        PlayerTextDrawShow(playerid, ProgressBar[playerid][1]);
        return 0;
    }
    return 1;
}

forward ProcessMatcha(playerid);
public ProcessMatcha(playerid)
{
    if(!IsPlayerConnected(playerid))
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);
        return 0;
    }

    if((!IsValidDynamicArea(Pedagang_Stuff[PdgCooking]) && !IsValidDynamicArea(Pedagang_Stuff[PdgCookingEms])))
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        return 0;
    }

    if((!IsPlayerInDynamicArea(playerid, Pedagang_Stuff[PdgCooking]) && !IsPlayerInDynamicArea(playerid, Pedagang_Stuff[PdgCookingEms])))
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        return 0;
    }

    if(AccountData[playerid][pInjured])
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        return 0;
    }

    if(Inventory_Count(playerid, "Gula") < 10)
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        ShowTDN(playerid, NOTIFICATION_ERROR, "Gula tidak cukup, (Min: 10)");
        return 0;
    }

    if(Inventory_Count(playerid, "Pure Water") < 10)
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        ShowTDN(playerid, NOTIFICATION_ERROR, "Pure Water tidak cukup, (Min: 10)");
        return 0;
    }

    if(GetTotalWeightFloat(playerid) > 50)
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        ShowTDN(playerid, NOTIFICATION_ERROR, "Inventory Anda Penuh");
        return 0;
    }

    if(AccountData[playerid][ActivityTime] >= 3)
    {
        KillTimer(pMasakTimer[playerid]);
        pMasakTimer[playerid] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);

        ClearAnimations(playerid, 1);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);

        Inventory_Remove(playerid, "Pure Water", 10);
        Inventory_Remove(playerid, "Gula", 10);
        Inventory_Add(playerid, "Milo", 1667, 10);
        ShowItemBox(playerid, "Received 10x", "Milo", 1667);
    }
    else 
    {
        AccountData[playerid][ActivityTime]  ++;

        new Float: progressvalue;
        progressvalue = AccountData[playerid][ActivityTime] * 103/3;
        PlayerTextDrawTextSize(playerid, ProgressBar[playerid][1], progressvalue, 3.0);
        PlayerTextDrawShow(playerid, ProgressBar[playerid][1]);
        return 0;
    }
    return 1;
}