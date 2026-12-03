#include <YSI\y_hooks>

CreateTDShortKey(playerid)
{
    PlayerTextdraws[playerid][textdraw_interaksi][0] = CreatePlayerTextDraw(playerid, 277.000, 343.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, PlayerTextdraws[playerid][textdraw_interaksi][0], 74.000, 15.000);
    PlayerTextDrawAlignment(playerid, PlayerTextdraws[playerid][textdraw_interaksi][0], 1);
    PlayerTextDrawColor(playerid, PlayerTextdraws[playerid][textdraw_interaksi][0], 10495);
    PlayerTextDrawSetShadow(playerid, PlayerTextdraws[playerid][textdraw_interaksi][0], 0);
    PlayerTextDrawSetOutline(playerid, PlayerTextdraws[playerid][textdraw_interaksi][0], 0);
    PlayerTextDrawBackgroundColor(playerid, PlayerTextdraws[playerid][textdraw_interaksi][0], 255);
    PlayerTextDrawFont(playerid, PlayerTextdraws[playerid][textdraw_interaksi][0], 4);
    PlayerTextDrawSetProportional(playerid, PlayerTextdraws[playerid][textdraw_interaksi][0], 1);

    PlayerTextdraws[playerid][textdraw_interaksi][1] = CreatePlayerTextDraw(playerid, 278.000, 344.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, PlayerTextdraws[playerid][textdraw_interaksi][1], 72.000, 13.000);
    PlayerTextDrawAlignment(playerid, PlayerTextdraws[playerid][textdraw_interaksi][1], 1);
    PlayerTextDrawColor(playerid, PlayerTextdraws[playerid][textdraw_interaksi][1], 512819199);
    PlayerTextDrawSetShadow(playerid, PlayerTextdraws[playerid][textdraw_interaksi][1], 0);
    PlayerTextDrawSetOutline(playerid, PlayerTextdraws[playerid][textdraw_interaksi][1], 0);
    PlayerTextDrawBackgroundColor(playerid, PlayerTextdraws[playerid][textdraw_interaksi][1], 255);
    PlayerTextDrawFont(playerid, PlayerTextdraws[playerid][textdraw_interaksi][1], 4);
    PlayerTextDrawSetProportional(playerid, PlayerTextdraws[playerid][textdraw_interaksi][1], 1);

    PlayerTextdraws[playerid][textdraw_interaksi][2] = CreatePlayerTextDraw(playerid, 292.000, 343.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, PlayerTextdraws[playerid][textdraw_interaksi][2], -1.000, 5.000);
    PlayerTextDrawAlignment(playerid, PlayerTextdraws[playerid][textdraw_interaksi][2], 1);
    PlayerTextDrawColor(playerid, PlayerTextdraws[playerid][textdraw_interaksi][2], 10495);
    PlayerTextDrawSetShadow(playerid, PlayerTextdraws[playerid][textdraw_interaksi][2], 0);
    PlayerTextDrawSetOutline(playerid, PlayerTextdraws[playerid][textdraw_interaksi][2], 0);
    PlayerTextDrawBackgroundColor(playerid, PlayerTextdraws[playerid][textdraw_interaksi][2], 255);
    PlayerTextDrawFont(playerid, PlayerTextdraws[playerid][textdraw_interaksi][2], 4);
    PlayerTextDrawSetProportional(playerid, PlayerTextdraws[playerid][textdraw_interaksi][2], 1);

    PlayerTextdraws[playerid][textdraw_interaksi][3] = CreatePlayerTextDraw(playerid, 284.000, 343.000, "Y");
    PlayerTextDrawLetterSize(playerid, PlayerTextdraws[playerid][textdraw_interaksi][3], 0.260, 1.399);
    PlayerTextDrawAlignment(playerid, PlayerTextdraws[playerid][textdraw_interaksi][3], 2);
    PlayerTextDrawColor(playerid, PlayerTextdraws[playerid][textdraw_interaksi][3], 10239);
    PlayerTextDrawSetShadow(playerid, PlayerTextdraws[playerid][textdraw_interaksi][3], 0);
    PlayerTextDrawSetOutline(playerid, PlayerTextdraws[playerid][textdraw_interaksi][3], 0);
    PlayerTextDrawBackgroundColor(playerid, PlayerTextdraws[playerid][textdraw_interaksi][3], 0);
    PlayerTextDrawFont(playerid, PlayerTextdraws[playerid][textdraw_interaksi][3], 1);
    PlayerTextDrawSetProportional(playerid, PlayerTextdraws[playerid][textdraw_interaksi][3], 1);

    PlayerTextdraws[playerid][textdraw_interaksi][4] = CreatePlayerTextDraw(playerid, 321.000, 345.000, "Public garage access");
    PlayerTextDrawLetterSize(playerid, PlayerTextdraws[playerid][textdraw_interaksi][4], 0.140, 0.899);
    PlayerTextDrawAlignment(playerid, PlayerTextdraws[playerid][textdraw_interaksi][4], 2);
    PlayerTextDrawColor(playerid, PlayerTextdraws[playerid][textdraw_interaksi][4], 10239);
    PlayerTextDrawSetShadow(playerid, PlayerTextdraws[playerid][textdraw_interaksi][4], 0);
    PlayerTextDrawSetOutline(playerid, PlayerTextdraws[playerid][textdraw_interaksi][4], 0);
    PlayerTextDrawBackgroundColor(playerid, PlayerTextdraws[playerid][textdraw_interaksi][4], 0);
    PlayerTextDrawFont(playerid, PlayerTextdraws[playerid][textdraw_interaksi][4], 1);
    PlayerTextDrawSetProportional(playerid, PlayerTextdraws[playerid][textdraw_interaksi][4], 1);

    PlayerTextdraws[playerid][textdraw_interaksi][5] = CreatePlayerTextDraw(playerid, 292.000, 352.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, PlayerTextdraws[playerid][textdraw_interaksi][5], -1.000, 5.000);
    PlayerTextDrawAlignment(playerid, PlayerTextdraws[playerid][textdraw_interaksi][5], 1);
    PlayerTextDrawColor(playerid, PlayerTextdraws[playerid][textdraw_interaksi][5], 10495);
    PlayerTextDrawSetShadow(playerid, PlayerTextdraws[playerid][textdraw_interaksi][5], 0);
    PlayerTextDrawSetOutline(playerid, PlayerTextdraws[playerid][textdraw_interaksi][5], 0);
    PlayerTextDrawBackgroundColor(playerid, PlayerTextdraws[playerid][textdraw_interaksi][5], 255);
    PlayerTextDrawFont(playerid, PlayerTextdraws[playerid][textdraw_interaksi][5], 4);
    PlayerTextDrawSetProportional(playerid, PlayerTextdraws[playerid][textdraw_interaksi][5], 1);
}

