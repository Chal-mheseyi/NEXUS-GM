#include <YSI\y_hooks>

new SelectVeh[MAX_PLAYERS] = {0, ...};
new PlayerText: HappyDealer[MAX_PLAYERS][37];
new STREAMER_TAG_CP:ShowroomCheckpoint;

ATRPShowroomTD(playerid)
{
    HappyDealer[playerid][0] = CreatePlayerTextDraw(playerid, 220.000, 209.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, HappyDealer[playerid][0], 29.000, 38.000);
    PlayerTextDrawAlignment(playerid, HappyDealer[playerid][0], 1);
    PlayerTextDrawColor(playerid, HappyDealer[playerid][0], 793726975);
    PlayerTextDrawSetShadow(playerid, HappyDealer[playerid][0], 0);
    PlayerTextDrawSetOutline(playerid, HappyDealer[playerid][0], 0);
    PlayerTextDrawBackgroundColor(playerid, HappyDealer[playerid][0], 255);
    PlayerTextDrawFont(playerid, HappyDealer[playerid][0], 4);
    PlayerTextDrawSetProportional(playerid, HappyDealer[playerid][0], 1);

    HappyDealer[playerid][1] = CreatePlayerTextDraw(playerid, 166.000, 209.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, HappyDealer[playerid][1], 29.000, 38.000);
    PlayerTextDrawAlignment(playerid, HappyDealer[playerid][1], 1);
    PlayerTextDrawColor(playerid, HappyDealer[playerid][1], 793726975);
    PlayerTextDrawSetShadow(playerid, HappyDealer[playerid][1], 0);
    PlayerTextDrawSetOutline(playerid, HappyDealer[playerid][1], 0);
    PlayerTextDrawBackgroundColor(playerid, HappyDealer[playerid][1], 255);
    PlayerTextDrawFont(playerid, HappyDealer[playerid][1], 4);
    PlayerTextDrawSetProportional(playerid, HappyDealer[playerid][1], 1);

    HappyDealer[playerid][2] = CreatePlayerTextDraw(playerid, 220.000, 240.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, HappyDealer[playerid][2], 29.000, 37.000);
    PlayerTextDrawAlignment(playerid, HappyDealer[playerid][2], 1);
    PlayerTextDrawColor(playerid, HappyDealer[playerid][2], -16776961);
    PlayerTextDrawSetShadow(playerid, HappyDealer[playerid][2], 0);
    PlayerTextDrawSetOutline(playerid, HappyDealer[playerid][2], 0);
    PlayerTextDrawBackgroundColor(playerid, HappyDealer[playerid][2], 255);
    PlayerTextDrawFont(playerid, HappyDealer[playerid][2], 4);
    PlayerTextDrawSetProportional(playerid, HappyDealer[playerid][2], 1);

    HappyDealer[playerid][3] = CreatePlayerTextDraw(playerid, 165.000, 240.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, HappyDealer[playerid][3], 29.000, 37.000);
    PlayerTextDrawAlignment(playerid, HappyDealer[playerid][3], 1);
    PlayerTextDrawColor(playerid, HappyDealer[playerid][3], -16776961);
    PlayerTextDrawSetShadow(playerid, HappyDealer[playerid][3], 0);
    PlayerTextDrawSetOutline(playerid, HappyDealer[playerid][3], 0);
    PlayerTextDrawBackgroundColor(playerid, HappyDealer[playerid][3], 255);
    PlayerTextDrawFont(playerid, HappyDealer[playerid][3], 4);
    PlayerTextDrawSetProportional(playerid, HappyDealer[playerid][3], 1);

    HappyDealer[playerid][4] = CreatePlayerTextDraw(playerid, 299.000, 285.000, "LD_DUAL:white");
    PlayerTextDrawTextSize(playerid, HappyDealer[playerid][4], 56.000, 34.000);
    PlayerTextDrawAlignment(playerid, HappyDealer[playerid][4], 1);
    PlayerTextDrawColor(playerid, HappyDealer[playerid][4], 793726975);
    PlayerTextDrawSetShadow(playerid, HappyDealer[playerid][4], 0);
    PlayerTextDrawSetOutline(playerid, HappyDealer[playerid][4], 0);
    PlayerTextDrawBackgroundColor(playerid, HappyDealer[playerid][4], 255);
    PlayerTextDrawFont(playerid, HappyDealer[playerid][4], 4);
    PlayerTextDrawSetProportional(playerid, HappyDealer[playerid][4], 1);

    HappyDealer[playerid][5] = CreatePlayerTextDraw(playerid, 281.000, 279.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, HappyDealer[playerid][5], 29.000, 37.000);
    PlayerTextDrawAlignment(playerid, HappyDealer[playerid][5], 1);
    PlayerTextDrawColor(playerid, HappyDealer[playerid][5], 793726975);
    PlayerTextDrawSetShadow(playerid, HappyDealer[playerid][5], 0);
    PlayerTextDrawSetOutline(playerid, HappyDealer[playerid][5], 0);
    PlayerTextDrawBackgroundColor(playerid, HappyDealer[playerid][5], 255);
    PlayerTextDrawFont(playerid, HappyDealer[playerid][5], 4);
    PlayerTextDrawSetProportional(playerid, HappyDealer[playerid][5], 1);

    HappyDealer[playerid][6] = CreatePlayerTextDraw(playerid, 281.000, 288.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, HappyDealer[playerid][6], 29.000, 37.000);
    PlayerTextDrawAlignment(playerid, HappyDealer[playerid][6], 1);
    PlayerTextDrawColor(playerid, HappyDealer[playerid][6], 793726975);
    PlayerTextDrawSetShadow(playerid, HappyDealer[playerid][6], 0);
    PlayerTextDrawSetOutline(playerid, HappyDealer[playerid][6], 0);
    PlayerTextDrawBackgroundColor(playerid, HappyDealer[playerid][6], 255);
    PlayerTextDrawFont(playerid, HappyDealer[playerid][6], 4);
    PlayerTextDrawSetProportional(playerid, HappyDealer[playerid][6], 1);

    HappyDealer[playerid][7] = CreatePlayerTextDraw(playerid, 343.000, 288.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, HappyDealer[playerid][7], 29.000, 37.000);
    PlayerTextDrawAlignment(playerid, HappyDealer[playerid][7], 1);
    PlayerTextDrawColor(playerid, HappyDealer[playerid][7], 793726975);
    PlayerTextDrawSetShadow(playerid, HappyDealer[playerid][7], 0);
    PlayerTextDrawSetOutline(playerid, HappyDealer[playerid][7], 0);
    PlayerTextDrawBackgroundColor(playerid, HappyDealer[playerid][7], 255);
    PlayerTextDrawFont(playerid, HappyDealer[playerid][7], 4);
    PlayerTextDrawSetProportional(playerid, HappyDealer[playerid][7], 1);

    HappyDealer[playerid][8] = CreatePlayerTextDraw(playerid, 343.000, 279.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, HappyDealer[playerid][8], 29.000, 37.000);
    PlayerTextDrawAlignment(playerid, HappyDealer[playerid][8], 1);
    PlayerTextDrawColor(playerid, HappyDealer[playerid][8], 793726975);
    PlayerTextDrawSetShadow(playerid, HappyDealer[playerid][8], 0);
    PlayerTextDrawSetOutline(playerid, HappyDealer[playerid][8], 0);
    PlayerTextDrawBackgroundColor(playerid, HappyDealer[playerid][8], 255);
    PlayerTextDrawFont(playerid, HappyDealer[playerid][8], 4);
    PlayerTextDrawSetProportional(playerid, HappyDealer[playerid][8], 1);

    HappyDealer[playerid][9] = CreatePlayerTextDraw(playerid, 197.000, 220.000, "BUY");
    PlayerTextDrawLetterSize(playerid, HappyDealer[playerid][9], 0.300, 1.500);
    PlayerTextDrawAlignment(playerid, HappyDealer[playerid][9], 1);
    PlayerTextDrawColor(playerid, HappyDealer[playerid][9], 1088475391);
    PlayerTextDrawSetShadow(playerid, HappyDealer[playerid][9], 0);
    PlayerTextDrawSetOutline(playerid, HappyDealer[playerid][9], 0);
    PlayerTextDrawBackgroundColor(playerid, HappyDealer[playerid][9], 150);
    PlayerTextDrawFont(playerid, HappyDealer[playerid][9], 1);
    PlayerTextDrawSetProportional(playerid, HappyDealer[playerid][9], 1);

    HappyDealer[playerid][10] = CreatePlayerTextDraw(playerid, 191.000, 249.000, "Cancel");
    PlayerTextDrawLetterSize(playerid, HappyDealer[playerid][10], 0.300, 1.500);
    PlayerTextDrawAlignment(playerid, HappyDealer[playerid][10], 1);
    PlayerTextDrawColor(playerid, HappyDealer[playerid][10], -1);
    PlayerTextDrawSetShadow(playerid, HappyDealer[playerid][10], 0);
    PlayerTextDrawSetOutline(playerid, HappyDealer[playerid][10], 0);
    PlayerTextDrawBackgroundColor(playerid, HappyDealer[playerid][10], 150);
    PlayerTextDrawFont(playerid, HappyDealer[playerid][10], 1);
    PlayerTextDrawSetProportional(playerid, HappyDealer[playerid][10], 1);

    HappyDealer[playerid][11] = CreatePlayerTextDraw(playerid, 208.000, 348.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, HappyDealer[playerid][11], 33.000, 40.000);
    PlayerTextDrawAlignment(playerid, HappyDealer[playerid][11], 1);
    PlayerTextDrawColor(playerid, HappyDealer[playerid][11], 793726975);
    PlayerTextDrawSetShadow(playerid, HappyDealer[playerid][11], 0);
    PlayerTextDrawSetOutline(playerid, HappyDealer[playerid][11], 0);
    PlayerTextDrawBackgroundColor(playerid, HappyDealer[playerid][11], 255);
    PlayerTextDrawFont(playerid, HappyDealer[playerid][11], 4);
    PlayerTextDrawSetProportional(playerid, HappyDealer[playerid][11], 1);

    HappyDealer[playerid][12] = CreatePlayerTextDraw(playerid, 270.000, 348.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, HappyDealer[playerid][12], 33.000, 40.000);
    PlayerTextDrawAlignment(playerid, HappyDealer[playerid][12], 1);
    PlayerTextDrawColor(playerid, HappyDealer[playerid][12], 793726975);
    PlayerTextDrawSetShadow(playerid, HappyDealer[playerid][12], 0);
    PlayerTextDrawSetOutline(playerid, HappyDealer[playerid][12], 0);
    PlayerTextDrawBackgroundColor(playerid, HappyDealer[playerid][12], 255);
    PlayerTextDrawFont(playerid, HappyDealer[playerid][12], 4);
    PlayerTextDrawSetProportional(playerid, HappyDealer[playerid][12], 1);

    HappyDealer[playerid][13] = CreatePlayerTextDraw(playerid, 344.000, 348.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, HappyDealer[playerid][13], 33.000, 40.000);
    PlayerTextDrawAlignment(playerid, HappyDealer[playerid][13], 1);
    PlayerTextDrawColor(playerid, HappyDealer[playerid][13], 793726975);
    PlayerTextDrawSetShadow(playerid, HappyDealer[playerid][13], 0);
    PlayerTextDrawSetOutline(playerid, HappyDealer[playerid][13], 0);
    PlayerTextDrawBackgroundColor(playerid, HappyDealer[playerid][13], 255);
    PlayerTextDrawFont(playerid, HappyDealer[playerid][13], 4);
    PlayerTextDrawSetProportional(playerid, HappyDealer[playerid][13], 1);

    HappyDealer[playerid][14] = CreatePlayerTextDraw(playerid, 407.000, 348.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, HappyDealer[playerid][14], 33.000, 40.000);
    PlayerTextDrawAlignment(playerid, HappyDealer[playerid][14], 1);
    PlayerTextDrawColor(playerid, HappyDealer[playerid][14], 793726975);
    PlayerTextDrawSetShadow(playerid, HappyDealer[playerid][14], 0);
    PlayerTextDrawSetOutline(playerid, HappyDealer[playerid][14], 0);
    PlayerTextDrawBackgroundColor(playerid, HappyDealer[playerid][14], 255);
    PlayerTextDrawFont(playerid, HappyDealer[playerid][14], 4);
    PlayerTextDrawSetProportional(playerid, HappyDealer[playerid][14], 1);

    HappyDealer[playerid][15] = CreatePlayerTextDraw(playerid, 235.000, 358.000, "<<o");
    PlayerTextDrawLetterSize(playerid, HappyDealer[playerid][15], 0.610, 2.198);
    PlayerTextDrawAlignment(playerid, HappyDealer[playerid][15], 1);
    PlayerTextDrawColor(playerid, HappyDealer[playerid][15], 1088475391);
    PlayerTextDrawSetShadow(playerid, HappyDealer[playerid][15], 0);
    PlayerTextDrawSetOutline(playerid, HappyDealer[playerid][15], 0);
    PlayerTextDrawBackgroundColor(playerid, HappyDealer[playerid][15], 150);
    PlayerTextDrawFont(playerid, HappyDealer[playerid][15], 1);
    PlayerTextDrawSetProportional(playerid, HappyDealer[playerid][15], 1);

    HappyDealer[playerid][16] = CreatePlayerTextDraw(playerid, 376.000, 358.000, "o>>");
    PlayerTextDrawLetterSize(playerid, HappyDealer[playerid][16], 0.610, 2.198);
    PlayerTextDrawAlignment(playerid, HappyDealer[playerid][16], 1);
    PlayerTextDrawColor(playerid, HappyDealer[playerid][16], 1088475391);
    PlayerTextDrawSetShadow(playerid, HappyDealer[playerid][16], 0);
    PlayerTextDrawSetOutline(playerid, HappyDealer[playerid][16], 0);
    PlayerTextDrawBackgroundColor(playerid, HappyDealer[playerid][16], 150);
    PlayerTextDrawFont(playerid, HappyDealer[playerid][16], 1);
    PlayerTextDrawSetProportional(playerid, HappyDealer[playerid][16], 1);

    HappyDealer[playerid][17] = CreatePlayerTextDraw(playerid, 431.000, 198.000, "LD_DUAL:white");
    PlayerTextDrawTextSize(playerid, HappyDealer[playerid][17], 124.000, 91.000);
    PlayerTextDrawAlignment(playerid, HappyDealer[playerid][17], 1);
    PlayerTextDrawColor(playerid, HappyDealer[playerid][17], 793726975);
    PlayerTextDrawSetShadow(playerid, HappyDealer[playerid][17], 0);
    PlayerTextDrawSetOutline(playerid, HappyDealer[playerid][17], 0);
    PlayerTextDrawBackgroundColor(playerid, HappyDealer[playerid][17], 255);
    PlayerTextDrawFont(playerid, HappyDealer[playerid][17], 4);
    PlayerTextDrawSetProportional(playerid, HappyDealer[playerid][17], 1);

    HappyDealer[playerid][18] = CreatePlayerTextDraw(playerid, 413.000, 191.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, HappyDealer[playerid][18], 33.000, 40.000);
    PlayerTextDrawAlignment(playerid, HappyDealer[playerid][18], 1);
    PlayerTextDrawColor(playerid, HappyDealer[playerid][18], 793726975);
    PlayerTextDrawSetShadow(playerid, HappyDealer[playerid][18], 0);
    PlayerTextDrawSetOutline(playerid, HappyDealer[playerid][18], 0);
    PlayerTextDrawBackgroundColor(playerid, HappyDealer[playerid][18], 255);
    PlayerTextDrawFont(playerid, HappyDealer[playerid][18], 4);
    PlayerTextDrawSetProportional(playerid, HappyDealer[playerid][18], 1);

    HappyDealer[playerid][19] = CreatePlayerTextDraw(playerid, 413.000, 255.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, HappyDealer[playerid][19], 33.000, 40.000);
    PlayerTextDrawAlignment(playerid, HappyDealer[playerid][19], 1);
    PlayerTextDrawColor(playerid, HappyDealer[playerid][19], 793726975);
    PlayerTextDrawSetShadow(playerid, HappyDealer[playerid][19], 0);
    PlayerTextDrawSetOutline(playerid, HappyDealer[playerid][19], 0);
    PlayerTextDrawBackgroundColor(playerid, HappyDealer[playerid][19], 255);
    PlayerTextDrawFont(playerid, HappyDealer[playerid][19], 4);
    PlayerTextDrawSetProportional(playerid, HappyDealer[playerid][19], 1);

    HappyDealer[playerid][20] = CreatePlayerTextDraw(playerid, 539.000, 255.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, HappyDealer[playerid][20], 33.000, 40.000);
    PlayerTextDrawAlignment(playerid, HappyDealer[playerid][20], 1);
    PlayerTextDrawColor(playerid, HappyDealer[playerid][20], 793726975);
    PlayerTextDrawSetShadow(playerid, HappyDealer[playerid][20], 0);
    PlayerTextDrawSetOutline(playerid, HappyDealer[playerid][20], 0);
    PlayerTextDrawBackgroundColor(playerid, HappyDealer[playerid][20], 255);
    PlayerTextDrawFont(playerid, HappyDealer[playerid][20], 4);
    PlayerTextDrawSetProportional(playerid, HappyDealer[playerid][20], 1);

    HappyDealer[playerid][21] = CreatePlayerTextDraw(playerid, 539.000, 192.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, HappyDealer[playerid][21], 33.000, 40.000);
    PlayerTextDrawAlignment(playerid, HappyDealer[playerid][21], 1);
    PlayerTextDrawColor(playerid, HappyDealer[playerid][21], 793726975);
    PlayerTextDrawSetShadow(playerid, HappyDealer[playerid][21], 0);
    PlayerTextDrawSetOutline(playerid, HappyDealer[playerid][21], 0);
    PlayerTextDrawBackgroundColor(playerid, HappyDealer[playerid][21], 255);
    PlayerTextDrawFont(playerid, HappyDealer[playerid][21], 4);
    PlayerTextDrawSetProportional(playerid, HappyDealer[playerid][21], 1);

    HappyDealer[playerid][22] = CreatePlayerTextDraw(playerid, 419.000, 209.000, "LD_DUAL:white");
    PlayerTextDrawTextSize(playerid, HappyDealer[playerid][22], 147.000, 68.000);
    PlayerTextDrawAlignment(playerid, HappyDealer[playerid][22], 1);
    PlayerTextDrawColor(playerid, HappyDealer[playerid][22], 793726975);
    PlayerTextDrawSetShadow(playerid, HappyDealer[playerid][22], 0);
    PlayerTextDrawSetOutline(playerid, HappyDealer[playerid][22], 0);
    PlayerTextDrawBackgroundColor(playerid, HappyDealer[playerid][22], 255);
    PlayerTextDrawFont(playerid, HappyDealer[playerid][22], 4);
    PlayerTextDrawSetProportional(playerid, HappyDealer[playerid][22], 1);

    HappyDealer[playerid][23] = CreatePlayerTextDraw(playerid, 179.000, 215.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, HappyDealer[playerid][23], 54.000, 26.000);
    PlayerTextDrawAlignment(playerid, HappyDealer[playerid][23], 1);
    PlayerTextDrawColor(playerid, HappyDealer[playerid][23], 793726975);
    PlayerTextDrawSetShadow(playerid, HappyDealer[playerid][23], 0);
    PlayerTextDrawSetOutline(playerid, HappyDealer[playerid][23], 0);
    PlayerTextDrawBackgroundColor(playerid, HappyDealer[playerid][23], 255);
    PlayerTextDrawFont(playerid, HappyDealer[playerid][23], 4);
    PlayerTextDrawSetProportional(playerid, HappyDealer[playerid][23], 1);
    PlayerTextDrawSetSelectable(playerid, HappyDealer[playerid][23], 1);

    HappyDealer[playerid][24] = CreatePlayerTextDraw(playerid, 180.000, 246.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, HappyDealer[playerid][24], 56.000, 25.000);
    PlayerTextDrawAlignment(playerid, HappyDealer[playerid][24], 1);
    PlayerTextDrawColor(playerid, HappyDealer[playerid][24], -16776961);
    PlayerTextDrawSetShadow(playerid, HappyDealer[playerid][24], 0);
    PlayerTextDrawSetOutline(playerid, HappyDealer[playerid][24], 0);
    PlayerTextDrawBackgroundColor(playerid, HappyDealer[playerid][24], 255);
    PlayerTextDrawFont(playerid, HappyDealer[playerid][24], 4);
    PlayerTextDrawSetProportional(playerid, HappyDealer[playerid][24], 1);
    PlayerTextDrawSetSelectable(playerid, HappyDealer[playerid][24], 1);

    HappyDealer[playerid][25] = CreatePlayerTextDraw(playerid, 312.000, 291.000, "Huntley");
    PlayerTextDrawLetterSize(playerid, HappyDealer[playerid][25], 0.239, 0.999);
    PlayerTextDrawAlignment(playerid, HappyDealer[playerid][25], 1);
    PlayerTextDrawColor(playerid, HappyDealer[playerid][25], 2147472639);
    PlayerTextDrawSetShadow(playerid, HappyDealer[playerid][25], 0);
    PlayerTextDrawSetOutline(playerid, HappyDealer[playerid][25], 0);
    PlayerTextDrawBackgroundColor(playerid, HappyDealer[playerid][25], 150);
    PlayerTextDrawFont(playerid, HappyDealer[playerid][25], 1);
    PlayerTextDrawSetProportional(playerid, HappyDealer[playerid][25], 1);

    HappyDealer[playerid][26] = CreatePlayerTextDraw(playerid, 311.000, 301.000, "$20.250");
    PlayerTextDrawLetterSize(playerid, HappyDealer[playerid][26], 0.239, 0.999);
    PlayerTextDrawAlignment(playerid, HappyDealer[playerid][26], 1);
    PlayerTextDrawColor(playerid, HappyDealer[playerid][26], 1604231423);
    PlayerTextDrawSetShadow(playerid, HappyDealer[playerid][26], 0);
    PlayerTextDrawSetOutline(playerid, HappyDealer[playerid][26], 0);
    PlayerTextDrawBackgroundColor(playerid, HappyDealer[playerid][26], 150);
    PlayerTextDrawFont(playerid, HappyDealer[playerid][26], 1);
    PlayerTextDrawSetProportional(playerid, HappyDealer[playerid][26], 1);

    HappyDealer[playerid][27] = CreatePlayerTextDraw(playerid, 224.000, 355.000, "LD_DUAL:white");
    PlayerTextDrawTextSize(playerid, HappyDealer[playerid][27], 58.000, 27.000);
    PlayerTextDrawAlignment(playerid, HappyDealer[playerid][27], 1);
    PlayerTextDrawColor(playerid, HappyDealer[playerid][27], 793726975);
    PlayerTextDrawSetShadow(playerid, HappyDealer[playerid][27], 0);
    PlayerTextDrawSetOutline(playerid, HappyDealer[playerid][27], 0);
    PlayerTextDrawBackgroundColor(playerid, HappyDealer[playerid][27], 255);
    PlayerTextDrawFont(playerid, HappyDealer[playerid][27], 4);
    PlayerTextDrawSetProportional(playerid, HappyDealer[playerid][27], 1);
    PlayerTextDrawSetSelectable(playerid, HappyDealer[playerid][27], 1);

    HappyDealer[playerid][28] = CreatePlayerTextDraw(playerid, 363.000, 355.000, "LD_DUAL:white");
    PlayerTextDrawTextSize(playerid, HappyDealer[playerid][28], 58.000, 27.000);
    PlayerTextDrawAlignment(playerid, HappyDealer[playerid][28], 1);
    PlayerTextDrawColor(playerid, HappyDealer[playerid][28], 793726975);
    PlayerTextDrawSetShadow(playerid, HappyDealer[playerid][28], 0);
    PlayerTextDrawSetOutline(playerid, HappyDealer[playerid][28], 0);
    PlayerTextDrawBackgroundColor(playerid, HappyDealer[playerid][28], 255);
    PlayerTextDrawFont(playerid, HappyDealer[playerid][28], 4);
    PlayerTextDrawSetProportional(playerid, HappyDealer[playerid][28], 1);
    PlayerTextDrawSetSelectable(playerid, HappyDealer[playerid][28], 1);

    HappyDealer[playerid][29] = CreatePlayerTextDraw(playerid, 421.000, 206.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, HappyDealer[playerid][29], 36.000, 38.000);
    PlayerTextDrawAlignment(playerid, HappyDealer[playerid][29], 1);
    PlayerTextDrawColor(playerid, HappyDealer[playerid][29], -16776961);
    PlayerTextDrawSetShadow(playerid, HappyDealer[playerid][29], 0);
    PlayerTextDrawSetOutline(playerid, HappyDealer[playerid][29], 0);
    PlayerTextDrawBackgroundColor(playerid, HappyDealer[playerid][29], 255);
    PlayerTextDrawFont(playerid, HappyDealer[playerid][29], 4);
    PlayerTextDrawSetProportional(playerid, HappyDealer[playerid][29], 1);
    PlayerTextDrawSetSelectable(playerid, HappyDealer[playerid][29], 1);

    HappyDealer[playerid][30] = CreatePlayerTextDraw(playerid, 450.000, 206.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, HappyDealer[playerid][30], 36.000, 38.000);
    PlayerTextDrawAlignment(playerid, HappyDealer[playerid][30], 1);
    PlayerTextDrawColor(playerid, HappyDealer[playerid][30], -1);
    PlayerTextDrawSetShadow(playerid, HappyDealer[playerid][30], 0);
    PlayerTextDrawSetOutline(playerid, HappyDealer[playerid][30], 0);
    PlayerTextDrawBackgroundColor(playerid, HappyDealer[playerid][30], 255);
    PlayerTextDrawFont(playerid, HappyDealer[playerid][30], 4);
    PlayerTextDrawSetProportional(playerid, HappyDealer[playerid][30], 1);
    PlayerTextDrawSetSelectable(playerid, HappyDealer[playerid][30], 1);

    HappyDealer[playerid][31] = CreatePlayerTextDraw(playerid, 481.000, 206.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, HappyDealer[playerid][31], 36.000, 38.000);
    PlayerTextDrawAlignment(playerid, HappyDealer[playerid][31], 1);
    PlayerTextDrawColor(playerid, HappyDealer[playerid][31], 16711935);
    PlayerTextDrawSetShadow(playerid, HappyDealer[playerid][31], 0);
    PlayerTextDrawSetOutline(playerid, HappyDealer[playerid][31], 0);
    PlayerTextDrawBackgroundColor(playerid, HappyDealer[playerid][31], 255);
    PlayerTextDrawFont(playerid, HappyDealer[playerid][31], 4);
    PlayerTextDrawSetProportional(playerid, HappyDealer[playerid][31], 1);
    PlayerTextDrawSetSelectable(playerid, HappyDealer[playerid][31], 1);

    HappyDealer[playerid][32] = CreatePlayerTextDraw(playerid, 513.000, 206.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, HappyDealer[playerid][32], 36.000, 38.000);
    PlayerTextDrawAlignment(playerid, HappyDealer[playerid][32], 1);
    PlayerTextDrawColor(playerid, HappyDealer[playerid][32], 1768516095);
    PlayerTextDrawSetShadow(playerid, HappyDealer[playerid][32], 0);
    PlayerTextDrawSetOutline(playerid, HappyDealer[playerid][32], 0);
    PlayerTextDrawBackgroundColor(playerid, HappyDealer[playerid][32], 255);
    PlayerTextDrawFont(playerid, HappyDealer[playerid][32], 4);
    PlayerTextDrawSetProportional(playerid, HappyDealer[playerid][32], 1);
    PlayerTextDrawSetSelectable(playerid, HappyDealer[playerid][32], 1);

    HappyDealer[playerid][33] = CreatePlayerTextDraw(playerid, 420.000, 239.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, HappyDealer[playerid][33], 36.000, 38.000);
    PlayerTextDrawAlignment(playerid, HappyDealer[playerid][33], 1);
    PlayerTextDrawColor(playerid, HappyDealer[playerid][33], 255);
    PlayerTextDrawSetShadow(playerid, HappyDealer[playerid][33], 0);
    PlayerTextDrawSetOutline(playerid, HappyDealer[playerid][33], 0);
    PlayerTextDrawBackgroundColor(playerid, HappyDealer[playerid][33], 255);
    PlayerTextDrawFont(playerid, HappyDealer[playerid][33], 4);
    PlayerTextDrawSetProportional(playerid, HappyDealer[playerid][33], 1);
    PlayerTextDrawSetSelectable(playerid, HappyDealer[playerid][33], 1);

    HappyDealer[playerid][34] = CreatePlayerTextDraw(playerid, 450.000, 239.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, HappyDealer[playerid][34], 36.000, 38.000);
    PlayerTextDrawAlignment(playerid, HappyDealer[playerid][34], 1);
    PlayerTextDrawColor(playerid, HappyDealer[playerid][34], -65281);
    PlayerTextDrawSetShadow(playerid, HappyDealer[playerid][34], 0);
    PlayerTextDrawSetOutline(playerid, HappyDealer[playerid][34], 0);
    PlayerTextDrawBackgroundColor(playerid, HappyDealer[playerid][34], 255);
    PlayerTextDrawFont(playerid, HappyDealer[playerid][34], 4);
    PlayerTextDrawSetProportional(playerid, HappyDealer[playerid][34], 1);
    PlayerTextDrawSetSelectable(playerid, HappyDealer[playerid][34], 1);

    HappyDealer[playerid][35] = CreatePlayerTextDraw(playerid, 481.000, 239.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, HappyDealer[playerid][35], 36.000, 38.000);
    PlayerTextDrawAlignment(playerid, HappyDealer[playerid][35], 1);
    PlayerTextDrawColor(playerid, HappyDealer[playerid][35], 512819199);
    PlayerTextDrawSetShadow(playerid, HappyDealer[playerid][35], 0);
    PlayerTextDrawSetOutline(playerid, HappyDealer[playerid][35], 0);
    PlayerTextDrawBackgroundColor(playerid, HappyDealer[playerid][35], 255);
    PlayerTextDrawFont(playerid, HappyDealer[playerid][35], 4);
    PlayerTextDrawSetProportional(playerid, HappyDealer[playerid][35], 1);
    PlayerTextDrawSetSelectable(playerid, HappyDealer[playerid][35], 1);

    HappyDealer[playerid][36] = CreatePlayerTextDraw(playerid, 513.000, 239.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, HappyDealer[playerid][36], 36.000, 38.000);
    PlayerTextDrawAlignment(playerid, HappyDealer[playerid][36], 1);
    PlayerTextDrawColor(playerid, HappyDealer[playerid][36], -4800001);
    PlayerTextDrawSetShadow(playerid, HappyDealer[playerid][36], 0);
    PlayerTextDrawSetOutline(playerid, HappyDealer[playerid][36], 0);
    PlayerTextDrawBackgroundColor(playerid, HappyDealer[playerid][36], 255);
    PlayerTextDrawFont(playerid, HappyDealer[playerid][36], 4);
    PlayerTextDrawSetProportional(playerid, HappyDealer[playerid][36], 1);
    PlayerTextDrawSetSelectable(playerid, HappyDealer[playerid][36], 1);

    return 1;
}

