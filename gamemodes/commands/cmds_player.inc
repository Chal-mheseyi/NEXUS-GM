#include <YSI\y_hooks>
CMD:dice(playerid, params[])
{
	if(AccountData[playerid][pInDoor] != 16 && AccountData[playerid][pInDoor] != 17 && AccountData[playerid][pInDoor] != 18 && AccountData[playerid][pInDoor] != 19) return Error(playerid, "You can only use dice in a Casino!");
	
	new value;
	if(sscanf(params, "d", value)) return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/dice [type dice] (1. One Dice | 2. Two Dice)");
	if(value < 1 || value > 2) return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/dice [type dice] (1. One Dice | 2. Two Dice) [Follow Format]");

	switch(value)
	{
		case 1: SendNearbyMessage(playerid, 15.0, COLOR_PURPLE, "** %s throws a dice into the air, and it lands on "RED"%d", ReturnName(playerid), Random(1, 6));
		case 2: SendNearbyMessage(playerid, 15.0, COLOR_PURPLE, "** %s throws two dice into the air, and they land on "RED"%d", ReturnName(playerid), Random(1, 12));
	}
	return 1;
}

CMD:livestream(playerid, params[])
{
	SendClientMessage(playerid, -1, ""BLUEJEGE"-------- [Player Livestream Channel] --------");

	foreach(new i : Player) if (LivemodeOn[i] && LivemodeTittle[i][0] != EOS) {
		SendClientMessageEx(playerid, -1, ""BLUEJEGE"%s[%d]: "WHITE"%s", AccountData[i][pUCP], i, LivemodeTittle[i]);
	}

	SendClientMessage(playerid, -1, ""BLUEJEGE"---------------------------------------------------------");
	return 1;
}

