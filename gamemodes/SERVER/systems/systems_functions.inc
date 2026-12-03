/*stock*/
forward CheckCharacters(playerid);
public CheckCharacters(playerid)
{
	new query[256];
	mysql_format(g_SQL, query, sizeof(query), "SELECT Char_Name, Char_Skin FROM player_characters WHERE Char_UCP= '%s' LIMIT %d;", AccountData[playerid][pUCP], MAX_CHARS + AccountData[playerid][pExtraChar]);
	mysql_tquery(g_SQL, query, "LoadCharacter", "d", playerid);
	return 1;
}

forward LoadCharacter(playerid);
public LoadCharacter(playerid)
{
	for(new x = 0; x < MAX_CHARS; x ++)
	{
		PlayerChar[playerid][x][0] = EOS;
	}
	for(new x = 0; x < cache_num_rows(); x ++)
	{
		cache_get_value_name(x, "Char_Name", PlayerChar[playerid][x]);
		cache_get_value_name_int(x, "Char_Skin", CharSkin[playerid][x]);
		printf("DEBUG: loaded charakter %d, name %s, skin: %d", x, PlayerChar[playerid][x], CharSkin[playerid][x]);
	}
	ShowMenuKarakterlist(playerid);
	return 1;
}

/*ShowCharacterList(playerid)
{
	new frmtname[256], count, strgbg[128];
	for (new i = 0; i < MAX_CHARS; i++) if (PlayerChar[playerid][i][0] != EOS)
	{
		format(strgbg, sizeof(strgbg), ""WHITE"%s\n", PlayerChar[playerid][i]);
		strcat(frmtname, strgbg);
		count++;
	}
	if (count < MAX_CHARS)	
		strcat(frmtname, ""GREEN"+ New Character");
	ShowPlayerDialog(playerid, DIALOG_CHARLIST, DIALOG_STYLE_LIST, ""TCRP"Nexus City "WHITE"- Character List", frmtname, "Select", "Exit");
	return 1;
}*/

forward DoubleUCPChecker(playerid);
public DoubleUCPChecker(playerid)
{
    for (new p = 0, maxp = GetPlayerPoolSize(); p < maxp; p ++) 
	{
		if (p != playerid && AccountData[p][IsLoggedIn] == true) 
		{
			if(!strcmp(AccountData[p][pUCP], AccountData[playerid][pUCP], true))
			{
				SendClientMessageEx(playerid, -1, "[Anti-Double Login] UCP %s is already in the server on another platform!", AccountData[playerid][pUCP]);
				KickEx(playerid);
				return 0;
			}
		}
	}
	return 1;
}

/*functions*/
forward CheckPlayerUCP(playerid, rcc);
public CheckPlayerUCP(playerid, rcc)
{
    if(rcc != g_RaceCheck[playerid]) return KickEx(playerid);
    DoubleUCPChecker(playerid);

    for(new i = 0; i < 4; i++) PlayerTextDrawShow(playerid, LogoHappy[playerid][i]);

    new frmxtdialog[255];
    
    new Cache:ucpCache = cache_save(); 

    if(cache_num_rows())
    {
        cache_get_field_content(0, "password", AccountData[playerid][pPassword], 65);
        cache_get_field_content(0, "salt", AccountData[playerid][pSalt], 65);

        if(cache_is_valid(ucpCache))
        {
            cache_delete(ucpCache);
            printf("[UCP] Cache ID successfully deleted.");
        }
        else
        {
            printf("[UCP] Cache ID is invalid or already deleted.");
        }

        if(!Blacklist_Check(playerid, "name", AccountData[playerid][pUCP])) 
        {
            if(AccountData[playerid][pPassword] < 1)
            {
                format(frmxtdialog, sizeof(frmxtdialog), ""WHITE"Welcome to "TCRP"Nexus City\n"WHITE"This UCP is already registered!\nUCP Name: "LIGHTGREEN"%s\
                \n"WHITE"Version: "TCRP""TEXT_GAMEMODE"\n"YELLOW"(Please create your new password below):", AccountData[playerid][pUCP]);
                ShowPlayerDialog(playerid, DIALOG_REGISTER, DIALOG_STYLE_PASSWORD, ""TCRP"Nexus City "WHITE"- Create Password", frmxtdialog, "Input", "Exit");
            }
            else if(AccountData[playerid][pPassword] > 10)
            {
                format(frmxtdialog, sizeof(frmxtdialog), ""WHITE"Welcome to "TCRP"Nexus City\n"WHITE"This UCP is already registered!\nUCP Name: "LIGHTGREEN"%s\
                \n"WHITE"Version: "TCRP""TEXT_GAMEMODE"\n"YELLOW"(Please enter your password correctly to login):", AccountData[playerid][pUCP]);
                ShowPlayerDialog(playerid, DIALOG_LOGIN, DIALOG_STYLE_PASSWORD, "UCP - Login", frmxtdialog, "Input", "Exit");
            }
        }
    }
    else
    {
        if(cache_is_valid(ucpCache))
        {
            cache_delete(ucpCache);
            printf("[UCP] Cache ID successfully deleted (no data).");
        }

        new insquery[128];
        mysql_format(g_SQL, insquery, sizeof(insquery), "INSERT INTO `playerucp` (`ucp`) VALUES ('%e')", AccountData[playerid][pUCP]);
        mysql_tquery(g_SQL, insquery);

        format(frmxtdialog, sizeof(frmxtdialog), ""WHITE"Welcome to "TCRP"Nexus City\n"WHITE"New UCP registered!\nUCP Name: "LIGHTGREEN"%s\
        \n"WHITE"Version: "TCRP""TEXT_GAMEMODE"\n"YELLOW"(Please create your new password below):", AccountData[playerid][pUCP]);
        ShowPlayerDialog(playerid, DIALOG_REGISTER, DIALOG_STYLE_PASSWORD, ""TCRP"Nexus City "WHITE"- Create Password", frmxtdialog, "Input", "Exit");
    }
    return 1;
}
forward LoginTimerDelay(playerid);
public LoginTimerDelay(playerid)
{
	KillTimer(LoginTimer[playerid]);
	SendClientMessage(playerid, 0xFFFF00AA, "[i] You have been kicked from the server for taking too long to enter your password!");
	KickEx(playerid);
	return 1;
}

forward CheckBanUCP(playerid);
public CheckBanUCP(playerid)
{
	if(cache_num_rows())
	{
		new Reason[40], PlayerName[24], BannedName[24];
	    new banTime_Int, banDate, banIP[16];
		cache_get_value_name(0, "name", BannedName);
		cache_get_value_name(0, "admin", PlayerName);
		cache_get_value_name(0, "reason", Reason);
		cache_get_value_name(0, "ip", banIP);
		cache_get_value_name_int(0, "ban_expire", banTime_Int);
		cache_get_value_name_int(0, "ban_date", banDate);

		new currentTime = gettime();
        if(banTime_Int != 0 && banTime_Int <= currentTime) // Unban the player.
		{
			new query[248];
			mysql_format(g_SQL, query, sizeof(query), "DELETE FROM player_bans WHERE name = '%s'", AccountData[playerid][pUCP]);
			mysql_tquery(g_SQL, query);
				
			SendClientMessageEx(playerid, X11_DEEPSKYBLUE1, "[i]"WHITE" Welcome back to the City, It's been %s since you were Banned.", ReturnTimelapse(banTime_Int, gettime()));
		}
		else
		{
			new query[248], PlayerIP[16], strgbg[712];
  			mysql_format(g_SQL, query, sizeof query, "UPDATE `player_bans` SET `last_activity_timestamp` = '%d' WHERE `name` = '%s'", gettime(), AccountData[playerid][pUCP]);
			mysql_tquery(g_SQL, query);
				
			AccountData[playerid][IsLoggedIn] = false;
			printf("[BANNED INFO]: Ban Getting Called on %s", AccountData[playerid][pUCP]);
			GetPlayerIp(playerid, PlayerIP, sizeof(PlayerIP));
			
			if(banTime_Int == 0)
			{
				format(strgbg, sizeof(strgbg), ""WHITE"Your UCP is blocked from Nexus City!\n\nBased on information:\n"YELLOW"UCP Name:"WHITE" %s\n"YELLOW"IP Address:"WHITE" %s\n"YELLOW"Admin On Duty:"WHITE" %s\n"YELLOW"Ban Date: "WHITE"%s\n"YELLOW"Reason:"WHITE" %s\n"YELLOW"Ban Duration: "WHITE"Permanent\
				\n\n"VERONA_G"REMEMBER:"WHITE" If you want to play again and not repeat it, join Discord: "YELLOW"dsc.gg/NexusCityroleplay"WHITE" then select channel #req-unbanned", BannedName, PlayerIP, PlayerName, ReturnDate(banDate), Reason);
				ShowPlayerDialog(playerid, DIALOG_DISPLAYBANNED, DIALOG_STYLE_MSGBOX, ""TCRP"Nexus City "WHITE"- UCP Blocked", strgbg, "Exit", "");
			}
			else
			{
				format(strgbg, sizeof(strgbg), ""WHITE"Your UCP is blocked from Nexus City!\n\nBased on information:\n"YELLOW"UCP Name:"WHITE" %s\n"YELLOW"IP Address:"WHITE" %s\n"YELLOW"Admin On Duty:"WHITE" %s\n"YELLOW"Ban Date: "WHITE"%s\n"YELLOW"Reason:"WHITE" %s\n"YELLOW"Ban Duration: "WHITE"%s\
				\n\n"VERONA_G"REMEMBER:"WHITE" If you want to play again and not repeat it, join Discord: "YELLOW"dsc.gg/NexusCityroleplay"WHITE" then select channel #req-unbanned", BannedName, PlayerIP, PlayerName, ReturnDate(banDate), Reason, RemainingTimelapse(banTime_Int));
				ShowPlayerDialog(playerid, DIALOG_DISPLAYBANNED, DIALOG_STYLE_MSGBOX, ""TCRP"Nexus City "WHITE"- UCP Blocked", strgbg, "Exit", "");
			}
  		}
	}
	return 1;
}