new MotorShowroom[10] = 
{
    509, 481, 510, 462, 461, 581, 521, 463, 468, 586
};

new TrukShowroom[7] = 
{
    422, 482, 478, 554, 440, 413, 418
};

new SuvShowroom[4] = 
{
    400, 404, 505, 458
};

new ClassicShowroom[6] = 
{
    536, 575, 534, 567, 576, 412
};

new CompactShowroom[14] = 
{
    602, 496, 401, 518, 527, 419, 587, 533, 526, 545, 474, 517, 419, 600
};

new LuxuryShowroom[16] = 
{
    445, 585, 466, 492, 546, 551, 516, 426, 467, 547, 550, 566, 540, 421, 529, 560
};

new AllShowroom[56] = 
{
    509, 481, 510, 462, 461, 581, 521, 463, 468, 586,
    422, 482, 554, 400, 404, 505,
    458, 536, 575, 534, 567, 576, 412,
    527, 587, 545, 517,
    445, 585, 466, 492, 546, 516, 426, 547,
    550, 566, 540, 421
};

Toggle_ShowroomTD(playerid, bool:toggle)
{
    if(!toggle)
    {
        for(new i; i < 37; i ++) PlayerTextDrawHide(playerid, HappyDealer[playerid][i]);
        for(new x = 0; x < 28; x ++) PlayerTextDrawShow(playerid, HAPPYSTATIC[playerid][x]);
        ShowHbeTextdraws(playerid, AccountData[playerid][pHUDMode]);
    }
    else
    {
        for(new i; i < 37; i ++) PlayerTextDrawShow(playerid, HappyDealer[playerid][i]);
        for(new x = 0; x < 15; x ++) PlayerTextDrawHide(playerid, HbeStuffs[playerid][x]);
        for(new x = 0; x < 28; x ++) PlayerTextDrawHide(playerid, HAPPYSTATIC[playerid][x]);
        HideHBE(playerid);
    }
    return 1;
}

