// ============================================================
//  NEPA v3 (needs nepa_system.inc, included BEFORE the ATM)
//  - Prepaid light units per house   (/meter /buyunits)
//  - Physical generators: buy the "Generator" item at an
//    electronics store, place it outside near your house
//    (/placegen), fuel it (/genfuel), start it (/generator)
//    and carry it back with /pickupgen
//  - Phone battery + charging        (/battery /chargephone)
//  - Electricians speed up fixes and get paid, /reportpower
//  Tables: nepa_players, nepa_house  (see nepa_tables.sql)
//  Include this file AFTER dyn_house, electric_funcs and phone_funcs.
// ============================================================
#include <YSI\y_hooks>

#define NEPA_UNIT_PRICE         100     // $ per prepaid unit
#define NEPA_UNIT_MINUTES       30      // 1 unit used every X minutes (owner online)
#define NEPA_STARTER_UNITS      100     // free units for houses that have no meter yet
#define NEPA_MAX_UNITS          1000
#define NEPA_FUEL_PRICE         50      // $ per liter
#define NEPA_FUEL_MAX           50      // liters
#define NEPA_FUEL_WARN          5       // low fuel warning (liters)
#define NEPA_GEN_MINUTES        10      // 1 liter burned every X minutes while it is running
#define NEPA_GEN_MODEL          920     // generator object
#define NEPA_GEN_Z              (-0.9)  // object height offset (change this if it floats or sinks)
#define NEPA_GEN_RANGE          35.0    // max distance from your front door
#define NEPA_GEN_COOLDOWN       60      // seconds before a hot generator can be carried
#define NEPA_BAT_MINUTES        4       // phone loses 1% every X minutes
#define NEPA_ELEC_PAY_PER_MIN   400     // $ per minute an electrician helped
#define NEPA_ELEC_PAY_MAX       5000

new NepaHousesLoaded,
	NepaHouseInit[MAX_RUMAH],
	NepaHouseUnits[MAX_RUMAH],
	NepaHouseGen[MAX_RUMAH],            // 1 = a generator is placed outside this house
	NepaHouseFuel[MAX_RUMAH],
	NepaHouseGenOn[MAX_RUMAH],
	Float:NepaGenPos[MAX_RUMAH][4],
	NepaGenInt[MAX_RUMAH],
	NepaGenVw[MAX_RUMAH],
	NepaGenCool[MAX_RUMAH],
	NepaGenLow[MAX_RUMAH],
	NepaGenHasObj[MAX_RUMAH],
	STREAMER_TAG_OBJECT:NepaGenObj[MAX_RUMAH],
	STREAMER_TAG_3D_TEXT_LABEL:NepaGenLabel[MAX_RUMAH];

new NepaBatLoaded[MAX_PLAYERS],
	NepaCharging[MAX_PLAYERS],
	NepaChargeSec[MAX_PLAYERS],
	NepaHelped[MAX_PLAYERS],
	NepaReportTick[MAX_PLAYERS],
	NepaMinute;

// ---------------------------------------------------------------
//  The generator object + label
// ---------------------------------------------------------------
stock Nepa_GenLabelText(h, str[], len)
{
	format(str, len, ""YELLOW"[Generator]\n%s\n"WHITE"Fuel: %d/%dL", NepaHouseGenOn[h] ? ""GREEN"RUNNING" : ""RED"OFF", NepaHouseFuel[h], NEPA_FUEL_MAX);
	return 1;
}