JavaTR: LoadPlayerData(playerid)
{	
	cache_get_value_name_int(0, "pID", AccountData[playerid][pID]);
	cache_get_value_name(0, "Char_UCP", AccountData[playerid][pUCP], 64);
	cache_get_value_name(0, "Char_Name", AccountData[playerid][pName]);
	cache_get_value_name(0, "Char_AdminName", AccountData[playerid][pAdminname]);
	cache_get_value_name(0, "Char_Origin", AccountData[playerid][pOrigin]);
	cache_get_value_name(0, "Char_IP", AccountData[playerid][pIP]);
	cache_get_value_name_int(0, "Char_Admin", AccountData[playerid][pAdmin]);

	//the star
	cache_get_value_name_int(0, "Char_TheStars", AccountData[playerid][pTheStars]);
	cache_get_value_name_int(0, "Char_TheStarsTime", AccountData[playerid][pTheStarsTime]);

	//handlegoodside && handlebadside
	cache_get_value_name_int(0, "Char_HandleGoodside", AccountData[playerid][pHandleGoodside]);
	cache_get_value_name_int(0, "Char_HandleBadside", AccountData[playerid][pHandleBadside]);

	cache_get_value_name_int(0, "Char_HandleBanned", AccountData[playerid][pHandleBanned]);

	//admin girl
	cache_get_value_name_int(0, "Char_AdminGirl", AccountData[playerid][pAdminGirl]);

	cache_get_value_name_int(0, "Char_AdminToggle", AccountData[playerid][pTogAC]);
	cache_get_value_name_int(0, "Char_AdminPoint", AccountData[playerid][aReceivedReports]);
	cache_get_value_name_int(0, "Char_Spy", AccountData[playerid][pTogSpy]);
	cache_get_value_name_int(0, "Char_Level", AccountData[playerid][pLevel]);
	cache_get_value_name_int(0, "Char_LevelUp", AccountData[playerid][pLevelUp]);
	cache_get_value_name_int(0, "Char_Vip", AccountData[playerid][pVip]);
	cache_get_value_name_int(0, "Char_VipTime", AccountData[playerid][pVipTime]);
	cache_get_value_name_int(0, "Char_Slotveh", AccountData[playerid][pExtraVehSlot]);
	cache_get_value_name_int(0, "Char_SlotHouse", AccountData[playerid][pHouseSlot]);
	cache_get_value_name(0, "Char_RegisterDate", AccountData[playerid][pRegDate]);
	cache_get_value_name(0, "Char_LastLogin", AccountData[playerid][pLastLogin]);
	cache_get_value_name_int(0, "Char_Money", AccountData[playerid][pMoney]);
	cache_get_value_name_int(0, "Char_RedMoney", AccountData[playerid][pRedMoney]);
	cache_get_value_name_int(0, "Char_BankMoney", AccountData[playerid][pBankMoney]);
	cache_get_value_name_int(0, "Char_Gopay", AccountData[playerid][pSaldoGopay]);
	cache_get_value_name_int(0, "Char_BankRek", AccountData[playerid][pBankRek]);

	cache_get_value_name(0, "Char_PhoneNum", AccountData[playerid][pPhone]);
	cache_get_value_name_int(0, "Char_Hours", AccountData[playerid][pHours]);
	cache_get_value_name_int(0, "Char_Minutes", AccountData[playerid][pMinutes]);
	cache_get_value_name_int(0, "Char_Seconds", AccountData[playerid][pSeconds]);
	cache_get_value_name_int(0, "Char_Payday", AccountData[playerid][pPaycheck]);
	cache_get_value_name_int(0, "Char_Skin", AccountData[playerid][pSkin]);
	cache_get_value_name_int(0, "Char_Gender", AccountData[playerid][pGender]);
	cache_get_value_name(0, "Char_Age", AccountData[playerid][pAge]);
	cache_get_value_name_int(0, "Char_BodyHeight", AccountData[playerid][pTinggiBadan]);	
	cache_get_value_name_int(0, "Char_BodyWeight", AccountData[playerid][pBeratBadan]);	
	cache_get_value_name_int(0, "Char_InDoor", AccountData[playerid][pInDoor]);
	cache_get_value_name_int(0, "Char_InHouse", AccountData[playerid][pInHouse]);
	cache_get_value_name_int(0, "Char_InRusun", AccountData[playerid][pInRusun]);
	cache_get_value_name_int(0, "Char_InBiz", AccountData[playerid][pInBiz]);
	cache_get_value_name_int(0, "Char_InFamily", AccountData[playerid][pInFamily]);
	cache_get_value_name_float(0, "Char_Render", AccountData[playerid][pMapSettings]);
	cache_get_value_name_int(0, "Char_RenderValue", AccountData[playerid][pMapRender]);
	cache_get_value_name_float(0, "Char_PosX", AccountData[playerid][pPosX]);
	cache_get_value_name_float(0, "Char_PosY", AccountData[playerid][pPosY]);
	cache_get_value_name_float(0, "Char_PosZ", AccountData[playerid][pPosZ]);
	cache_get_value_name_float(0, "Char_PosA", AccountData[playerid][pPosA]);
	cache_get_value_name_int(0, "Char_IntID", AccountData[playerid][pInt]);
	cache_get_value_name_int(0, "Char_WID", AccountData[playerid][pWorld]);
	cache_get_value_name_float(0, "Char_Health", AccountData[playerid][pHealth]);
	if(AccountData[playerid][pHealth] < 0.0 || AccountData[playerid][pHealth] > 100.0) AccountData[playerid][pHealth] = 100.0;

	cache_get_value_name_float(0, "Char_Armour", AccountData[playerid][pArmour]);
	cache_get_value_name_int(0, "Char_Hunger", AccountData[playerid][pHunger]);
	cache_get_value_name_int(0, "Char_Thirst", AccountData[playerid][pThirst]);
	cache_get_value_name_int(0, "Char_Stress", AccountData[playerid][pStress]);
	cache_get_value_name_int(0, "Char_KnockDown", AccountData[playerid][pInjured]);
	cache_get_value_name_int(0, "Char_OnDuty", AccountData[playerid][pOnDuty]);
	cache_get_value_name_int(0, "Char_Faction", AccountData[playerid][pFaction]);
	cache_get_value_name_int(0, "Char_FactionRank", AccountData[playerid][pFactionRank]);
	cache_get_value_name_int(0, "Char_Family", AccountData[playerid][pFamily]);
	cache_get_value_name_int(0, "Char_FamilyRank", AccountData[playerid][pFamilyRank]);
	cache_get_value_name_int(0, "Char_Jail", AccountData[playerid][pJail]);
	cache_get_value_name_int(0, "Char_JailTime", AccountData[playerid][pJailTime]);
	cache_get_value_name(0, "Char_JailReason", AccountData[playerid][pJailReason]);
	cache_get_value_name(0, "Char_JailBy", AccountData[playerid][pJailBy]);
	cache_get_value_name_int(0, "Char_Arrest", AccountData[playerid][pArrest]);
	cache_get_value_name_int(0, "Char_ArrestTime", AccountData[playerid][pArrestTime]);
	cache_get_value_name_int(0, "Char_AskTime", AccountData[playerid][pAskTime]);
	cache_get_value_name_int(0, "Char_Warn", AccountData[playerid][pWarn]);
	cache_get_value_name_int(0, "Char_Job", AccountData[playerid][pJob]);
	cache_get_value_name_int(0, "Char_MowerTime", AccountData[playerid][pMowerTime]);
	cache_get_value_name_int(0, "Char_Helmet", AccountData[playerid][pHelmet]);
	cache_get_value_name_int(0, "Char_TogPM", AccountData[playerid][pTogPM]);
	cache_get_value_name_int(0, "Char_TogGlobal", AccountData[playerid][pTogGlobal]);
	
	forex(i, 13)
	{
		new zquery[256];
		format(zquery, sizeof(zquery), "Gun%d", i + 1);
		cache_get_value_name_int(0, zquery, AccountData[playerid][pGuns][i]);

		format(zquery, sizeof(zquery), "Ammo%d", i + 1);
		cache_get_value_name_int(0, zquery, AccountData[playerid][pAmmo][i]);
	}
	cache_get_value_name_int(0, "Char_Head", AccountData[playerid][pHead]);
	cache_get_value_name_int(0, "Char_Stomach", AccountData[playerid][pPerut]);
	cache_get_value_name_int(0, "Char_LeftArm", AccountData[playerid][pLHand]);
	cache_get_value_name_int(0, "Char_RightArm", AccountData[playerid][pRHand]);
	cache_get_value_name_int(0, "Char_LeftFoot", AccountData[playerid][pLFoot]);
	cache_get_value_name_int(0, "Char_RightFoot", AccountData[playerid][pRFoot]);
	cache_get_value_name_float(0, "Char_BackpackWeight", AccountData[playerid][pBeratItem]);
	cache_get_value_name_float(0, "Char_RusunStorage", AccountData[playerid][pRusunCapacity]);
	cache_get_value_name_float(0, "Char_GudangStorage", AccountData[playerid][pGudangCapacity]);
	cache_get_value_name_int(0, "Char_DCTime", AccountData[playerid][LastSpawn]);
	cache_get_value_name_int(0, "Char_HasRusunID", AccountData[playerid][pOwnedRusun]);
	cache_get_value_name_int(0, "Char_SimA", AccountData[playerid][pSimA]);
	cache_get_value_name_int(0, "Char_SimB", AccountData[playerid][pSimB]);
	cache_get_value_name_int(0, "Char_SimC", AccountData[playerid][pSimC]);
	cache_get_value_name_int(0, "Char_SimATime", AccountData[playerid][pSimATime]);
	cache_get_value_name_int(0, "Char_SimBTime", AccountData[playerid][pSimBTime]);
	cache_get_value_name_int(0, "Char_SimCTime", AccountData[playerid][pSimCTime]);
	cache_get_value_name_int(0, "Char_WeaponLic", AccountData[playerid][pGunLic]);
	cache_get_value_name_int(0, "Char_WeaponLicTime", AccountData[playerid][pGunLicTime]);
	cache_get_value_name_int(0, "Char_HuntingLic", AccountData[playerid][pHuntingLic]);
	cache_get_value_name_int(0, "Char_HuntingLicTime", AccountData[playerid][pHuntingLicTime]);
	cache_get_value_name_int(0, "Char_Earphone", AccountData[playerid][pEarphone]);
	cache_get_value_name_int(0, "Char_Radio", AccountData[playerid][pRadio]);
	cache_get_value_name_int(0, "Char_KnockTime", AccountData[playerid][pInjuredTime]);
	cache_get_value_name_int(0, "Char_Ktp", AccountData[playerid][Ktp]);
	cache_get_value_name_int(0, "Char_KtpTime", AccountData[playerid][pKtpTime]);
	cache_get_value_name_int(0, "Char_HasGudangID", AccountData[playerid][pHasGudangID]);
	cache_get_value_name_int(0, "Char_GudangRentTime", AccountData[playerid][pGudangRentTime]);
	cache_get_value_name_int(0, "Char_DownloadWhatsapp", AccountData[playerid][DownloadWhatsapp]);
	cache_get_value_name_int(0, "Char_DownloadGojek", AccountData[playerid][DownloadGojek]);
	cache_get_value_name_int(0, "Char_DownloadSpotify", AccountData[playerid][DownloadSpotify]);
	cache_get_value_name_int(0, "Char_DownloadTwitter", AccountData[playerid][DownloadTwitter]);

	cache_get_value_name_int(0, "Char_VehPara", AccountData[playerid][pOwnPara]);


	cache_get_value_name_int(0, "Char_MaskID", AccountData[playerid][pMaskID]);
	cache_get_value_name_int(0, "Char_Uniform", AccountData[playerid][pUniform]);
	cache_get_value_name_int(0, "Char_UsingUniform", AccountData[playerid][pUsingUniform]);
	cache_get_value_name_int(0, "Char_DutyPD", AccountData[playerid][pDutyPD]);
	cache_get_value_name_int(0, "Char_DutyPemerintah", AccountData[playerid][pDutyPemerintah]);
	cache_get_value_name_int(0, "Char_DutyEms", AccountData[playerid][pDutyEms]);
	cache_get_value_name_int(0, "Char_DutyBengkel", AccountData[playerid][pDutyBengkel]);
	cache_get_value_name_int(0, "Char_DutyPedagang", AccountData[playerid][pDutyPedagang]);
	cache_get_value_name_int(0, "Char_DutyTrans", AccountData[playerid][pDutyTrans]);
	cache_get_value_name_int(0, "Char_Kompensasi", AccountData[playerid][pKompensasi]);
	cache_get_value_name_int(0, "Char_AdminHide", AccountData[playerid][pAdminHide]);
	cache_get_value_name_int(0, "Char_OwnedHouse", AccountData[playerid][pOwnedHouse]);
	cache_get_value_name_int(0, "Char_TogAutoEngine", AccountData[playerid][pTogAutoEngine]);
	cache_get_value_name_int(0, "Char_DelayTrashmaster", AccountData[playerid][pTrashmasterDelay]);
	cache_get_value_name_int(0, "Char_ClaimSP", AccountData[playerid][pClaimStarterpack]);
	cache_get_value_name_int(0, "Char_OnlineTimer", AccountData[playerid][OnlineTimer]);

	cache_get_value_name_int(0, "Char_BenefitGirl", AccountData[playerid][pBenefitGirl]);

	cache_get_value_name_int(0, "Char_Booster1", AccountData[playerid][pBenefitBooster1]);
	cache_get_value_name_int(0, "Char_Booster2", AccountData[playerid][pBenefitBooster2]);
	
	cache_get_value_name_int(0, "Char_SKS", AccountData[playerid][pSKS]);
	cache_get_value_name_int(0, "Char_SKSTime", AccountData[playerid][pSKSTime]);
	cache_get_value_name(0, "Char_SKSNameDoc", AccountData[playerid][pSKSNameDoc]);
	cache_get_value_name(0, "Char_SKSRankDoc", AccountData[playerid][pSKSRankDoc]);
	cache_get_value_name(0, "Char_SKSReason", AccountData[playerid][pSKSReason]);
	cache_get_value_name_int(0, "Char_SKCK", AccountData[playerid][pSKCK]);
	cache_get_value_name_int(0, "Char_SKCKTime", AccountData[playerid][pSKCKTime]);
	cache_get_value_name(0, "Char_SKCKNamePol", AccountData[playerid][pSKCKNamePol]);
	cache_get_value_name(0, "Char_SKCKRankPol", AccountData[playerid][pSKCKRankPol]);
	cache_get_value_name(0, "Char_SKCKReason", AccountData[playerid][pSKCKReason]);

	cache_get_value_name_int(0, "Char_BPJS", AccountData[playerid][pBPJS]);
	cache_get_value_name_int(0, "Char_BPJSTime", AccountData[playerid][pBPJSTime]);
	cache_get_value_name(0, "Char_BPJSLevel", AccountData[playerid][pBPJSLevel]);

	cache_get_value_name(0, "Char_VipName", AccountData[playerid][pVipNameCustom]);
	cache_get_value_name(0, "Char_CallRingtone", AccountData[playerid][phoneCallRingtone]);

	cache_get_value_name(0, "Char_TwitterPassword", AccountData[playerid][TwitterPassword]);
	cache_get_value_name(0, "Char_TwitterName", AccountData[playerid][TwitterName]);
	cache_get_value_name_int(0, "Char_Twitter", AccountData[playerid][Twitter]);

	cache_get_value_name_int(0, "Char_Spotify", AccountData[playerid][Spotify]);
	cache_get_value_name(0, "Char_SpotifyName", AccountData[playerid][SpotifyName]);
	cache_get_value_name(0, "Char_SpotifyPassword", AccountData[playerid][SpotifyPassword]);

	cache_get_value_name_int(0, "Char_FriendHouse", AccountData[playerid][pFriendHouseID]);
	cache_get_value_name_int(0, "Char_SweeperDelay", AccountData[playerid][pSweeperTime]);
	cache_get_value_name_int(0, "Char_DeliveryDelay", AccountData[playerid][pDeliveryTime]);
	cache_get_value_name_int(0, "Char_ForkliftDelay", AccountData[playerid][pForkliftTime]);
	cache_get_value_name_int(0, "Char_XmasGift", AccountData[playerid][pXmasTime]);
	cache_get_value_name_int(0, "Char_SKWB", AccountData[playerid][pSKWB]);
	cache_get_value_name_int(0, "Char_SKWBTime", AccountData[playerid][pSKWBTime]);
	cache_get_value_name_int(0, "Char_NotifStyle", AccountData[playerid][pStyleNotif]);
	cache_get_value_name_int(0, "Char_AirplaneMode", AccountData[playerid][phoneAirplaneMode]);
	cache_get_value_name_int(0, "Char_HUDMode", AccountData[playerid][pHUDMode]);
	cache_get_value_name_int(0, "workshop", AccountData[playerid][pWorkshop]);
	cache_get_value_name_int(0, "workshoprank", AccountData[playerid][pWorkshopRank]);
	
	for (new i; i < 17; i++)
	{
		WeaponSettings[playerid][i][Position][0] = -0.116;
		WeaponSettings[playerid][i][Position][1] = 0.189;
		WeaponSettings[playerid][i][Position][2] = 0.088;
		WeaponSettings[playerid][i][Position][3] = 0.0;
		WeaponSettings[playerid][i][Position][4] = 44.5;
		WeaponSettings[playerid][i][Position][5] = 0.0;
		WeaponSettings[playerid][i][Bone] = 1;
		WeaponSettings[playerid][i][Hidden] = false;
	}

	if(!AccountData[playerid][pMaskID])
		AccountData[playerid][pMaskID] = random(90000) + 10000;
	
	AccountData[playerid][IsLoggedIn] = true;
	SelectCharIndex[playerid] = -1;
	AccountData[playerid][pACTime] = gettime() + 5;
	// EnablePlayerCameraTarget(playerid, true);

	new cQuery[1048];
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "SELECT * FROM `inventory` WHERE `ID`=%d", AccountData[playerid][pID]);
	mysql_tquery(g_SQL, cQuery, "LoadPlayerInventory", "d", playerid);
	
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "SELECT * FROM `weaponsettings` WHERE `Owner`=%d", AccountData[playerid][pID]);
	mysql_tquery(g_SQL, cQuery, "OnWeaponsLoaded", "d", playerid);

	mysql_format(g_SQL, cQuery, sizeof(cQuery), "SELECT * FROM `contacts` WHERE `ID`=%d AND `contactOwner`=%d", AccountData[playerid][pID], AccountData[playerid][pID]);
	mysql_tquery(g_SQL, cQuery, "LoadPlayerContact", "d", playerid);

	mysql_format(g_SQL, cQuery, sizeof(cQuery), "SELECT * FROM `blacklist_players` WHERE `PID` = %d", AccountData[playerid][pID]);
	mysql_tquery(g_SQL, cQuery, "LoadBlacklistInfo", "d", playerid);

	mysql_format(g_SQL, cQuery, sizeof(cQuery), "SELECT * FROM `toys` WHERE `Owner` = '%s' LIMIT 1", AccountData[playerid][pName]);
	mysql_tquery(g_SQL, cQuery, "LoadPlayerToys", "d", playerid);

	mysql_format(g_SQL, cQuery, sizeof(cQuery), "SELECT * FROM `toys_axp` WHERE `Owner` = '%s' LIMIT 1", AccountData[playerid][pName]);
	mysql_tquery(g_SQL, cQuery, "LoadPlayerToysAxp", "d", playerid);

	mysql_format(g_SQL, cQuery, sizeof(cQuery), "SELECT * FROM `dragon_toys` WHERE `Owner` = '%s' LIMIT 1", AccountData[playerid][pName]);
	mysql_tquery(g_SQL, cQuery, "LoadPlayerDragonToys", "d", playerid);

	mysql_format(g_SQL, cQuery, sizeof(cQuery), "SELECT * FROM `sonic_toys` WHERE `Owner` = '%s' LIMIT 1", AccountData[playerid][pName]);
	mysql_tquery(g_SQL, cQuery, "LoadPlayerSonicToys", "d", playerid);

	mysql_format(g_SQL, cQuery, sizeof(cQuery), "SELECT * FROM `grinch_toys` WHERE `Owner` = '%s' LIMIT 1", AccountData[playerid][pName]);
	mysql_tquery(g_SQL, cQuery, "LoadPlayerGrinchToys", "d", playerid);

	mysql_format(g_SQL, cQuery, sizeof(cQuery), "SELECT * FROM `ghost_toys` WHERE `Owner` = '%s' LIMIT 1", AccountData[playerid][pName]);
	mysql_tquery(g_SQL, cQuery, "LoadPlayerGhostToys", "d", playerid);

	if(gettime() > AccountData[playerid][LastSpawn])
	{
		if(AccountData[playerid][pInjured])
		{
			ResetVariableSpawn(playerid);

			Warning(playerid, ""RED"INFO:"WHITE" You were previously unconscious and didn't wake up for 15 minutes. You are in a Coma");
			Warning(playerid, "All items in your bag have been lost because you experienced a Coma.");

			GameTextForPlayer(playerid, "~w~YOU ARE~r~ IN A COMA!", 8000, 4);
			
			SetPlayerHealthEx(playerid, 100.0);
			AccountData[playerid][pInjured] = 0;
			AccountData[playerid][pInjuredTime] = 0;
			Inventory_Clear(playerid);
			
			/*ShowPlayerDialog(playerid, DIALOG_SELECT_SPAWNEXPIRED, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Select Spawn Location",
			"Spawn Point\tDetail\tLocation\
			\nInternational Airport\tYou will spawn at the airport\tLos Santos\
			\nLast Exit\tYou will spawn at Last Exit\tOcean Docs\
			\nLas Venturas Airport\tYou will spawn at the airport\tLas Venturas\
			\nCarnaval\tYou will spawn at the carnival ride\tSanta Maria Beach\
			\nHouse\tYou will spawn in front of your house\t-\
			\nApartment\tYou will spawn in front of your rented motel\t-", "Select", "");*/
			ShowSpawnTextdraws(playerid);

			SetSpawnInfo(playerid, NO_TEAM, AccountData[playerid][pSkin], AccountData[playerid][pPosX], AccountData[playerid][pPosY], AccountData[playerid][pPosZ], AccountData[playerid][pPosA], 0, 0, 0, 0, 0, 0);
			SpawnPlayer(playerid);
			Streamer_UpdateEx(playerid, AccountData[playerid][pPosX], AccountData[playerid][pPosY], AccountData[playerid][pPosZ]);
			SetPlayerVirtualWorldEx(playerid, AccountData[playerid][pWorld]);
			SetPlayerInteriorEx(playerid, AccountData[playerid][pInt]);
			AccountData[playerid][playerClickSpawn] = 0;
		}
		else if(AccountData[playerid][pArrest] > 0)
		{
			SetPlayerArrest(playerid, AccountData[playerid][pArrest]);
			AccountData[playerid][playerClickSpawn] = 1;
		}
		else if(AccountData[playerid][pJail] > 0)
		{
			SpawnPlayerInJail(playerid);
			AccountData[playerid][playerClickSpawn] = 1;
		}
		else
		{
			Info(playerid, "Your last exit time has expired (1 hour). Please choose to Respawn.");

			ResetVariableSpawn(playerid);
			/*ShowPlayerDialog(playerid, DIALOG_SELECT_SPAWNEXPIRED, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Select Spawn Location",
			"Spawn Point\tDetail\tLocation\
			\nInternational Airport\tYou will spawn at the airport\tLos Santos\
			\nLast Exit\tYou will spawn at Last Exit\tOcean Docs\
			\nLas Venturas Airport\tYou will spawn at the airport\tLas Venturas\
			\nCarnaval\tYou will spawn at the carnival ride\tSanta Maria Beach\
			\nHouse\tYou will spawn in front of your house\t-\
			\nApartment\tYou will spawn in front of your rented motel\t-", "Select", "");*/
			ShowSpawnTextdraws(playerid);

			SetSpawnInfo(playerid, NO_TEAM, AccountData[playerid][pSkin], AccountData[playerid][pPosX], AccountData[playerid][pPosY], AccountData[playerid][pPosZ], AccountData[playerid][pPosA], 0, 0, 0, 0, 0, 0);
			SpawnPlayer(playerid);
			Streamer_UpdateEx(playerid, AccountData[playerid][pPosX], AccountData[playerid][pPosY], AccountData[playerid][pPosZ]);
			SetPlayerVirtualWorldEx(playerid, AccountData[playerid][pWorld]);
			SetPlayerInteriorEx(playerid, AccountData[playerid][pInt]);
			AccountData[playerid][playerClickSpawn] = 0;
			//SetPVarInt(playerid, "SpawnExpired", 0);
		}
	}
	else if(AccountData[playerid][pArrest] > 0)
	{
		SetPlayerArrest(playerid, AccountData[playerid][pArrest]);
		AccountData[playerid][playerClickSpawn] = 1;
	}
	else if(AccountData[playerid][pJail] > 0)
	{
		SpawnPlayerInJail(playerid);
		AccountData[playerid][playerClickSpawn] = 1;
	}
	else
	{
		HideSpawnTextdraws(playerid);
		AccountData[playerid][pPosX] = AccountData[playerid][pPosX];
		AccountData[playerid][pPosY] = AccountData[playerid][pPosY];
		AccountData[playerid][pPosZ] = AccountData[playerid][pPosZ];
		AccountData[playerid][pPosA] = AccountData[playerid][pPosA];
		SetPlayerVirtualWorldEx(playerid, AccountData[playerid][pWorld]);
		SetPlayerInteriorEx(playerid, AccountData[playerid][pInt]);
		AccountData[playerid][playerClickSpawn] = 1;
		//SetPVarInt(playerid, "SpawnExpired", 1);
	}

	/*if(gettime() > AccountData[playerid][LastSpawn])
	{
		if(AccountData[playerid][pInjured])
		{
			HideSpawnTextdraws(playerid);
			AccountData[playerid][pPosX] = AccountData[playerid][pPosX];
			AccountData[playerid][pPosY] = AccountData[playerid][pPosY];
			AccountData[playerid][pPosZ] = AccountData[playerid][pPosZ];
			AccountData[playerid][pPosA] = AccountData[playerid][pPosA];
			SetPlayerVirtualWorldEx(playerid, AccountData[playerid][pWorld]);
			SetPlayerInteriorEx(playerid, AccountData[playerid][pInt]);
			AccountData[playerid][playerClickSpawn] = 1;
			// SetPVarInt(playerid, "SpawnExpired", 1);
		}
		else if(AccountData[playerid][pArrest] > 0)
		{
			SetPlayerArrest(playerid, AccountData[playerid][pArrest]);
			AccountData[playerid][playerClickSpawn] = 1;
		}
		else if(AccountData[playerid][pJail] > 0)
		{
			SpawnPlayerInJail(playerid);
			AccountData[playerid][playerClickSpawn] = 1;
		}
		else
		{
			Info(playerid, "Your last exit time has expired (1 hour). Please choose to Respawn.");
			ResetVariableSpawn(playerid);
			ShowPlayerDialog(playerid, DIALOG_SELECT_SPAWNEXPIRED, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Select Spawn Location",
			"Spawn Point\tDetail\tLocation\
			\nInternational Airport\tYou will spawn at the airport\tLos Santos\
			\nMerak Port\tYou will spawn at the port\tOcean Docs\
			\nLas Venturas Airport\tYou will spawn at the airport\tLas Venturas\
			\nCarnaval\tYou will spawn at the carnival ride\tSanta Maria Beach\
			\nHouse\tYou will spawn in front of your house\t-\
			\nApartment\tYou will spawn in front of your rented motel\t-", "Select", "");
			// ShowSpawnTextdraws(playerid);

			new rand = random(sizeof(SpawnPelabuhan));
			AccountData[playerid][pPosX] = SpawnPelabuhan[rand][0];
			AccountData[playerid][pPosY] = SpawnPelabuhan[rand][1];
			AccountData[playerid][pPosZ] = SpawnPelabuhan[rand][2];
			AccountData[playerid][pPosA] = SpawnPelabuhan[rand][3];
			SetPlayerInteriorEx(playerid, 0);
			SetPlayerVirtualWorldEx(playerid, 1);
			AccountData[playerid][playerClickSpawn] = 0;
			// SetPVarInt(playerid, "SpawnExpired", 0);
		}
	}
	else if(AccountData[playerid][pArrest] > 0)
	{
		SetPlayerArrest(playerid, AccountData[playerid][pArrest]);
		AccountData[playerid][playerClickSpawn] = 1;
	}
	else if(AccountData[playerid][pJail] > 0)
	{
		SpawnPlayerInJail(playerid);
		AccountData[playerid][playerClickSpawn] = 1;
	}
	else
	{
		// HideSpawnTextdraws(playerid);
		AccountData[playerid][pPosX] = AccountData[playerid][pPosX];
		AccountData[playerid][pPosY] = AccountData[playerid][pPosY];
		AccountData[playerid][pPosZ] = AccountData[playerid][pPosZ];
		AccountData[playerid][pPosA] = AccountData[playerid][pPosA];
		SetPlayerVirtualWorldEx(playerid, AccountData[playerid][pWorld]);
		SetPlayerInteriorEx(playerid, AccountData[playerid][pInt]);
		AccountData[playerid][playerClickSpawn] = 1;
		// SetPVarInt(playerid, "SpawnExpired", 1);
	}*/
	SetSpawnInfo(playerid, NO_TEAM, AccountData[playerid][pSkin], AccountData[playerid][pPosX], AccountData[playerid][pPosY], AccountData[playerid][pPosZ], AccountData[playerid][pPosA], 0, 0, 0, 0, 0, 0);
	SpawnPlayer(playerid);
	Streamer_UpdateEx(playerid, AccountData[playerid][pPosX], AccountData[playerid][pPosY], AccountData[playerid][pPosZ]);
	
	// LoadPlayerVehicle(playerid);
	LoadPlayerJob(playerid);
	RefreshFactionMap(playerid);
	ShowHbeTextdraws(playerid, AccountData[playerid][pHUDMode]);
	SetPlayerColor(playerid, COLOR_WHITE);
	TextDrawShowForPlayer(playerid, JamNova[0]);

	Player_ToggleDisableAntiCheat(playerid, false);
	Player_ToggleAntiHealthHack(playerid, true);
	Player_ToggleTelportAntiCheat(playerid, true);
	Streamer_SetVisibleItems(STREAMER_TYPE_OBJECT, AccountData[playerid][pMapRender], playerid);
	Streamer_SetRadiusMultiplier(STREAMER_TYPE_OBJECT, AccountData[playerid][pMapSettings], playerid);
	return 1;
}
 