hook OnPlayerConnect(playerid)
{
    ATRPShowroomTD(playerid);
    SetPVarInt(playerid, "SelectShowroomID", 0);
    SelectVeh[playerid] = 0;
    return 1;
}

hook OnPlayerDisconnect(playerid, reason)
{
    if(GetPVarInt(playerid, "SelectShowroomID") != 0)
    {
        DestroyVehicle(ShowroomVeh[playerid]);
        ShowroomVeh[playerid] = INVALID_VEHICLE_ID;
    }
    for(new i; i < 37; i ++) PlayerTextDrawDestroy(playerid, HappyDealer[playerid][i]);
    return 1;
}

hook OnGameModeExit()
{
    GlobalTDDestroy();
    return 1;
}

hook OnScriptInit()
{
    ShowroomCheckpoint = CreateDynamicCP(1042.3744, 234.2350, 15.5392, 2.0, -1, 2, -1, 10.0);
    return 1;
}

hook OnPlayerEnterDynamicCP(playerid, STREAMER_TAG_CP:checkpointid)
{
    if(checkpointid == ShowroomCheckpoint)
    {
        ShowKey(playerid, "[Y] Menu Showroom");
        pWarna1[playerid] = 0;
        pWarna2[playerid] = 0;
    }
    return 1;
}