stock Nepa_GenRefresh(h)
{
	if(NepaGenHasObj[h])
	{
		DestroyDynamicObject(NepaGenObj[h]);
		DestroyDynamic3DTextLabel(NepaGenLabel[h]);
		NepaGenHasObj[h] = 0;
	}
	if(!NepaHouseGen[h]) return 1;

	new str[128];
	Nepa_GenLabelText(h, str, sizeof(str));

	NepaGenObj[h] = CreateDynamicObject(NEPA_GEN_MODEL, NepaGenPos[h][0], NepaGenPos[h][1], NepaGenPos[h][2] + NEPA_GEN_Z, 0.0, 0.0, NepaGenPos[h][3], NepaGenVw[h], NepaGenInt[h], -1, 150.0, 0.0);
	NepaGenLabel[h] = CreateDynamic3DTextLabel(str, -1, NepaGenPos[h][0], NepaGenPos[h][1], NepaGenPos[h][2] + 0.9, 8.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, NepaGenVw[h], NepaGenInt[h]);
	NepaGenHasObj[h] = 1;
	return 1;
}

stock Nepa_GenUpdateLabel(h)
{
	if(!NepaGenHasObj[h]) return 0;

	new str[128];
	Nepa_GenLabelText(h, str, sizeof(str));
	UpdateDynamic3DTextLabelText(NepaGenLabel[h], -1, str);
	return 1;
}

// ---------------------------------------------------------------
//  House data (load / save)
// ---------------------------------------------------------------
stock Nepa_SaveHouse(h)
{
	new query[500];
	mysql_format(g_SQL, query, sizeof(query), "INSERT INTO `nepa_house` (`houseid`,`units`,`hasgen`,`fuel`,`genon`,`genx`,`geny`,`genz`,`gena`,`genint`,`genvw`) VALUES (%d,%d,%d,%d,%d,%f,%f,%f,%f,%d,%d) ON DUPLICATE KEY UPDATE `units`=%d, `hasgen`=%d, `fuel`=%d, `genon`=%d, `genx`=%f, `geny`=%f, `genz`=%f, `gena`=%f, `genint`=%d, `genvw`=%d",
	h, NepaHouseUnits[h], NepaHouseGen[h], NepaHouseFuel[h], NepaHouseGenOn[h], NepaGenPos[h][0], NepaGenPos[h][1], NepaGenPos[h][2], NepaGenPos[h][3], NepaGenInt[h], NepaGenVw[h],
	NepaHouseUnits[h], NepaHouseGen[h], NepaHouseFuel[h], NepaHouseGenOn[h], NepaGenPos[h][0], NepaGenPos[h][1], NepaGenPos[h][2], NepaGenPos[h][3], NepaGenInt[h], NepaGenVw[h]);
	mysql_tquery(g_SQL, query);
	return 1;
}

forward LoadNepaHouses();
public LoadNepaHouses()
{
	new rows = cache_num_rows(), h;
	for(new i = 0; i < rows; i++)
	{
		cache_get_value_name_int(i, "houseid", h);
		if(h < 0 || h >= MAX_RUMAH) continue;

		cache_get_value_name_int(i, "units", NepaHouseUnits[h]);
		cache_get_value_name_int(i, "hasgen", NepaHouseGen[h]);
		cache_get_value_name_int(i, "fuel", NepaHouseFuel[h]);
		cache_get_value_name_float(i, "genx", NepaGenPos[h][0]);
		cache_get_value_name_float(i, "geny", NepaGenPos[h][1]);
		cache_get_value_name_float(i, "genz", NepaGenPos[h][2]);
		cache_get_value_name_float(i, "gena", NepaGenPos[h][3]);
		cache_get_value_name_int(i, "genint", NepaGenInt[h]);
		cache_get_value_name_int(i, "genvw", NepaGenVw[h]);
		NepaHouseGenOn[h] = 0; // generators are off after a restart
		NepaHouseInit[h] = 1;

		// old generators from before v3 have no position: they are gone
		if(NepaHouseGen[h] && NepaGenPos[h][0] == 0.0 && NepaGenPos[h][1] == 0.0) NepaHouseGen[h] = 0;

		if(NepaHouseGen[h]) Nepa_GenRefresh(h);
	}
	NepaHousesLoaded = 1;
	printf("[NEPA]: House meters loaded %d", rows);
	return 1;
}

