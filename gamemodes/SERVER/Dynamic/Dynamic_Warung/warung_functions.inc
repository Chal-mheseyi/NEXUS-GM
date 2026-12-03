#include <YSI\y_hooks>
#define MAX_WARUNG 50

enum 	e_warung
{
	warungType,
	Float:warungPOS[3],
	warungInterior,
	warungWorld,

	STREAMER_TAG_MAP_ICON:warungMap,
	STREAMER_TAG_PICKUP:warungPickup,
	STREAMER_TAG_3D_TEXT_LABEL:warungLabel,
};

new WarungData[MAX_WARUNG][e_warung],
	Iterator:Warung<MAX_WARUNG>;

Warung_Refresh(id)
{
	if(id != -1)
	{
		if(DestroyDynamic3DTextLabel(WarungData[id][warungLabel]))
			WarungData[id][warungLabel] = STREAMER_TAG_3D_TEXT_LABEL: INVALID_STREAMER_ID;
		
		if(DestroyDynamicPickup(WarungData[id][warungPickup]))
			WarungData[id][warungPickup] = STREAMER_TAG_PICKUP: INVALID_STREAMER_ID;

		if(DestroyDynamicMapIcon(WarungData[id][warungMap]))
			WarungData[id][warungMap] = STREAMER_TAG_MAP_ICON: INVALID_STREAMER_ID;

		if(WarungData[id][warungType] == 1) // shop
		{
			WarungData[id][warungLabel] = CreateDynamic3DTextLabel("Press "GREEN"[Y]"WHITE" to buy", -1, WarungData[id][warungPOS][0], WarungData[id][warungPOS][1], WarungData[id][warungPOS][2] + 0.55, 3.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, WarungData[id][warungWorld], WarungData[id][warungInterior]);
			WarungData[id][warungMap] = CreateDynamicMapIcon(WarungData[id][warungPOS][0], WarungData[id][warungPOS][1], WarungData[id][warungPOS][2], 17, -1, WarungData[id][warungWorld], WarungData[id][warungInterior], -1, 1500.0, MAPICON_LOCAL, -1, 1);
			WarungData[id][warungPickup] = CreateDynamicPickup(2992, 23, WarungData[id][warungPOS][0], WarungData[id][warungPOS][1], WarungData[id][warungPOS][2], WarungData[id][warungWorld], WarungData[id][warungInterior], -1, 2.5, -1, 0);
		}
		else if(WarungData[id][warungType] == 2) // electronics
		{
			WarungData[id][warungLabel] = CreateDynamic3DTextLabel("Press "GREEN"[Y]"WHITE" to buy", -1, WarungData[id][warungPOS][0], WarungData[id][warungPOS][1], WarungData[id][warungPOS][2] + 0.55, 3.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, WarungData[id][warungWorld], WarungData[id][warungInterior]);
			WarungData[id][warungMap] = CreateDynamicMapIcon(WarungData[id][warungPOS][0], WarungData[id][warungPOS][1], WarungData[id][warungPOS][2], 48, -1, WarungData[id][warungWorld], WarungData[id][warungInterior], -1, 1500.0, MAPICON_LOCAL, -1, 1);
			WarungData[id][warungPickup] = CreateDynamicPickup(1277, 23, WarungData[id][warungPOS][0], WarungData[id][warungPOS][1], WarungData[id][warungPOS][2], WarungData[id][warungWorld], WarungData[id][warungInterior], -1, 2.5, -1, 0);
		}
		else if(WarungData[id][warungType] == 3) // clothes
		{
			WarungData[id][warungLabel] = CreateDynamic3DTextLabel("Press "GREEN"[Y]"WHITE" to buy clothes", -1, WarungData[id][warungPOS][0], WarungData[id][warungPOS][1], WarungData[id][warungPOS][2] + 0.55, 4.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, WarungData[id][warungWorld], WarungData[id][warungInterior]);
			WarungData[id][warungMap] = CreateDynamicMapIcon(WarungData[id][warungPOS][0], WarungData[id][warungPOS][1], WarungData[id][warungPOS][2], 45, -1, WarungData[id][warungWorld], WarungData[id][warungInterior], -1, 1500.0, MAPICON_LOCAL, -1, 1);
			WarungData[id][warungPickup] = CreateDynamicPickup(1275, 23, WarungData[id][warungPOS][0], WarungData[id][warungPOS][1], WarungData[id][warungPOS][2], WarungData[id][warungWorld], WarungData[id][warungInterior], -1, 3.0, -1, 0);
		}
	}
	return 1;
}