hook OnPlayerLeaveDynamicCP(playerid, STREAMER_TAG_CP:checkpointid)
{
    if(checkpointid == ShowroomCheckpoint)
    {
        HideShortKey(playerid);
    }
    return 1;
}

IsLuxuryVeh(modelid)
{
    for(new i = 0; i < sizeof(LuxuryShowroom); i++)
    {
        if(modelid == LuxuryShowroom[i]) return 1;
    }
    return 0;
}
IsTruckVeh(modelid)
{
    for(new i = 0; i < sizeof(TrukShowroom); i++)
    {
        if(modelid == TrukShowroom[i]) return 1;
    }
    return 0;
}
IsCompactVeh(modelid)
{
    for(new i = 0; i < sizeof(CompactShowroom); i++)
    {
        if(modelid == CompactShowroom[i]) return 1;
    }
    return 0;
}

LuxuryCost(playerid)
{
    if(LuxuryShowroom[SelectVeh[playerid]] == 445) return 234500;
    if(LuxuryShowroom[SelectVeh[playerid]] == 507) return 232500;
    if(LuxuryShowroom[SelectVeh[playerid]] == 585) return 234000;
    if(LuxuryShowroom[SelectVeh[playerid]] == 466) return 231000;
    if(LuxuryShowroom[SelectVeh[playerid]] == 492) return 226500;
    if(LuxuryShowroom[SelectVeh[playerid]] == 546) return 227000;
    if(LuxuryShowroom[SelectVeh[playerid]] == 551) return 220000;
    if(LuxuryShowroom[SelectVeh[playerid]] == 516) return 230500;
    if(LuxuryShowroom[SelectVeh[playerid]] == 426) return 230000;
    if(LuxuryShowroom[SelectVeh[playerid]] == 467) return 220000;
    if(LuxuryShowroom[SelectVeh[playerid]] == 547) return 227000;
    if(LuxuryShowroom[SelectVeh[playerid]] == 580) return 230500;
    if(LuxuryShowroom[SelectVeh[playerid]] == 550) return 238500;
    if(LuxuryShowroom[SelectVeh[playerid]] == 566) return 230000;
    if(LuxuryShowroom[SelectVeh[playerid]] == 540) return 229000;
    if(LuxuryShowroom[SelectVeh[playerid]] == 421) return 231000;
    if(LuxuryShowroom[SelectVeh[playerid]] == 529) return 225000;
    if(LuxuryShowroom[SelectVeh[playerid]] == 560) return 275000;

    return -1;
}