CMD:livemode(playerid, params[])
{
	new frmtxt[255];
	if(sscanf(params, "s[255]", frmtxt)) return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/livemode [title]");
	if(LivemodeOn[playerid]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are already in Livemode, remove it first ~y~'/livemodeoff'");

	LivemodeOn[playerid] = true;
	format(LivemodeTittle[playerid], sizeof(frmtxt), ""BLUEJEGE"%s", frmtxt);
	SendClientMessage(playerid, -1, ""BLUEJEGE"LIVESTREAM: "WHITE"Enabled");

	AccountData[playerid][LiveStream] = CreateDynamic3DTextLabel(LivemodeTittle[playerid], -1, 0, 0, -10, 10.0, playerid);
	Streamer_SetFloatData(STREAMER_TYPE_3D_TEXT_LABEL, AccountData[playerid][LiveStream], E_STREAMER_ATTACH_OFFSET_Z, 0.30);
	return 1;
}

CMD:livemodeoff(playerid, params[])
{
	if(!LivemodeOn[playerid]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not in Livestreaming Mode!");

	LivemodeOn[playerid] = false;
	LivemodeTittle[playerid][0] = EOS;
	SendClientMessage(playerid, -1, ""BLUEJEGE"LIVESTREAM: "WHITE"Disabled");

	if(IsValidDynamic3DTextLabel(AccountData[playerid][LiveStream])) DestroyDynamic3DTextLabel(AccountData[playerid][LiveStream]);
	return 1;
}

CMD:fspawn(playerid, params[])
{
	SendStaffMessage(X11_RED, "[AntiCheat]"YELLOW" %s(%d)"LIGHTGREY" has been kicked from the server for suspected Fake Spawn", ReturnName(playerid), playerid);
	SendClientMessageEx(playerid, X11_RED, "[AntiCheat]"YELLOW" %s(%d)"LIGHTGREY" has been kicked from the server for suspected Fake Spawn", ReturnName(playerid), playerid);
	KickEx(playerid);
	return 1;
}

CMD:cdm(playerid, params[])
{
	SendStaffMessage(X11_RED, "[AntiCheat]"YELLOW" %s(%d)"LIGHTGREY" has been kicked from the server for suspected Fake Spawn", ReturnName(playerid), playerid);
	SendClientMessageEx(playerid, X11_RED, "[AntiCheat]"YELLOW" %s(%d)"LIGHTGREY" has been kicked from the server for suspected Fake Spawn", ReturnName(playerid), playerid);
	KickEx(playerid);
	return 1;
}

CMD:mapstealer(playerid, params[])
{
	SendStaffMessage(X11_RED, "[AntiCheat]"YELLOW" %s(%d)"LIGHTGREY" has been kicked from the server for suspected Mapstealer.luac", ReturnName(playerid), playerid);
	SendClientMessageEx(playerid, X11_RED, "[AntiCheat]"YELLOW" %s(%d)"LIGHTGREY" has been kicked from the server for suspected Mapstealer.luac", ReturnName(playerid), playerid);
	KickEx(playerid);
	return 1;
}

CMD:rem(playerid, params[])
{
	SendStaffMessage(X11_RED, "[AntiCheat]"YELLOW" %s(%d)"LIGHTGREY" has been kicked from the server for suspected Rem. CS", ReturnName(playerid), playerid);
	SendClientMessageEx(playerid, X11_RED, "[AntiCheat]"YELLOW" %s(%d)"LIGHTGREY" has been kicked from the server for suspected Rem. CS", ReturnName(playerid), playerid);
	KickEx(playerid);
	return 1;
}

CMD:kontol1(playerid, params[])
{
	SendStaffMessage(X11_RED, "[AntiCheat]"YELLOW" %s(%d)"LIGHTGREY" has been kicked from the server for suspected DDoS. ", ReturnName(playerid), playerid);
	SendClientMessageEx(playerid, X11_RED, "[AntiCheat]"YELLOW" %s(%d)"LIGHTGREY" has been kicked from the server for suspected DDoS.", ReturnName(playerid), playerid);
	KickEx(playerid);
	return 1;
}

CMD:revter(playerid, params[])
{
	SendStaffMessage(X11_RED, "[AntiCheat]"YELLOW" %s(%d)"LIGHTGREY" has been kicked from the server for suspected revter. ", ReturnName(playerid), playerid);
	SendClientMessageEx(playerid, X11_RED, "[AntiCheat]"YELLOW" %s(%d)"LIGHTGREY" has been kicked from the server for suspected revter.", ReturnName(playerid), playerid);
	KickEx(playerid);
	return 1;
}

CMD:fakeafk(playerid, params[])
{
	SendStaffMessage(X11_RED, "[AntiCheat]"YELLOW" %s(%d)"LIGHTGREY" has been kicked from the server for suspected Fake AFK!", ReturnName(playerid), playerid);
	SendClientMessageEx(playerid, X11_RED, "[AntiCheat]"YELLOW" %s(%d)"LIGHTGREY" has been kicked from the server for suspected Fake AFK!", ReturnName(playerid), playerid);
	KickEx(playerid);
	return 1;
}

CMD:invis(playerid, params[])
{
	SendStaffMessage(X11_RED, "[AntiCheat]"YELLOW" %s(%d)"LIGHTGREY" has been kicked from the server for suspected Invisible Hacks", ReturnName(playerid), playerid);
	SendClientMessageEx(playerid, X11_RED, "[AntiCheat]"YELLOW" %s(%d)"LIGHTGREY" has been kicked from the server for suspected Invisible Hacks", ReturnName(playerid), playerid);
	KickEx(playerid);
	return 1;
}

CMD:dgun(playerid, params[])
{
	SendClientMessageEx(playerid, X11_RED, "[AntiCheat]"YELLOW" %s(%d)"LIGHTGREY" has been kicked from the server for suspected Weapon Hacks", ReturnName(playerid), playerid);
	KickEx(playerid);
	return 1;
}

CMD:attachedit(playerid, params[])
{
	CallRemoteFunction("AttachEditFS", "d", playerid);
	return 1;
}


CMD:netstats(playerid, params[])
{
	new hours, minutes, seconds;
	GetElapsedTime(AccountData[playerid][OnlineTimer], hours, minutes, seconds);
	SendClientMessageEx(playerid, -1, "[i] Ping: %d ms | Packet Loss: %.2f | Playtime: %02d:%02d:%02d", GetPlayerPing(playerid), GetPlayerPacketLoss(playerid), hours, minutes, seconds);
	return 1;
}

alias:dokterlokal("medis")
CMD:dokterlokal(playerid, params[])
{
	if(!AccountData[playerid][pInjured]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Can only be used when injured!");
	if(AccountData[playerid][ActivityTime] != 0) return ShowTDN(playerid, NOTIFICATION_WARNING, "You are doing something, wait until the progress finishes!");

	new count;
	foreach(new i : Player) if (AccountData[i][IsLoggedIn])
	{
		if(AccountData[i][pFaction] == FACTION_EMS && AccountData[i][pDutyEms]) count ++;
	}
	if(count >= 2) return ShowTDN(playerid, NOTIFICATION_ERROR, "Cannot be used when there are EMS on duty!");

	AccountData[playerid][ActivityTime] = 1;
	PlayerTextDrawSetString(playerid, ProgressBar[playerid][2], "LOCAL DOCTOR");
	ShowProgressBar(playerid);
	
	AccountData[playerid][DokterLokalTimer] = SetTimerEx("UsingDokterLokal", 1000, true, "d", playerid);
	return 1;
}

CMD:fps(playerid, params[])
{
	if(!AccountData[playerid][ToggleFPS])
	{
		AccountData[playerid][ToggleFPS] = true;
		PlayerTextDrawShow(playerid, FPStextdraws[playerid][0]);
		ShowTDN(playerid, NOTIFICATION_INFO, "You have enabled FPS Info");
	}
	else
	{
		AccountData[playerid][ToggleFPS] = false;
		PlayerTextDrawHide(playerid, FPStextdraws[playerid][0]);
		ShowTDN(playerid, NOTIFICATION_INFO, "You have disabled FPS Info");
	}
	return 1;
}

CMD:exittrunk(playerid, params[])
{
	if(!AccountData[playerid][pSpawned])
		return 0;
	
	if(GetPVarInt(playerid, "PlayerInTrunk") != 1) 
		return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not inside the trunk!");
	
	new Float:x, Float:y, Float:z;
	GetVehicleBoot(AccountData[playerid][pTempVehID], x, y, z);
	PlayerSpectateVehicle(playerid, INVALID_VEHICLE_ID);
	
	SendRPMeAboveHead(playerid, "climbs out of the trunk", X11_PLUM1);
	SetSpawnInfo(playerid, 0, AccountData[playerid][pSkin], x, y, z, 0.0, 0, 0, 0, 0, 0, 0);
	TogglePlayerSpectating(playerid, false);

	SetPlayerHealth(playerid, AccountData[playerid][pHealth]);
	SetPlayerArmour(playerid, AccountData[playerid][pArmour]);
	SetPVarInt(playerid, "PlayerInTrunk", 0);
	TrunkVehEntered[AccountData[playerid][pTempVehID]] = INVALID_PLAYER_ID;
	AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
	return 1;
}

CMD:settings(playerid, params[])
{
	if(!AccountData[playerid][pSpawned])
		return 0;

	if(Dialog_Opened(playerid))
		return 0;

	static list[522];
	format(list, sizeof(list), "Settings\tStatus\
	\n"WHITE"Character ID:\t"RED"%d\
	\n"GRAY"Username Control Panel (UCP):\t"GRAY"%s\
	\n"WHITE"Character Name:\t"WHITE"%s\n\
	\n"GRAY"Dynamic Object Render\t%s\
	\n"WHITE"Auto Engine\t%s\
	\n"GRAY"Private Message\t%s\
	\n"WHITE"Global Message\t%s\
	\n"GRAY"Notif Style\t%s\
	\n"WHITE"HUD Style\t%s", AccountData[playerid][pID], AccountData[playerid][pUCP], AccountData[playerid][pName], GetPlayerRenderName(playerid),
	AccountData[playerid][pTogAutoEngine] ? ""GREEN"Enabled" : ""RED"Disabled", AccountData[playerid][pTogPM] ? ""GREEN"Enabled" : ""RED"Disabled", AccountData[playerid][pTogGlobal] ? ""GREEN"Enabled" : ""RED"Disabled",
	AccountData[playerid][pStyleNotif] == 1 ? ""YELLOW"Textdraw" : ""YELLOW"Chat Logs", AccountData[playerid][pHUDMode] == 1 ? ""YELLOW"Left" : ""YELLOW"Center");
	Dialog_Show(playerid, DialogToggle, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Settings", list, "Select", "Cancel");
	return 1;
}

CMD:cl(playerid, params[])
{
	new
		option[24],
		angka1,
		angka2,
		result;
	
	if(sscanf(params, "ds[24]d", angka1, option, angka2))
	{
		ShowTDN(playerid, NOTIFICATION_INFO, "/cl [number1] [operator] [number2] (Example: /cl 25 * 55)");
		return 1;
	}

	// Check if operator is valid
	if(!strcmp(option, "*", true)) // multiplication
	{
		result = angka1 * angka2;
	}
	else if(!strcmp(option, "/", true)) // division
	{
		result = angka1 / angka2;
	}
	else if(!strcmp(option, "-", true)) // subtraction
	{
		result = angka1 - angka2;
	}
	else if(!strcmp(option, "+", true)) // addition
	{
		result = angka1 + angka2;
	}
	else 
	{
		Error(playerid, "Invalid operator!");
	}

	ShowTDN(playerid, NOTIFICATION_INFO, sprintf("Calculator result: "YELLOW"%d", result));
	return 1;
}

CMD:mywarn(playerid, params[])
{
	new query[255], Cache:execute;
	mysql_format(g_SQL, query, sizeof(query), "SELECT * FROM `warninglogs` WHERE `pID`=%d", AccountData[playerid][pID]);
	execute = mysql_query(g_SQL, query, true);
	new rowscount = cache_num_rows();
	if(rowscount)
	{
		new list[1218], type, typename[125], sender[64], date, reason[128];
		format(list, sizeof(list), "Type\tIssuer\tDate\tReason\n");
		for(new x; x < rowscount; ++x)
		{
			cache_get_value_name_int(x, "WarnType", type);
			cache_get_value_name(x, "WarnSender", sender);
			cache_get_value_name_int(x, "WarnTime", date);
			cache_get_value_name(x, "WarnReason", reason);
			switch(type)
			{
				case 1: format(typename, sizeof(typename), ""ORANGE"[Warn]");
				case 2: format(typename, sizeof(typename), ""YELLOW"[Jail]");
				case 3: format(typename, sizeof(typename), ""RED"[BAN]");
			}

			format(list, sizeof(list), "%s%s\t%s\t%s\t%s\n", list, typename, sender, ReturnDateNoTime(date), reason);
		}
		ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Warning History", list, "Close", "");
	}
	else 
	{
		new list[255];
		format(list, sizeof(list), "Type\tIssuer\tDate\tReason\n");
		format(list, sizeof(list), "%sNo warnings can be displayed.", list);
		ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Warning History", list, "Close", "");
	}
	cache_delete(execute);
	return 1;
}

CMD:delay(playerid, params[])
{
	if(!SQL_IsCharacterLogged(playerid))
		return 0;
	
	new shstr[255];
	format(shstr, sizeof(shstr), "Activity\tTime (Minutes)\
	\nMower Sidejob\t%d\
	\n"GRAY"Delivery Sidejob\t"GRAY"%d\
	\nSweeper Sidejob\t%d\
	\n"GRAY"Forklift Sidejob\t"GRAY"%d\
	\nTrashmaster Sidejob\t%d", 
	AccountData[playerid][pMowerTime]/60, 
	AccountData[playerid][pDeliveryTime]/60, 
	AccountData[playerid][pSweeperTime]/60,
	AccountData[playerid][pForkliftTime]/60,
	AccountData[playerid][pTrashmasterDelay]/60);
	ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Delay Time", shstr, "Close", "");
	return 1;
}

CMD:sm(playerid, params[])
{
	new 
		list[2046],
		status1[100],
		status2[100],
		status3[100],
		status4[100],
		status5[100],
		status6[100],
		PoliceCount,
		EMSCount
	;
	
	foreach(new i : Player) if (IsPlayerConnected(i)) {
		if(AccountData[i][pDutyPD]) PoliceCount++;
		if(AccountData[i][pDutyEms]) EMSCount++;
	}
	if(PoliceCount >= 4 && EMSCount >= 2) 
	{
		status1 = ""GREEN"Allowed";
		status2 = ""GREEN"Allowed";
		status3 = ""GREEN"Allowed";
		status4 = ""GREEN"Allowed";
	} 
	else 
	{
		status1 = ""ORANGE"Cloudy";
		status2 = ""ORANGE"Cloudy";
		status3 = ""ORANGE"Cloudy";
		status4 = ""ORANGE"Cloudy";
	}
	if(PoliceCount >= 5 && EMSCount >= 3) {
		status5 = ""GREEN"Allowed";
	} else {
		status5 = ""ORANGE"Cloudy";
	}

	if(PoliceCount >= 15 && EMSCount >= 6) {
		status6 = ""GREEN"Allowed";
	} else {
		status6 = ""ORANGE"Cloudy";
	}

	format(list, sizeof(list), "Roleplay Activity\tRequirement\tStatus\
	\nMugging/Pickpocketing/Scam\t4 Police & 2 EMS\t%s\
	\n"GRAY"Farm (Uranium/Cannabis)/Crafting/Money Laundering\t"GRAY"4 Police & 2 EMS\t%s\
	\nCar Stealing\t4 Police & 2 EMS\t%s\
	\n"GRAY"Shop Robbery\t"GRAY"4 Police & 2 EMS\t%s\
	\n"GRAY"Jewelry Robbery\t"GRAY"5 Police & 3 EMS\t%s\
	\nWar\t15 Police & 6 EMS\t%s", status1, status2, status3, status4, status5, status6);
	ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Cloudy Status", list, "Close", "");
	return 1;
}

/*CMD:skydive(playerid, params[])
{
	if(!IsPlayerInRangeOfPoint(playerid, 2.5, -2237.6846, -1743.9290, 480.8447)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Can only be used at the SkyDive point!");
	if(AccountData[playerid][pMoney] < 50) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have enough money for skydiving!");

	SetPlayerPos(playerid, -2207.0583, -1802.6747, 748.9734);
	ShowItemBox(playerid, "Removed $50", "MONEY", 1212);
	TakeMoney(playerid, 50);
	SendClientMessage(playerid, -1, ""YELLOW"SKYDIVE:"WHITE" Don't forget to open your parachute!");
	
	SetPVarInt(playerid, "DurringSkyDive", 1);
	GivePlayerWeapon(playerid, 46, 1);
	return 1;
}*/

CMD:mask(playerid, params[])
{
	new frmtmask[100], Float:HP, Float:AM;
	GetPlayerHealth(playerid, HP);
	GetPlayerArmour(playerid, AM);

	if(AccountData[playerid][pAdminDuty]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are on Administrator Duty!");
	if(AccountData[playerid][pLevel] < 5) return ShowTDN(playerid, NOTIFICATION_ERROR, "You must be level 5 to use this!");
	if(!PlayerHasItem(playerid, "Masker")) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have a Mask!");
	if(!AccountData[playerid][pMaskOn])
	{
		AccountData[playerid][pMaskOn] = 1;
		format(frmtmask, sizeof(frmtmask), "Mask #%d\nH: ["RED"%.2f"WHITE"] A: [%.2f]", AccountData[playerid][pMaskID], HP, AM);
		foreach(new i : Player) if (IsPlayerConnected(i))
		{
			if(IsValidDynamic3DTextLabel(NameTag[i][playerid]))
				DestroyDynamic3DTextLabel(NameTag[i][playerid]);
			
			NameTag[i][playerid] = STREAMER_TAG_3D_TEXT_LABEL: INVALID_STREAMER_ID;
		}
		AccountData[playerid][pMaskLabel] = CreateDynamic3DTextLabel(frmtmask, -1, 0.0, 0.0, 0.25, 20.0, playerid, INVALID_VEHICLE_ID, 1, -1, -1, -1, 20.0, -1, 0);
		SendRPMeAboveHead(playerid, "takes out a mask and puts it on", X11_PLUM1);
	}
	else
	{
		AccountData[playerid][pMaskOn] = 0;
		if(IsValidDynamic3DTextLabel(AccountData[playerid][pMaskLabel])) DestroyDynamic3DTextLabel(AccountData[playerid][pMaskLabel]);
		SendRPMeAboveHead(playerid, "removes their mask", X11_PLUM1);
	}
	return 1;
}

CMD:evipname(playerid, params[])
{
	if(!AccountData[playerid][pVip]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not a VIP user!");	

	ShowPlayerDialog(playerid, DIALOG_VIP_NAME, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- VIP Name Custom",
	"Use the format below to add colors\
	\n- (b) = Blue Color\
	\n- (p) = Pink Color\
	\n- (bl) = Black Color\
	\n- (w) = White Color\
	\n- (r) = Red Color\
	\n- (g) = Green Color\
	\n- (y) = Yellow Color\
	\n\nExample: (r)Red (y)Yellow (g)Green = Colors will be Red Yellow Green\
	\n(Enter your custom VIP name below):", "Submit", "Cancel");
	return 1;
}

CMD:mprice(playerid, params[])
{
	if(!AccountData[playerid][IsLoggedIn]) 
		return 0;
	
	static frmtprice[2856];
	format(frmtprice, sizeof(frmtprice), ""YELLOW"========== [Nexus City City Works Department] ==========\
	\n\n"WHITE"------ [Mining Results] ------\
	\n"WHITE"~> Copper Price: "RED"%s"ARWIN1"/pcs"WHITE" =>"GREEN" %s"ARWIN1"/pcs\
	\n"WHITE"~> Iron Price: "RED"%s"ARWIN1"/pcs"WHITE" =>"GREEN" %s"ARWIN1"/pcs\
	\n"WHITE"~> Gold Price: "RED"%s"ARWIN1"/pcs"WHITE" =>"GREEN" %s"ARWIN1"/pcs\
	\n"WHITE"~> Diamond Price: "RED"%s"ARWIN1"/pcs"WHITE" =>"GREEN" %s"ARWIN1"/pcs\
	\n"WHITE"~> Material Price: "RED"%s"ARWIN1"/pcs"WHITE" =>"GREEN" %s"ARWIN1"/pcs\
	\n\n"WHITE"------ [Recycler Results] ------\
	\n"WHITE"~> Aluminum Price: "RED"%s"ARWIN1"/pcs"WHITE" =>"GREEN" %s"ARWIN1"/pcs\
	\n"WHITE"~> Rubber Price: "RED"%s"ARWIN1"/pcs"WHITE" =>"GREEN" %s"ARWIN1"/pcs\
	\n"WHITE"~> Glass Price: "RED"%s"ARWIN1"/pcs"WHITE" =>"GREEN" %s"ARWIN1"/pcs\
	\n"WHITE"~> Steel Price: "RED"%s"ARWIN1"/pcs"WHITE" =>"GREEN" %s"ARWIN1"/pcs\
	\n\n"WHITE"------ [Others] -----\
	\n"WHITE"~> Packed Chicken Price: "RED"%s"ARWIN1"/pcs"WHITE" =>"GREEN" %s"ARWIN1"/pcs\
	\n"WHITE"~> Processed Milk Price: "RED"%s"ARWIN1"/pcs"WHITE" =>"GREEN" %s"ARWIN1"/pcs\
	\n"WHITE"~> Clothing Price: "RED"%s"ARWIN1"/pcs"WHITE" =>"GREEN" %s"ARWIN1"/pcs\
	\n"WHITE"~> Packed Wood Price: "RED"%s"ARWIN1"/pcs"WHITE" =>"GREEN" %s"ARWIN1"/pcs\
	\n"WHITE"~> Gas Price: "RED"%s"ARWIN1"/pcs"WHITE" =>"GREEN" %s"ARWIN1"/pcs",
	FormatMoney(OldTembagaPrice), FormatMoney(TembagaPrice),
	FormatMoney(OldBesiPrice), FormatMoney(BesiPrice),
	FormatMoney(OldEmasPrice), FormatMoney(EmasPrice),
	FormatMoney(OldBerlianPrice), FormatMoney(BerlianPrice),
	FormatMoney(OldMaterialPrice), FormatMoney(MaterialPrice),
	FormatMoney(OldAlumuniumPrice), FormatMoney(AlumuniumPrice),
	FormatMoney(OldKaretPrice), FormatMoney(KaretPrice),
	FormatMoney(OldKacaPrice), FormatMoney(KacaPrice),
	FormatMoney(OldBajaPrice), FormatMoney(BajaPrice),
	FormatMoney(OldAyamKemasPrice), FormatMoney(AyamKemasPrice),
	FormatMoney(OldSusuOlahPrice), FormatMoney(SusuOlahPrice),
	FormatMoney(OldPakaianPrice), FormatMoney(PakaianPrice),
	FormatMoney(OldKayuKemasPrice), FormatMoney(KayuKemasPrice),
	FormatMoney(OldGasPrice), FormatMoney(GasPrice));
	ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, ""TCRP"Nexus City "WHITE"- Selling Prices", frmtprice, "Close", "");
	return 1;
}

CMD:cmusik(playerid, params[])
{
	//if(AccountData[playerid][pVip] == 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not a VIP user!");
	new vehicleid = GetPlayerVehicleID(playerid);
	new vehicle_index = Vehicle_ReturnID(vehicleid);

	if(vehicle_index == RETURN_INVALID_VEHICLE_ID)
		return 1;
	
	if(!IsPlayerInAnyVehicle(playerid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Can only be used inside a vehicle!");
	if(GetPlayerState(playerid) != PLAYER_STATE_DRIVER) return ShowTDN(playerid, NOTIFICATION_ERROR, "You must move to the Driver seat to use this!");
	Dialog_Show(playerid, VehicleAudioPlayer, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Vehicle Music", "Spotify - Brighten your life like the morning sun\n\n"GRAY"We recommend you upload MP3 files to Discord first.\n"RED_E"Note: This feature does not support direct YouTube links!\nEnter 'off' to stop the music!\n\n"YELLOW"(Once the MP3 file is uploaded to Discord, copy the link and paste it below):",
	"Input", "Cancel");
	return 1;
}

Dialog:VehicleAudioPlayer(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		if(strlen(inputtext) < 1 || strlen(inputtext) > 128)
			return 	Dialog_Show(playerid, VehicleAudioPlayer, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Vehicle Music", "ERROR, link length cannot be below 1 or above 128 characters!\n\nSpotify - Brighten your life like the morning sun\n\n"GRAY"We recommend you upload MP3 files to Discord first.\n"RED_E"Note: This feature does not support direct YouTube links!\nEnter 'off' to stop the music!\n\n"YELLOW"(Once the MP3 file is uploaded to Discord, copy the link and paste it below):", "Input", "Cancel");

		PlayVehicleAudioInCar(playerid, inputtext);
	}
	else ShowTDN(playerid, NOTIFICATION_INFO, "You have canceled the selection!");
	return 1;
}

Dialog:DialogToggle(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;
	if(response)
	{
		switch(listitem)
		{
			case 3: // Dynamic Render
			{
				ShowPlayerDialog(playerid, DIALOG_STREAMER_CONFIG, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Render Settings",
				"Priority\tRendered Object\tRadius Multiplier\
				\nVery Low\t250\t0.2\
				\n"GRAY"Low\t500\t0.5\
				\nMedium\t750\t1.0\
				\n"GRAY"High\t1000\t2.0", "Set", "Cancel");
			}
			case 4:// Auto Engine
			{
				switch(AccountData[playerid][pTogAutoEngine])
				{
					case false:
					{
						AccountData[playerid][pTogAutoEngine] = AccountData[playerid][pTogAutoEngine] ? (false) : (true);
						mysql_tquery(g_SQL, sprintf("UPDATE player_characters SET Char_TogAutoEngine = '%d' WHERE pID = '%d'", AccountData[playerid][pTogAutoEngine], GetUCPSQLID(playerid)));
						ShowTDN(playerid, NOTIFICATION_INFO, "You have enabled Auto Engine!");
					}
					case true:
					{
						AccountData[playerid][pTogAutoEngine] = AccountData[playerid][pTogAutoEngine] ? (false) : (true);
						mysql_tquery(g_SQL, sprintf("UPDATE player_characters SET Char_TogAutoEngine = '%d' WHERE pID = '%d'", AccountData[playerid][pTogAutoEngine], GetUCPSQLID(playerid)));
						ShowTDN(playerid, NOTIFICATION_INFO, "You have disabled Auto Engine!");
					}
				}
			}
			case 5:// Toggle Private Message
			{
				switch(AccountData[playerid][pTogPM])
				{
					case false:// Enable
					{
						AccountData[playerid][pTogPM] = AccountData[playerid][pTogPM] ? (false) : (true);
						ShowTDN(playerid, NOTIFICATION_INFO, "You have enabled Private Message");
						mysql_tquery(g_SQL, sprintf("UPDATE player_characters SET Char_TogPM = '%d' WHERE pID = '%d'", AccountData[playerid][pTogPM], GetUCPSQLID(playerid)));
					}
					case true://
					{
						AccountData[playerid][pTogPM] = AccountData[playerid][pTogPM] ? (false) : (true);
						ShowTDN(playerid, NOTIFICATION_INFO, "You have disabled Private Message");
						mysql_tquery(g_SQL, sprintf("UPDATE player_characters SET Char_TogPM = '%d' WHERE pID = '%d'", AccountData[playerid][pTogPM], GetUCPSQLID(playerid)));
					}
				}
			}
			case 6:// Toggle Global Message
			{
				switch(AccountData[playerid][pTogGlobal])
				{
					case false:// Enable
					{
						AccountData[playerid][pTogGlobal] = AccountData[playerid][pTogGlobal] ? (false) : (true);
						ShowTDN(playerid, NOTIFICATION_INFO, "You have enabled Global Message");
						mysql_tquery(g_SQL, sprintf("UPDATE player_characters SET Char_TogPM = '%d' WHERE pID = '%d'", AccountData[playerid][pTogGlobal], GetUCPSQLID(playerid)));
					}
					case true://
					{
						AccountData[playerid][pTogGlobal] = AccountData[playerid][pTogGlobal] ? (false) : (true);
						ShowTDN(playerid, NOTIFICATION_INFO, "You have disabled Global Message");
						mysql_tquery(g_SQL, sprintf("UPDATE player_characters SET Char_TogPM = '%d' WHERE pID = '%d'", AccountData[playerid][pTogGlobal], GetUCPSQLID(playerid)));
					}
				}
			}
			case 7:// Toggle Notif Style
			{
				switch(AccountData[playerid][pStyleNotif])
				{
					case 1:// Enable
					{
						AccountData[playerid][pStyleNotif] = 2;
						ShowTDN(playerid, NOTIFICATION_INFO, "Notif Style successfully changed to Chat Logs");
						mysql_tquery(g_SQL, sprintf("UPDATE player_characters SET Char_NotifStyle = '%d' WHERE pID = '%d'", AccountData[playerid][pStyleNotif], GetUCPSQLID(playerid)));
					}
					case 2://
					{
						AccountData[playerid][pStyleNotif] = 1;
						ShowTDN(playerid, NOTIFICATION_INFO, "Notif Style successfully changed to Textdraws");
						mysql_tquery(g_SQL, sprintf("UPDATE player_characters SET Char_NotifStyle = '%d' WHERE pID = '%d'", AccountData[playerid][pStyleNotif], GetUCPSQLID(playerid)));
					}
				}
			}
			case 8: // Hud mode
			{
				switch(AccountData[playerid][pHUDMode])
				{
					case 1: // Left
					{
						AccountData[playerid][pHUDMode] = 2;
						ShowHbeTextdraws(playerid, AccountData[playerid][pHUDMode]);
						ShowTDN(playerid, NOTIFICATION_SUKSES, "Successfully changed HUD Style to Left");
					}
					case 2:
					{
						AccountData[playerid][pHUDMode] = 1;
						ShowHbeTextdraws(playerid, AccountData[playerid][pHUDMode]);
						ShowTDN(playerid, NOTIFICATION_SUKSES, "Successfully changed HUD Style to Center");
					}
				}
			}
		}
	}
	return 1;
}

// --------------------- REPORT TO FACTION-----------------
/*CMD:911(playerid, params[])
{
	static 
		Float:x, Float:y, Float:z;
	
	GetPlayerPos(playerid, x, y, z);

	if(isnull(params))
		return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/911 [message]");

	if(AccountData[playerid][pHotlineTime] >= gettime()){
		ShowTDN(playerid, NOTIFICATION_WARNING, sprintf("Please wait %d seconds before sending hotline to factions again", AccountData[playerid][pHotlineTime] - gettime()));
		return 1;
	}
	foreach(new i : Player) {
		if(AccountData[i][pFaction] == 1 && AccountData[i][pDutyPD]) {
			SendClientMessageEx(i, -1, ""GRAY"[911] "WHITE"Report From %s (%d) // Location: %s // Phone No: %s", GetRPName(playerid), playerid, GetLocation(x, y, z), AccountData[playerid][pPhone]);
			SendClientMessageEx(i, -1, ""WHITE"-> %s", params);
		}
	}
	AccountData[playerid][pHotlineTime] = gettime() + 180;
	SendClientMessageEx(playerid, -1, ""GRAY"[911] "WHITE"Report From %s (%d) // Location: %s // Phone No: %s", GetRPName(playerid), playerid, GetLocation(x, y, z), AccountData[playerid][pPhone]);
	SendClientMessageEx(playerid, -1, ""WHITE"-> %s", params);
	ShowTDN(playerid, NOTIFICATION_SUKSES, "Successfully sent message to POLICE!");
	return 1;
}
CMD:ems(playerid, params[])
{
	if(isnull(params))
		return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/ems [message]");
	
	if(AccountData[playerid][pHotlineTime] >= gettime())
	{
		ShowTDN(playerid, NOTIFICATION_WARNING, sprintf("Please wait %d seconds before sending hotline to factions again!", AccountData[playerid][pHotlineTime] - gettime()));
		return 1;
	}

	foreach(new i : Player) {
		if(AccountData[i][pFaction] == 3 && AccountData[i][pDutyEms]) {
			SendClientMessageEx(i, -1, ""C_DOKTER"[EMS CALL CENTER]"WHITE" Report From %s (%d) // Phone No: %s", GetRPName(playerid), playerid, AccountData[playerid][pPhone]);
			SendClientMessageEx(i, -1, ""WHITE"-> %s", params);
		}
	}
	AccountData[playerid][pHotlineTime] = gettime() + 180;
	SendClientMessageEx(playerid, -1, ""C_DOKTER"[EMS CALL CENTER]"WHITE" Report From %s (%d) // Phone No: %s", GetRPName(playerid), playerid, AccountData[playerid][pPhone]);
	SendClientMessageEx(playerid, -1, ""WHITE"-> %s", params);
	ShowTDN(playerid, NOTIFICATION_SUKSES, "Successfully sent message to EMS!");
	return 1;
}*/

CMD:rst(playerid, params[])
{
	if(isnull(params))
		return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/rst [message]");
	
	if(AccountData[playerid][pHotlineTime] >= gettime())
	{
		ShowTDN(playerid, NOTIFICATION_WARNING, sprintf("Please wait %d seconds before sending hotline to factions again!", AccountData[playerid][pHotlineTime] - gettime()));
		return 1;
	}

	foreach(new i : Player) {
		if(AccountData[i][pFaction] == 6 && AccountData[i][pDutyPedagang]) {
			SendClientMessageEx(i, -1, ""C_PEDAGANG"[RESTO CALL CENTER]"WHITE" Message From %s (%d) // Phone No: %s", GetRPName(playerid), playerid, AccountData[playerid][pPhone]);
			SendClientMessageEx(i, -1, ""WHITE"-> %s", params);
		}
	}
	AccountData[playerid][pHotlineTime] = gettime() + 180;
	SendClientMessageEx(playerid, -1, ""C_PEDAGANG"[RESTO CALL CENTER]"WHITE" Message From %s (%d) // Phone No: %s", GetRPName(playerid), playerid, AccountData[playerid][pPhone]);
	SendClientMessageEx(playerid, -1, ""WHITE"-> %s", params);
	ShowTDN(playerid, NOTIFICATION_SUKSES, "Successfully sent message to RESTO!");
	return 1;
}
CMD:mek(playerid, params[])
{
	if(isnull(params))
		return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/mek [message]");
	
	if(AccountData[playerid][pHotlineTime] >= gettime())
	{
		ShowTDN(playerid, NOTIFICATION_WARNING, sprintf("Please wait %d seconds before sending hotline to factions again!", AccountData[playerid][pHotlineTime] - gettime()));
		return 1;
	}

	foreach(new i : Player) {
		if(AccountData[i][pFaction] == FACTION_BENGKEL && AccountData[i][pDutyBengkel]) {
			SendClientMessageEx(i, -1, ""C_BENGKEL"[MECHANIC CALL CENTER]"WHITE" Message From %s (%d) // Phone No: %s", GetRPName(playerid), playerid, AccountData[playerid][pPhone]);
			SendClientMessageEx(i, -1, ""WHITE"-> %s", params);
		}
	}
	AccountData[playerid][pHotlineTime] = gettime() + 180;
	SendClientMessageEx(playerid, -1, ""C_BENGKEL"[MECHANIC CALL CENTER]"WHITE" Message From %s (%d) // Phone No: %s", GetRPName(playerid), playerid, AccountData[playerid][pPhone]);
	SendClientMessageEx(playerid, -1, ""WHITE"-> %s", params);
	ShowTDN(playerid, NOTIFICATION_SUKSES, "Successfully sent message to WORKSHOP!");
	return 1;
}

/*CMD:pemda(playerid, params[])
{
	if(isnull(params)) return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/pemda [message]");

	if(AccountData[playerid][pHotlineTime] >= gettime())
	{
		ShowTDN(playerid, NOTIFICATION_WARNING, sprintf("Please wait %d seconds before sending hotline to factions again!", AccountData[playerid][pHotlineTime] - gettime()));
		return 1;
	}

	foreach(new i : Player) {
		if(AccountData[i][pFaction] == FACTION_PEMERINTAH && AccountData[i][pDutyPemerintah]) {
			SendClientMessageEx(i, -1, ""SKYBLUE"[GOVERNMENT HOTLINE]"WHITE" Message From %s (%d) // Phone No: %s", GetRPName(playerid), playerid, AccountData[playerid][pPhone]);
			SendClientMessageEx(i, -1, ""WHITE"-> %s", params);
		}
	}
	AccountData[playerid][pHotlineTime] = gettime() + 180;
	SendClientMessageEx(playerid, -1, ""SKYBLUE"[GOVERNMENT HOTLINE]"WHITE" Message From %s (%d) // Phone No: %s", GetRPName(playerid), playerid, AccountData[playerid][pPhone]);
	SendClientMessageEx(playerid, -1, ""WHITE"-> %s", params);
	ShowTDN(playerid, NOTIFICATION_SUKSES, "Successfully sent message to Government!");
	return 1;
}*/

CMD:carry(playerid, params[])
{
	if(IsDragging[playerid] != INVALID_PLAYER_ID) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are already carrying someone!");
	if(AccountData[playerid][pDraggedBy] != INVALID_PLAYER_ID) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are being carried by someone!");
	if(IsPlayerInAnyVehicle(playerid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "You must be outside of a vehicle!");

	new otherid;
	if(sscanf(params, "u", otherid)) return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/carry [name/playerid]");
	if(!IsPlayerConnected(otherid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is not connected to the server!");
	if(IsPlayerInAnyVehicle(otherid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is inside a vehicle!");
	if(!IsPlayerNearPlayer(playerid, otherid, 3.0)) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not near that player!");
	if(otherid == playerid) return ShowTDN(playerid, NOTIFICATION_ERROR, "Cannot do this to yourself!");

	foreach(new i : Player) if (IsPlayerConnected(i)) if (i != playerid)
	{
		if(IsDragging[i] == otherid) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is already being carried by someone else!");
	}
	SendClientMessageEx(otherid, -1, "[i] %s requests to carry you. "YELLOW"'/accept carry'"WHITE" to accept", ReturnName(playerid));
	SendClientMessageEx(playerid, -1, "[i] You requested to carry %s. Please wait for a response", ReturnName(otherid));
	AccountData[otherid][pDragOffer] = playerid;
	return 1;
}

CMD:uncarry(playerid, params[])
{
	new carryID = AccountData[playerid][pDraggedBy];
	if(carryID == INVALID_PLAYER_ID) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not being carried by anyone/forced drag cannot uncarry!");
	if(AccountData[playerid][pCuffed]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are handcuffed!");
	if(IsDragging[carryID] == playerid)
	{
		TogglePlayerControllable(playerid, true);
		IsDragging[carryID] = INVALID_PLAYER_ID;
		AccountData[playerid][pDraggedBy] = INVALID_PLAYER_ID;
		
		ShowTDN(playerid, NOTIFICATION_INFO, "You have released the carry!");
		Warning(carryID, "%s has released you from the carry", ReturnName(playerid));

		if(GetPVarInt(carryID, "OnCarry")) {
			DeletePVar(carryID, "OnCarry");
		}
	}
	return 1;
}

alias:accept("acc")
CMD:accept(playerid, params[])
{
	static
		option[15],
		nextParams[125];
		
	if(isnull(params))
	{
		Syntax(playerid, "/accept [entity] (taxi, carry, seat, workshop)");
		return 1;
	}
	
	if(sscanf(params, "s[15]S()[125]", option, nextParams))
	{
		Syntax(playerid, "/accept [entity] (taxi, carry, seat, workshop)");
		return 1;
	}
	/*if(!strcmp(option, "buyveh", true))
	{
		if(AccountData[playerid][pCarSeller] == INVALID_PLAYER_ID)
			return ShowTDN(playerid, NOTIFICATION_ERROR, "There is no vehicle offer for you!");
		
		new 
			seller = AccountData[playerid][pCarSeller],
			vehicleid = AccountData[playerid][pCarOffered],
			price = AccountData[playerid][pCarValue];
		
		if(!IsPlayerNearPlayer(playerid, seller, 3.0))
			return ShowTDN(playerid, NOTIFICATION_ERROR, "You must be near the Seller!");
		
		new count = 0;
		foreach(new carid : PvtVehicles)
		{
			if(PlayerVehicle[carid][pVehExists] && PlayerVehicle[carid][pVehOwnerID] == AccountData[playerid][pID])
				count ++;
		}
		if(count >= GetPlayerVehicleLimit(playerid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Your vehicle slots are full!");
		if(AccountData[playerid][pMoney] < price) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have enough money!");
		
		new vehicle_index;
		if((vehicle_index = Vehicle_ReturnID(vehicleid)) != RETURN_INVALID_VEHICLE_ID)
		{
			PlayerVehicle[vehicle_index][pVehOwnerID] = AccountData[playerid][pID];
			TakeMoney(playerid, price);
			GiveMoney(seller, price);
			SendClientMessageToAllEx(X11_CORNFLOWERBLUE, "[i] %s Belonging to %s sold to %s for %s", AccountData[playerid][pTempText], GetRPName(seller), GetRPName(playerid), FormatMoney(price));

			new cQuery[598];
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "UPDATE `player_vehicles` SET `PVeh_OwnerID`=%d WHERE `id`=%d", PlayerVehicle[vehicle_index][pVehOwnerID], PlayerVehicle[vehicle_index][pVehID]);
			mysql_tquery(g_SQL, cQuery);

			static shstr[255];
			format(shstr, sizeof(shstr), "Bought %s belonging to %s for %s", GetVehicleName(PlayerVehicle[vehicle_index][pVehPhysic]), AccountData[AccountData[playerid][pCarSeller]][pName], FormatMoney(AccountData[playerid][pCarValue]));
			AddPMoneyLog(AccountData[playerid][pName], AccountData[playerid][pUCP], shstr, AccountData[playerid][pCarValue]);

			AccountData[playerid][pCarSeller] = INVALID_PLAYER_ID;
			AccountData[playerid][pCarOffered] = -1;
			AccountData[playerid][pCarValue] = 0;
		}
	}*/
	if(!strcmp(option, "carry", true))
	{
		new targetid = AccountData[playerid][pDragOffer];
		if(targetid == INVALID_PLAYER_ID) return ShowTDN(playerid, NOTIFICATION_ERROR, "There is no carry request for you.");

		IsDragging[targetid] = playerid;
		AccountData[playerid][pDragOffer] = INVALID_PLAYER_ID;
		AccountData[playerid][pDraggedBy] = targetid;
		SendRPMeAboveHead(targetid, "grabs the person nearby and starts dragging", X11_PLUM1);
		SendRPMeAboveHead(playerid, "being carried", X11_LIGHTGREEN);
		SendClientMessageEx(targetid, -1, "You are now carrying %s", ReturnName(playerid));
		ShowTDN(playerid, NOTIFICATION_INFO, "Use '"YELLOW"/uncarry"WHITE"' to free yourself from the carry");
	}
	/*else if(!strcmp(option, "boxing", true))
	{
		new otherid;
		if(sscanf(nextParams, "d", otherid)) return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/accept boxing [boxing id]");
		if(!IsPlayerConnected(otherid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is not connected to the server!");
		if(AreaIsFull) return ShowTDN(playerid, NOTIFICATION_ERROR, "Someone is using the arena, please wait until they finish!");
		if(!IsPlayerInRangeOfPoint(playerid, 100.0, 771.8782, -68.1927, 1000.6563)) return ShowTDN(playerid, NOTIFICATION_ERROR, "You must be in the boxing area!");
		if(BoxingOffer[playerid] == otherid)
		{
			ResetPlayerWeapons(playerid);
			ResetPlayerWeapons(otherid);
			UpdateWeapons(playerid);
			UpdateWeapons(otherid);
			AreaIsFull = 1;
			DurringBoxing[playerid] = true;
			DurringBoxing[otherid] = true;
			BoxingOfferTime[playerid] = 0;
			SetPlayerFightingStyle(playerid, FIGHT_STYLE_BOXING);
			SetPlayerFightingStyle(otherid, FIGHT_STYLE_BOXING);
			SetPlayerPositionEx(playerid, 766.7020, -66.6718, 1001.5692, 179.7884, 3000);
			SetPlayerPositionEx(otherid, 766.6351, -70.8262, 1001.5692, 358.1788, 3000);
			SetPlayerSkin(playerid, 80);
			SetPlayerSkin(otherid, 81);

			SetPlayerHealth(playerid, 100.0);
			SetPlayerArmour(playerid, 0);
			SetPlayerHealth(otherid, 100.0);
			SetPlayerArmour(otherid, 0);
			foreach(new i : Player) if (IsPlayerConnected(i) && IsPlayerInRangeOfPoint(i, 100.0, 771.8782, -68.1927, 1000.6563))
			{
				GameTextForPlayer(i, sprintf("~r~%s~n~~w~vs~n~~b~%s", ReturnName(playerid), ReturnName(otherid)), 3000, 6);
			}
		}
	}*/
	else if(!strcmp(option, "seat", true))
	{
		new otherid = ChangeSeatWithPlayerID[playerid],
			vehicleid = ChangeSeatVehicleID[playerid];

		if(otherid == INVALID_PLAYER_ID) return ShowTDN(playerid, NOTIFICATION_ERROR, "No one requested to swap seats!");
		if(!IsPlayerInVehicle(otherid, vehicleid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player must be in the same vehicle!");
		if(!IsPlayerNearPlayer(playerid, otherid, 5.0)) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is not near you!");

		IsPlayerChangeSeat[playerid] = true;
		IsPlayerChangeSeat[otherid] = true;
		SetTimerEx("OnPlayerChangeToDriver", 100, false, "d", otherid);
		SetTimerEx("OnPlayerChangeToPass", 100, false, "d", playerid);
	}
	else if(!strcmp(option, "taxi", true))
	{
		if(AccountData[playerid][pFaction] != FACTION_TRANS) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not a member of Nexus City Transportation!");
		if(!AccountData[playerid][pDutyTrans]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not On Duty TRANS!");
		if(AccountData[playerid][pInjured]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You cannot accept calls while injured!");
		if(!IsPlayerInAnyVehicle(playerid) || GetPlayerState(playerid) == PLAYER_STATE_ONFOOT) return ShowTDN(playerid, NOTIFICATION_ERROR, "You must be inside a Trans vehicle!");

		new otherid;
		if(sscanf(nextParams, "d", otherid)) return Syntax(playerid, "/accept taxi [client id]"); 
		if(!IsPlayerConnected(otherid)) return Error(playerid, "That player is not connected to the server!");
		if(!AccountData[otherid][pTaxiOrder]) return Error(playerid, "That player did not order a taxi!");
		if(AdminVehicle{GetPlayerVehicleID(playerid)}) return ShowTDN(playerid, NOTIFICATION_ERROR, "This vehicle belongs to a server administrator!");
	
		new vehicleid;
		if((vehicleid = Vehicle_Nearest2(playerid)) != -1)
		{
			if(PlayerVehicle[vehicleid][pVehFaction] != FACTION_TRANS) return ShowTDN(playerid, NOTIFICATION_ERROR, "This is not a Trans vehicle!");
			if(PlayerVehicle[vehicleid][pVehOwnerID] != AccountData[playerid][pID]) return ShowTDN(playerid, NOTIFICATION_ERROR, "This vehicle is not yours!");
			SetPlayerRaceCheckpoint(playerid, 1, GetPVarFloat(otherid, "pX"), GetPVarFloat(otherid, "pY"), GetPVarFloat(otherid, "pZ"), 0.0, 0.0, 0.0, 4.0);
			AccountData[otherid][pTaxiOrder] = false;

			pMapCP[playerid] = true;
			
			////(playerid, GetPVarFloat(otherid, "pX"), GetPVarFloat(otherid, "pY"), GetPVarFloat(otherid, "pZ"), COLOR_BLUE);
			Info(playerid, "You have accepted a taxi order from "YELLOW"%s(%d)", ReturnName(otherid), otherid);
			Info(otherid, ""YELLOW"%s(%d)"WHITE" has accepted your taxi order and is on the way.", ReturnName(playerid), playerid);
		}
	}
	else if(!strcmp(option, "workshop", true))
	{
		if(IsPlayerConnected(AccountData[playerid][pWsOffer]))
		{
            if(AccountData[playerid][pWsInvite] > -1)
			{
                AccountData[playerid][pWorkshop] = AccountData[playerid][pWsInvite];
				AccountData[playerid][pWorkshopRank] = 1;
				Info(playerid, "You have accepted the workshop invite from %s", AccountData[AccountData[playerid][pWsOffer]][pName]);
				Info(AccountData[playerid][pWsOffer], "%s has accepted your workshop invite", AccountData[playerid][pName]);
				AccountData[playerid][pWsInvite] = 0;
				AccountData[playerid][pWsOffer] = -1;
			}
			else
			{
				ShowTDN(playerid, NOTIFICATION_ERROR, "Invalid workshop id!");
				return 1;
			}
        }
        else
		{
            ShowTDN(playerid, NOTIFICATION_ERROR, "No one has offered you!");
            return 1;
        }
	}
	else return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/accept [entity] (buyveh, taxi, carry, workshop)");
	return 1;
}

CMD:helpbb(playerid, params[])
{
	if(!AccountData[playerid][IsLoggedIn])	
		return ShowTDN(playerid, NOTIFICATION_ERROR, "You must be logged in to use this");

	if(isnull(params))
	{
		ShowTDN(playerid, NOTIFICATION_SYNTAX, "/bb [name]~n~ play, pick up");
		return 1;
	}
	return 1;
}
CMD:takebb(playerid, params[])
{
	if(!AccountData[playerid][IsLoggedIn])
		return 0;
	
	if(Inventory_Count(playerid, "Boombox") < 1)
		return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have a boombox");

	if(!GetPVarInt(playerid, "PlacedBB"))
	{
		SendClientMessageEx(playerid, -1, "{00ff00}[!]{ffffff}: You haven't placed a boombox before to pick up");
	}
	if(IsPlayerInRangeOfPoint(playerid, 3.0, GetPVarFloat(playerid, "BBX"), GetPVarFloat(playerid, "BBY"), GetPVarFloat(playerid, "BBZ")))
	{
		PickUpBoombox(playerid);
		SendRPMeAboveHead(playerid, "picks up the boombox from the ground and puts it back", X11_PLUM1);
	}
	return 1;
}

CMD:bb(playerid, params[])
{
	if(!AccountData[playerid][IsLoggedIn])
		return 0;
	
	if(Inventory_Count(playerid, "Boombox") < 1)
		return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have a boombox");
		
	if(!AccountData[playerid][pVip]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not a VIP user!");

    if(GetPVarType(playerid, "PlacedBB"))
	{
		if(IsPlayerInRangeOfPoint(playerid, 3.0, GetPVarFloat(playerid, "BBX"), GetPVarFloat(playerid, "BBY"), GetPVarFloat(playerid, "BBZ")))
		{
			ShowPlayerDialog(playerid, DANN_BOOMBOX, DIALOG_STYLE_LIST, ""TCRP"Nexus City "WHITE"- Boombox", "Turn Off Boombox\nPlay Music", "Select", "Cancel");
		}
		else
		{
	   		return ShowTDN(playerid, NOTIFICATION_ERROR, "~g~[!]~w~: You are not near your boombox!");
		}
	}
	else
	{
		ShowTDN(playerid, NOTIFICATION_ERROR, "You haven't placed a boombox before!");
	}  
	return 1;
}

stock StopStream(playerid)
{
	DeletePVar(playerid, "pAudioStream");
    StopAudioStreamForPlayer(playerid);
}

stock PlayStream(playerid, url[], Float:posX = 0.0, Float:posY = 0.0, Float:posZ = 0.0, Float:distance = 50.0, usepos = 0)
{
	if(GetPVarType(playerid, "pAudioStream")) StopAudioStreamForPlayer(playerid);
	else SetPVarInt(playerid, "pAudioStream", 1);
    PlayAudioStreamForPlayer(playerid, url, posX, posY, posZ, distance, usepos);
}

stock PickUpBoombox(playerid)
{
    foreach(new i : Player)
	{
 		if(IsPlayerInDynamicArea(i, GetPVarInt(playerid, "BBArea")))
   		{
     		StopStream(i);
		}
	}
	ApplyAnimation(playerid, "CARRY", "liftup", 4.1, 0, 0, 0, 0, 0, 1);
	DeletePVar(playerid, "BBArea");
	DestroyDynamicObject(GetPVarInt(playerid, "PlacedBB"));
	DestroyDynamic3DTextLabel(Text3D:GetPVarInt(playerid, "BBLabel"));
	DeletePVar(playerid, "PlacedBB"); DeletePVar(playerid, "BBLabel");
 	DeletePVar(playerid, "BBX"); DeletePVar(playerid, "BBY"); DeletePVar(playerid, "BBZ");
	DeletePVar(playerid, "BBInt");
	DeletePVar(playerid, "BBVW");
	DeletePVar(playerid, "BBStation");
	return 1;
}

/*CMD:elist(playerid, params[])
{
	if(AccountData[playerid][IsLoggedIn] == false) return ShowTDN(playerid, NOTIFICATION_ERROR, "You must be logged in to use this");

	ShowPlayerDialog(playerid, DialogElist, DIALOG_STYLE_LIST, ""TCRP"Nexus City "WHITE"- Animation List", "Elist\nEprop Anim\nInteraksi Anim", "Select", "Cancel");
	return 1;
}*/

CMD:flist(playerid, params[])
{
	if(!SQL_IsCharacterLogged(playerid))
		return 0;

	new 
		countpd,
		countpemer,
		countems,
		countbengkel,
		countpdg,
		counttrans;

	foreach(new i : Player) if (IsPlayerConnected(i))
	{
		if(AccountData[i][pDutyPD]) countpd++;
		if(AccountData[i][pDutyPemerintah]) countpemer++;
		if(AccountData[i][pDutyEms]) countems++;
		if(AccountData[i][pDutyBengkel]) countbengkel++;
		if(AccountData[i][pDutyPedagang]) countpdg++;
		if(AccountData[i][pDutyTrans]) counttrans++;
	}

	ShowFlistTD(playerid, true);

	new polis[64], pemerintah[64], medis[64], trans[64], bengkel[64], pedagang[64];

	format(polis, sizeof(polis), "%d", countpd);
	PlayerTextDrawSetString(playerid, FlistTD[playerid][16], polis);
	PlayerTextDrawShow(playerid, FlistTD[playerid][16]);

	format(pemerintah, sizeof(pemerintah), "%d", countpemer);
	PlayerTextDrawSetString(playerid, FlistTD[playerid][17], pemerintah);
	PlayerTextDrawShow(playerid, FlistTD[playerid][17]);

	format(medis, sizeof(medis), "%d", countems);
	PlayerTextDrawSetString(playerid, FlistTD[playerid][18], medis);
	PlayerTextDrawShow(playerid, FlistTD[playerid][18]);

	format(trans, sizeof(trans), "%d", counttrans);
	PlayerTextDrawSetString(playerid, FlistTD[playerid][19], trans);
	PlayerTextDrawShow(playerid, FlistTD[playerid][19]);

	format(bengkel, sizeof(bengkel), "%d", countbengkel);
	PlayerTextDrawSetString(playerid, FlistTD[playerid][20], bengkel);
	PlayerTextDrawShow(playerid, FlistTD[playerid][20]);

	format(pedagang, sizeof(pedagang), "%d", countpdg);
	PlayerTextDrawSetString(playerid, FlistTD[playerid][21], pedagang);
	PlayerTextDrawShow(playerid, FlistTD[playerid][21]);

	Info(playerid, "Use "YELLOW"/fhide "WHITE"to close Flist");
	return 1;
}

CMD:fhide(playerid, params[])
{
	if(!SQL_IsCharacterLogged(playerid))
		return 0;
	
	ShowFlistTD(playerid, false);
	ShowTDN(playerid, NOTIFICATION_SUKSES, "Successfully closed flist!");
	return 1;
}

ShowFlistTD(playerid, bool:chess7)
{
	if(chess7)
	{
		for(new i = 0; i < 22; i++) PlayerTextDrawShow(playerid, FlistTD[playerid][i]);
	}
	else
	{
		for(new i = 0; i < 22; i++) PlayerTextDrawHide(playerid, FlistTD[playerid][i]);
	}
	return 1;
}

CMD:fixbug(playerid, params[])
{
	if(!AccountData[playerid][IsLoggedIn])
		return false;
	
	Dialog_Show(playerid, DialogFixMe, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Fix Me", "Complaint\nVisual Bug\nCharacter Stuck on Object\nCharacter Freezing", "Select", "Cancel");
	return 1;
}

Dialog:DialogFixMe(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;
	{
		switch(listitem)
		{
			case 0:
			{
				if(AccountData[playerid][pInRusun] != -1)
				{
					SetPlayerInteriorEx(playerid, 1);
					SetPlayerVirtualWorldEx(playerid, AccountData[playerid][pInRusun]);
					SetPlayerPositionEx(playerid, 244.2521, 304.9150, 999.1484, 268.6741, 2500);
				}

				else if(AccountData[playerid][pInHouse] != -1)
				{
					SetPlayerInteriorEx(playerid, HouseData[AccountData[playerid][pInHouse]][hsInt]);
					SetPlayerVirtualWorldEx(playerid, AccountData[playerid][pInHouse]);
					SetPlayerPositionEx(playerid, HouseData[AccountData[playerid][pInHouse]][hsIntPos][0], HouseData[AccountData[playerid][pInHouse]][hsIntPos][1], HouseData[AccountData[playerid][pInHouse]][hsIntPos][2], HouseData[AccountData[playerid][pInHouse]][hsIntPos][3], 2500);
				}

				else if(AccountData[playerid][pInDoor] != -1)
				{
					SetPlayerInteriorEx(playerid, DoorData[AccountData[playerid][pInDoor]][dIntint]);
					SetPlayerVirtualWorldEx(playerid, DoorData[AccountData[playerid][pInDoor]][dIntvw]);
					SetPlayerPositionEx(playerid, DoorData[AccountData[playerid][pInDoor]][dIntposX], DoorData[AccountData[playerid][pInDoor]][dIntposY], DoorData[AccountData[playerid][pInDoor]][dIntposZ], DoorData[AccountData[playerid][pInDoor]][dIntposA], 2500);
				}

				else if(AccountData[playerid][pInFamily] != -1)
				{
					SetPlayerInteriorEx(playerid, FamData[AccountData[playerid][pInFamily]][famInterior]);
					SetPlayerVirtualWorldEx(playerid, AccountData[playerid][pInFamily]);
					SetPlayerPositionEx(playerid, FamData[AccountData[playerid][pInFamily]][famIntPos][0], FamData[AccountData[playerid][pInFamily]][famIntPos][1], FamData[AccountData[playerid][pInFamily]][famIntPos][2], FamData[AccountData[playerid][pInFamily]][famIntPos][3], 2500);
				}

				else
				{
					SetPlayerVirtualWorldEx(playerid, 0);
					SetPlayerInteriorEx(playerid, 0);
				}
				ShowTDN(playerid, NOTIFICATION_INFO, "Our system has successfully helped you with the Visual Bug issue");
			}
			case 1:
			{
				new Float: POS[3];
				GetPlayerPos(playerid, POS[0], POS[1], POS[2]);
				SetPlayerPos(playerid, POS[0], POS[1], POS[2] + 9.0);
				if(IsPlayerInAnyVehicle(playerid)) RemovePlayerFromVehicle(playerid);

				ShowTDN(playerid, NOTIFICATION_INFO, "Our system has successfully helped you with the Character Stuck on Object issue");
			}
			case 2:
			{
				AccountData[playerid][pFreeze] = 0;
                TogglePlayerControllable(playerid, 1);

				ShowTDN(playerid, NOTIFICATION_INFO, "Our system has successfully helped you with the Character Freezing issue");
			}
		}
	}
	return 1;
}

CMD:help(playerid, params[])
{
	if(!AccountData[playerid][IsLoggedIn])
		return ShowTDN(playerid, NOTIFICATION_ERROR, "You must be logged into the server!");
	
	Dialog_Show(playerid, DialogHelp, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Help", "Help Type\tDescription\
	\nBasic Commands\tContains basic CMDs for players\
	\n"GRAY"Vehicle Commands\t"GRAY"Contains some CMDs about vehicles\
	\nRoleplay Commands\tContains some CMDs to enhance roleplay\
	\n"GRAY"Basic Guide\t"GRAY"Contains some basic guides for Nexus City\
	\nHunger & Thirst Guide\tContains some guides about character needs", "Select", "Cancel");	
	return 1;
}

Dialog:DialogHelp(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		switch(listitem)
		{
			case 0:
			{
				ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Basic Commands",
				"Command Type\tDescription\
				\n"GRAY"/settings\t"GRAY"To toggle server settings\
				\n/drag\tCarry another player\
				\n"GRAY"/gum\t"GRAY"Give dirty money to another player\
				\n/whisper\tWhisper to people around you\
				\n"GRAY"/saving\t"GRAY"Save all your account data to the center\
				\n/qa\tTo answer quizzes from the city admin\
				\n"GRAY"/medis\t"GRAY"To use Local Doctor if there are no EMS on duty in the city\
				\n/fixme\tTo request fix for bugs from administrators\
				\n"GRAY"/setrender\t"GRAY"Adjust object render distance/limit on the server\
				\n/admins\tView list of Online Administrators in the city\
				\n"GRAY"/elist\t"GRAY"To view the list of available animations on the server\
				\n/flist\tTo view the list of Factions On Duty\
				\n"GRAY"/sm\t"GRAY"To view the Cloudy status for roleplay activities\
				\n/e\tPerform an animation\
				\n"GRAY"/eprop\t"GRAY"Perform a property animation\
				\n/einter\tPerform an interaction animation with another player\
				\n"GRAY"/ask\t"GRAY"Ask about features/anything on the server\
				\n/report\tTo report something that happened on the server to an admin", "Close", "");
			}
			case 1:
			{
				ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City"WHITE" - Vehicle Commands",
				"Command Type\tDescription\
				\n/sellveh\tSell a vehicle to another player\
				\n"GRAY"/en\t"GRAY"Turn the vehicle engine on/off manually\
				\n/myv\tView the list of your own vehicles\
				\n"GRAY"/windows\t"GRAY"Open/close vehicle windows\
				\n/sl\tSet vehicle speed limit", "Close", "");
			}
			case 2:
			{
				ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City"WHITE" - Roleplay Commands",
				"Command Type\tDescription\
				\n/ado\tDescribe a situation with a 3D text label\
				\n"GRAY"/me\t"GRAY"Describe RP activity with a label above the head\
				\n/do\tDescribe the RP atmosphere with a label above the head\
				\n"GRAY"/pm\t"GRAY"Private Message as the name suggests\
				\n/w\tTo whisper to another player\
				\n"GRAY"/b\t"GRAY"Local OOC Chat\
				\n/o\tGlobal OOC Chat", "Close", "");
			}
			case 3:
			{
				ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City"WHITE" - Basic Guide",
				"Command Type\tDescription\
				\n/sv\tTo change voice distance mode\
				\n"GRAY"/e (animation name)\t"GRAY"To play an animation\
				\n/eprop (property animation name)\tTo play a property animation\
				\n"GRAY"/einter (interaction animation name)\t"GRAY"To play an interaction animation\
				\nN Key\tTo open the Radial Menu\
				\n"GRAY"Crouch + ALT Key\t"GRAY"To pick up items on the ground\
				\nF Key\tEnter/exit interiors", "Close", "");
			}
			case 4:
			{
				ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, ""TCRP"Nexus City"WHITE" - Hunger & Thirst Guide",
				""WHITE"Since "TCRP"Nexus City"WHITE" is a Roleplay server, your character\
				\ncan feel hunger, thirst, and stress.\
				\nHow to distinguish them and find them on your screen?\
				\n\nGenerally all three are located at the bottom left of your screen,\
				\nHunger ~> Marked with a "YELLOW"Yellow"WHITE" bar with a food icon\
				\nThirst ~> Marked with a "SKYBLUE"Blue"WHITE" bar.\
				\n"WHITE"Stress ~> Marked with a "RED"Red"WHITE" bar.\
				\n\n"WHITE"You must use food & drink items to fill your hunger & thirst needs,\
				\nif they are "ORANGE"empty"WHITE" your character will automatically pass out. The stress bar\
				\nis designed uniquely where you must prevent it from filling up, if stress reaches the highest bar\
				\nyour character will experience "ORANGE"dizziness"WHITE" and your screen will turn purple.\
				\nTo reduce stress you can go to "ORANGE"Bahamas"WHITE" or "ORANGE"Carnival"WHITE" or consume marijuana if\
				\nyou have it or consume Alprazolam.", "Close", "");
			}
		}
	}
	return 1;
}

CMD:stopsmoke(playerid, params[])
{
	if(!IsPlayerSmoking[playerid]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not smoking");

	ApplyAnimationEx(playerid, "GRENADE", "WEAPON_throw", 4.1, 0, 0, 0, 0, 0, 1);
	IsPlayerSmoking[playerid] = false;
	CountSmoking[playerid] = 0;
	SendRPMeAboveHead(playerid, "throws the cigarette butt to the ground", X11_PLUM1);
	return 1;
}

CMD:saving(playerid, params[])
{
	if(IsPlayerInEvent(playerid))
		return ShowTDN(playerid, NOTIFICATION_ERROR, "You are participating in an event!");

	if(AccountData[playerid][IsLoggedIn] == false)
		return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not logged in!");
		
	UpdatePlayerData(playerid);
	ShowTDN(playerid, NOTIFICATION_INFO, "Successfully updated your account data to "TCRP"Nexus City Database");
	return 1;
}

CMD:savedatabase(playerid, params[])
{
	foreach(new i : Player)
	{
		UpdatePlayerData(i);
		SendClientMessageToAllEx(-1, "{C6E2FF}[AdmCmd]{FF0000} %s {C6E2FF}Successfully backed up all online player accounts to {FF9999}Nexus City Database", AccountData[playerid][pAdminname]);
	}
	return 1;
}

CMD:mypos(playerid, params[])
{
	new int, Float:px,Float:py,Float:pz, Float:a;
	GetPlayerPos(playerid, px, py, pz);
	GetPlayerFacingAngle(playerid, a);
	int = GetPlayerInterior(playerid);
	new MapZone:zone = GetPlayerMapZone(playerid);
	new name[MAX_MAP_ZONE_NAME];
	GetMapZoneName(zone, name);
	SendClientMessageEx(playerid, COLOR_WHITE, "Your Current Location: %s (%0.3f, %0.3f, %0.3f, %0.3f) Int = %d", name, px, py, pz, a, int);
	return 1;
}

CMD:health(playerid, params[])
{
	new string[400];
	new hh = AccountData[playerid][pHead];
	new hp = AccountData[playerid][pPerut];
	new htk = AccountData[playerid][pRHand];
	new htka = AccountData[playerid][pLHand];
	new hkk = AccountData[playerid][pRFoot];
	new hkka = AccountData[playerid][pLFoot];
	format(string, sizeof string, "Body Part\tCondition\n");
	format(string, sizeof string, "%s "WHITE"Head\t%d.0%%\n", string, hh);
	format(string, sizeof string, "%s "GRAY"Stomach\t%d.0%%\n", string, hp);
	format(string, sizeof string, "%s "WHITE"Right Arm\t%d.0%%\n", string, htk);
	format(string, sizeof string, "%s "GRAY"Left Arm\t%d.0%%\n", string, htka);
	format(string, sizeof string, "%s "WHITE"Right Leg\t%d.0%%\n", string, hkk);
	format(string, sizeof string, "%s "GRAY"Left Leg\t%d.0%%\n", string, hkka);
	ShowPlayerDialog(playerid, DIALOG_HEALTH, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City"WHITE" - Health", string, "Close", "");
    return 1;
}

CMD:cursor(playerid, params[])
{
	SelectTextDraw(playerid, COLOR_BLUE);
	return 1;
}

CMD:hktp(playerid, params[])
{
	for(new i = 0; i < 61; i ++)
	{
		PlayerTextDrawHide(playerid, ktpTextdraws[playerid][i]);
	}
	CancelSelectTextDraw(playerid);
	return 1;
}

alias:hidekta("hkta")
CMD:hidekta(playerid, params[])
{
	for(new i = 0; i < 41; i ++)
	{
		PlayerTextDrawHide(playerid, KTAtextdraws[playerid][i]);
	}
	return 1;
}

CMD:pay(playerid, params[])
{
	if(!SQL_IsCharacterLogged(playerid)) 
		return ShowTDN(playerid, NOTIFICATION_ERROR, "You must be connected to the server!");
	
	new 
		money,
		otherid
	;
	if(sscanf(params, "ud", otherid, money)) return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/pay [name/playerid] [amount]");
	if(!IsPlayerConnected(otherid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is not connected to the server!");
	if(!IsPlayerNearPlayer(playerid, otherid, 2.5)) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is not near you!");
	if(otherid == playerid) return ShowTDN(playerid, NOTIFICATION_ERROR, "Cannot send to yourself!");
	if(AccountData[playerid][pMoney] < money) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have that much money!");
	if(money < 1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Invalid amount!");
	if(money > 1000000000) return ShowTDN(playerid, NOTIFICATION_ERROR, "Max transaction amount is 1 million!");
	if(gettime() < AccountData[playerid][pLastPay] + 60) return ShowTDN(playerid, NOTIFICATION_ERROR, "Wait 1 minute to use pay again!");

	GiveMoney(otherid, money);
	TakeMoney(playerid, money);

	ShowTDN(playerid, NOTIFICATION_SUKSES, sprintf("Successfully gave %s to %s", FormatMoney(money), ReturnName(otherid)));
	ShowTDN(otherid, NOTIFICATION_INFO, sprintf("You received %s", FormatMoney(money)));

	foreach(new i : Player) if (IsPlayerConnected(i)) if (AccountData[i][pAdmin] > 0 || AccountData[i][pTheStars] > 0)
	{
		if(money > 5000)
		{
			SendClientMessageEx(i, -1, ""YELLOW"[RTM Alert]: %s (%d) gave %s to %s (%d)", AccountData[playerid][pName], playerid, FormatMoney(money), AccountData[otherid][pName], otherid);
		}
		else 
		{
			SendClientMessageEx(i, -1, ""YELLOW"[Pay]: %s (%d) gave %s to %s (%d)", AccountData[playerid][pName], playerid, FormatMoney(money), AccountData[otherid][pName], otherid);
		}
	}
	new frmxt[255];
	format(frmxt, sizeof(frmxt), "Gave money to %s worth $%d", AccountData[otherid][pName], money);
	AddPMoneyLog(AccountData[playerid][pName], AccountData[playerid][pUCP], frmxt, money);
	AccountData[playerid][pLastPay] = gettime();

	// new dc[712];
	// format(dc, sizeof dc, "**🔥 | Pay Logs**\n\n**Sender**: %s\n**Sender UCP**: %s\n**Level**: %d\n\n**Receiver**: %s\n**Receiver UCP**: %s\n**Level**: %d\n\n**Amount**: %s\n\n**NOTE**: If the payment exceeds $5000 to a new account, admins are assigned to ask the concerned party as they might be doing RTM!",
	// AccountData[playerid][pName], AccountData[playerid][pUCP], AccountData[playerid][pLevel], AccountData[otherid][pName], AccountData[otherid][pUCP], AccountData[otherid][pLevel], FormatMoney(money));
	// SendEmbedMessage("Nexus City", dc, "Security RTM Money", "https://cdn.discordapp.com/attachments/1011319839366856806/1110744778250919976/20230426_210737-1_2.png", "https://cdn.discordapp.com/attachments/1124221192778285076/1124227665201725450/1.png", "1109630050174779472", 0xeeca0d);
	return 1;
}

CMD:gum(playerid, params[])
{
	if(!SQL_IsCharacterLogged(playerid))
		return 0;
	
	new otherid, value;
	if(sscanf(params, "ud", otherid, value)) return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/gum [name/playerid] [amount]");
	if(!IsPlayerConnected(otherid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is not connected to the server!");
	if(!IsPlayerNearPlayer(playerid, otherid, 2.0)) return ShowTDN(playerid, NOTIFICATION_ERROR, "You must be near that player!");
	if(otherid == playerid) return ShowTDN(playerid, NOTIFICATION_ERROR, "Cannot send to yourself!");
	if(value < 1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Invalid amount!");
	if(value > AccountData[playerid][pRedMoney]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have that much red money!");
	
	AccountData[otherid][pRedMoney] += value;
	AccountData[playerid][pRedMoney] -= value;

	ShowTDN(playerid, NOTIFICATION_SUKSES, sprintf("You have successfully given ~g~%s~w~ red money", FormatMoney(value)));
	ShowTDN(otherid, NOTIFICATION_INFO, sprintf("You received ~g~%s~w~ red money", FormatMoney(value)));

	new tss[255];
	mysql_format(g_SQL, tss, sizeof(tss), "UPDATE `player_characters` SET `Char_RedMoney` = `Char_RedMoney` + %d WHERE `pID`=%d", value, AccountData[otherid][pID]);
	mysql_tquery(g_SQL, tss);
	
	mysql_format(g_SQL, tss, sizeof(tss), "UPDATE `player_characters` SET `Char_RedMoney` = `Char_RedMoney` - %d WHERE `pID`=%d", value, AccountData[playerid][pID]);
	mysql_tquery(g_SQL, tss);
	return 1;
}

CMD:stats(playerid, params[])
{
	Player_Stats(playerid, playerid);
	return 1;
}

CMD:ado(playerid, params[])
{
	new Float:x, Float:y, Float:z;

	if (isnull(params))
		return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/ado [text] 'off' to remove text");
	
	if (strlen(params) > 128)	
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Max text can only maximum 128 characters!");
	
	if (!strcmp(params, "off", true))
	{
		if (!AccountData[playerid][pAdoActive])
			return ShowTDN(playerid, NOTIFICATION_ERROR, "You haven't created an ADO before!");
		
		if (IsValidDynamic3DTextLabel(AccountData[playerid][pAdoTag]))
			DestroyDynamic3DTextLabel(AccountData[playerid][pAdoTag]);
		
		AccountData[playerid][pAdoTag] = Text3D: INVALID_STREAMER_ID;
		AccountData[playerid][pAdoActive] = false;
		ShowTDN(playerid, NOTIFICATION_SUKSES, "Text successfully removed");
		return 1;
	}

	new name[MAX_PLAYERS + 1];

	if (AccountData[playerid][pMaskOn]) format(name, sizeof(name), "Strangers_#%d", AccountData[playerid][pMaskID]);
	else format(name, sizeof(name), "%s", ReturnName(playerid));

	FixText(params);
	GetPlayerPos(playerid, x, y, z);

	Info(playerid, "ADO: %s", params);
	AccountData[playerid][pAdoActive] = true;

	if (IsValidDynamic3DTextLabel(AccountData[playerid][pAdoTag])) UpdateDynamic3DTextLabelText(AccountData[playerid][pAdoTag], COLOR_CLIENT, sprintf("(( %s ))\n>> %s[%d] <<", params, name, playerid));
	else AccountData[playerid][pAdoTag] = CreateDynamic3DTextLabel(sprintf("(( %s ))\n>> %s[%d] <<", params, name, playerid), COLOR_CLIENT, x, y, z, 15.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, GetPlayerVirtualWorld(playerid), GetPlayerInterior(playerid));
	return 1;
}

CMD:apm(playerid, params[])
{
	static 
		userid,
		text[128]
	;
	if(sscanf(params, "us[128]", userid, text))
		return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/apm [playerid/Name] [message]");
	
	if(CheckAdmin(playerid, 2))
		return PermissionError(playerid);
	
	if(userid == INVALID_PLAYER_ID || !IsPlayerConnected(userid))
		return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is not connected to the server!");
	
	SendClientMessageEx(userid, X11_YELLOW, "((PM From "RED"Admin"WHITE": %s))", text);
	SendClientMessageEx(playerid,  X11_YELLOW, "((PM To %s (%d): %s))", ReturnName(userid), userid, text);
	return 1;
}

CMD:pm(playerid, params[])
{
    new msg[512], userid;

    // Parse parameter: /pm [playerid/name] [message]
    if(sscanf(params, "us[512]", userid, msg))
        return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/pm [playerid/Name] [message]");

    // Check target is valid first
    if(userid == INVALID_PLAYER_ID || !IsPlayerConnected(userid))
        return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is not connected to the server!");

    // Check sender is valid
    if(!IsPlayerConnected(playerid) || !AccountData[playerid][IsLoggedIn])
        return ShowTDN(playerid, NOTIFICATION_ERROR , "You must be connected to the server!");
    
    // Check sender's PM toggle
    if(!AccountData[playerid][pTogPM])
        return ShowTDN(playerid, NOTIFICATION_ERROR, "You must enable Private Message first '/settings'");

    // Check admin duty
    if(AccountData[userid][pAdminDuty])
        return ShowTDN(playerid, NOTIFICATION_ERROR, "You cannot send PM to an admin who is On Duty!");
    
    // Check sending to self
    if(userid == playerid)
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Cannot send PM to yourself!");

    PlayerPlaySound(playerid, 1085, 0, 0, 0);

    // Send PM
    if(AccountData[userid][pTogPM])
    {
        if(strlen(msg) > 64) 
        {
            // Send to target
            SendClientMessageEx(userid, X11_YELLOW, "((PM From %s (%d): %.64s...", GetRPName(playerid), playerid, msg);
            SendClientMessageEx(userid, X11_YELLOW, "... %s))", msg[64]); // send remaining message starting from index 64

            // Send to sender
            SendClientMessageEx(playerid, X11_YELLOW, "((PM To %s (%d): %.64s...", GetRPName(userid), userid, msg);
            SendClientMessageEx(playerid, X11_YELLOW, "... %s))", msg[64]); // send remaining message starting from index 64
        } 
        else 
        {
            // Short message
            SendClientMessageEx(playerid, X11_YELLOW, "((PM To %s (%d): %s))", GetRPName(userid), userid, msg);
            SendClientMessageEx(userid, X11_YELLOW, "((PM From %s (%d): %s))", GetRPName(playerid), playerid, msg);
        }
    }
    else ShowTDN(playerid, NOTIFICATION_ERROR, "That player does not have Private Message enabled!");

    // Send to admin spy
    foreach(new i : Player) if (IsPlayerConnected(i) && SQL_IsCharacterLogged(i))
    {
        if(AccountData[i][pAdmin] >= 1 && AccountData[i][pTogSpy])
        {
            if(strlen(msg) > 64)
            {
                SendClientMessageEx(i, X11_YELLOW, "((PM From %s(%d) To %s(%d)): %.64s...", GetRPName(playerid), playerid, GetRPName(userid), userid, msg);
                SendClientMessageEx(i, X11_YELLOW, "... %s))", msg[64]);
            }
            else
            {
                SendClientMessageEx(i, X11_YELLOW, "((PM From %s(%d) To %s(%d)): %s)", GetRPName(playerid), playerid, GetRPName(userid), userid, msg);
            }
        }
    }
    return 1;
}

CMD:w(playerid, params[])
{
	new strings[128], otherid;
	if(sscanf(params, "us[128]", otherid, strings))
		return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/w(hisper) [playerid/Name] [message]");
	
	if(!IsPlayerConnected(otherid))
		return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is not connected to the server!");
	
	if(otherid == playerid)
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Cannot send to yourself!");

	if(otherid == INVALID_PLAYER_ID)
		return ShowTDN(playerid, NOTIFICATION_ERROR, "That player is not connected to the server!");
	
	if(!NearPlayer(playerid, otherid, 3.0))
		return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not near that player!");
	
	if(strlen(strings) > 64)
	{
		SendClientMessageEx(otherid, -1, "{7AA6B6}((Whisper From %s (%d): %.64s...", GetRPName(playerid), playerid, strings);
		SendClientMessageEx(otherid, -1, "{7AA6B6}...%s))", strings[64]);

		SendClientMessageEx(playerid, -1, "{7AA6B6}((Whisper To %s (%d): %.64s...", GetRPName(otherid), otherid, strings);
		SendClientMessageEx(playerid, -1, "{7AA6B6}...%s))", strings[64]);
		SendRPMeAboveHead(playerid, "whispers to the person nearby", X11_PLUM1);
	}
	else 
	{
		SendClientMessageEx(playerid, -1, "{7AA6B6}((Whisper To %s (%d): %s))", GetRPName(otherid), otherid, strings);
		SendClientMessageEx(otherid, -1, "{7AA6B6}((Whisper From %s (%d): %s))", GetRPName(playerid), playerid, strings);
		SendRPMeAboveHead(playerid, "whispers to the person nearby", X11_PLUM1);
	}

	foreach(new i : Player) if (IsPlayerConnected(i) && SQL_IsCharacterLogged(i))
	{
		if(AccountData[i][pAdmin] >= 1 && AccountData[i][pTogSpy])
		{
			if(strlen(strings) > 64)
			{
				SendClientMessageEx(i, -1, "{7AA6B6}((Whisper From %s(%d) To %s(%d)): %.64s...", GetRPName(playerid), playerid, GetRPName(otherid), otherid, strings);
				SendClientMessageEx(i, -1, "{7AA6B6}... %s)", strings[64]);
			}
			else
			{
				SendClientMessageEx(i, -1, "{7AA6B6}((Whisper From %s(%d) To %s(%d)): %s)", GetRPName(playerid), playerid, GetRPName(otherid), otherid, strings);
			}
		}
	}
	return 1;
}

CMD:b(playerid, params[])
{
	if(!AccountData[playerid][IsLoggedIn])
		return ShowTDN(playerid, NOTIFICATION_ERROR, "You must be logged into the server!");
	
	if(isnull(params))
		return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/b [local OOC]");
	
	if(AccountData[playerid][pAdminDuty])
	{
		if(strlen(params) > 64)
		{
			SendNearbyMessage(playerid, 20.0, -1, ""WHITE"[L] "YELLOW"%s "WHITE"| %s [%d]: (( %.64s ..", GetStaffRank(playerid), GetAdminName(playerid), playerid, params);
			SendNearbyMessage(playerid, 20.0, -1, ""WHITE".. %s ))", params[64]);
		}
		else
		{
			SendNearbyMessage(playerid, 20.0, -1, ""WHITE"[L] "YELLOW"%s "WHITE"| %s [%d]: (( %s ))", GetStaffRank(playerid), GetUCPName(playerid), playerid, params);
		}
	}
	else 
	{
		if(strlen(params) > 64)
		{
			SendNearbyMessage(playerid, 20.0, -1, ""WHITE"[L] %s"WHITE" | %s [%d]: (( %.64s..", GetPlayerLevelName(playerid), GetUCPName(playerid), playerid, params);
			SendNearbyMessage(playerid, 20.0, -1, ""WHITE".. %s ))", params[64]);
		}
		else 
		{
			SendNearbyMessage(playerid, 20.0, -1, ""WHITE"[L] %s"WHITE" | %s [%d]: (( %s ))", GetPlayerLevelName(playerid), GetUCPName(playerid), playerid, params);
		}
	}
	return 1;
}

alias:clearchat("cc")
CMD:clearchat(playerid, params[])
{
	ClearAllChat(playerid);
	return 1;
}

CMD:gps(playerid, params[])
{
	if(BusIndex[playerid] != 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are currently working as a bus driver!");
	if(DurringSweeping[playerid]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are currently working as a street sweeper!");
	//if(PlayerKargoVars[playerid][KargoStarted]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are currently working as a Cargo Driver!");

	if(AccountData[playerid][pFaction] == FACTION_EMS && AccountData[playerid][pDutyEms]) {
		Dialog_Show(playerid, GpsMenu, DIALOG_STYLE_LIST, ""TCRP"Nexus City "WHITE"- GPS Menu",
		"GPS Location\n"GRAY"Emergency Signal (EMS)", "Select", "Cancel");
	} else {
		ShowPlayerDialog(playerid, LokasiGps, DIALOG_STYLE_LIST, ""TCRP"Nexus City "WHITE"- Location",
		"Public Locations\
		\n"GRAY"Job Locations\
		\nHobby Locations\
		\n"GRAY"Shop Locations\
		\nCity ATMs\
		\n"GRAY"Public Garages\
		\nCity Trash Bins\
		\nNexus City Gas Station\
		\n"GRAY"Modshop Workshop\
		\nMy House\
		\nAvailable Houses\
		\nWorkshop\
		\n"RED"(Disable Checkpoint)\
		\n"RED"(Disable Share Location)", "Select", "Cancel");
	}
	return 1;
}

CMD:fixveh(playerid, params[])
{
    new vehicleid;
    if(sscanf(params, "d", vehicleid)) 
        return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/fixveh [vehicle id]");

    if(!IsValidVehicle(vehicleid)) 
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Invalid Vehicle ID!");

    new index = Vehicle_ReturnID(vehicleid);
    if(index == RETURN_INVALID_VEHICLE_ID) 
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Vehicle not found!");

    if(PlayerVehicle[index][pVehOwnerID] != AccountData[playerid][pID]) 
        return ShowTDN(playerid, NOTIFICATION_ERROR, "This vehicle is not yours!");

    if(AccountData[playerid][pMoney] < 5000)
        return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have enough money to repair the vehicle ($5,000)!");

    AccountData[playerid][ActivityTime] = 1;
    PlayerTextDrawSetString(playerid, ProgressBar[playerid][2], "REPAIRING VEHICLE");
    ShowProgressBar(playerid);

    isFixingVehicle[playerid] = 1; 
    FixVehicleTarget[playerid] = vehicleid;
    AccountData[playerid][FixVehTimer] = SetTimerEx("UsingFixVehicle", 1000, true, "i", playerid);

    ShowTDN(playerid, NOTIFICATION_INFO, "You are repairing the vehicle... wait 60 seconds.");

    return 1;
}

// ===== FORWARD & PUBLIC
forward UsingFixVehicle(playerid);
public UsingFixVehicle(playerid)
{
    if(!IsPlayerConnected(playerid))
    {
        KillTimer(AccountData[playerid][FixVehTimer]);
        AccountData[playerid][FixVehTimer] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);
        isFixingVehicle[playerid] = 0;
        return 0;
    }

    if(AccountData[playerid][ActivityTime] >= 60) 
    {
        KillTimer(AccountData[playerid][FixVehTimer]);
        AccountData[playerid][FixVehTimer] = -1;
        AccountData[playerid][ActivityTime] = 0;
        HideProgressBar(playerid);
        isFixingVehicle[playerid] = 0;

        new vehicleid = FixVehicleTarget[playerid];
        if(IsValidVehicle(vehicleid))
        {
            new index = Vehicle_ReturnID(vehicleid);
            if(index != RETURN_INVALID_VEHICLE_ID)
            {
                ValidRepairVehicle(vehicleid);

                if(PlayerVehicle[index][pVehEngineUpgrade] == 1)
                    SetValidVehicleHealth(vehicleid, 2000);
                else
                    SetValidVehicleHealth(vehicleid, 1000);

                if(PlayerVehicle[index][pVehBodyUpgrade] == 3)
                    PlayerVehicle[index][pVehBodyRepair] = 1000.0;

                TakeMoney(playerid, 5000);
                ShowTDN(playerid, NOTIFICATION_SUKSES, sprintf("Vehicle [VID: %d] [%s] successfully repaired! Cost: $5,000", vehicleid, GetVehicleName(vehicleid)));
            }
        }
    }
    else
    {
        AccountData[playerid][ActivityTime]++;
        static Float:progressvalue;
        progressvalue = AccountData[playerid][ActivityTime] * 110.0 / 60.0;
        PlayerTextDrawTextSize(playerid, ProgressBar[playerid][1], progressvalue, 3.0);
        PlayerTextDrawShow(playerid, ProgressBar[playerid][1]);
        return 0;
    }
    return 1;
}


CMD:fcrash(playerid, params[])
{
	SendClientMessageEx(playerid, X11_RED, "[AntiCheat]"YELLOW" %s(%d)"LIGHTGREY" has been kicked from the server for suspected Crasher.luac", ReturnName(playerid), playerid);
	SendStaffMessage(X11_TOMATO, "[AntiCheat]"YELLOW" %s(%d)"LIGHTGREY" has been kicked from the server for suspected Crasher.luac", ReturnName(playerid), playerid);
	KickEx(playerid);
	return 1;
}

CMD:xgun(playerid, params[])
{
	SendClientMessageEx(playerid, X11_RED, "[AntiCheat]"YELLOW" %s(%d)"LIGHTGREY" has been kicked from the server for suspected /xgun", ReturnName(playerid), playerid);
	SendStaffMessage(X11_TOMATO, "[AntiCheat]"YELLOW" %s(%d)"LIGHTGREY" has been kicked from the server for suspected /xgun", ReturnName(playerid), playerid);
	KickEx(playerid);
	return 1;
}

CMD:autowalk(playerid, params[])
{
	SendClientMessageEx(playerid, X11_RED, "[AntiCheat]"YELLOW" %s(%d)"LIGHTGREY" has been kicked from the server for suspected Autowalk.luac", ReturnName(playerid), playerid);
	SendStaffMessage(X11_TOMATO, "[AntiCheat]"YELLOW" %s(%d)"LIGHTGREY" has been kicked from the server for suspected Autowalk.luac", ReturnName(playerid), playerid);
	KickEx(playerid);
	return 1;
}

CMD:aotot(playerid, params[])
{
	SendClientMessageEx(playerid, X11_RED, "[AntiCheat]"YELLOW" %s(%d)"LIGHTGREY" has been kicked from the server for suspected aotot.luac", ReturnName(playerid), playerid);
	SendStaffMessage(X11_TOMATO, "[AntiCheat]"YELLOW" %s(%d)"LIGHTGREY" has been kicked from the server for suspected aotot.luac", ReturnName(playerid), playerid);
	KickEx(playerid);
	return 1;
}

CMD:pinmenu(playerid, params[])
{
	SendClientMessageEx(playerid, X11_RED, "[AntiCheat]"YELLOW" %s(%d)"LIGHTGREY" has been kicked from the server for suspected pin menu.luac", ReturnName(playerid), playerid);
	SendStaffMessage(X11_TOMATO, "[AntiCheat]"YELLOW" %s(%d)"LIGHTGREY" has been kicked from the server for suspected pin menu.luac", ReturnName(playerid), playerid);
	KickEx(playerid);
	return 1;
}

CMD:sion(playerid, params[])
{
	SendClientMessageEx(playerid, X11_RED, "[AntiCheat]"YELLOW" %s(%d)"LIGHTGREY" has been kicked from the server for suspected pin menu.luac", ReturnName(playerid), playerid);
	SendStaffMessage(X11_TOMATO, "[AntiCheat]"YELLOW" %s(%d)"LIGHTGREY" has been kicked from the server for suspected pin menu.luac", ReturnName(playerid), playerid);
	KickEx(playerid);
	return 1;
}

CMD:duplikat(playerid, params[])
{
	SendClientMessageEx(playerid, X11_RED, "[AntiCheat]"YELLOW" %s(%d)"LIGHTGREY" has been kicked from the server for suspected pin menu.luac", ReturnName(playerid), playerid);
	SendStaffMessage(X11_TOMATO, "[AntiCheat]"YELLOW" %s(%d)"LIGHTGREY" has been kicked from the server for suspected pin menu.luac", ReturnName(playerid), playerid);
	KickEx(playerid);
	return 1;
}