hook OnPlayerConnect(playerid)
{
    CreateTDShortKey(playerid);
    return 1;
}

hook OnPlayerDisconnect(playerid, reason)
{
    for(new x = 0; x < 6; x++)
    {
        PlayerTextDrawDestroy(playerid, PlayerTextdraws[playerid][textdraw_interaksi][x]);
    }
}

// ---- Context button for the Android client ----
// Every [Y]/[H] prompt shown by ShowKey also sends a hint to the app, which shows a
// tappable button with the same text. Format: GameText "~INT~<key>|<label>".
new gHintText[MAX_PLAYERS][48];
new gHintKey[MAX_PLAYERS];
new gHintTimer[MAX_PLAYERS] = {-1, ...};

stock ContextHint_Send(playerid)
{
    new str[96];
    format(str, sizeof(str), "~INT~%c|%s", gHintKey[playerid], gHintText[playerid]);
    GameTextForPlayer(playerid, str, 900, 3);
    return 1;
}

stock ContextHint_Clear(playerid)
{
    if(gHintTimer[playerid] != -1)
    {
        KillTimer(gHintTimer[playerid]);
        gHintTimer[playerid] = -1;
    }
    if(gHintText[playerid][0])
    {
        gHintText[playerid][0] = EOS;
        if(IsPlayerConnected(playerid)) GameTextForPlayer(playerid, "~INT~OFF", 100, 3);
    }
    return 1;
}

forward ContextHint_Tick(playerid);
public ContextHint_Tick(playerid)
{
    if(!IsPlayerConnected(playerid) || !gHintText[playerid][0])
    {
        ContextHint_Clear(playerid);
        return 0;
    }
    ContextHint_Send(playerid);
    return 1;
}

stock ContextHint_Set(playerid, const text[])
{
    new i = 0, o = 0, len = strlen(text), key = 'Y';
    if(len > 2 && text[0] == '[')
    {
        key = text[1];
        while(i < len && text[i] != ']') i++;
        i++;
    }
    while(i < len && (text[i] == ' ' || text[i] == '-')) i++;
    while(i < len && o < 40)
    {
        if(text[i] == '~')
        {
            i++;
            while(i < len && text[i] != '~') i++;
            i++;
            continue;
        }
        gHintText[playerid][o++] = text[i++];
    }
    gHintText[playerid][o] = EOS;
    if(!gHintText[playerid][0]) format(gHintText[playerid], sizeof(gHintText[]), "Interact");
    if(key != 'Y' && key != 'N' && key != 'H') key = 'Y';
    gHintKey[playerid] = key;

    if(gHintTimer[playerid] != -1) KillTimer(gHintTimer[playerid]);
    gHintTimer[playerid] = SetTimerEx("ContextHint_Tick", 500, true, "i", playerid);
    ContextHint_Send(playerid);
    return 1;
}

ShowKey(playerid, const text[])
{
    PlayerTextDrawSetString(playerid, PlayerTextdraws[playerid][textdraw_interaksi][4], text);
    for(new x = 0; x < 6; x++)
    {
        PlayerTextDrawShow(playerid, PlayerTextdraws[playerid][textdraw_interaksi][x]);
    }
    PlayerPlaySound(playerid, 1058, 0, 0, 0);
    ContextHint_Set(playerid, text);
    return 1;
}

HideShortKey(playerid)
{
    PlayerTextDrawHide(playerid, PlayerTextdraws[playerid][textdraw_interaksi][0]);
    PlayerTextDrawHide(playerid, PlayerTextdraws[playerid][textdraw_interaksi][1]);
    PlayerTextDrawHide(playerid, PlayerTextdraws[playerid][textdraw_interaksi][2]);
    PlayerTextDrawHide(playerid, PlayerTextdraws[playerid][textdraw_interaksi][3]);
    PlayerTextDrawHide(playerid, PlayerTextdraws[playerid][textdraw_interaksi][4]);
    PlayerTextDrawHide(playerid, PlayerTextdraws[playerid][textdraw_interaksi][5]);
    ContextHint_Clear(playerid);
    return 1;
}