CompactCost(playerid)
{
    if(CompactShowroom[SelectVeh[playerid]] == 602) return 234500;
    if(CompactShowroom[SelectVeh[playerid]] == 496) return 232500;
    if(CompactShowroom[SelectVeh[playerid]] == 401) return 234000;
    if(CompactShowroom[SelectVeh[playerid]] == 518) return 231500;
    if(CompactShowroom[SelectVeh[playerid]] == 527) return 226500;
    if(CompactShowroom[SelectVeh[playerid]] == 589) return 227500;
    if(CompactShowroom[SelectVeh[playerid]] == 419) return 229000;
    if(CompactShowroom[SelectVeh[playerid]] == 587) return 230500;
    if(CompactShowroom[SelectVeh[playerid]] == 533) return 235000;
    if(CompactShowroom[SelectVeh[playerid]] == 526) return 229000;
    if(CompactShowroom[SelectVeh[playerid]] == 545) return 227000;
    if(CompactShowroom[SelectVeh[playerid]] == 474) return 230500;
    if(CompactShowroom[SelectVeh[playerid]] == 517) return 238000;
    if(CompactShowroom[SelectVeh[playerid]] == 419) return 230000;
    if(CompactShowroom[SelectVeh[playerid]] == 600) return 229000;
    return -1;
}

ClassicCost(playerid)
{
    if(ClassicShowroom[SelectVeh[playerid]] == 536) return 221500;
    if(ClassicShowroom[SelectVeh[playerid]] == 575) return 227000;
    if(ClassicShowroom[SelectVeh[playerid]] == 534) return 223500;
    if(ClassicShowroom[SelectVeh[playerid]] == 567) return 220000;
    if(ClassicShowroom[SelectVeh[playerid]] == 535) return 220030;
    if(ClassicShowroom[SelectVeh[playerid]] == 576) return 219500;
    if(ClassicShowroom[SelectVeh[playerid]] == 412) return 221000;

    return -1;
}

TrukCost(playerid)
{
    if(TrukShowroom[SelectVeh[playerid]] == 422) return 222500;
    if(TrukShowroom[SelectVeh[playerid]] == 482) return 225000;
    if(TrukShowroom[SelectVeh[playerid]] == 478) return 219000;
    if(TrukShowroom[SelectVeh[playerid]] == 554) return 227500;
    if(TrukShowroom[SelectVeh[playerid]] == 543) return 221000;
    if(TrukShowroom[SelectVeh[playerid]] == 440) return 218000;
    if(TrukShowroom[SelectVeh[playerid]] == 413) return 220000;
    if(TrukShowroom[SelectVeh[playerid]] == 418) return 220000;
    return -1;
}

SuvCost(playerid)
{
    if(SuvShowroom[SelectVeh[playerid]] == 579) return 222500;
    if(SuvShowroom[SelectVeh[playerid]] == 400) return 225000;
    if(SuvShowroom[SelectVeh[playerid]] == 404) return 219000;
    if(SuvShowroom[SelectVeh[playerid]] == 589) return 227050;
    if(SuvShowroom[SelectVeh[playerid]] == 505) return 221000;
    if(SuvShowroom[SelectVeh[playerid]] == 479) return 218000;
    if(SuvShowroom[SelectVeh[playerid]] == 458) return 220000;
    return -1;
}

MotorCost(playerid)
{
    if(MotorShowroom[SelectVeh[playerid]] == 509) return 20000;
    if(MotorShowroom[SelectVeh[playerid]] == 481) return 25000;
    if(MotorShowroom[SelectVeh[playerid]] == 510) return 50000;
    if(MotorShowroom[SelectVeh[playerid]] == 462) return 70000;
    if(MotorShowroom[SelectVeh[playerid]] == 461) return 11100;
    if(MotorShowroom[SelectVeh[playerid]] == 581) return 11000;
    if(MotorShowroom[SelectVeh[playerid]] == 521) return 11450;
    if(MotorShowroom[SelectVeh[playerid]] == 463) return 11700;
    if(MotorShowroom[SelectVeh[playerid]] == 468) return 40000;
    if(MotorShowroom[SelectVeh[playerid]] == 586) return 11000;
    return -1;
}

AllCost(playerid)
{
    switch(AllShowroom[SelectVeh[playerid]])
    {
        case 509: return 2000000;
        case 481: return 250000;
        case 510: return 5000000;
        case 462: return 7000000;
        case 461: return 1110000;
        case 581: return 1100000;
        case 521: return 1140050;
        case 463: return 1170000;
        case 468: return 400000;
        case 586: return 110000;
        case 422: return 2225000;
        case 482: return 2000000;
        case 554: return 4275000;
        case 400: return 10000000;
        case 404: return 8000000;
        case 505: return  15000000;
        case 458: return  8000000;
        case 536: return  22000000;
        case 575: return 22700000;
        case 534: return 18300500;
        case 567: return 15000000;
        case 576: return 21000000;
        case 412: return 15000000;
        case 527: return 15000000;
        case 587: return 50000000;
        case 545: return 1200000;
        case 517: return 70000000;
        case 445: return 25000000;
        case 585: return 22000000;
        case 466: return 30000000;
        case 492: return 30000000;
        case 546: return 12000000;
        case 516: return 15000000;
        case 426: return 22000000;
        case 547: return 9000000;
        case 550: return 25000000;
        case 566: return 27000000;
        case 540: return 2290000;
        case 421: return 8310000;
    }
    return -1;
}