// houses without a meter yet get some free starter units (so nobody is suddenly in the dark)
stock Nepa_HouseCheck(h)
{
	if(!NepaHousesLoaded) return 0;
	if(NepaHouseInit[h]) return 1;

	NepaHouseInit[h] = 1;
	NepaHouseUnits[h] = NEPA_STARTER_UNITS;
	NepaHouseGen[h] = 0;
	NepaHouseFuel[h] = 0;
	NepaHouseGenOn[h] = 0;
	Nepa_SaveHouse(h);
	return 1;
}

stock Nepa_HousePowered(h)
{
	// a running generator with fuel always gives light
	if(NepaHouseGen[h] && NepaHouseGenOn[h] && NepaHouseFuel[h] > 0) return 1;

	if(!NepaHousesLoaded) return NepaOut ? 0 : 1; // meters not loaded: just follow the grid
	Nepa_HouseCheck(h);

	if(!NepaOut && NepaHouseUnits[h] > 0) return 1;
	return 0;
}

// commands that change house data only work when the database is ready
stock Nepa_Ready(playerid)
{
	if(!NepaHousesLoaded)
	{
		Error(playerid, "The meter database is not ready. Ask an admin to run nepa_tables.sql and restart.");
		return 0;
	}
	return 1;
}

// the house the player is standing in (or -1)
stock Nepa_InsideHouse(playerid)
{
	if(GetPlayerInterior(playerid) == 0 && GetPlayerVirtualWorld(playerid) == 0) return -1;

	new h = AccountData[playerid][pInHouse];
	if(h < 0 || h >= MAX_RUMAH || !Iter_Contains(House, h)) return -1;
	return h;
}

// called by nepa_system.inc: is it dark for a player who is indoors?
Nepa_IndoorDark(playerid)
{
	new h = Nepa_InsideHouse(playerid);
	if(h == -1) return NepaOut ? 1 : 0;                      // shops, hospital...: follow the grid
	if(HouseData[h][hsOwnerID] == 0) return NepaOut ? 1 : 0; // unowned houses follow the grid
	return Nepa_HousePowered(h) ? 0 : 1;
}

// 0 = can't charge, 1 = charging in a powered house, 2 = charging in a running car
stock Nepa_CanCharge(playerid)
{
	new h = Nepa_InsideHouse(playerid);
	if(h != -1)
	{
		if(HouseData[h][hsOwnerID] == 0) return NepaOut ? 0 : 1;
		return Nepa_HousePowered(h) ? 1 : 0;
	}

	if(IsPlayerInAnyVehicle(playerid))
	{
		new engine, lights, alarm, doors, bonnet, boot, objective;
		GetVehicleParamsEx(GetPlayerVehicleID(playerid), engine, lights, alarm, doors, bonnet, boot, objective);
		if(engine == 1) return 2;
	}
	return 0;
}

stock Nepa_OwnHouse(playerid)
{
	new h = Nepa_InsideHouse(playerid);
	if(h == -1)
	{
		Error(playerid, "You must be inside your house to do this.");
		return -1;
	}
	if(HouseData[h][hsOwnerID] == 0 || HouseData[h][hsOwnerID] != AccountData[playerid][pID])
	{
		Error(playerid, "This is not your house.");
		return -1;
	}
	Nepa_HouseCheck(h);
	return h;
}

// the online owner of a house (or INVALID_PLAYER_ID)
stock Nepa_OwnerOf(h)
{
	foreach(new i : Player)
	{
		if(SQL_IsCharacterLogged(i) && AccountData[i][pID] == HouseData[h][hsOwnerID]) return i;
	}
	return INVALID_PLAYER_ID;
}

// ---------------------------------------------------------------
//  Physical generator: place, pick up, start, fuel
// ---------------------------------------------------------------
// the placed generator the player is standing next to (or -1)
stock Nepa_NearGen(playerid)
{
	foreach(new h : House)
	{
		if(!NepaHouseGen[h]) continue;
		if(GetPlayerInterior(playerid) != NepaGenInt[h] || GetPlayerVirtualWorld(playerid) != NepaGenVw[h]) continue;
		if(IsPlayerInRangeOfPoint(playerid, 3.5, NepaGenPos[h][0], NepaGenPos[h][1], NepaGenPos[h][2])) return h;
	}
	return -1;
}

