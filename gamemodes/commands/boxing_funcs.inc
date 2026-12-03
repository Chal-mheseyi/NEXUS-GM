#include <YSI\y_hooks>

new AreaIsFull = 0,
    BoxingInvite[MAX_PLAYERS] = { INVALID_PLAYER_ID, ... },
    BoxingOffer[MAX_PLAYERS] = { INVALID_PLAYER_ID, ... },
    BoxingPrice[MAX_PLAYERS] = { 0, ...},
    BoxingOfferTime[MAX_PLAYERS] = { 0, ... },
    bool: DurringBoxing[MAX_PLAYERS] = { false, ... };

hook OnGameModeInit()
{
    AreaIsFull = 0;
    return 1;
}

hook OnPlayerConnect(playerid)
{
    BoxingInvite[playerid] = INVALID_PLAYER_ID;
    BoxingOffer[playerid] = INVALID_PLAYER_ID;
    BoxingPrice[playerid] = 0;
    BoxingOfferTime[playerid] = 0;
    DurringBoxing[playerid] = false;
    return 1;
}

hook OnPlayerDisconnect(playerid, reason)
{
    if(DurringBoxing[playerid] && BoxingInvite[playerid] != INVALID_PLAYER_ID)
    {
        new targetid = BoxingInvite[playerid];
        SetPlayerSkin(targetid, AccountData[targetid][pSkin]);
        GiveMoney(targetid, BoxingPrice[playerid]);
        SetPlayerFightingStyle(targetid, FIGHT_STYLE_NORMAL);
        SetPlayerHealth(targetid, AccountData[targetid][pHealth]);
        SetPlayerArmour(targetid, AccountData[targetid][pArmour]);
        TogglePlayerControllable(targetid, 1);
        SetWeapons(targetid);
        foreach(new i : Player) if (IsPlayerConnected(i) && IsPlayerInRangeOfPoint(i, 100.0, 771.8782, -68.1927, 1000.6563))
        {
            GameTextForPlayer(i, sprintf("~r~%s Winner", ReturnName(targetid)), 3000, 6);
        }
        Info(targetid, "Your boxing opponent has disconnected from the server. You have received the prize money "GREEN"%s", FormatMoney(BoxingPrice[playerid]));

        DurringBoxing[targetid] = false;
        BoxingPrice[targetid] = 0;
        BoxingOffer[targetid] = INVALID_PLAYER_ID;
        AreaIsFull = 0;
    }
    return 1;
}

CMD:inviteboxing(playerid, params[])
{
    if(!IsPlayerInRangeOfPoint(playerid, 100.0, 771.8782, -68.1927, 1000.6563)) return ShowTDN(playerid, NOTIFICATION_ERROR, "You must be in the boxing area!");
    if(AreaIsFull) return ShowTDN(playerid, NOTIFICATION_ERROR, "The arena is currently in use, please wait until it's finished!");

    new otherid, price;
    if(sscanf(params, "ud", otherid, price)) return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/inviteboxing [name/playerid] [bet amount]");
    if(!IsPlayerConnected(otherid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is not connected to the server!");
    if(price < 1 || price > AccountData[playerid][pMoney]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Invalid amount or exceeds your available money!");
    if(BoxingOffer[otherid] != INVALID_PLAYER_ID) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player has already received an invitation from someone else!");
    if(BoxingInvite[playerid] != INVALID_PLAYER_ID) return ShowTDN(playerid, NOTIFICATION_ERROR, "You have already invited someone else!");
    if(!IsPlayerNearPlayer(playerid, otherid, 3.0)) return ShowTDN(playerid, NOTIFICATION_ERROR, "You must be near that player!");

    BoxingInvite[playerid] = otherid;
    BoxingOffer[otherid] = playerid;
    BoxingPrice[playerid] = price;
    BoxingOfferTime[otherid] = gettime() + 120;
    SendCustomMessage(playerid, "BOXING", "You have successfully invited another player to box");
    SendCustomMessage(otherid, "BOXING", "Someone has invited you to fight with a bet of "GREEN"%s"WHITE". Use "YELLOW"'/accept boxing #%d'"WHITE" to accept the offer", FormatMoney(BoxingPrice[playerid]), playerid);
    return 1;
}

hook OnPlayerDeath(playerid, killerid, reason)
{
    if(BoxingInvite[playerid] == killerid && DurringBoxing[playerid])
    {
        new targetid = BoxingInvite[playerid];
        foreach(new i : Player) if (IsPlayerConnected(i) && IsPlayerInRangeOfPoint(i, 100.0, 771.8782, -68.1927, 1000.6563))
        {
            GameTextForPlayer(i, sprintf("~r~%s Winner", ReturnName(targetid)), 3000, 6);
        }

        SetPlayerSkin(playerid, AccountData[playerid][pSkin]);
        SetPlayerSkin(targetid, AccountData[targetid][pSkin]);
        GiveMoney(targetid, BoxingPrice[playerid]);
        TakeMoney(playerid, BoxingPrice[playerid]);
        SetPlayerPositionEx(playerid, 767.5090, -77.7895, 1000.6563, 0.0, 2000);
        SetPlayerPositionEx(targetid, 763.0502, -77.4224, 1000.6563, 0.0, 2000);
        SetPlayerFightingStyle(playerid, FIGHT_STYLE_NORMAL);
        SetPlayerFightingStyle(targetid, FIGHT_STYLE_NORMAL);
        SetPlayerHealth(targetid, AccountData[targetid][pHealth]);
        SetPlayerArmour(targetid, AccountData[targetid][pArmour]);
        SetWeapons(playerid);
        SetWeapons(targetid);

        AccountData[playerid][pInjured] = false;
        AccountData[playerid][pInjuredTime] = 0;
        SetPlayerHealth(playerid, AccountData[playerid][pHealth]);
        SetPlayerArmour(playerid, AccountData[playerid][pArmour]);
        BoxingOffer[targetid] = INVALID_PLAYER_ID;
        BoxingInvite[targetid] = INVALID_PLAYER_ID;
        BoxingPrice[targetid] = 0;
        DurringBoxing[targetid] = false;
        BoxingOfferTime[targetid] = 0;

        BoxingInvite[playerid] = INVALID_PLAYER_ID;
        BoxingOffer[playerid] = INVALID_PLAYER_ID;
        BoxingPrice[playerid] = 0;
        DurringBoxing[playerid] = false;
        BoxingOfferTime[playerid] = 0;
        AreaIsFull = 0;
    }
    return 1;
}

ptask BoxingOfferUpdate[1000](playerid)
{
    if(BoxingOffer[playerid] != INVALID_PLAYER_ID && BoxingOfferTime[playerid] != 0)
    {
        if(BoxingOfferTime[playerid] <= gettime())
        {
            new offer = BoxingOffer[playerid];
            BoxingInvite[offer] = INVALID_PLAYER_ID;
            BoxingPrice[offer] = 0;
            Info(offer, "The player you invited to fight has ignored your invitation!");

            BoxingOffer[playerid] = INVALID_PLAYER_ID;
            BoxingOfferTime[playerid] = 0;
        }
    }
    return 1;
}