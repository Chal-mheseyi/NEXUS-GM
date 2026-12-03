#if defined _vehicles_quickkeys_included
	#endinput
#endif
#define _vehicles_quickkeys_included

// Interaction hints for the Android context button.
// The app shows a button when the server sends a hint (see ui_shortkeys.inc):
//   vehicle, at the back of it   -> "Vehicle"                      (runs /vmenu)
//   driving                      -> "Start Engine" / "Stop Engine" (runs /en)
//   house entrance               -> "Enter"  (Y)
//   business / door entrance     -> "Enter"  (F)
//   inside a business or door    -> "Exit"   (F) at the exit point
//   at a business counter        -> "Buy"                          (runs /buy)
// Start the scanner once from OnGameModeInit:  SetTimer("VehHint_Scan", 700, true);

stock Vehicle_FindBootNearby(playerid)
{
	new vehid = GetNearestVehicleToPlayer(playerid, 5.0, false);
	if(vehid == INVALID_VEHICLE_ID) return INVALID_VEHICLE_ID;

	new Float:bx, Float:by, Float:bz;
	GetVehicleBoot(vehid, bx, by, bz);
	if(!IsPlayerInRangeOfPoint(playerid, 3.5, bx, by, bz)) return INVALID_VEHICLE_ID;
	return vehid;
}

stock Vehicle_OpenMenuNearby(playerid)
{
	new vehid = Vehicle_FindBootNearby(playerid);
	if(vehid == INVALID_VEHICLE_ID) return 0;

	NearestVehicleID[playerid] = vehid;
	ShowPlayerDialog(playerid, DIALOG_VEHICLE_MENU, DIALOG_STYLE_LIST, ""TCRP"Nexus City "WHITE"- Vehicle Menu",
		"Lock/Unlock\n"GRAY"Lights\nOpen/Close Hood\n"GRAY"Open/Close Trunk\nVehicle Storage\n"GRAY"Holster\nEnter Trunk",
		"Select", "Cancel");
	return 1;
}

CMD:vmenu(playerid, params[])
{
	if(!AccountData[playerid][pSpawned]) return 1;
	if(AccountData[playerid][pInjured]) return 1;
	if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT) return 1;

	if(!Vehicle_OpenMenuNearby(playerid))
		return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not near a vehicle trunk!");
	return 1;
}

// Kept so the call in Main.pwn still compiles: H on foot at a vehicle opens the menu.
stock Vehicle_QuickKeys(playerid, newkeys, oldkeys)
{
	if(!PRESSED(KEY_CTRL_BACK)) return 1;
	if(!AccountData[playerid][pSpawned] || AccountData[playerid][pInjured]) return 1;
	if(GetPlayerState(playerid) == PLAYER_STATE_ONFOOT) Vehicle_OpenMenuNearby(playerid);
	return 1;
}

forward VehHint_Scan();
public VehHint_Scan()
{
	foreach(new i : Player)
	{
		if(!AccountData[i][pSpawned] || AccountData[i][pInjured]) continue;
		if(gHintText[i][0]) continue; // a [Y] prompt is already showing, it wins
		if(AccountData[i][ActivityTime] != 0) continue;

		new pstate = GetPlayerState(i);

		// Driving: engine on/off
		if(pstate == PLAYER_STATE_DRIVER)
		{
			if(AccountData[i][pTurningEngine]) continue;

			new vehid = GetPlayerVehicleID(i);
			if(!IsEngineVehicle(vehid)) continue;

			if(!GetEngineStatus(vehid))
			{
				GameTextForPlayer(i, "~INT~/en|Start Engine", 900, 3);
			}
			else
			{
				new Float:vx, Float:vy, Float:vz;
				GetVehicleVelocity(vehid, vx, vy, vz);
				if(floatsqroot(vx * vx + vy * vy + vz * vz) * 180.0 < 3.0)
					GameTextForPlayer(i, "~INT~/en|Stop Engine", 900, 3);
			}
			continue;
		}

		if(pstate != PLAYER_STATE_ONFOOT) continue;

		// Inside a business: buy at the counter, or leave at the exit
		new inbiz = AccountData[i][pInBiz];
		if(inbiz != -1 && Iter_Contains(Bisnis, inbiz))
		{
			if(Biz_AtPoint(i, inbiz) && BisnisData[inbiz][bProd] > 0)
			{
				GameTextForPlayer(i, "~INT~/buy|Buy", 900, 3);
				continue;
			}
			if(IsPlayerInRangeOfPoint(i, 2.8, BisnisData[inbiz][bIntposX], BisnisData[inbiz][bIntposY], BisnisData[inbiz][bIntposZ]))
			{
				GameTextForPlayer(i, "~INT~F|Exit", 900, 3);
				continue;
			}
		}

		// Inside a door interior: leave at the exit
		new indoor = AccountData[i][pInDoor];
		if(indoor != -1 && Iter_Contains(Doors, indoor))
		{
			if(IsPlayerInRangeOfPoint(i, 1.5, DoorData[indoor][dIntposX], DoorData[indoor][dIntposY], DoorData[indoor][dIntposZ]))
			{
				GameTextForPlayer(i, "~INT~F|Exit", 900, 3);
				continue;
			}
		}

		// Entrances: businesses and doors use F
		new bool:hit = false;
		foreach(new bid : Bisnis)
		{
			if(IsPlayerInRangeOfPoint(i, 2.8, BisnisData[bid][bExtposX], BisnisData[bid][bExtposY], BisnisData[bid][bExtposZ]))
			{
				hit = true;
				break;
			}
		}
		if(!hit)
		{
			foreach(new did : Doors)
			{
				if(IsPlayerInRangeOfPoint(i, 1.5, DoorData[did][dExtposX], DoorData[did][dExtposY], DoorData[did][dExtposZ]))
				{
					hit = true;
					break;
				}
			}
		}
		if(hit)
		{
			GameTextForPlayer(i, "~INT~F|Enter", 900, 3);
			continue;
		}

		// House entrance uses Y
		foreach(new hid : House)
		{
			if(IsPlayerInRangeOfPoint(i, 1.0, HouseData[hid][hsExtPos][0], HouseData[hid][hsExtPos][1], HouseData[hid][hsExtPos][2]))
			{
				hit = true;
				break;
			}
		}
		if(hit)
		{
			GameTextForPlayer(i, "~INT~Y|Enter", 900, 3);
			continue;
		}

		// Vehicle: at the back of it
		if(Vehicle_FindBootNearby(i) != INVALID_VEHICLE_ID)
			GameTextForPlayer(i, "~INT~/vmenu|Vehicle", 900, 3);
	}
	return 1;
}