stock Nepa_OwnNearGen(playerid)
{
	new h = Nepa_NearGen(playerid);
	if(h == -1)
	{
		Error(playerid, "You must stand next to your generator (outside your house).");
		return -1;
	}
	if(HouseData[h][hsOwnerID] == 0 || HouseData[h][hsOwnerID] != AccountData[playerid][pID])
	{
		Error(playerid, "This is not your generator.");
		return -1;
	}
	return h;
}

CMD:placegen(playerid, params[])
{
	if(!SQL_IsCharacterLogged(playerid)) return 0;
	if(!Nepa_Ready(playerid)) return 1;
	if(!PlayerHasItem(playerid, "Generator")) return Error(playerid, "You don't have a Generator. Buy one at an electronics store.");
	if(GetPlayerInterior(playerid) != 0 || GetPlayerVirtualWorld(playerid) != 0) return Error(playerid, "A generator must be placed outside, near the front of your house.");
	if(IsPlayerInAnyVehicle(playerid)) return Error(playerid, "Get out of the vehicle first.");

	// your nearest house
	new best = -1, Float:bestd = NEPA_GEN_RANGE;
	foreach(new h : House)
	{
		if(HouseData[h][hsOwnerID] == 0 || HouseData[h][hsOwnerID] != AccountData[playerid][pID]) continue;

		new Float:d = GetPlayerDistanceFromPoint(playerid, HouseData[h][hsExtPos][0], HouseData[h][hsExtPos][1], HouseData[h][hsExtPos][2]);
		if(d < bestd)
		{
			bestd = d;
			best = h;
		}
	}
	if(best == -1) return Error(playerid, "You must be near the front of your own house (within %d meters).", floatround(NEPA_GEN_RANGE));
	if(NepaHouseGen[best]) return Error(playerid, "Your house already has a generator outside. Use /pickupgen first.");

	Nepa_HouseCheck(best);

	new Float:x, Float:y, Float:z, Float:a;
	GetPlayerPos(playerid, x, y, z);
	GetPlayerFacingAngle(playerid, a);

	NepaGenPos[best][0] = x + (1.0 * floatsin(-a, degrees));
	NepaGenPos[best][1] = y + (1.0 * floatcos(-a, degrees));
	NepaGenPos[best][2] = z;
	NepaGenPos[best][3] = a;
	NepaGenInt[best] = GetPlayerInterior(playerid);
	NepaGenVw[best] = GetPlayerVirtualWorld(playerid);

	Inventory_Remove(playerid, "Generator", 1);
	ShowItemBox(playerid, "Removed 1x", "Generator", NEPA_GEN_MODEL);

	NepaHouseGen[best] = 1;
	NepaHouseGenOn[best] = 0;
	NepaGenCool[best] = 0;
	NepaGenLow[best] = 0;
	Nepa_SaveHouse(best);
	Nepa_GenRefresh(best);

	ShowTDN(playerid, NOTIFICATION_SUKSES, "Generator placed! Add fuel with /genfuel and start it with /generator.");
	return 1;
}

CMD:pickupgen(playerid, params[])
{
	if(!SQL_IsCharacterLogged(playerid)) return 0;
	if(!Nepa_Ready(playerid)) return 1;

	new h = Nepa_OwnNearGen(playerid);
	if(h == -1) return 1;

	if(NepaHouseGenOn[h]) return Error(playerid, "Switch the generator off first (/generator).");

	new left = NEPA_GEN_COOLDOWN - (gettime() - NepaGenCool[h]);
	if(NepaGenCool[h] && left > 0) return Error(playerid, "The generator is still hot! Wait %d more second(s).", left);
	if(GetTotalWeightFloat(playerid) >= 50) return Error(playerid, "Your inventory is full!");

	Inventory_Add(playerid, "Generator", NEPA_GEN_MODEL, 1);
	ShowItemBox(playerid, "Received 1x", "Generator", NEPA_GEN_MODEL);

	NepaHouseGen[h] = 0;
	NepaGenCool[h] = 0;
	Nepa_SaveHouse(h);
	Nepa_GenRefresh(h);

	ShowTDN(playerid, NOTIFICATION_SUKSES, sprintf("You picked up your generator. %d liters of fuel stay in your tank.", NepaHouseFuel[h]));
	return 1;
}