Warung_Nearest(playerid)
{
	foreach(new i : Warung) if (IsPlayerInRangeOfPoint(playerid, 3.0, WarungData[i][warungPOS][0], WarungData[i][warungPOS][1], WarungData[i][warungPOS][2]))
	{
		return i;
	}
	return -1;
}

/*WarungNearby(playerid)
{
	foreach(new i : Warung) if (WarungData[i][warungType] == 1)
	{
		static Float:X, Float:Y, Float:Z, Float:dist;
		GetPlayerPos(playerid, X, Y, Z);

		dist = GetDistanceBetweenPoints(WarungData[i][warungPOS][0], WarungData[i][warungPOS][1], WarungData[i][warungPOS][2], X, Y, Z);

		if(dist <= 350.0)
		{
			return i;
		}
	}
	return -1;
}*/

/*ClothesStoreNearby(playerid)
{
	foreach(new i : Warung) if (WarungData[i][warungType] == 3)
	{
		static Float:X, Float:Y, Float:Z, Float:dist;
		GetPlayerPos(playerid, X, Y, Z);

		dist = GetDistanceBetweenPoints(WarungData[i][warungPOS][0], WarungData[i][warungPOS][1], WarungData[i][warungPOS][2], X, Y, Z);

		if(dist <= 350.0)
		{
			return i;
		}
	}
	return -1;
}

ElectronicStoreNearby(playerid)
{
	foreach(new i : Warung) if (WarungData[i][warungType] == 2)
	{
		static Float:X, Float:Y, Float:Z, Float:dist;
		GetPlayerPos(playerid, X, Y, Z);

		dist = GetDistanceBetweenPoints(WarungData[i][warungPOS][0], WarungData[i][warungPOS][1], WarungData[i][warungPOS][2], X, Y, Z);

		if(dist <= 350.0)
		{
			return i;
		}
	}
	return -1;
}*/

forward LoadWarung();
public LoadWarung()
{
	new id, rows = cache_num_rows();
	new Cache:Wrgcache;
	if(rows)
	{
		Wrgcache = cache_save();

		for(new i = 0; i < rows; i ++)
		{
			id = cache_get_field_int(i, "ShopID");
			WarungData[id][warungPOS][0] = cache_get_field_float(i, "ShopX");
			WarungData[id][warungPOS][1] = cache_get_field_float(i, "ShopY");
			WarungData[id][warungPOS][2] = cache_get_field_float(i, "ShopZ");
			WarungData[id][warungInterior] = cache_get_field_int(i, "ShopInterior");
			WarungData[id][warungWorld] = cache_get_field_int(i, "ShopWorld");
			WarungData[id][warungType] = cache_get_field_int(i, "ShopType");
			
			Warung_Refresh(id);
			Iter_Add(Warung, id);
		}
		printf("[Dynamic Warung]: Total Shops loaded: %d.", rows);
		if(cache_is_valid(Wrgcache))
        {
            cache_delete(Wrgcache);
            printf("[Dynamic Warung]: Cache successfully cleared.");
        }
        else
        {
            printf("[Dynamic Warung]: Cache is invalid or has been deleted.");
        }
	}
	return 1;
}

Warung_Save(id)
{
	new cQuery[525];
	format(cQuery, sizeof(cQuery), "UPDATE `warung` SET \ 
	`ShopX` = %f, `ShopY` = %f, `ShopZ` = %f, `ShopInterior` = %d, `ShopWorld` = %d \ 
	WHERE `ShopID` = %d", WarungData[id][warungPOS][0], WarungData[id][warungPOS][1], WarungData[id][warungPOS][2], 
	WarungData[id][warungWorld], WarungData[id][warungInterior], id);
	return mysql_tquery(g_SQL, cQuery);
}