ResetVariableSpawn(playerid)
{
	// Variable Duty
	if(AccountData[playerid][pDutyPD] || AccountData[playerid][pDutyPemerintah] || AccountData[playerid][pDutyTrans] 
		|| AccountData[playerid][pDutyEms] || AccountData[playerid][pDutyPedagang] || AccountData[playerid][pDutyBengkel])
	{
		AccountData[playerid][pDutyPD] = 0;
		AccountData[playerid][pDutyPemerintah] = 0;
		AccountData[playerid][pDutyEms] = 0;
		AccountData[playerid][pDutyTrans] = 0;
		AccountData[playerid][pDutyPedagang] = 0;
		AccountData[playerid][pDutyBengkel] = 0;
	}

	if(AccountData[playerid][pUsingUniform])
	{
		AccountData[playerid][pUniform] = 0;
		AccountData[playerid][pUsingUniform] = false;
		SetPlayerSkin(playerid, AccountData[playerid][pSkin]);
	}	

	// Interior And world
	/*AccountData[playerid][pWorld] = 0;
	AccountData[playerid][pInt] = 0;
	AccountData[playerid][pInHouse] = -1;
	AccountData[playerid][pInDoor] = -1;
	AccountData[playerid][pInRusun] = -1;
	AccountData[playerid][pInFamily] = -1;
	AccountData[playerid][pInBiz] = -1;*/
	AccountData[playerid][OnlineTimer] = 0;
	return 1;
}