/* Other Func */
VehicleTruckSelect(playerid)
{
    if(IsValidVehicle(ShowroomVeh[playerid]))
    {
        DestroyVehicle(ShowroomVeh[playerid]);
        ShowroomVeh[playerid] = INVALID_VEHICLE_ID;
    }

    ShowroomVeh[playerid] = CreateVehicle(TrukShowroom[SelectVeh[playerid]], 1027.7688, 237.1656, 15.2641, 324.3192, pWarna1[playerid], pWarna2[playerid], 60000, 0);
    LinkVehicleToInterior(ShowroomVeh[playerid], GetPlayerInterior(playerid));
    SetVehicleVirtualWorld(ShowroomVeh[playerid], GetPlayerVirtualWorld(playerid));
    SetValidVehicleHealth(ShowroomVeh[playerid], 1000.0);
    
    PutPlayerInVehicle(playerid, ShowroomVeh[playerid], 0);
    SetPlayerCameraPos(playerid, 1036.682, 242.037, 16.233);
    SetPlayerCameraLookAt(playerid, 1032.315, 239.626, 15.901);
    return 1;
}

VehicleSuvSelect(playerid)
{
    if(IsValidVehicle(ShowroomVeh[playerid]))
    {
        DestroyVehicle(ShowroomVeh[playerid]);
        ShowroomVeh[playerid] = INVALID_VEHICLE_ID;
    }

    ShowroomVeh[playerid] = CreateVehicle(SuvShowroom[SelectVeh[playerid]], 1027.7688, 237.1656, 15.2641, 324.3192, pWarna1[playerid], pWarna2[playerid], 60000, 0);
    LinkVehicleToInterior(ShowroomVeh[playerid], GetPlayerInterior(playerid));
    SetVehicleVirtualWorld(ShowroomVeh[playerid], GetPlayerVirtualWorld(playerid));
    SetValidVehicleHealth(ShowroomVeh[playerid], 1000.0);
    
    PutPlayerInVehicle(playerid, ShowroomVeh[playerid], 0);
    SetPlayerCameraPos(playerid, 1036.682, 242.037, 16.233);
    SetPlayerCameraLookAt(playerid, 1032.315, 239.626, 15.901);
}

VehicleMotorSelect(playerid)
{
    if(IsValidVehicle(ShowroomVeh[playerid]))
    {
        DestroyVehicle(ShowroomVeh[playerid]);
        ShowroomVeh[playerid] = INVALID_VEHICLE_ID;
    }

    ShowroomVeh[playerid] = CreateVehicle(MotorShowroom[SelectVeh[playerid]], 1027.7688, 237.1656, 15.2641, 324.3192, pWarna1[playerid], pWarna2[playerid], 60000, 0);
    LinkVehicleToInterior(ShowroomVeh[playerid], GetPlayerInterior(playerid));
    SetVehicleVirtualWorld(ShowroomVeh[playerid], GetPlayerVirtualWorld(playerid));
    SetValidVehicleHealth(ShowroomVeh[playerid], 1000.0);
    
    PutPlayerInVehicle(playerid, ShowroomVeh[playerid], 0);
    SetPlayerCameraPos(playerid, 1036.682, 242.037, 16.233);
    SetPlayerCameraLookAt(playerid, 1032.315, 239.626, 15.901);
}

VehicleLowriderSelect(playerid)
{
    if(IsValidVehicle(ShowroomVeh[playerid]))
    {
        DestroyVehicle(ShowroomVeh[playerid]);
        ShowroomVeh[playerid] = INVALID_VEHICLE_ID;
    }

    ShowroomVeh[playerid] = CreateVehicle(ClassicShowroom[SelectVeh[playerid]], 1027.7688, 237.1656, 15.2641, 324.3192, pWarna1[playerid], pWarna2[playerid], 60000, 0);
    LinkVehicleToInterior(ShowroomVeh[playerid], GetPlayerInterior(playerid));
    SetVehicleVirtualWorld(ShowroomVeh[playerid], GetPlayerVirtualWorld(playerid));
    SetValidVehicleHealth(ShowroomVeh[playerid], 1000.0);
    
    PutPlayerInVehicle(playerid, ShowroomVeh[playerid], 0);
    SetPlayerCameraPos(playerid, 1036.682, 242.037, 16.233);
    SetPlayerCameraLookAt(playerid, 1032.315, 239.626, 15.901);
}

VehicleCompactSelect(playerid)
{
    if(IsValidVehicle(ShowroomVeh[playerid]))
    {
        DestroyVehicle(ShowroomVeh[playerid]);
        ShowroomVeh[playerid] = INVALID_VEHICLE_ID;
    }

    ShowroomVeh[playerid] = CreateVehicle(CompactShowroom[SelectVeh[playerid]], 1027.7688, 237.1656, 15.2641, 324.3192, pWarna1[playerid], pWarna2[playerid], 60000, 0);
    LinkVehicleToInterior(ShowroomVeh[playerid], GetPlayerInterior(playerid));
    SetVehicleVirtualWorld(ShowroomVeh[playerid], GetPlayerVirtualWorld(playerid));
    SetValidVehicleHealth(ShowroomVeh[playerid], 1000.0);
    
    PutPlayerInVehicle(playerid, ShowroomVeh[playerid], 0);
    SetPlayerCameraPos(playerid, 1036.682, 242.037, 16.233);
    SetPlayerCameraLookAt(playerid, 1032.315, 239.626, 15.901);
}

VehicleLuxurySelect(playerid)
{
    if(IsValidVehicle(ShowroomVeh[playerid]))
    {
        DestroyVehicle(ShowroomVeh[playerid]);
        ShowroomVeh[playerid] = INVALID_VEHICLE_ID;
    }

    ShowroomVeh[playerid] = CreateVehicle(LuxuryShowroom[SelectVeh[playerid]], 1027.7688, 237.1656, 15.2641, 324.3192, pWarna1[playerid], pWarna2[playerid], 60000, 0);
    LinkVehicleToInterior(ShowroomVeh[playerid], GetPlayerInterior(playerid));
    SetVehicleVirtualWorld(ShowroomVeh[playerid], GetPlayerVirtualWorld(playerid));
    SetValidVehicleHealth(ShowroomVeh[playerid], 1000.0);
    
    PutPlayerInVehicle(playerid, ShowroomVeh[playerid], 0);
    SetPlayerCameraPos(playerid, 1036.682, 242.037, 16.233);
    SetPlayerCameraLookAt(playerid, 1032.315, 239.626, 15.901);
}

VehicleAllSelect(playerid)
{
    if(IsValidVehicle(ShowroomVeh[playerid]))
    {
        DestroyVehicle(ShowroomVeh[playerid]);
        ShowroomVeh[playerid] = INVALID_VEHICLE_ID;
    }

    ShowroomVeh[playerid] = CreateVehicle(AllShowroom[SelectVeh[playerid]], 1027.7688, 237.1656, 15.2641, 324.3192, pWarna1[playerid], pWarna2[playerid], 60000, 0);
    LinkVehicleToInterior(ShowroomVeh[playerid], GetPlayerInterior(playerid));
    SetVehicleVirtualWorld(ShowroomVeh[playerid], GetPlayerVirtualWorld(playerid));
    SetValidVehicleHealth(ShowroomVeh[playerid], 1000.0);

    PutPlayerInVehicle(playerid, ShowroomVeh[playerid], 0);
    SetPlayerCameraPos(playerid, 1036.682, 242.037, 16.233);
    SetPlayerCameraLookAt(playerid, 1032.315, 239.626, 15.901);
}