CMD:generator(playerid, params[])
{
	if(!SQL_IsCharacterLogged(playerid)) return 0;
	if(!Nepa_Ready(playerid)) return 1;

	new h = Nepa_OwnNearGen(playerid);
	if(h == -1) return 1;

	if(NepaHouseGenOn[h])
	{
		NepaHouseGenOn[h] = 0;
		NepaGenCool[h] = gettime();
		ShowTDN(playerid, NOTIFICATION_INFO, "You switched the generator OFF. Let it cool before carrying it.");
	}
	else
	{
		if(NepaHouseFuel[h] < 1) return Error(playerid, "The generator has no fuel. Use /genfuel.");

		NepaHouseGenOn[h] = 1;
		NepaGenLow[h] = 0;
		ShowTDN(playerid, NOTIFICATION_SUKSES, "Generator started! Your house has light while it runs and has fuel.");
	}

	Nepa_SaveHouse(h);
	Nepa_GenUpdateLabel(h);
	return 1;
}

CMD:genfuel(playerid, params[])
{
	if(!SQL_IsCharacterLogged(playerid)) return 0;
	if(!Nepa_Ready(playerid)) return 1;

	new liters;
	if(sscanf(params, "i", liters)) return Syntax(playerid, "/genfuel [liters] (stand next to your generator)");

	new h = Nepa_OwnNearGen(playerid);
	if(h == -1) return 1;

	if(liters < 1 || NepaHouseFuel[h] + liters > NEPA_FUEL_MAX) return Error(playerid, "The tank holds %d liters (it has %d now).", NEPA_FUEL_MAX, NepaHouseFuel[h]);

	new cost = liters * NEPA_FUEL_PRICE;
	if(AccountData[playerid][pMoney] < cost) return Error(playerid, "%d liters cost %s.", liters, FormatMoney(cost));

	TakeMoney(playerid, cost);
	NepaHouseFuel[h] += liters;
	if(NepaHouseFuel[h] > NEPA_FUEL_WARN) NepaGenLow[h] = 0;
	Nepa_SaveHouse(h);
	Nepa_GenUpdateLabel(h);

	ShowTDN(playerid, NOTIFICATION_SUKSES, sprintf("Added %d liters for %s. Tank: %d/%dL.", liters, FormatMoney(cost), NepaHouseFuel[h], NEPA_FUEL_MAX));
	return 1;
}

// the owner left: generators don't run on their own
hook OnPlayerDisconnect(playerid, reason)
{
	if(SQL_IsCharacterLogged(playerid))
	{
		foreach(new h : House)
		{
			if(NepaHouseGen[h] && NepaHouseGenOn[h] && HouseData[h][hsOwnerID] == AccountData[playerid][pID])
			{
				NepaHouseGenOn[h] = 0;
				NepaGenCool[h] = gettime();
				Nepa_SaveHouse(h);
				Nepa_GenUpdateLabel(h);
			}
		}
	}
	return 1;
}

// ---------------------------------------------------------------
//  Electricians
// ---------------------------------------------------------------
// called once a minute while the light is out
Nepa_ElectricianBoost()
{
	new count;
	foreach(new i : Player)
	{
		if(IsPlayerConnected(i) && IsElectricanWorking(i))
		{
			count++;
			NepaHelped[i]++;
		}
	}
	if(count > 3) count = 3;
	return count;
}