CMD:addwarung(playerid, params[])
{
	if(CheckAdmin(playerid, 6)) return PermissionError(playerid);

	new 
		id = Iter_Free(Warung),
		type,
		tss[525],
		Float:x,
		Float:y,
		Float:z
	;
	GetPlayerPos(playerid, x, y, z);

	if(sscanf(params, "d", type)) return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/addshop [type]~n~1. Shop 2. Electronics 3. Clothes");
	if(type < 1 || type > 3) return ShowTDN(playerid, NOTIFICATION_ERROR, "Invalid Type!");
	if(id == -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Cannot add more shops!");

	if(type == 1) 
	{
		WarungData[id][warungPOS][0] = x;
		WarungData[id][warungPOS][1] = y;
		WarungData[id][warungPOS][2] = z;
		WarungData[id][warungType] = 1;
		WarungData[id][warungInterior] = GetPlayerInterior(playerid);
		WarungData[id][warungWorld] = GetPlayerVirtualWorld(playerid);

		Warung_Refresh(id);
		SendStaffMessage(X11_ARWIN, ""RED"%s"ARWIN1" has created Dynamic Shop ID: %d", GetAdminName(playerid), id);
	}
	else if(type == 2)
	{
		WarungData[id][warungPOS][0] = x;
		WarungData[id][warungPOS][1] = y;
		WarungData[id][warungPOS][2] = z;
		WarungData[id][warungType] = 2;
		WarungData[id][warungInterior] = GetPlayerInterior(playerid);
		WarungData[id][warungWorld] = GetPlayerVirtualWorld(playerid);

		Warung_Refresh(id);
		SendStaffMessage(X11_ARWIN, ""RED"%s"ARWIN1" has created Dynamic Electronics Shop ID: %d", GetAdminName(playerid), id);
	}
	else if(type == 3)
	{
		WarungData[id][warungPOS][0] = x;
		WarungData[id][warungPOS][1] = y;
		WarungData[id][warungPOS][2] = z;
		WarungData[id][warungType] = 3;
		WarungData[id][warungInterior] = GetPlayerInterior(playerid);
		WarungData[id][warungWorld] = GetPlayerVirtualWorld(playerid);

		Warung_Refresh(id);
		SendStaffMessage(X11_ARWIN, ""RED"%s"ARWIN1" has created Dynamic Clothes Shop ID: %d", GetAdminName(playerid), id);
	}
	Iter_Add(Warung, id);

	mysql_format(g_SQL, tss, sizeof(tss), "INSERT INTO `warung` SET `ShopID`=%d, `ShopX`=%f, `ShopY`=%f, `ShopZ`=%f, `ShopInterior`=%d, `ShopWorld`=%d, `ShopType`=%d",
	id, WarungData[id][warungPOS][0], WarungData[id][warungPOS][1], WarungData[id][warungPOS][2], WarungData[id][warungInterior], WarungData[id][warungWorld], WarungData[id][warungType]);
	mysql_tquery(g_SQL, tss, "OnWarungCreated", "dd", playerid, id);
	return 1;
}

CMD:removewarung(playerid, params[])
{
	if(CheckAdmin(playerid, 6)) return PermissionError(playerid);

	new id, icsr[255];
	if(sscanf(params, "d", id)) return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/removewarung [id]");
	if(!Iter_Contains(Warung, id)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Shop ID does not exist!");
	if(id < 0 || id > MAX_WARUNG) return ShowTDN(playerid, NOTIFICATION_ERROR, "Invalid Shop ID!");

	WarungData[id][warungPOS][0] = WarungData[id][warungPOS][1] = WarungData[id][warungPOS][2] = 0.0;
	WarungData[id][warungInterior] = WarungData[id][warungWorld] = WarungData[id][warungType] = 0;

	Warung_Refresh(id);
	SendStaffMessage(X11_ARWIN, ""RED"%s"ARWIN1" has Deleted Dynamic Shop ID: %d", GetAdminName(playerid), id);

	Iter_Remove(Warung, id);
	mysql_format(g_SQL, icsr, sizeof(icsr), "DELETE FROM `warung` WHERE `ShopID` = %d", id);
	mysql_tquery(g_SQL, icsr);
	return 1;
}

CMD:gotowarung(playerid, params[])
{
	if(CheckAdmin(playerid, 6)) return PermissionError(playerid);

	new id;
	if(sscanf(params, "d", id)) return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/gotowarung [id]");
	if(!Iter_Contains(Warung, id)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Shop ID does not exist!");
	if(id < 0 || id > MAX_WARUNG) return ShowTDN(playerid, NOTIFICATION_ERROR, "Invalid Shop ID!");

	SetPlayerPos(playerid, WarungData[id][warungPOS][0], WarungData[id][warungPOS][1], WarungData[id][warungPOS][2]);
	SetPlayerInterior(playerid, WarungData[id][warungInterior]);
	SetPlayerVirtualWorld(playerid, WarungData[id][warungWorld]);
	AccountData[playerid][pInDoor] = -1;
    AccountData[playerid][pInHouse] = -1;
    AccountData[playerid][pInBiz] = -1;
    AccountData[playerid][pInFamily] = -1;
    AccountData[playerid][pInRusun] = -1;
	SendStaffMessage(X11_ARWIN, ""RED"%s"ARWIN1" Teleported to Shop ID:%d", GetAdminName(playerid), id);
	return 1;
}

forward OnWarungCreated(playerid, id);
public OnWarungCreated(playerid, id)
{
	ShowTDN(playerid, NOTIFICATION_SUKSES, "Successfully created shop!");
	Warung_Save(id);
	return 1;
}

/* Hook */
hook OnPlayerKeyStateChange(playerid, newkeys, oldkeys)
{
	if(newkeys & KEY_YES && GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
	{
		new id = Warung_Nearest(playerid);
		if(id > -1)
		{
			if(IsPlayerInRangeOfPoint(playerid, 1.5, WarungData[id][warungPOS][0], WarungData[id][warungPOS][1], WarungData[id][warungPOS][2]))
			{
				if(WarungData[id][warungType] == 1)
				{
					ShowWarungTD(playerid, true);

					for(new i = 11; i < 22; i++)
						PlayerTextDrawHide(playerid, WarungTD[playerid][i]);

					new modelID[11] = {19567, 19570, 19896, 19998, 18632, 1603, 18979, 19036, 365, 18641, 19632};
					for(new i = 0; i < 11; i++)
					{
						PlayerTextDrawSetPreviewModel(playerid, WarungTD[playerid][11 + i], modelID[i]);
						PlayerTextDrawShow(playerid, WarungTD[playerid][11 + i]);
					}

					new stringItemName[11][32] = {
						"Jollof Rice", "Pure Water", "Cigarettes", "Lighter", "Fishing Rod",
						"Bait", "Helmet", "Mask", "Pilox", "Flashlight", "Campfire"
					};
					for(new i = 0; i < 11; i++)
					{
						PlayerTextDrawSetString(playerid, WarungTD[playerid][35 + i], stringItemName[i]);
						PlayerTextDrawShow(playerid, WarungTD[playerid][35 + i]);
					}

					for(new i = 22; i < 28; i++)
						PlayerTextDrawHide(playerid, WarungTD[playerid][i]);

					PlayerTextDrawShow(playerid, WarungTD[playerid][22]);
					PlayerTextDrawShow(playerid, WarungTD[playerid][26]);
					for(new i = 0; i < 10; i++)
					{
						if(pUnselectWarungUse[playerid] != -1 && pUnselectWarungUse[playerid] != i)
						{
							PlayerTextDrawColor(playerid, WarungTD[playerid][pUnselectWarungUse[playerid]], 59);
							PlayerTextDrawShow(playerid, WarungTD[playerid][pUnselectWarungUse[playerid]]);
						}
					}
				}
				else if(WarungData[id][warungType] == 2)
				{
					ShowPlayerDialog(playerid, DIALOG_WARUNG_ELEKTRONIK, DIALOG_STYLE_TABLIST_HEADERS, sprintf(""TCRP"Nexus City "WHITE"- Shop No.%02d", id),
					"Item Name\tPrice\
					\nVervhone (Smartphone)\t$1800\
					\n"GRAY"Radio\t"GRAY"$950\
					\nEarphone\t$300\
					\n"GRAY"Boombox\t"GRAY"$500\
					\nRace Tablet\t"GRAY"$2000", "Select", "Cancel");
				}
				else if(WarungData[id][warungType] == 3)
				{
					SetPlayerCameraFacingStore(playerid);
				}
			}
		}
	}
	return 1;
}

hook OnDialogResponse(playerid, dialogid, response, listitem, inputtext[])
{
	switch(dialogid)
	{
		case DIALOG_WARUNG_ELEKTRONIK:
		{
			if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "You have cancelled the selection");
			switch(listitem)
			{
				case 0: //smartphone
				{
					if(AccountData[playerid][pMoney] < 1800) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have enough money!");
					TakeMoney(playerid, 1800);

					Inventory_Add(playerid, "Smartphone", 18870);
					ShowItemBox(playerid, "Received 1x", "Smartphone", 18870);
				}
				case 1: // Radio
				{
					// if(AccountData[playerid][pRadio]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You already have a radio!");
					if(AccountData[playerid][pMoney] < 950) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have enough money!");
					TakeMoney(playerid, 950);

					// AccountData[playerid][pRadio] = 1;
					Inventory_Add(playerid, "Radio", 19942);
					ShowItemBox(playerid, "Received 1x", "Radio", 19942);
					ShowTDN(playerid, NOTIFICATION_SUKSES, "Purchase successful");

					/*new icsr[125];
					mysql_format(g_SQL, icsr, sizeof(icsr), "UPDATE `player_characters` SET `Char_Radio`=1 WHERE `pID`=%d", AccountData[playerid][pID]);
					mysql_tquery(g_SQL, icsr);*/
					
				}
				case 2: //Earphone
				{
					if(AccountData[playerid][pEarphone]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You already have earphones!");	
					if(AccountData[playerid][pMoney] < 300) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have enough money!");
					TakeMoney(playerid, 300);

					AccountData[playerid][pEarphone] = 1;
					ShowTDN(playerid, NOTIFICATION_SUKSES, "Purchase successful");

					new icsr[125];
					mysql_format(g_SQL, icsr, sizeof(icsr), "UPDATE `player_characters` SET `Char_Earphone`=1 WHERE `pID`=%d", AccountData[playerid][pID]);
					mysql_tquery(g_SQL, icsr);
				}
				case 3: //boombox
				{
					if(AccountData[playerid][pVip] < 1) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not a VIP user!");
					if(AccountData[playerid][pMoney] < 500) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have enough money!");
					if(PlayerHasItem(playerid, "Boombox")) return ShowTDN(playerid, NOTIFICATION_ERROR, "You already have a boombox!");

					TakeMoney(playerid, 500);
					Inventory_Add(playerid, "Boombox", 2103);
					ShowItemBox(playerid, "Received 1x", "Boombox", 2103);
				}
				case 4: //race tablet
				{
				
					if(AccountData[playerid][pMoney] < 2000) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have enough money!");
					if(PlayerHasItem(playerid, "Race Tablet")) return ShowTDN(playerid, NOTIFICATION_ERROR, "You already have a Race Tablet!");

					TakeMoney(playerid, 2000);
					Inventory_Add(playerid, "Race Tablet", 19894);
					ShowItemBox(playerid, "Received 1x", "Race Tablet", 19894);
				}
			}
		}
		case DIALOG_WARUNG:
		{
			if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "You have cancelled the selection");
			switch(listitem)
			{
				case 0: // nasi uduk
				{
					ShowPlayerDialog(playerid, DIALOG_BUY_NASIUDUK, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Shop", 
					"You will buy Jollof Rice for "GREEN"$250/pcs\n"YELLOW"(Enter how many you want to buy):", "Buy", "Cancel");
				}
				case 1: //mineral water
				{
					ShowPlayerDialog(playerid, DIALOG_BUY_AIRMINERAL, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Shop", 
					"You will buy Pure Water for "GREEN"$200/pcs\n"YELLOW"(Enter how many you want to buy):", "Buy", "Cancel");
				}
				case 2: //Cigarettes
				{
					if(AccountData[playerid][pMoney] < 55) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have enough money!");
					TakeMoney(playerid, 55);

					Inventory_Add(playerid, "Cigarettes", 19896, 12);
					ShowItemBox(playerid, "Received 12x", "Cigarettes", 19896);
				}
				case 3: //Lighter
				{
					if(AccountData[playerid][pMoney] < 150) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have enough money!");
					TakeMoney(playerid, 150);

					Inventory_Add(playerid, "Lighter", 19998);
					ShowItemBox(playerid, "Received 1x", "Lighter", 19998);
				}
				case 4: // Fishing Rod
				{
					if(AccountData[playerid][pMoney] < 80) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have enough money!");
					TakeMoney(playerid, 80);

					Inventory_Add(playerid, "Fishing Rod", 18632);
					ShowItemBox(playerid, "Received 1x", "Fishing Rod", 18632);
				}
				case 5: // Bait
				{
					ShowPlayerDialog(playerid, DIALOG_BUY_UMPAN, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Shop", 
					"You will buy Bait for "GREEN"$18/bait\n"YELLOW"(Enter how many you want to buy)", "Buy", "Cancel");
				}
				case 6: //Helmet
				{
					if(AccountData[playerid][pHelmet]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You already have a helmet!");
					if(AccountData[playerid][pMoney] < 150) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have enough money!");
					TakeMoney(playerid, 150);
					AccountData[playerid][pHelmet] = 1;
					ShowTDN(playerid, NOTIFICATION_SUKSES, "Purchase successful");	
				}
				case 7: // mask
				{
					if(AccountData[playerid][pMoney] < 650) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have enough money!");
					TakeMoney(playerid, 650);

					Inventory_Add(playerid, "Mask", 19036);
					ShowItemBox(playerid, "Received 1x", "Mask", 19036);
				}
				case 8:
				{
					if(AccountData[playerid][pMoney] < 10000) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have enough money!");
					TakeMoney(playerid, 10000);

					Inventory_Add(playerid, "Pilox", 365);
					ShowItemBox(playerid, "Received 1x", "Pilox", 365);
				}
				case 9:
				{
					if(AccountData[playerid][pMoney] < 1000) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have enough money!");
					TakeMoney(playerid, 1000);

					Inventory_Add(playerid, "Flashlight", 18641);
					ShowItemBox(playerid, "Received 1x", "Flashlight", 18641);
				}
				case 10:
				{
					if(AccountData[playerid][pVip] < 1) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not a VIP user!");
					if(AccountData[playerid][pMoney] < 2500) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have enough money!");
					TakeMoney(playerid, 2500);

					Inventory_Add(playerid, "Campfire", 19632);
					ShowItemBox(playerid, "Received 1x", "Campfire", 19632);
				}
			}
		}
		case DIALOG_BUY_NASIUDUK:
		{
			if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "You have cancelled the selection!");
		
			if(isnull(inputtext))
			{
				return ShowPlayerDialog(playerid, DIALOG_BUY_NASIUDUK, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Shop",
				"Error: Cannot be left empty!\nYou will buy Jollof Rice for "GREEN"$250/pcs\n"YELLOW"(Enter how many you want to buy):", "Buy", "Cancel");
			}

			if(!IsNumeric(inputtext))
			{
				return ShowPlayerDialog(playerid, DIALOG_BUY_NASIUDUK, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Shop",
				"Error: Only numbers can be entered!\nYou will buy Jollof Rice for "GREEN"$250/pcs\n"YELLOW"(Enter how many you want to buy):", "Buy", "Cancel");
			}

			if(strval(inputtext) < 1 || strval(inputtext) > (strval(inputtext) * 250))
			{
				return ShowPlayerDialog(playerid, DIALOG_BUY_NASIUDUK, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Shop",
				"Error: Invalid quantity!\nYou will buy Jollof Rice for "GREEN"$250/pcs\n"YELLOW"(Enter how many you want to buy):", "Buy", "Cancel");
			}
			new quantity = strval(inputtext);
			new value = quantity * 250;

			if(value > AccountData[playerid][pMoney]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have enough money!");
			if(GetTotalWeightFloat(playerid) >= 50) return ShowTDN(playerid, NOTIFICATION_ERROR, "Your inventory is full!");
			TakeMoney(playerid, value);

			Inventory_Add(playerid, "Jollof Rice", 19567, quantity);
			ShowItemBox(playerid, sprintf("Received %dx", quantity), "Jollof Rice", 19567);
		}
		case DIALOG_BUY_AIRMINERAL:
		{
			if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "You have cancelled the selection!");
		
			if(isnull(inputtext))
			{
				return ShowPlayerDialog(playerid, DIALOG_BUY_AIRMINERAL, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Shop",
				"Error: Cannot be left empty!\nYou will buy Pure Water for "GREEN"$200/pcs\n"YELLOW"(Enter how many you want to buy):", "Buy", "Cancel");
			}

			if(!IsNumeric(inputtext))
			{
				return ShowPlayerDialog(playerid, DIALOG_BUY_AIRMINERAL, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Shop",
				"Error: Only numbers can be entered!\nYou will buy Pure Water for "GREEN"$200/pcs\n"YELLOW"(Enter how many you want to buy):", "Buy", "Cancel");
			}

			if(strval(inputtext) < 1 || strval(inputtext) > (strval(inputtext) * 200))
			{
				return ShowPlayerDialog(playerid, DIALOG_BUY_AIRMINERAL, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Shop",
				"Error: Invalid quantity!\nYou will buy Pure Water for "GREEN"$200/pcs\n"YELLOW"(Enter how many you want to buy):", "Buy", "Cancel");
			}
			new quantity = strval(inputtext);
			new value = quantity * 200;

			if(value > AccountData[playerid][pMoney]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have enough money!");
			if(GetTotalWeightFloat(playerid) >= 50) return ShowTDN(playerid, NOTIFICATION_ERROR, "Your inventory is full!");
			TakeMoney(playerid, value);

			Inventory_Add(playerid, "Pure Water", 19570, quantity);
			ShowItemBox(playerid, sprintf("Received %dx", quantity), "Pure Water", 19570);
		}
		case DIALOG_BUY_UMPAN:
		{
			if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "You have cancelled the selection!");
		
			if(isnull(inputtext))
			{
				return ShowPlayerDialog(playerid, DIALOG_BUY_UMPAN, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Shop",
				"Error: Cannot be left empty!\nYou will buy Bait for "GREEN"$18/pcs\n"YELLOW"(Enter how many you want to buy):", "Buy", "Cancel");
			}

			if(!IsNumeric(inputtext))
			{
				return ShowPlayerDialog(playerid, DIALOG_BUY_UMPAN, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Shop",
				"Error: Only numbers can be entered!\nYou will buy Bait for "GREEN"$18/pcs\n"YELLOW"(Enter how many you want to buy):", "Buy", "Cancel");
			}

			if(strval(inputtext) < 1 || strval(inputtext) > (strval(inputtext) * 18))
			{
				return ShowPlayerDialog(playerid, DIALOG_BUY_UMPAN, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Shop",
				"Error: Invalid quantity!\nYou will buy Bait for "GREEN"$18/pcs\n"YELLOW"(Enter how many you want to buy):", "Buy", "Cancel");
			}
			new quantity = strval(inputtext);
			new value = quantity * 18;

			if(AccountData[playerid][pMoney] < value) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have enough money!");
			if(GetTotalWeightFloat(playerid) >= 50) return ShowTDN(playerid, NOTIFICATION_ERROR, "Your inventory is full!");
			TakeMoney(playerid, value);

			Inventory_Add(playerid, "Bait", 1603, quantity);
			ShowItemBox(playerid, sprintf("Received %dx", quantity), "Bait", 1603);
		}
	}
	return 1;
}

ShowWarungTD(playerid, bool:Chess7)
{
	if(Chess7)
	{
		for(new i = 0; i < 46; i++)
		{
			PlayerTextDrawShow(playerid, WarungTD[playerid][i]);
			SelectTextDraw(playerid, COLOR_BLUE);
		}
	}
	else
	{
		for(new i = 0; i < 46; i++)
		{
			PlayerTextDrawHide(playerid, WarungTD[playerid][i]);
			CancelSelectTextDraw(playerid);
		}
	}
	return 1;
}

stock BuyProdukWarung(playerid, itemid)
{
	new harga = WarungHarga[itemid];
	if(harga > AccountData[playerid][pMoney]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have enough money!");

	switch(itemid)
	{
		case 0:
		{
			if(GetTotalWeightFloat(playerid) >= 50) return ShowTDN(playerid, NOTIFICATION_ERROR, "Your inventory is full!");
			TakeMoney(playerid, harga);

			Inventory_Add(playerid, "Jollof Rice", 19567, 1);
			ShowItemBox(playerid, "Received 1x", "Jollof Rice", 19567);
			Info(playerid, "You successfully bought 1 Jollof Rice");
			pSelectWarungUse[playerid] = -1;
			pUnselectWarungUse[playerid] = -1;
		}
		case 1:
		{
			if(GetTotalWeightFloat(playerid) >= 50) return ShowTDN(playerid, NOTIFICATION_ERROR, "Your inventory is full!");
			TakeMoney(playerid, harga);

			Inventory_Add(playerid, "Pure Water", 19570, 1);
			ShowItemBox(playerid, "Received 1x", "Pure Water", 19570);
			Info(playerid, "You successfully bought 1 Pure Water");
			pSelectWarungUse[playerid] = -1;
			pUnselectWarungUse[playerid] = -1;
		}
		case 2:
		{
			TakeMoney(playerid, harga);
			Inventory_Add(playerid, "Cigarettes", 19896, 12);
			ShowItemBox(playerid, "Received 12x", "Cigarettes", 19896);
			Info(playerid, "You successfully bought 1 pack of Cigarettes");
			pSelectWarungUse[playerid] = -1;
			pUnselectWarungUse[playerid] = -1;
		}
		case 3:
		{
			TakeMoney(playerid, harga);
			Inventory_Add(playerid, "Lighter", 19998);
			ShowItemBox(playerid, "Received 1x", "Lighter", 19998);
			Info(playerid, "You successfully bought 1 Lighter");
			pSelectWarungUse[playerid] = -1;
			pUnselectWarungUse[playerid] = -1;
		}
		case 4:
		{
			TakeMoney(playerid, harga);
			Inventory_Add(playerid, "Fishing Rod", 18632);
			ShowItemBox(playerid, "Received 1x", "Fishing Rod", 18632);
			Info(playerid, "You successfully bought 1 Fishing Rod");
			pSelectWarungUse[playerid] = -1;
			pUnselectWarungUse[playerid] = -1;
		}
		case 5:
		{
			if(GetTotalWeightFloat(playerid) >= 50) return ShowTDN(playerid, NOTIFICATION_ERROR, "Your inventory is full!");
			TakeMoney(playerid, harga);

			Inventory_Add(playerid, "Bait", 1603, 1);
			ShowItemBox(playerid, "Received 1x", "Bait", 1603);
			Info(playerid, "You successfully bought 1 Bait");
			pSelectWarungUse[playerid] = -1;
			pUnselectWarungUse[playerid] = -1;
		}
		case 6:
		{
			if(AccountData[playerid][pHelmet]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You already have a helmet!");
			TakeMoney(playerid, harga);
			AccountData[playerid][pHelmet] = 1;
			ShowTDN(playerid, NOTIFICATION_SUKSES, "Purchase successful");	
			Info(playerid, "You successfully bought a Helmet");
			pSelectWarungUse[playerid] = -1;
			pUnselectWarungUse[playerid] = -1;
		}
		case 7:
		{
			TakeMoney(playerid, harga);
			Inventory_Add(playerid, "Mask", 19036);
			ShowItemBox(playerid, "Received 1x", "Mask", 19036);
			Info(playerid, "You successfully bought a Mask");
			pSelectWarungUse[playerid] = -1;
			pUnselectWarungUse[playerid] = -1;
		}
		case 8:
		{
			TakeMoney(playerid, harga);
			Inventory_Add(playerid, "Pilox", 365);
			ShowItemBox(playerid, "Received 1x", "Pilox", 365);
			Info(playerid, "You successfully bought Pilox");
			pSelectWarungUse[playerid] = -1;
			pUnselectWarungUse[playerid] = -1;
		}
		case 9:
		{
			TakeMoney(playerid, 1000);
			Inventory_Add(playerid, "Flashlight", 18641);
			ShowItemBox(playerid, "Received 1x", "Flashlight", 18641);
			Info(playerid, "You successfully bought a Flashlight");
			pSelectWarungUse[playerid] = -1;
			pUnselectWarungUse[playerid] = -1;
		}
		case 10:
		{
			if(AccountData[playerid][pVip] < 1) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not a VIP user!");
			TakeMoney(playerid, harga);

			Inventory_Add(playerid, "Campfire", 19632);
			ShowItemBox(playerid, "Received 1x", "Campfire", 19632);
			Info(playerid, "You successfully bought a Campfire");
			pSelectWarungUse[playerid] = -1;
			pUnselectWarungUse[playerid] = -1;
		}
	}
	return 1;
}