forward MakeWargaOffline(playerid, name[]);
public MakeWargaOffline(playerid, name[]) 
{
	if(!cache_num_rows()) 
	{
		return ShowTDN(playerid, NOTIFICATION_ERROR, sprintf("Account with the name %s not found!", name));
	}
	else
	{
		new RegID;
		cache_get_value_index_int(0, 0, RegID);

		new query[155];
		mysql_format(g_SQL, query, sizeof(query), "UPDATE `player_characters` SET `Char_Family`=-1, `Char_FamilyRank`=0, `Char_Faction`=0, `Char_FactionRank`=0 WHERE `pID`=%d", RegID);
		mysql_tquery(g_SQL, query);
		ShowTDN(playerid, NOTIFICATION_SUKSES, sprintf("Successfully removed faction status of %s", name));
	}
	return 1;
}

forward InsertPlayerName(playerid, const name[]);
public InsertPlayerName(playerid, const name[])
{
	new rows = cache_num_rows();
	if(rows > 0)
	{
		ShowPlayerDialog(playerid, DIALOG_MAKE_CHAR, DIALOG_STYLE_INPUT, ""TCRP"Nexus City Roleplay "WHITE"- Character Creation",
		""RED"Error:"WHITE" That name is already in use!\n"WHITE"Welcome to "TCRP"Nexus City\n"WHITE"Before playing you must create your character first\nEnter character name only with Indonesian names!\nExample: Rey_Simanjuntak, Sujiwo_Atmaja, etc", "Input", "Cancel");
	}
	else
	{
		SetPVarInt(playerid, "CreateName", 1);
		format(AccountData[playerid][pTempName], MAX_PLAYER_NAME, name);
		new AtmInfo[256];
        format(AtmInfo,1000,"%s", name);
        PlayerTextDrawSetString(playerid, RegisterNexusCity[playerid][28], AtmInfo);
        PlayerTextDrawShow(playerid, RegisterNexusCity[playerid][28]);
		format(AccountData[playerid][pUCP], 22, GetName(playerid));
		CreateCharStepDone[playerid][0] = true;
		//ShowPlayerDialog(playerid, DIALOG_AGE, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Date of Birth", "Please enter your date of birth in format dd/mm/yyyy example: (25/09/2001)", "Input", "");
	}
	return 1;
}