Nepa_OnOutage()
{
	foreach(new i : Player)
	{
		NepaHelped[i] = 0;
		if(IsPlayerConnected(i) && IsElectricanWorking(i))
		{
			SendClientMessageEx(i, -1, ""YELLOW"[NEPA] "WHITE"Fault on the grid! Electricians, go fix am. Each of you cut the outage and NEPA go pay you.");
		}
	}
	return 1;
}

Nepa_OnRestored()
{
	foreach(new i : Player)
	{
		if(NepaHelped[i] > 0)
		{
			new pay = NepaHelped[i] * NEPA_ELEC_PAY_PER_MIN;
			if(pay > NEPA_ELEC_PAY_MAX) pay = NEPA_ELEC_PAY_MAX;
			NepaHelped[i] = 0;

			if(IsPlayerConnected(i))
			{
				GiveMoney(i, pay);
				SendClientMessageEx(i, -1, ""YELLOW"[NEPA] "WHITE"NEPA don pay you %s for helping bring the light back.", FormatMoney(pay));
			}
		}
	}
	return 1;
}

CMD:reportpower(playerid, params[])
{
	if(!SQL_IsCharacterLogged(playerid)) return 0;
	if(!NepaOut) return Error(playerid, "Light dey. Nothing to report.");
	if(NepaReportTick[playerid] && (GetTickCount() - NepaReportTick[playerid]) < 120000) return Error(playerid, "You don report am already. Wait small.");

	NepaReportTick[playerid] = GetTickCount();
	new count;
	foreach(new i : Player)
	{
		if(IsPlayerConnected(i) && IsElectricanWorking(i))
		{
			count++;
			SendClientMessageEx(i, -1, ""YELLOW"[NEPA] "WHITE"%s reported a power fault. Go fix am!", AccountData[playerid][pName]);
		}
	}

	if(count) SendClientMessageEx(playerid, -1, ""YELLOW"[NEPA] "WHITE"Your report reach %d electrician(s).", count);
	else SendClientMessageEx(playerid, -1, ""YELLOW"[NEPA] "WHITE"No electrician dey on duty now. Abeg wait for NEPA.");
	return 1;
}

// ---------------------------------------------------------------
//  House meter and prepaid units
// ---------------------------------------------------------------
CMD:meter(playerid, params[])
{
	if(!SQL_IsCharacterLogged(playerid)) return 0;

	new h = Nepa_InsideHouse(playerid);
	if(h == -1) return Error(playerid, "You must be inside a house.");
	if(HouseData[h][hsOwnerID] == 0) return Error(playerid, "This house has no owner, so no meter.");
	if(!NepaHousesLoaded) return Error(playerid, "The meter database is not ready (table missing?). Ask an admin to run nepa_tables.sql and restart.");
	Nepa_HouseCheck(h);

	new genstr[96];
	if(!NepaHouseGen[h]) format(genstr, sizeof(genstr), "none placed (buy one at an electronics store, then /placegen)");
	else format(genstr, sizeof(genstr), "%s, fuel %d/%dL", NepaHouseGenOn[h] ? "RUNNING" : "OFF", NepaHouseFuel[h], NEPA_FUEL_MAX);

	SendClientMessageEx(playerid, -1, ""YELLOW"[METER] "WHITE"Prepaid units: "GREEN"%d "WHITE"| Grid: %s | Generator: %s", NepaHouseUnits[h], NepaOut ? "NO LIGHT" : "light dey", genstr);
	return 1;
}