hook OnPlayerKeyStateChange(playerid, newkeys, oldkeys)
{
    if(newkeys & KEY_YES && GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
    {
        if(IsPlayerInDynamicCP(playerid, ShowroomCheckpoint))
        {
            if(AccountData[playerid][pInjured]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda sedang pingsan!");
            EnableAntiCheatForPlayer(playerid, 4, false);
            
            ShowPlayerDialog(playerid, DIALOG_SHOWROOM_MENU, DIALOG_STYLE_LIST, ""TCRP"Nexus City "WHITE"- Showroom",
            "Buy Car\n"RED"Sell Vehicles to the State", "Choose", "Cancel");
        }
    }
    return 1;
}

hook OnDialogResponse(playerid, dialogid, response, listitem, inputtext[])
{
    switch(dialogid)
    {
        case DIALOG_SHOWROOM_MENU:
        {
            if(!response)
            {
                SetPVarInt(playerid, "SelectShowroomID", 0);
                EnableAntiCheatForPlayer(playerid, 4, true);
                return 1;
            }
            
            if(AccountData[playerid][pInjured])
            {
                ShowTDN(playerid, NOTIFICATION_ERROR, "You are fainting!");
                return 1;
            }

            switch(listitem)
            {
                case 0: // Buy Car (all vehicles in one list)
                {
                    SelectVeh[playerid] = 0;
                    SetPVarInt(playerid, "SelectShowroomID", 7);
                    SetPlayerVirtualWorld(playerid, (playerid+1));
                    TogglePlayerControllable(playerid, 0);
                    VehicleAllSelect(playerid);

                    PlayerTextDrawSetString(playerid, HappyDealer[playerid][25], sprintf("%s~n~", GetVehicleModelName(AllShowroom[SelectVeh[playerid]])));
                    PlayerTextDrawSetString(playerid, HappyDealer[playerid][26], sprintf("%s~g~", FormatMoney(AllCost(playerid))));
                    Toggle_ShowroomTD(playerid, true);
                    SelectTextDraw(playerid, 0xFF9999FF);
                }
                case 1: // Sell vehicles to the state
                {
                    ShowPlayerDialog(playerid, DIALOG_SHOWROOM_SELL, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Sell Vehicles",
                    "Hi, do you want to sell a vehicle?\n(Please enter the VID of the vehicle you wish to sell in the column below.):", "Submit", "Cancel");
                }
            }
        }
        case DIALOG_SHOWROOM_SELL:
        {
            if(!response)
            {
                ShowTDN(playerid, NOTIFICATION_INFO, "You have canceled the selection.");
                EnableAntiCheatForPlayer(playerid, 4, true);
                return 1;
            }

            foreach(new i : PvtVehicles) if(PlayerVehicle[i][pVehExists])
            {
                if(strval(inputtext) == PlayerVehicle[i][pVehPhysic])
                {
                    if(!IsValidVehicle(PlayerVehicle[i][pVehPhysic])) return ShowTDN(playerid, NOTIFICATION_ERROR, "The vehicle does not spawn!");
                    if(PlayerVehicle[i][pVehRental] != -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "You can't sell rental vehicles!");
                    if(PlayerVehicle[i][pVehOwnerID] != AccountData[playerid][pID]) return ShowTDN(playerid, NOTIFICATION_ERROR, "This vehicle is not yours!");
                    if(PlayerVehicle[i][pVehFaction] > FACTION_NONE) return ShowTDN(playerid, NOTIFICATION_ERROR, "Agency vehicles cannot be sold in the showroom!");
                    if(!IsABicycle(PlayerVehicle[i][pVehPhysic]) && PlayerVehicle[i][pVehPlateOwn] != 1) return ShowTDN(playerid, NOTIFICATION_ERROR, "This vehicle does not have a license plate yet!");
                    
                    new value = (PlayerVehicle[i][pVehPrice]/100)*50;
                    PlayerVehicle[i][pVehExists] = false;
                    DestroyVehicle(PlayerVehicle[i][pVehPhysic]);
                    GiveMoney(playerid, value);
                    ShowItemBox(playerid, sprintf("Received %s", FormatMoney((PlayerVehicle[i][pVehPrice]/2))), "Money", 1212);
                    ShowTDN(playerid, NOTIFICATION_SUKSES, "The sale was successful.");

                    PlayerVehicle[i][pVehOwnerID] = -1;
                    PlayerVehicle[i][pVehPhysic] = INVALID_VEHICLE_ID;

                    new query[255];
                    mysql_format(g_SQL, query, sizeof(query), "DELETE FROM `player_vehicles` WHERE `id`=%d", PlayerVehicle[i][pVehID]);
                    mysql_tquery(g_SQL, query);
                    Iter_Remove(PvtVehicles, i); 
                }
            }
        }
    }
    return 1;
}


ShowroomVehicle_Create(ownerid, modelid, Float:x, Float:y, Float:z, Float:angle, color1, color2, cost)
{
    static vehicleid;
    if ((vehicleid = Iter_Free(PvtVehicles)) != cellmin)
    {
        Iter_Add(PvtVehicles, vehicleid);

        PlayerVehicle[vehicleid][pVehExists] = true;
        PlayerVehicle[vehicleid][pVehModelID] = modelid;
        PlayerVehicle[vehicleid][pVehOwnerID] = AccountData[ownerid][pID];
        format(PlayerVehicle[vehicleid][pVehPlate], 64, "-");

        PlayerVehicle[vehicleid][pVehPos][0] = x;
        PlayerVehicle[vehicleid][pVehPos][1] = y;
        PlayerVehicle[vehicleid][pVehPos][2] = z;
        PlayerVehicle[vehicleid][pVehPos][3] = angle;

        PlayerVehicle[vehicleid][pVehInsuranced] = false;
        PlayerVehicle[vehicleid][pVehImpounded] = false;

        PlayerVehicle[vehicleid][pVehColor1] = color1;
        PlayerVehicle[vehicleid][pVehColor2] = color2;
        PlayerVehicle[vehicleid][pVehPaintjob] = -1;

        PlayerVehicle[vehicleid][pVehLocked] = false;
        PlayerVehicle[vehicleid][pVehFuel] = MAX_FUEL_FULL;
        PlayerVehicle[vehicleid][pVehHealth] = 1000.0;
        PlayerVehicle[vehicleid][pVehRental] = -1;
        PlayerVehicle[vehicleid][pVehRentTime] = 0;
        PlayerVehicle[vehicleid][pVehParked] = -1;
        PlayerVehicle[vehicleid][pVehHouseGarage] = -1;
        PlayerVehicle[vehicleid][pVehHelipadGarage] = -1;
        PlayerVehicle[vehicleid][pVehFamiliesGarage] = -1;
        PlayerVehicle[vehicleid][pVehFactStored] = -1;
        PlayerVehicle[vehicleid][pVehFaction] = FACTION_NONE;

        PlayerVehicle[vehicleid][pVehPrice] = cost;
        PlayerVehicle[vehicleid][pVehNeon] = 0;
        PlayerVehicle[vehicleid][cTogNeon] = 0;

        PlayerVehicle[vehicleid][pVehDamage][0] = 0;
        PlayerVehicle[vehicleid][pVehDamage][1] = 0;
        PlayerVehicle[vehicleid][pVehDamage][2] = 0;
        PlayerVehicle[vehicleid][pVehDamage][3] = 0;

        PlayerVehicle[vehicleid][pVehPlateTime] = 0;
        PlayerVehicle[vehicleid][pVehPlateOwn] = 0;
        PlayerVehicle[vehicleid][pVehInterior] = 0;
        PlayerVehicle[vehicleid][pVehWorld] = 0;

        PlayerVehicle[vehicleid][pVehEngineUpgrade] = 0;
        PlayerVehicle[vehicleid][pVehBodyUpgrade] = 0;
        PlayerVehicle[vehicleid][pVehBodyRepair] = 0;
        PlayerVehicle[vehicleid][pVehBroken] = 0;
        PlayerVehicle[vehicleid][vehDonation] = 0;

        new Float:defaultCap = 15.0; 
        if(IsLuxuryVeh(modelid)) defaultCap = 30.0;
        else if(IsCompactVeh(modelid)) defaultCap = 20.0;
        else if(IsTruckVeh(modelid)) defaultCap = 60.0;
        PlayerVehicle[vehicleid][pVehCapacity] = defaultCap;

        PlayerVehicle[vehicleid][pVehWeight] = 0.0;

        PlayerVehicle[vehicleid][pVehWeapon][0] = 0;
        PlayerVehicle[vehicleid][pVehWeapon][1] = 0;
        PlayerVehicle[vehicleid][pVehWeapon][2] = 0;
        PlayerVehicle[vehicleid][pVehAmmo][0] = 0;
        PlayerVehicle[vehicleid][pVehAmmo][1] = 0;
        PlayerVehicle[vehicleid][pVehAmmo][2] = 0;
        PlayerVehicle[vehicleid][pVehDCTime] = 0;

        for(new j = 0; j < 17; j ++) {
            PlayerVehicle[vehicleid][pVehMod][j] = 0;
        }

        PlayerVehicle[vehicleid][pVehPhysic] = CreateVehicle(PlayerVehicle[vehicleid][pVehModelID], PlayerVehicle[vehicleid][pVehPos][0], PlayerVehicle[vehicleid][pVehPos][1], PlayerVehicle[vehicleid][pVehPos][2], PlayerVehicle[vehicleid][pVehPos][3], PlayerVehicle[vehicleid][pVehColor1], PlayerVehicle[vehicleid][pVehColor2], 600000);
        VehicleCore[PlayerVehicle[vehicleid][pVehPhysic]][vCoreFuel] = PlayerVehicle[vehicleid][pVehFuel];
        SetVehicleNumberPlate(PlayerVehicle[vehicleid][pVehPhysic], PlayerVehicle[vehicleid][pVehPlate]);
        SetVehicleVirtualWorld(PlayerVehicle[vehicleid][pVehPhysic], PlayerVehicle[vehicleid][pVehWorld]);
        LinkVehicleToInterior(PlayerVehicle[vehicleid][pVehPhysic], PlayerVehicle[vehicleid][pVehInterior]);

        SetPlayerPositionEx(ownerid, 520.7665, -1287.1577, 17.9932, 199.5307, 1000);
        SetPlayerInteriorEx(ownerid, 0);
        SetPlayerVirtualWorldEx(ownerid, 0);
        AccountData[ownerid][pInDoor] = -1;
        AccountData[ownerid][pInHouse] = -1;
        AccountData[ownerid][pInRusun] = -1;
        AccountData[ownerid][pInFamily] = -1;
        AccountData[ownerid][pInBiz] = -1;
        SetCameraBehindPlayer(ownerid);
        CancelSelectTextDraw(ownerid);
        EnableAntiCheatForPlayer(ownerid, 4, true);

        mysql_tquery(g_SQL, "INSERT INTO player_vehicles (PVeh_Faction) VALUES('0')", "OnVehBuyCreated", "dd", ownerid, vehicleid);
        return vehicleid;
    }
    return -1;
}

/*ShowroomVehicle_Create(ownerid, modelid, Float:x, Float:y, Float:z, Float:angle, color1, color2, cost)
{
    new i = Iter_Free(PvtVehicles);
    if(i == INVALID_ITERATOR_SLOT) return printf("Tidak ada Iterator Free pada PvtVehicles");

    PlayerVehicle[i][pVehExists] = true;
    PlayerVehicle[i][pVehModelID] = modelid;
    PlayerVehicle[i][pVehOwnerID] = AccountData[ownerid][pID];
    format(PlayerVehicle[i][pVehPlate], 64, "-");

	PlayerVehicle[i][pVehPos][0] = x;
	PlayerVehicle[i][pVehPos][1] = y;
	PlayerVehicle[i][pVehPos][2] = z;
	PlayerVehicle[i][pVehPos][3] = angle;

	PlayerVehicle[i][pVehInsuranced] = false;
	PlayerVehicle[i][pVehImpounded] = false;

	PlayerVehicle[i][pVehColor1] = color1;
	PlayerVehicle[i][pVehColor2] = color2;
	PlayerVehicle[i][pVehPaintjob] = -1;

	PlayerVehicle[i][pVehLocked] = false;
	PlayerVehicle[i][pVehFuel] = MAX_FUEL_FULL;
	PlayerVehicle[i][pVehHealth] = 1000.0;
	PlayerVehicle[i][pVehRental] = -1;
	PlayerVehicle[i][pVehRentTime] = 0;
	PlayerVehicle[i][pVehParked] = -1;
	PlayerVehicle[i][pVehHouseGarage] = -1;
    PlayerVehicle[i][pVehHelipadGarage] = -1;
	PlayerVehicle[i][pVehFamiliesGarage] = -1;
	PlayerVehicle[i][pVehFactStored] = -1;
	PlayerVehicle[i][pVehFaction] = FACTION_NONE;

    PlayerVehicle[i][pVehPrice] = cost;
	PlayerVehicle[i][pVehNeon] = 0;
	PlayerVehicle[i][cTogNeon] = 0;
	
	PlayerVehicle[i][pVehDamage][0] = 0;
	PlayerVehicle[i][pVehDamage][1] = 0;
	PlayerVehicle[i][pVehDamage][2] = 0;
	PlayerVehicle[i][pVehDamage][3] = 0;

	PlayerVehicle[i][pVehPlateTime] = 0;
	PlayerVehicle[i][pVehPlateOwn] = 0;
	PlayerVehicle[i][pVehInterior] = 0;
	PlayerVehicle[i][pVehWorld] = 0;

    PlayerVehicle[i][pVehEngineUpgrade] = 0;
	PlayerVehicle[i][pVehBodyUpgrade] = 0;
	PlayerVehicle[i][pVehBodyRepair] = 0;
	
	PlayerVehicle[i][pVehBroken] = 0;

	PlayerVehicle[i][vehDonation] = 0;
	PlayerVehicle[i][pVehCapacity] = 0;
	
	PlayerVehicle[i][pVehWeapon][0] = 0;
	PlayerVehicle[i][pVehWeapon][1] = 0;
	PlayerVehicle[i][pVehWeapon][2] = 0;
	PlayerVehicle[i][pVehAmmo][0] = 0;
	PlayerVehicle[i][pVehAmmo][1] = 0;
	PlayerVehicle[i][pVehAmmo][2] = 0;
    PlayerVehicle[i][pVehDCTime] = 0;

    for(new j = 0; j < 17; j ++) {
        PlayerVehicle[i][pVehMod][j] = 0;
    }

    PlayerVehicle[i][pVehPhysic] = CreateVehicle(PlayerVehicle[i][pVehModelID], PlayerVehicle[i][pVehPos][0], PlayerVehicle[i][pVehPos][1], PlayerVehicle[i][pVehPos][2], PlayerVehicle[i][pVehPos][3], PlayerVehicle[i][pVehColor1], PlayerVehicle[i][pVehColor2], 600000, 0);
    VehicleCore[PlayerVehicle[i][pVehPhysic]][vCoreFuel] = PlayerVehicle[i][pVehFuel];
    SetVehicleNumberPlate(PlayerVehicle[i][pVehPhysic], PlayerVehicle[i][pVehPlate]);
    SetVehicleVirtualWorld(PlayerVehicle[i][pVehPhysic], PlayerVehicle[i][pVehWorld]);
    LinkVehicleToInterior(PlayerVehicle[i][pVehPhysic], PlayerVehicle[i][pVehInterior]);

    SetPlayerPositionEx(ownerid, 520.7665, -1287.1577, 17.9932, 199.5307, 1000);
    SetPlayerInteriorEx(ownerid, 0);
    SetPlayerVirtualWorldEx(ownerid, 0);
    AccountData[ownerid][pInDoor] = -1;
    AccountData[ownerid][pInHouse] = -1;
    AccountData[ownerid][pInRusun] = -1;
    AccountData[ownerid][pInFamily] = -1;
    AccountData[ownerid][pInBiz] = -1;
    SetCameraBehindPlayer(ownerid);
    CancelSelectTextDraw(ownerid);
    EnableAntiCheatForPlayer(ownerid, 4, true);

    Iter_Add(PvtVehicles, i);
    
    new cQuery[1048];
    mysql_format(g_SQL, cQuery, sizeof(cQuery), "INSERT INTO `player_vehicles` (`PVeh_OwnerID`, `PVeh_ModelID`, `PVeh_Price`, `PVeh_Fuel`, `PVeh_Health`, `PVeh_Plate`, `PVeh_Parked`, `PVeh_Housed`, `PVeh_Families`, `PVeh_FactionGarage`, `PVeh_Rental`, `PVeh_RentTime`, \
    `PVeh_PosX`, `PVeh_PosY`, `PVeh_PosZ`, `PVeh_PosA`, `PVeh_Color1`, `PVeh_Color2`, `PVeh_Paintjob`, `PVeh_World`, `PVeh_Interior`) VALUES ('%d', '%d', '%d', '%d', '%f', '%s', '%d', '%d', '%d', '%d', '%d', '%d', '%f', '%f', '%f', '%f', '%d', '%d', '%d', '%d', '%d')",
    PlayerVehicle[i][pVehOwnerID], PlayerVehicle[i][pVehModelID], PlayerVehicle[i][pVehPrice], PlayerVehicle[i][pVehFuel], PlayerVehicle[i][pVehHealth], PlayerVehicle[i][pVehPlate], PlayerVehicle[i][pVehParked], PlayerVehicle[i][pVehHouseGarage], PlayerVehicle[i][pVehFamiliesGarage], PlayerVehicle[i][pVehFactStored],
    PlayerVehicle[i][pVehRental], PlayerVehicle[i][pVehRentTime], PlayerVehicle[i][pVehPos][0], PlayerVehicle[i][pVehPos][1], PlayerVehicle[i][pVehPos][2], PlayerVehicle[i][pVehPos][3], PlayerVehicle[i][pVehColor1], PlayerVehicle[i][pVehColor2], PlayerVehicle[i][pVehPaintjob], PlayerVehicle[i][pVehWorld], PlayerVehicle[i][pVehInterior]);
    mysql_tquery(g_SQL, cQuery, "OnVehBuyCreated", "ii", ownerid, i);
    return 1;
}*/