forward OnPlayerRegister(playerid);
public OnPlayerRegister(playerid)
{
	if(AccountData[playerid][IsLoggedIn] == true) return ShowTDN(playerid, NOTIFICATION_ERROR, "Your account is already logged in!");

	AccountData[playerid][pID] = cache_insert_id();
	AccountData[playerid][IsLoggedIn] = true;
	format(AccountData[playerid][pName], MAX_PLAYER_NAME, AccountData[playerid][pTempName]);
	format(AccountData[playerid][pAdminname], MAX_PLAYER_NAME, AccountData[playerid][pUCP]);
	format(AccountData[playerid][pIP], 16, ReturnIP(playerid));
	format(AccountData[playerid][pSKSNameDoc], 40, "N/A");
	format(AccountData[playerid][pSKSRankDoc], 40, "N/A");
	format(AccountData[playerid][pSKSReason], 40, "N/A");
	format(AccountData[playerid][pSKCKNamePol], 40, "N/A");
	format(AccountData[playerid][pSKCKRankPol], 40, "N/A");
	format(AccountData[playerid][pSKCKRankPol], 40, "N/A");
	format(AccountData[playerid][pBPJSLevel], 40, "N/A");

	AccountData[playerid][phoneCallRingtone][0] = EOS;
	AccountData[playerid][pHUDMode] = 1;
	AccountData[playerid][phoneAirplaneMode] = false;
	AccountData[playerid][AirdropPermission] = false;
	AccountData[playerid][pStyleNotif] = 1;
	AccountData[playerid][DownloadWhatsapp] = 0;
	AccountData[playerid][DownloadGojek] = 0;
	AccountData[playerid][DownloadSpotify] = 0;
	AccountData[playerid][DownloadTwitter] = 0;
	AccountData[playerid][pAdmin] = 0;
	AccountData[playerid][pTheStars] = 0;
	AccountData[playerid][pTheStarsTime] = 0;
	AccountData[playerid][pHandleGoodside] = 0;
	AccountData[playerid][pHandleBanned] = 0;
	AccountData[playerid][pAdminGirl] = 0;
	AccountData[playerid][pHandleBadside] = 0;
	AccountData[playerid][pMapSettings] = 2.0;
	AccountData[playerid][pMapRender] = 1000;
	AccountData[playerid][pTogPM] = 1;
	AccountData[playerid][pTogGlobal] = 1;
	AccountData[playerid][pTogAC] = 1;
	AccountData[playerid][pHealth] = 100.0;
	AccountData[playerid][pArmour] = 0;
	AccountData[playerid][pLevel] = 1;
	AccountData[playerid][pLevelUp] = 1;
	AccountData[playerid][pHunger] = 100;
	AccountData[playerid][pThirst] = 100;
	AccountData[playerid][pStress] = 0;
	AccountData[playerid][pMoney] = 6000;
	AccountData[playerid][pBankMoney] = 2000;
	AccountData[playerid][Ktp] = 0;
	AccountData[playerid][pSweeperTime] = 0;
	AccountData[playerid][pDeliveryTime] = 0;
	AccountData[playerid][pForkliftTime] = 0;
	AccountData[playerid][pMowerTime] = 0;
	AccountData[playerid][pTogAutoEngine] = 1;
	AccountData[playerid][pHuntingLic] = 0;
	AccountData[playerid][pHuntingLicTime] = 0;
	AccountData[playerid][pGunLic] = 0;
	AccountData[playerid][pGunLicTime] = 0;
	AccountData[playerid][pKtpTime] = 0;
	AccountData[playerid][pSimA] = 0;
	AccountData[playerid][pSimB] = 0;
	AccountData[playerid][pSimC] = 0;
	AccountData[playerid][pSimATime] = 0;
	AccountData[playerid][pSimBTime] = 0;
	AccountData[playerid][pSimCTime] = 0;
	AccountData[playerid][pEarphone] = 0;
	AccountData[playerid][pOwnPara] = 0;
	AccountData[playerid][pRadio] = 0;
	AccountData[playerid][pTogAutoEngine] = 1;
	AccountData[playerid][pFriendHouseID] = -1;
	AccountData[playerid][pOwnedHouse] = -1;
	AccountData[playerid][pOwnedRusun] = -1;
	AccountData[playerid][pHasGudangID] = -1;
	AccountData[playerid][pClaimStarterpack] = 0;
	AccountData[playerid][pBenefitGirl] = 0;
	AccountData[playerid][pBenefitBooster1] = 0;
	AccountData[playerid][pBenefitBooster2] = 0;
	AccountData[playerid][LastSpawn] = 0;
	AccountData[playerid][pGudangCapacity] = 0.0;
	AccountData[playerid][pRusunCapacity] = 0.0;
	AccountData[playerid][pWorkshop] = -1;
	AccountData[playerid][pHouseSlot] = 1;
	AccountData[playerid][pMaskID] = random(90000) + 10000;
	AccountData[playerid][pSKWB] = 1;
	AccountData[playerid][pSKWBTime] = gettime() + (7 * 86400); // One week
	Inventory_Clear(playerid);
	//Inventory_Add(playerid, "Backpack", 3026);
	//ShowItemBox(playerid, "Received 1x", "Backpack", 3026);

	AccountData[playerid][Twitter] = 0;
	format(AccountData[playerid][TwitterName], 64, "");
	format(AccountData[playerid][TwitterPassword], 64, "");

	AccountData[playerid][Spotify] = 0;
	format(AccountData[playerid][SpotifyName], 64, "");
	format(AccountData[playerid][SpotifyPassword], 64, "");

	AccountData[playerid][pHead] = 100;
	AccountData[playerid][pPerut] = 100;
	AccountData[playerid][pLHand] = 100;
	AccountData[playerid][pRHand] = 100;
	AccountData[playerid][pLFoot] = 100;
	AccountData[playerid][pRFoot] = 100;
	SelectCharIndex[playerid] = -1;

	SendClientMessage(playerid, -1, "");
	SendClientMessage(playerid, -1, "");
	SendClientMessage(playerid, -1, "");
	SendClientMessage(playerid, -1, "");
	SendClientMessage(playerid, -1, "");

	// SetPVarInt(playerid, "CreateName", 0);
	// SetPVarInt(playerid, "CreateAge", 0);
	// SetPVarInt(playerid, "CreateWeight", 0);
	// SetPVarInt(playerid, "CreateHeight", 0);
	// SetPVarInt(playerid, "CreateOrigin", 0);

	DeletePVar(playerid, "CreateName");
	DeletePVar(playerid, "CreateAge");
	DeletePVar(playerid, "CreateGender");
	DeletePVar(playerid, "CreateHeight");
	DeletePVar(playerid, "CreateOrigin");
	
	new query[255], rand = RandomEx(111111, 999999);
	new rekening = rand+AccountData[playerid][pID];
	mysql_format(g_SQL, query, sizeof(query), "SELECT `Char_BankRek` FROM `player_characters` WHERE `Char_BankRek`=%d", rekening);
	mysql_tquery(g_SQL, query, "BankRekening", "id", playerid, rekening);

	new nope[128];
	format(nope, sizeof(nope), "0812%d%d%d%d%d%d%d%d", random(10), random(10), random(10), random(10), random(10), random(10), random(10), random(10));
	mysql_format(g_SQL, query, sizeof(query), "SELECT Char_PhoneNum FROM player_characters WHERE Char_PhoneNum='%s'", nope);
	mysql_tquery(g_SQL, query, "PhoneNumber", "is", playerid, nope);

	mysql_format(g_SQL, query, sizeof(query), "INSERT INTO `blacklist_players` SET `PID` = %d", AccountData[playerid][pID]);
	mysql_tquery(g_SQL, query);	

	SetSpawnInfo(playerid, NO_TEAM, AccountData[playerid][pSkin], 2730.0957, -2446.5662, 17.5937, 263.6985, 0, 0, 0, 0, 0, 0);
	SpawnPlayer(playerid);
	ShowHbeTextdraws(playerid, AccountData[playerid][pHUDMode]);
	SetPlayerColor(playerid, COLOR_WHITE);
	Player_ToggleAntiHealthHack(playerid, true);

	Info(playerid, "Character creation successful. Please select a location where you want to land for the first time.");
	ShowPlayerDialog(playerid, DIALOG_SELECT_SPAWN, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Select Spawn Location",
	"Spawn Point\tDetail\tLocation\nInternational Airport\tYou will spawn at the airport\tLos Santos\n", "Select", "");
	return 1;
}