CMD:buyunits(playerid, params[])
{
	if(!SQL_IsCharacterLogged(playerid)) return 0;
	if(!Nepa_Ready(playerid)) return 1;

	new amount;
	if(sscanf(params, "i", amount)) return Syntax(playerid, "/buyunits [amount of units]");

	new h = Nepa_OwnHouse(playerid);
	if(h == -1) return 1;

	if(amount < 1 || amount > 500) return Error(playerid, "You can buy 1-500 units at a time.");
	if(NepaHouseUnits[h] + amount > NEPA_MAX_UNITS) return Error(playerid, "The meter can hold %d units at most.", NEPA_MAX_UNITS);

	new cost = amount * NEPA_UNIT_PRICE;
	if(AccountData[playerid][pMoney] < cost) return Error(playerid, "You need %s for %d units.", FormatMoney(cost), amount);

	TakeMoney(playerid, cost);
	NepaHouseUnits[h] += amount;
	Nepa_SaveHouse(h);

	ShowTDN(playerid, NOTIFICATION_SUKSES, sprintf("Bought %d units for %s. Meter: %d units.", amount, FormatMoney(cost), NepaHouseUnits[h]));
	return 1;
}

// ---------------------------------------------------------------
//  Phone battery + charging
// ---------------------------------------------------------------
forward OnNepaBatteryLoaded(playerid);
public OnNepaBatteryLoaded(playerid)
{
	if(!IsPlayerConnected(playerid)) return 1;

	if(cache_num_rows())
	{
		cache_get_value_name_int(0, "battery", NepaBattery[playerid]);
		if(NepaBattery[playerid] < 0) NepaBattery[playerid] = 0;
		if(NepaBattery[playerid] > 100) NepaBattery[playerid] = 100;
	}
	else NepaBattery[playerid] = 100;

	NepaBatLoaded[playerid] = 1;
	return 1;
}

stock Nepa_SaveBattery(playerid)
{
	if(!NepaBatLoaded[playerid]) return 0;

	new query[220];
	mysql_format(g_SQL, query, sizeof(query), "INSERT INTO `nepa_players` (`pID`,`battery`) VALUES (%d,%d) ON DUPLICATE KEY UPDATE `battery`=%d", AccountData[playerid][pID], NepaBattery[playerid], NepaBattery[playerid]);
	mysql_tquery(g_SQL, query);
	return 1;
}

hook OnPlayerSpawn(playerid)
{
	if(SQL_IsCharacterLogged(playerid) && !NepaBatLoaded[playerid])
	{
		new query[120];
		mysql_format(g_SQL, query, sizeof(query), "SELECT `battery` FROM `nepa_players` WHERE `pID`=%d LIMIT 1", AccountData[playerid][pID]);
		mysql_tquery(g_SQL, query, "OnNepaBatteryLoaded", "i", playerid);
	}
	return 1;
}

hook OnPlayerDisconnect(playerid, reason)
{
	Nepa_SaveBattery(playerid);
	NepaBatLoaded[playerid] = 0;
	NepaCharging[playerid] = 0;
	NepaChargeSec[playerid] = 0;
	NepaHelped[playerid] = 0;
	NepaBattery[playerid] = 100;
	return 1;
}

CMD:battery(playerid, params[])
{
	if(!SQL_IsCharacterLogged(playerid)) return 0;
	SendClientMessageEx(playerid, -1, ""YELLOW"[PHONE] "WHITE"Battery: "GREEN"%d%%"WHITE"%s", NepaBattery[playerid], NepaCharging[playerid] ? " (charging)" : "");
	return 1;
}

CMD:chargephone(playerid, params[])
{
	if(!SQL_IsCharacterLogged(playerid)) return 0;
	if(!PlayerHasItem(playerid, "Smartphone")) return Error(playerid, "You don't have a Smartphone.");

	if(NepaCharging[playerid])
	{
		NepaCharging[playerid] = 0;
		return ShowTDN(playerid, NOTIFICATION_INFO, "You unplugged your phone.");
	}

	if(NepaBattery[playerid] >= 100) return Error(playerid, "Your phone is already fully charged.");
	if(!Nepa_CanCharge(playerid)) return Error(playerid, "No power here. Charge in a house with light (or a running generator), or in a car with the engine on.");

	NepaCharging[playerid] = 1;
	NepaChargeSec[playerid] = 0;
	ShowTDN(playerid, NOTIFICATION_SUKSES, "Phone plugged in. Stay here while it charges (use /chargephone again to unplug).");
	return 1;
}

