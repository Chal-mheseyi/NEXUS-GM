#include <YSI\y_hooks>

stock LoadVarsRongsok()
{
    CreateDynamicPickup(19570, 23, 2183.0188, -1986.7108, 13.1645, -1, -1, -1, 10.0);
    CreateDynamic3DTextLabel(""YELLOW"[Scrap Dealer]\n\n"WHITE"Bottles "VERONA_GREEN"$4/bottle\n\n"VERONA_GREEN"[Y] "WHITE"Sell Bottles", -1, 2183.0188, -1986.7108, 13.1645+1.4, 6.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);
}

hook OnGameModeInit()
{
    LoadVarsRongsok();
    return 1;
}

hook OnPlayerKeyStateChange(playerid, newkeys, oldkeys)
{
    if(newkeys & KEY_YES && GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
    {
        if(IsPlayerInRangeOfPoint(playerid, 3.0, 2183.0188, -1986.7108, 13.1645))
        {
            if(!PlayerHasItem(playerid, "Bottle")) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have any Bottles!");
            new total = Inventory_Count(playerid, "Bottle");
            new pay = total * 4;

            GiveMoney(playerid, pay);
            Inventory_Remove(playerid, "Bottle", total);
            ShowItemBox(playerid, sprintf("Received %s", FormatMoney(pay)), "MONEY", 1212);
            SendClientMessageEx(playerid, -1, ""YELLOW"[!]"WHITE": You sold %dx bottles", total);
        }
    }
    return 1;
}