forward BankRekening(playerid, rekening);
public BankRekening(playerid, rekening)
{
	if(cache_num_rows())
	{
		// Account number already exists in database
		new query[125], rand = RandomEx(111111, 999999);
		new rek = rand+AccountData[playerid][pID];
		mysql_format(g_SQL, query, sizeof(query), "SELECT `Char_BankRek` FROM `player_characters` WHERE `Char_BankRek`=%d", rekening);
		mysql_tquery(g_SQL, query, "BankRekening", "id", playerid, rek);
		SendClientMessageEx(playerid, -1, "[i] There is a duplicate account number. We are searching for a new one for you...");
	}
	else 
	{
		new query[125];
		mysql_format(g_SQL, query, sizeof(query), "UPDATE `player_characters` SET `Char_BankRek`=%d WHERE `pID`=%d", rekening, AccountData[playerid][pID]);
		mysql_tquery(g_SQL, query);
		AccountData[playerid][pBankRek] = rekening;
	}
	return 1;
}

forward PhoneNumber(playerid, phone[]);
public PhoneNumber(playerid, phone[])
{
	if(cache_num_rows() > 0)
	{
		new phones[128], query[218];
		format(phones, sizeof(phones), "0812%d%d%d%d%d%d%d%d", random(10), random(10), random(10), random(10), random(10), random(10), random(10), random(10));
		mysql_format(g_SQL, query, sizeof(query), "SELECT `Char_PhoneNum` FROM `player_characters` WHERE `Char_PhoneNum`='%s'", phones);
		mysql_tquery(g_SQL, query, "PhoneNumber", "is", playerid, phones);
		SendClientMessageEx(playerid, -1, "[i] That phone number is already in use. We are searching for a new one");
	}
	else 
	{
		new query[128];
		mysql_format(g_SQL, query, sizeof(query), "UPDATE `player_characters` SET `Char_PhoneNum`='%s' WHERE `pID`='%d'", phone, AccountData[playerid][pID]);
		mysql_tquery(g_SQL, query);
		format(AccountData[playerid][pPhone], 64, phone);
	}
	return true;
}

FUNC::_KickPlayerDelayed(playerid)
{
	Kick(playerid);
	return 1;
}

FUNC::SafeLogin(playerid)
{
	// Main Menu Features.
	SetPlayerVirtualWorld(playerid, 0);
	return 1;
}

forward a_ChangeAdminName(otherplayer, playerid, nname[]);
public a_ChangeAdminName(otherplayer, playerid, nname[])
{
	new rowcount = cache_num_rows();
	if(rowcount)
	{
		// Name Exists
		return Error(playerid, "Account with admin name "RED"%s"WHITE" is already registered. Please use another name!.", nname);
	}
	else
	{
		new oldname[100];
		format(oldname, sizeof(oldname), AccountData[otherplayer][pAdminname]);
		format(AccountData[otherplayer][pAdminname], MAX_PLAYER_NAME, nname);

		
		new query[512];
	    mysql_format(g_SQL, query, sizeof(query), "UPDATE `player_characters` SET `Char_AdminName`='%s' WHERE `pID`=%d", nname, AccountData[otherplayer][pID]);
		mysql_tquery(g_SQL, query);
		
		SendStaffMessage(X11_ARWIN, ""RED"%s"ARWIN1" has changed the admin name of "RED"%s"ARWIN1" to "RED"%s.", AccountData[playerid][pAdminname], oldname, nname);
	}
    return 1;
}

FUNC::CheckPlayerIP(playerid, zplayerIP[])
{
	new count = cache_num_rows(), datez, line[248], tstr[64], lstr[128];
	if(count)
	{
		datez = 0;
 		line = "";
 		format(line, sizeof(line), "Names matching IP: %s:\n\n", zplayerIP);
 		for(new i = 0; i != count; i++)
		{
			// Get the name  ache and append it to the dialog content
			cache_get_value_index(i, 0, lstr);
			strcat(line, lstr);
			datez ++;

			if(datez == 5)
				strcat(line, "\n"), datez = 0;
			else
				strcat(line, "\t\t");
		}

		tstr = "{ACB5BA}Aliases for {70CAFA}", strcat(tstr, zplayerIP);
		ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, tstr, line, "Close", "");
	}
	else
 	{
		Error(playerid, "No other accounts from this IP!");
	}
	return 1;
}

FUNC::CheckPlayerIP2(playerid, zplayerIP[])
{
	new rows = cache_num_rows(), datez, line[248], tstr[64], lstr[128];
	if(!rows)
	{
		Error(playerid, "No other accounts from this IP!");
	}
	else
 	{
 		datez = 0;
 		line = "";
 		format(line, sizeof(line), "Names matching IP: %s:\n\n", zplayerIP);
 		for(new i = 0; i != rows; i++)
		{
			// Get the name from the cache and append it to the dialog content
			cache_get_value_index(i, 0, lstr);
			strcat(line, lstr);
			datez ++;

			if(datez == 5)
				strcat(line, "\n"), datez = 0;
			else
				strcat(line, "\t\t");
		}

		tstr = "{ACB5BA}Aliases for {70CAFA}", strcat(tstr, zplayerIP);
		ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, tstr, line, "Close", "");
	}
	return 1;
}

forward OnOBanQueryData(adminid, UCPToBan[], banReason[], banTime);
public OnOBanQueryData(adminid, UCPToBan[], banReason[], banTime)
{
	if(!cache_num_rows())
	{
		ShowTDN(adminid, NOTIFICATION_ERROR, sprintf("Account %s not found", UCPToBan));
	}
	else 
	{
		new datez, PlayerIP[16];
		cache_get_value_index(0, 0, PlayerIP);
		if(banTime != 0)
		{
			datez = gettime() + (banTime * 86400);
			SendClientMessageToAllEx(X11_ARWIN, "[AdmCmd] "RED"%s"ARWIN1" has banned (offline) Account: %s for %d days", AccountData[adminid][pAdminname], UCPToBan, banTime);
			SendClientMessageToAllEx(-1, "~> %s", banReason);
		}
		else 
		{
			SendClientMessageToAllEx(X11_ARWIN, "[AdmCmd] "RED"%s"ARWIN1" has banned (offline) "RED"Permanent"ARWIN1" Account: %s", AccountData[adminid][pAdminname], UCPToBan);
			SendClientMessageToAllEx(-1, "~> %s", banReason);
		}
		new twsmk[512];
		mysql_format(g_SQL, twsmk, sizeof(twsmk), "INSERT INTO player_bans (name, ip, admin, reason, ban_date, ban_expire) VALUES ('%s', '%s', '%s', '%s', UNIX_TIMESTAMP(), %d)", UCPToBan, PlayerIP, AccountData[adminid][pAdminname], banReason, datez);
		mysql_tquery(g_SQL, twsmk);
	}
	return 1;
}

JavaTR: PressJumpReset(playerid)
{
    PlayerPressedJump[playerid] = 0; // Reset the variable
    return 1;
}

FUNC::SeretUpdate(playerid, target)
{
	if(AccountData[target][pDragged])
	{
		static
        Float:fX,
        Float:fY,
        Float:fZ,
        Float:fAngle;

        GetPlayerPos(playerid, fX, fY, fZ);
        GetPlayerFacingAngle(playerid, fAngle);

        fX -= 3.0 * floatsin(-fAngle, degrees);
        fY -= 3.0 * floatcos(-fAngle, degrees);

        SetPlayerPos(target, fX, fY, fZ);
        SetPlayerInterior(target, GetPlayerInterior(playerid));
        SetPlayerVirtualWorld(target, GetPlayerVirtualWorld(playerid));
		ApplyAnimation(target,"PED","WALK_civi",4.1,1,1,1,1,1);
	}
	return 1;
}

//Server Timer
FUNC::pCountDown()
{
	Count--;
	if(0 >= Count)
	{
		Count = -1;
		KillTimer(countTimer);
		foreach(new ii : Player)
		{
 			if(showCD[ii] == 1)
   			{
   				GameTextForPlayer(ii, "~w~GO~r~!~g~!~b~!", 2500, 6);
   				PlayerPlaySound(ii, 1057, 0, 0, 0);
   				showCD[ii] = 0;
   				if(IsPlayerInEvent(ii) == 1)
   				{
   					// TogglePlayerControllable(ii, 1);
   				}
			}
		}
	}
	else
	{
		foreach(new ii : Player)
		{
 			if(showCD[ii] == 1)
   			{
				GameTextForPlayer(ii, CountText[Count-1], 2500, 6);
				PlayerPlaySound(ii, 1056, 0, 0, 0);
   			}
		}
	}
	return 1;
}

/* Other Functions */

/*FUNC::SetVehicleToUnfreeze(playerid, vehicleid, Float:x, Float:y, Float:z, Float:a)
{
    if(!IsPlayerInRangeOfPoint(playerid, 15.0, x, y, z))
        return 0;

    AccountData[playerid][pFreeze] = 0;
    SetVehiclePos(vehicleid, x, y, z);
	SetVehicleZAngle(vehicleid, a);
    TogglePlayerControllable(playerid, 1);
    return 1;
}*/