// every second: charging
forward Nepa_ExtraSecond();
public Nepa_ExtraSecond()
{
	foreach(new i : Player)
	{
		if(!NepaCharging[i]) continue;

		new mode = Nepa_CanCharge(i);
		if(!mode)
		{
			NepaCharging[i] = 0;
			SendClientMessageEx(i, -1, ""YELLOW"[PHONE] "WHITE"Charging stopped: no power.");
			continue;
		}

		NepaChargeSec[i]++;
		if(NepaChargeSec[i] >= ((mode == 1) ? 6 : 20))
		{
			NepaChargeSec[i] = 0;
			if(NepaBattery[i] < 100) NepaBattery[i]++;
			if(NepaBattery[i] >= 100)
			{
				NepaCharging[i] = 0;
				SendClientMessageEx(i, -1, ""YELLOW"[PHONE] "WHITE"Your phone is fully charged.");
			}
		}
	}
	return 1;
}

// every minute: phone drain, house meters, generator fuel
forward Nepa_ExtraMinute();
public Nepa_ExtraMinute()
{
	NepaMinute++;

	// phone drain
	if((NepaMinute % NEPA_BAT_MINUTES) == 0)
	{
		foreach(new i : Player)
		{
			if(!SQL_IsCharacterLogged(i) || !NepaBatLoaded[i] || NepaCharging[i] || NepaBattery[i] < 1) continue;

			NepaBattery[i]--;
			if(NepaBattery[i] == 15 || NepaBattery[i] == 5) SendClientMessageEx(i, -1, ""YELLOW"[PHONE] "WHITE"Low battery: %d%%. Use /chargephone.", NepaBattery[i]);
			else if(NepaBattery[i] == 0) SendClientMessageEx(i, -1, ""YELLOW"[PHONE] "WHITE"Your phone battery is dead! Charge it with /chargephone.");
		}
	}

	if(!NepaHousesLoaded) return 1;

	new bool:unitTurn = ((NepaMinute % NEPA_UNIT_MINUTES) == 0), bool:genTurn = ((NepaMinute % NEPA_GEN_MINUTES) == 0);
	if(!unitTurn && !genTurn) return 1;

	foreach(new h : House)
	{
		if(HouseData[h][hsOwnerID] == 0 || !NepaHouseInit[h]) continue;

		new bool:changed = false;

		// prepaid meter: only runs while the owner is online
		if(unitTurn && !NepaOut && NepaHouseUnits[h] > 0 && Nepa_OwnerOf(h) != INVALID_PLAYER_ID)
		{
			NepaHouseUnits[h]--;
			changed = true;
		}

		// a running generator burns fuel
		if(genTurn && NepaHouseGen[h] && NepaHouseGenOn[h] && NepaHouseFuel[h] > 0)
		{
			NepaHouseFuel[h]--;
			changed = true;

			new owner = Nepa_OwnerOf(h);
			if(NepaHouseFuel[h] < 1)
			{
				NepaHouseGenOn[h] = 0;
				NepaGenCool[h] = gettime();
				if(owner != INVALID_PLAYER_ID) SendClientMessageEx(owner, -1, ""YELLOW"[GENERATOR] "WHITE"Your generator ran out of fuel and stopped!");
			}
			else if(NepaHouseFuel[h] <= NEPA_FUEL_WARN && !NepaGenLow[h])
			{
				NepaGenLow[h] = 1;
				if(owner != INVALID_PLAYER_ID) SendClientMessageEx(owner, -1, ""YELLOW"[GENERATOR] "WHITE"Your generator fuel is low (%d liters left).", NepaHouseFuel[h]);
			}
			Nepa_GenUpdateLabel(h);
		}

		if(changed) Nepa_SaveHouse(h);
	}
	return 1;
}

hook OnGameModeInit()
{
	SetTimer("Nepa_ExtraSecond", 1000, true);
	SetTimer("Nepa_ExtraMinute", 60000, true);
	return 1;
}