stock IsPlayerNearPlayer(playerid, targetid, Float:radius)
{
    static
        Float:fX,
        Float:fY,
        Float:fZ;

    GetPlayerPos(targetid, fX, fY, fZ);

    return (GetPlayerInterior(playerid) == GetPlayerInterior(targetid) && GetPlayerVirtualWorld(playerid) == GetPlayerVirtualWorld(targetid)) && IsPlayerInRangeOfPoint(playerid, radius, fX, fY, fZ);
}
stock GetCapacity(playerid)
{
	return floatround(AccountData[playerid][pBeratItem]);
}

stock GetHealth(playerid)
{
	new Float:health;
	GetPlayerHealth(playerid, health);
	return floatround(health);
}

stock GetArmor(playerid)
{
	new Float:armor;
 	GetPlayerArmour(playerid, armor);
	return floatround(armor);
}

stock GetName(playerid)
{
	new name[MAX_PLAYER_NAME + 1];
 	GetPlayerName(playerid,name,sizeof(name));
	return name;
}

forward CheckUCP(playerid, nameucp[]);
public CheckUCP(playerid, nameucp[])
{
	new count = cache_num_rows(), datez, line[248], tstr[64], lstr[128];
	if(count)
	{
		datez = 0;
 		line = "";
 		format(line, sizeof(line), "List of Characters Owned:\n\n", nameucp);
 		for(new i = 0; i != count; i++)
		{
			// Get the name  ache and append it to the dialog content
			cache_get_value_index(i, 0, lstr);
			strcat(line, lstr);
			datez ++;

			if(datez == 5)
				strcat(line, "\n"), datez = 0;
			else
				strcat(line, "\n");
		}

		tstr = ""TCRP"Nexus City"WHITE"- UCP: {FFFF00}", strcat(tstr, nameucp);
		ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, tstr, line, "Close", "");
	}
	else
 	{
		Error(playerid, "UCP %s not found", nameucp);
	}
	return 1;
}

forward FactDutyHour(playerid);
public FactDutyHour(playerid)
{
	if(!AccountData[playerid][pDutyPD] && !AccountData[playerid][pDutyEms] && !AccountData[playerid][pDutyPemerintah]
		&& !AccountData[playerid][pDutyTrans] && !AccountData[playerid][pDutyBengkel] && !AccountData[playerid][pDutyPedagang])
	{
		return KillTimer(AccountData[playerid][pDutyTimer]);
	}

	AccountData[playerid][pFactDutyTimer] += 1;
	if(AccountData[playerid][pFactDutyTimer] == 3600)
	{
		AccountData[playerid][pBankMoney] += 1000;
		AccountData[playerid][pFactDutyTimer] = 0;
		Info(playerid, "You have received your 1 hour duty pay from the government directly deposited into your account "GREEN"$1000");
		GameTextForPlayer(playerid, "+ 5,000 XP", 2000, 1);
		GivePlayerXP(playerid, 5000);
	}
	return 1;
}

forward FireUp(playerid);
public FireUp(playerid)
{
	PlayerPlayNearbySound(playerid, 17705);
	MoveDynamicObject(FireworkObject[playerid], GetPVarFloat(playerid, "FireX"), GetPVarFloat(playerid, "FireY"), GetPVarFloat(playerid, "FireZ") + 50.0, 20.0, 90.0, 0.0, 0.0);
	SetTimerEx("FireDuar", 2500, false, "d", playerid);
	return 1;
}

FUNC::FireDuar(playerid)
{
	KillTimer(FireworkTimer[playerid]);
	FireworkTimer[playerid] = -1;
	CreateExplosion(GetPVarFloat(playerid, "FireX"), GetPVarFloat(playerid, "FireY"), GetPVarFloat(playerid, "FireZ") + 50.0, 0, 15.0);
	PlayerPlayNearbySound(playerid, 17003);
	if(DestroyDynamicObject(FireworkObject[playerid])) 
		FireworkObject[playerid] = STREAMER_TAG_OBJECT: INVALID_STREAMER_ID;
	return 1;
}
forward UsingDokterLokal(playerid); 
public UsingDokterLokal(playerid)
{
	if(!IsPlayerConnected(playerid))
	{
		KillTimer(AccountData[playerid][DokterLokalTimer]);
		AccountData[playerid][DokterLokalTimer] = -1;
		AccountData[playerid][ActivityTime] = 0;
		HideProgressBar(playerid);
		return 0;
	}

	if(!AccountData[playerid][pInjured])
	{
		KillTimer(AccountData[playerid][DokterLokalTimer]);
		AccountData[playerid][DokterLokalTimer] = -1;
		AccountData[playerid][ActivityTime] = 0;
		HideProgressBar(playerid);
		ShowTDN(playerid, NOTIFICATION_ERROR, "You are not unconscious!");
		return 0;
	}

	if(AccountData[playerid][ActivityTime] >= 15)
	{
		KillTimer(AccountData[playerid][DokterLokalTimer]);
		AccountData[playerid][DokterLokalTimer] = -1;
		AccountData[playerid][ActivityTime] = 0;
		HideProgressBar(playerid);

		ClearAnimations(playerid, 1);
		StopLoopingAnim(playerid);
		SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
		ApplyAnimation(playerid, "CARRY", "crry_prtial", 4.0, 0, 0, 0, 0, 0, 1);

		AccountData[playerid][pInjured] = 0;
		AccountData[playerid][pInjuredTime] = 0;
		SetPlayerHealthEx(playerid, 100.0);
		
		TakeMoney(playerid, 2000);
		ShowItemBox(playerid, "Removed $2000", "Money", 1212);
	}
	else
	{
		AccountData[playerid][ActivityTime] ++;
		ShowTDdeathNexusCity(playerid, false);

		static Float:progressvalue;
		progressvalue = AccountData[playerid][ActivityTime]*110/15;
		PlayerTextDrawTextSize(playerid, ProgressBar[playerid][1], progressvalue, 3.0);
		PlayerTextDrawShow(playerid, ProgressBar[playerid][1]);
		return 0;
	}
	return 1;
}

stock LoadServerPickup()
{
	static strings[598];
	format(strings, sizeof(strings), "Welcome to "TCRP"Nexus City\n"YELLOW"'/help'"WHITE" -> Instructions & help.\n"YELLOW"'/ask'"WHITE" -> Only for asking about server & features.\n"YELLOW"'/report"WHITE" -> Report bugs or players violating rules.");
	CreateDynamicPickup(1239, 23, 2756.3777, -2447.4297, 13.7050, -1, -1, -1, 10.0);
	CreateDynamicPickup(1239, 23, 1692.4619, -2325.5718, 13.5469, -1, -1, -1, 10.0);
	CreateDynamicPickup(1239, 23, 1682.6135, 1444.3638, 10.7720, -1, -1, -1, 10.0);
	CreateDynamic3DTextLabel(strings, -1, 2756.3777, -2447.4297, 13.7050 + 1.2, 8.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);
	CreateDynamic3DTextLabel(strings, -1, 1692.4619, -2325.5718, 13.5469 + 1.2, 8.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);
	CreateDynamic3DTextLabel(strings, -1, 1682.6135, 1444.3638, 10.7720 + 1.2, 8.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);

	format(strings, sizeof(strings), ""TCRP"[Mount Chilliad Vehicle Parachute Point]\n\n"YELLOW"`/buypara`"WHITE"-> Start vehicle parachute jump.\n"WHITE"[Price]:"GREEN"$100");
	CreateDynamic3DTextLabel(strings, COLOR_WHITE, -2237.6846, -1743.9290, 480.8447 + 0.25, 10.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);
	CreateDynamicPickup(1310, 23, -2237.6846, -1743.9290, 480.8447, -1, -1, -1, 15.0); // Skydive
	
	CreateDynamic3DTextLabel(""GRAY"[Starterpack Point]\n"WHITE"Press "YELLOW"Y"WHITE" here to get your starterpack.", -1, 1675.340087, -2326.237548, 13.546875 + 0.1, 10.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);// federal
	CreateDynamic3DTextLabel(""GRAY"[Federal Gate Point]\n"WHITE"Press "YELLOW"Horn"WHITE" here to open the Gate.", -1, 135.5095, 1938.0144, 18.9363 + 0.1, 10.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);// federal
    CreateDynamic3DTextLabel(""GRAY"[Federal Gate Point]\n"WHITE"Press "YELLOW"Horn"WHITE" here to open the Gate.", -1, 135.0618, 1945.4528, 19.0004 + 0.1, 10.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);// federal
	printf("[Counting Object Server]: Total Server Objects loaded %d.", CountDynamicObjects());
}

task MarketPriceUpdate[3600000]()
{
	ChangeMPrice();
	return 1;
}

task GlobalTimeRusun[1000]()
{
	UpdateRusunTime();
	return 1;
}

forward ChangeMPrice();
public ChangeMPrice()
{
	OldTembagaPrice = TembagaPrice;
	OldBesiPrice = BesiPrice;
	OldEmasPrice = EmasPrice;
	OldBerlianPrice = BerlianPrice;
	OldMaterialPrice = MaterialPrice;
	OldAlumuniumPrice = AlumuniumPrice;
	OldKaretPrice = KaretPrice;
	OldKacaPrice = KacaPrice;
	OldBajaPrice = BajaPrice;
	OldAyamKemasPrice = AyamKemasPrice;
	OldSusuOlahPrice = SusuOlahPrice;
	OldPakaianPrice = PakaianPrice;
	OldKayuKemasPrice = KayuKemasPrice;
	OldGasPrice = GasPrice;

	TembagaPrice = RandomEx(5, 18);
	BesiPrice = RandomEx(7, 18);
	EmasPrice = RandomEx(14, 24);
	BerlianPrice = RandomEx(108, 210);
	MaterialPrice = RandomEx(7, 19);
	AlumuniumPrice = RandomEx(14, 26);
	KaretPrice = RandomEx(6, 17);
	KacaPrice = RandomEx(7, 19);
	BajaPrice = RandomEx(10, 23);
	AyamKemasPrice = RandomEx(13, 24);
	SusuOlahPrice = RandomEx(13, 25);
	PakaianPrice = RandomEx(15, 33);
	KayuKemasPrice = RandomEx(19, 34);
	GasPrice = RandomEx(12, 27);
	SendClientMessageToAll(-1, "[i] Market prices have changed, use '/mprice' to see the latest selling prices");
	return 1; 
}
static bool:sudahUpdate = false; // Prevent repeated updates within 1 second
task UpdateRusunTime[1000]() // Execute every second
{
    new currentTime = gettime();
    if (currentTime < g_RusunTime || sudahUpdate) return 1; // Skip if not time yet or already updated

    sudahUpdate = true; // Mark that update has been done to prevent repetition in one cycle

    foreach (new rsid : Rusun)
    {
        new ownerID = RusunData[rsid][rusunOwnerID];
        if (ownerID < 0) continue;

        foreach (new player : Player)
        {
            if (strcmp(AccountData[player][pName], RusunData[rsid][rusunOwner], true) == 0)
            {
                AccountData[player][pOwnedRusun] = -1;
                break;
            }
        }

        new query[128];
        format(query, sizeof(query), "UPDATE `player_characters` SET `Char_HasRusunID`=-1 WHERE `pID`=%d", ownerID);
        mysql_tquery(g_SQL, query, "", "");

        // Reset apartment data
        format(RusunData[rsid][rusunOwner], 32, "N/A");
        RusunData[rsid][rusunOwnerID] = 0;
        Rusun_Refresh(rsid);
        Rusun_Save(rsid);
    }

    g_RusunTime = currentTime + (30 * 86400);
    new timeQuery[96];
    format(timeQuery, sizeof(timeQuery), "UPDATE `stuffs` SET `globaltime_rusun`=%d WHERE `ID`=0", g_RusunTime);
    mysql_tquery(g_SQL, timeQuery, "", "");
    
    SetTimer("ResetUpdateFlag", 1000, false);
    return 1;
}

ptask GiveGovermentAllowance[900000](playerid)
{
	if(!AccountData[playerid][pSpawned])
		return 0;
		
	if(GetPlayerVIPLevel(playerid) == 1)
	{
		AccountData[playerid][pBankMoney] += 100;
		ShowTDN(playerid, NOTIFICATION_INFO, "You have received government allowance of ~g~$100");
		Info(playerid, "You are a VIP Yellow Ranger user, you get an additional 25 XP.");
		GivePlayerXP(playerid, 25);
		PlayerPlaySound(playerid, 1139, 0.0, 0.0, 0.0);
	}
	else if(GetPlayerVIPLevel(playerid) == 2)
	{
		AccountData[playerid][pBankMoney] += 150;
		ShowTDN(playerid, NOTIFICATION_INFO, "You have received government allowance of ~g~$150");
		Info(playerid, "You are a VIP Green Ranger user, you get an additional 55 XP.");
		GivePlayerXP(playerid, 55);
		PlayerPlaySound(playerid, 1139, 0.0, 0.0, 0.0);
	}
	else if(GetPlayerVIPLevel(playerid) == 3)
	{
		AccountData[playerid][pBankMoney] += 350;
		ShowTDN(playerid, NOTIFICATION_INFO, "You have received government allowance of ~g~$350");
		Info(playerid, "You are a VIP Red Ranger user, you get an additional 100 XP.");
		GivePlayerXP(playerid, 100);
		PlayerPlaySound(playerid, 1139, 0.0, 0.0, 0.0);
	}
	else 
	{
		AccountData[playerid][pBankMoney] += 50;
		ShowTDN(playerid, NOTIFICATION_INFO, "You have received government allowance of ~g~$50");
		PlayerPlaySound(playerid, 1139, 0.0, 0.0, 0.0);
		GivePlayerXP(playerid, 2);
	}
	return 1;
}

JavaTR: DestroyLabelOut(playerid)
{
	KillTimer(labelDisconnectTimer[playerid]);
	labelDisconnectTimer[playerid] = -1;

	if(DestroyDynamic3DTextLabel(labelDisconnect[playerid]))
		labelDisconnect[playerid] = STREAMER_TAG_3D_TEXT_LABEL: INVALID_STREAMER_ID;

	return 1;
}

forward HidePlayerFooter(playerid);
public HidePlayerFooter(playerid)
{
	if(!AccountData[playerid][pShowFooter])
		return 0;
	
	AccountData[playerid][pShowFooter] = false;
	KillTimer(AccountData[playerid][pFooterTimer]);
	AccountData[playerid][pFooterTimer] = 0;
	return PlayerTextDrawHide(playerid, ATRP_Footer[playerid]);
}

forward HidePlayerWarning(playerid);
public HidePlayerWarning(playerid)
{
	if(!ShowWarning[playerid])
		return 0;
	
	ShowWarning[playerid] = false;
	KillTimer(WarningTimer[playerid]);
	WarningTimer[playerid] = 0;
	for(new i = 0; i < 10; i++) {
		TextDrawHideForPlayer(playerid, ATRP_Warning[i]);
	}
	return 1;
}

Blacklist_Check(playerid, const type[], target[])
{
	new Cache:execute;

	execute = mysql_query(g_SQL, sprintf("SELECT * FROM `player_bans` WHERE `%s` = '%s' LIMIT 1;", type, target));

	new date, time, strgbg[1056];
	new reason[128], ip[16], username[MAX_PLAYER_NAME], banby[MAX_PLAYER_NAME];

	if(cache_num_rows())
	{
		time = cache_get_field_int(0, "ban_expire");
		date = cache_get_field_int(0, "ban_date");

		cache_get_field_content(0, "ip", ip);
		cache_get_field_content(0, "name", username);
		cache_get_field_content(0, "admin", banby);
		cache_get_field_content(0, "reason", reason);

		new currentTime = gettime();
		if(time != 0 && time <= currentTime) // removing banned status
		{
			new pbanname[MAX_PLAYER_NAME];
			GetPlayerName(playerid, pbanname, MAX_PLAYER_NAME);
			AccountData[playerid][IsLoggedIn] = false;
			Blacklist_RemoveBan(pbanname);
			Info(playerid, "Server has automatically removed the banned status of this account. Do not repeat the same thing again!");

			mysql_tquery(g_SQL, sprintf("SELECT * FROM `player_characters` WHERE `Char_Name` = '%s' LIMIT 1;", pbanname), "LoadPlayerData", "d", playerid);
		}
		else
		{
			new PlayerIP[16];
			GetPlayerIp(playerid, PlayerIP, sizeof(PlayerIP));
			mysql_tquery(g_SQL, sprintf("UPDATE `player_bans` SET `last_activity_timestamp` = '%d' WHERE `name` = '%s'", gettime(), AccountData[playerid][pUCP]));
				
			AccountData[playerid][IsLoggedIn] = false;
			printf("[BANNED INFO]: Ban Getting Called on %s", AccountData[playerid][pUCP]);
			GetPlayerIp(playerid, PlayerIP, sizeof(PlayerIP));
			SendClientMessage(playerid, X11_DARKRED, "[i] Your UCP is blocked from the server.");

			if(!time)
			{
				format(strgbg, sizeof(strgbg), ""WHITE"Your UCP is blocked from Nexus City!\n\nBased on information:\n"YELLOW"UCP Name:"WHITE" %s\n"YELLOW"IP Address:"WHITE" %s\n"YELLOW"Admin On Duty:"WHITE" %s\n"YELLOW"Ban Date: "WHITE"%s\n"YELLOW"Reason:"WHITE" %s\n"YELLOW"Ban Duration: "WHITE"Permanent\
				\n\n"VERONA_G"REMEMBER:"WHITE" If you want to play again and not repeat it, join Discord: "YELLOW"dsc.gg/NexusCityroleplay"WHITE" then select channel #req-unbanned", username, PlayerIP, banby, ReturnDate(date), reason);
				ShowPlayerDialog(playerid, DIALOG_DISPLAYBANNED, DIALOG_STYLE_MSGBOX, ""TCRP"Nexus City "WHITE"- UCP Blocked", strgbg, "Exit", "");
			}
			else
			{
				format(strgbg, sizeof(strgbg), ""WHITE"Your UCP is blocked from Nexus City!\n\nBased on information:\n"YELLOW"UCP Name:"WHITE" %s\n"YELLOW"IP Address:"WHITE" %s\n"YELLOW"Admin On Duty:"WHITE" %s\n"YELLOW"Ban Date: "WHITE"%s\n"YELLOW"Reason:"WHITE" %s\n"YELLOW"Ban Duration: "WHITE"%s\
				\n\n"VERONA_G"REMEMBER:"WHITE" If you want to play again and not repeat it, join Discord: "YELLOW"dsc.gg/NexusCityroleplay"WHITE" then select channel #req-unbanned", username, PlayerIP, banby, ReturnDate(date), reason, RemainingTimelapse(time));
				ShowPlayerDialog(playerid, DIALOG_DISPLAYBANNED, DIALOG_STYLE_MSGBOX, ""TCRP"Nexus City "WHITE"- UCP Blocked", strgbg, "Exit", "");
			}
		}
		// KickEx(playerid);
		return 1;
	}

	cache_delete(execute);
	return 0;
}

SQL_ReturnEscaped(const string[])
{
    new entry[256];
    mysql_escape_string(string, entry, sizeof(entry));
    return entry;
}

Blacklist_RemoveBan(const username[])
{
	mysql_tquery(g_SQL, sprintf("DELETE FROM `player_bans` WHERE `name` = '%s';", SQL_ReturnEscaped(username)));
	return 1;
}

Blacklist_UCPExists(const type[], const target[])
{
	new Cache:execute;

	execute = mysql_query(g_SQL, sprintf("SELECT `%s` FROM `player_characters` WHERE `%s` = '%s' LIMIT 1;", type, type, target));

	if(cache_num_rows()) {
		cache_delete(execute);
		return 1;
	}
	cache_delete(execute);
	return 0;
}

Blacklist_Exists(const type[], const target[])
{
	new Cache:execute;

	execute = mysql_query(g_SQL, sprintf("SELECT `%s` FROM `player_bans` WHERE `%s` = '%s' LIMIT 1;", type, type, target));

	if(cache_num_rows()) {
		cache_delete(execute);
		return 1;
	}
	cache_delete(execute);
	return 0;
}

FUNC::WeatherRotator()
{
	new index = Random(sizeof(g_aWeatherRotations));

	SetWeather(g_aWeatherRotations[index]);
	WorldWeather = g_aWeatherRotations[index];
}


function UpdateJamOoc()
{
    new hours, minute, sec;
    gettime(hours, minute, sec);

    // Add 7 hour offset for IC
    hours = (hours + 7) % 24; // %24 to keep 0-23

    TextDrawSetString(JamNova[0], "%02d:%02d:%02d", hours, minute, sec);
}