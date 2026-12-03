// ============================================================
//  Okada and Keke taxi side job
//  Anybody can start a shift with /okada: a bike (okada) or a
//  tricycle (keke) is given to you for the shift. Passengers
//  wait at houses and ATMs around the city. Pick them up, take
//  them to their destination and get paid.
//  No job, licence or faction needed: a way for newbies to earn.
// ============================================================
#include <YSI\y_hooks>

#define OKADA_MODEL_BIKE        462     // Faggio scooter
#define OKADA_MODEL_KEKE        457     // Caddy (tricycle)
#define OKADA_BASE_FARE         150.0
#define OKADA_PER_METER         0.25
#define OKADA_KEKE_BONUS        1.3     // keke is slower: pays more
#define OKADA_MAX_FARE          900
#define OKADA_IDLE_SECONDS      600     // shift ends if nothing happens for this long
#define OKADA_MAX_BOARD_SPEED   40      // km/h

new OkState[MAX_PLAYERS],               // 0 = off, 1 = going to the passenger, 2 = carrying
	OkVeh[MAX_PLAYERS],
	OkType[MAX_PLAYERS],
	OkHasMarks[MAX_PLAYERS],
	OkFare[MAX_PLAYERS],
	OkStartTick[MAX_PLAYERS],
	OkEarned[MAX_PLAYERS],
	OkRides[MAX_PLAYERS],
	OkLastAct[MAX_PLAYERS],
	OkOffSince[MAX_PLAYERS],
	Float:OkStartHP[MAX_PLAYERS],
	Float:OkFrom[MAX_PLAYERS][3],
	Float:OkTo[MAX_PLAYERS][3],
	STREAMER_TAG_CP:OkCP[MAX_PLAYERS],
	STREAMER_TAG_MAP_ICON:OkIcon[MAX_PLAYERS];

new Float:OkPts[1600][3];

new const OkPickLine[3][] =
{
	"Oga abeg, carry me go %s. I dey rush small!",
	"Good day sir, take me to %s abeg.",
	"Please go gently o, I wan reach %s safe."
};

new const OkDropLine[3][] =
{
	"Thank you sir! God bless you.",
	"Na so! Oya, this one na your tip.",
	"Correct rider! See you next time."
};

// ---------------------------------------------------------------
//  Helpers
// ---------------------------------------------------------------
stock Okada_Speed(vehicleid)
{
	new Float:vx, Float:vy, Float:vz;
	GetVehicleVelocity(vehicleid, vx, vy, vz);
	return floatround(floatsqroot((vx * vx) + (vy * vy) + (vz * vz)) * 180.0);
}

// houses and outdoor ATMs are the "addresses" passengers come from
stock Okada_Candidates()
{
	new n;
	foreach(new h : House)
	{
		if(n >= 1600) break;
		OkPts[n][0] = HouseData[h][hsExtPos][0];
		OkPts[n][1] = HouseData[h][hsExtPos][1];
		OkPts[n][2] = HouseData[h][hsExtPos][2];
		n++;
	}
	foreach(new a : ATMS)
	{
		if(n >= 1600) break;
		if(AtmData[a][atmInt] != 0 || AtmData[a][atmWorld] != 0) continue;
		OkPts[n][0] = AtmData[a][atmX];
		OkPts[n][1] = AtmData[a][atmY];
		OkPts[n][2] = AtmData[a][atmZ];
		n++;
	}
	return n;
}

stock Okada_PickPoint(Float:rx, Float:ry, Float:minD, Float:maxD, &Float:ox, &Float:oy, &Float:oz)
{
	new n = Okada_Candidates();
	if(n < 2) return 0;

	for(new t = 0; t < 80; t++)
	{
		new k = random(n);
		new Float:d = floatsqroot(floatpower(OkPts[k][0] - rx, 2.0) + floatpower(OkPts[k][1] - ry, 2.0));
		if(d >= minD && d <= maxD)
		{
			ox = OkPts[k][0];
			oy = OkPts[k][1];
			oz = OkPts[k][2];
			return 1;
		}
	}
	return 0;
}

stock Okada_ClearMarks(playerid)
{
	if(OkHasMarks[playerid])
	{
		DestroyDynamicCP(OkCP[playerid]);
		DestroyDynamicMapIcon(OkIcon[playerid]);
		OkHasMarks[playerid] = 0;
	}
	return 1;
}

stock Okada_SetMark(playerid, Float:x, Float:y, Float:z)
{
	Okada_ClearMarks(playerid);
	OkCP[playerid] = CreateDynamicCP(x, y, z, 3.5, 0, 0, playerid, 400.0);
	OkIcon[playerid] = CreateDynamicMapIcon(x, y, z, 0, X11_RED, 0, 0, playerid, 8000.0, MAPICON_GLOBAL);
	OkHasMarks[playerid] = 1;
	return 1;
}

stock Okada_End(playerid, const reason[], bool:silent = false)
{
	if(OkState[playerid] == 0) return 0;

	Okada_ClearMarks(playerid);

	new veh = OkVeh[playerid];
	if(veh != 0 && IsValidVehicle(veh))
	{
		if(IsPlayerConnected(playerid) && GetPlayerVehicleID(playerid) == veh) RemovePlayerFromVehicle(playerid);
		DestroyVehicle(veh);
	}

	new rides = OkRides[playerid], earned = OkEarned[playerid];
	OkState[playerid] = 0;
	OkVeh[playerid] = 0;
	OkRides[playerid] = 0;
	OkEarned[playerid] = 0;
	OkOffSince[playerid] = 0;

	if(!silent && IsPlayerConnected(playerid))
	{
		SendClientMessageEx(playerid, -1, ""YELLOW"[OKADA] "WHITE"%s", reason);
		SendClientMessageEx(playerid, -1, ""YELLOW"[OKADA] "WHITE"Shift over: %d ride(s), you earned %s.", rides, FormatMoney(earned));
	}
	return 1;
}

stock Okada_NewRide(playerid)
{
	if(OkState[playerid] == 0) return 0;

	new veh = OkVeh[playerid];
	if(!IsValidVehicle(veh)) return Okada_End(playerid, "Your vehicle is gone.");

	new Float:px, Float:py, Float:pz, Float:fx, Float:fy, Float:fz;
	GetVehiclePos(veh, px, py, pz);

	if(!Okada_PickPoint(px, py, 150.0, 900.0, fx, fy, fz))
	{
		if(!Okada_PickPoint(px, py, 40.0, 6000.0, fx, fy, fz)) return Okada_End(playerid, "There are no passengers around right now. Try again later.");
	}

	OkFrom[playerid][0] = fx;
	OkFrom[playerid][1] = fy;
	OkFrom[playerid][2] = fz;
	OkState[playerid] = 1;
	OkLastAct[playerid] = gettime();

	Okada_SetMark(playerid, fx, fy, fz);
	SendClientMessageEx(playerid, -1, ""YELLOW"[OKADA] "WHITE"A passenger is waiting at %s. Go and pick him up! (red marker)", GetLocation(fx, fy, fz));
	return 1;
}

forward Okada_NextRide(playerid);
public Okada_NextRide(playerid)
{
	if(IsPlayerConnected(playerid) && OkState[playerid] == 3) Okada_NewRide(playerid);
	return 1;
}

// arriving at the red marker (called from the checkpoint and from the timer)
stock Okada_Arrive(playerid)
{
	if(OkState[playerid] == 0) return 0;
	if(GetPlayerVehicleID(playerid) != OkVeh[playerid]) return 0;

	new veh = OkVeh[playerid];

	if(OkState[playerid] == 1)
	{
		if(Okada_Speed(veh) > OKADA_MAX_BOARD_SPEED) return ShowTDN(playerid, NOTIFICATION_WARNING, "Slow down! Your passenger can't jump on at this speed.");

		new Float:tx, Float:ty, Float:tz;
		if(!Okada_PickPoint(OkFrom[playerid][0], OkFrom[playerid][1], 350.0, 1800.0, tx, ty, tz))
		{
			if(!Okada_PickPoint(OkFrom[playerid][0], OkFrom[playerid][1], 150.0, 8000.0, tx, ty, tz)) return Okada_End(playerid, "Your passenger changed his mind.");
		}

		OkTo[playerid][0] = tx;
		OkTo[playerid][1] = ty;
		OkTo[playerid][2] = tz;

		new Float:dist = floatsqroot(floatpower(tx - OkFrom[playerid][0], 2.0) + floatpower(ty - OkFrom[playerid][1], 2.0));
		new Float:fare = (OKADA_BASE_FARE + (dist * OKADA_PER_METER));
		if(OkType[playerid] == 1) fare *= OKADA_KEKE_BONUS;
		OkFare[playerid] = floatround(fare);
		if(OkFare[playerid] > OKADA_MAX_FARE) OkFare[playerid] = OKADA_MAX_FARE;

		GetVehicleHealth(veh, OkStartHP[playerid]);
		OkStartTick[playerid] = GetTickCount();
		OkLastAct[playerid] = gettime();
		OkState[playerid] = 2;

		Okada_SetMark(playerid, tx, ty, tz);
		new line[128];
		format(line, sizeof(line), OkPickLine[random(3)], GetLocation(tx, ty, tz));
		SendClientMessageEx(playerid, -1, ""YELLOW"[PASSENGER] "WHITE"%s", line);
		SendClientMessageEx(playerid, -1, ""YELLOW"[OKADA] "WHITE"Passenger on board. Drive safely to the red marker!");
	}
	else if(OkState[playerid] == 2)
	{
		new fare = OkFare[playerid];

		// rough or slow rides pay less, quick rides get a tip
		new Float:hp;
		GetVehicleHealth(veh, hp);

		new Float:dist = floatsqroot(floatpower(OkTo[playerid][0] - OkFrom[playerid][0], 2.0) + floatpower(OkTo[playerid][1] - OkFrom[playerid][1], 2.0));
		new seconds = (GetTickCount() - OkStartTick[playerid]) / 1000, expected = floatround(dist / 9.0) + 15;
		new note[64];
		note[0] = EOS;

		if(OkStartHP[playerid] - hp > 120.0)
		{
			fare = (fare * 70) / 100;
			format(note, sizeof(note), " (rough ride: -30%%)");
		}
		else if(seconds <= expected)
		{
			fare = (fare * 120) / 100;
			format(note, sizeof(note), " (fast ride tip: +20%%)");
		}
		else if(seconds > (expected * 5) / 2)
		{
			fare = (fare * 80) / 100;
			format(note, sizeof(note), " (slow ride: -20%%)");
		}

		GiveMoney(playerid, fare);
		OkEarned[playerid] += fare;
		OkRides[playerid]++;
		OkLastAct[playerid] = gettime();

		Okada_ClearMarks(playerid);
		SendClientMessageEx(playerid, -1, ""YELLOW"[PASSENGER] "WHITE"%s", OkDropLine[random(3)]);
		SendClientMessageEx(playerid, -1, ""YELLOW"[OKADA] "WHITE"Ride finished. You earned %s%s. Total this shift: %s", FormatMoney(fare), note, FormatMoney(OkEarned[playerid]));

		OkState[playerid] = 3; // waiting for the next passenger
		SetTimerEx("Okada_NextRide", 6000, false, "i", playerid);
	}
	return 1;
}

// ---------------------------------------------------------------
//  Commands and dialog
// ---------------------------------------------------------------
CMD:okada(playerid, params[])
{
	if(!SQL_IsCharacterLogged(playerid)) return 0;

	if(OkState[playerid] != 0)
	{
		Okada_End(playerid, "You ended your shift.");
		return 1;
	}

	if(IsPlayerInjured(playerid)) return Error(playerid, "You are unconscious!");
	if(IsPlayerInAnyVehicle(playerid)) return Error(playerid, "Get out of your vehicle first.");

	Dialog_Show(playerid, OKADA_MENU, DIALOG_STYLE_LIST, ""TCRP"Nexus City "WHITE"- Okada & Keke",
	"Okada (motorbike)\nKeke (tricycle, pays 30% more)", "Start", "Cancel");
	return 1;
}

Dialog:OKADA_MENU(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;
	if(OkState[playerid] != 0) return 1;
	if(IsPlayerInjured(playerid)) return Error(playerid, "You are unconscious!");
	if(IsPlayerInAnyVehicle(playerid)) return Error(playerid, "Get out of your vehicle first.");
	if(Okada_Candidates() < 2) return Error(playerid, "There are not enough addresses in the city for passengers yet.");

	new Float:x, Float:y, Float:z, Float:a;
	GetPlayerPos(playerid, x, y, z);
	GetPlayerFacingAngle(playerid, a);

	new model = (listitem == 1) ? OKADA_MODEL_KEKE : OKADA_MODEL_BIKE;
	new veh = CreateVehicle(model, x + (2.0 * floatsin(-a, degrees)), y + (2.0 * floatcos(-a, degrees)), z + 0.5, a, (listitem == 1) ? 6 : 3, 1, 60000);
	if(veh == INVALID_VEHICLE_ID) return Error(playerid, "Could not create your vehicle. Try again.");

	VehicleCore[veh][vCoreFuel] = MAX_FUEL_FULL;
	SetValidVehicleHealth(veh, 1000.0);
	SwitchVehicleEngine(veh, true);
	SwitchVehicleLight(veh, true);
	SetVehicleNumberPlate(veh, (listitem == 1) ? "KEKE" : "OKADA");

	// nobody else can take your vehicle
	new engine, lights, alarm, doors, bonnet, boot, objective;
	GetVehicleParamsEx(veh, engine, lights, alarm, doors, bonnet, boot, objective);
	SetVehicleParamsEx(veh, engine, lights, alarm, 1, bonnet, boot, objective);

	PutPlayerInVehicle(playerid, veh, 0);

	OkVeh[playerid] = veh;
	OkType[playerid] = listitem;
	OkEarned[playerid] = 0;
	OkRides[playerid] = 0;
	OkOffSince[playerid] = 0;
	OkLastAct[playerid] = gettime();
	OkState[playerid] = 1;

	SendClientMessageEx(playerid, -1, ""YELLOW"[OKADA] "WHITE"Your shift started! Pick up passengers at the red marker. Use /okada again to end the shift.");
	Okada_NewRide(playerid);
	return 1;
}

// ---------------------------------------------------------------
//  Checkpoint, timer and cleanup
// ---------------------------------------------------------------
hook OnPlayerEnterDynamicCP(playerid, STREAMER_TAG_CP:checkpointid)
{
	if(OkState[playerid] == 1 || OkState[playerid] == 2)
	{
		if(OkHasMarks[playerid] && checkpointid == OkCP[playerid]) Okada_Arrive(playerid);
	}
	return 1;
}

forward Okada_Tick();
public Okada_Tick()
{
	new now = gettime();
	foreach(new i : Player)
	{
		if(OkState[i] == 0) continue;

		new veh = OkVeh[i];
		if(!IsValidVehicle(veh))
		{
			Okada_End(i, "Your vehicle is gone.");
			continue;
		}

		new Float:hp;
		GetVehicleHealth(veh, hp);
		if(hp < 250.0)
		{
			Okada_End(i, "Your vehicle is wrecked.");
			continue;
		}

		if(GetPlayerVehicleID(i) != veh)
		{
			if(!OkOffSince[i])
			{
				OkOffSince[i] = now;
				SendClientMessageEx(i, -1, ""YELLOW"[OKADA] "WHITE"Get back on your vehicle within 30 seconds or your shift ends!");
			}
			else if((now - OkOffSince[i]) > 30)
			{
				Okada_End(i, "You left your vehicle for too long.");
				continue;
			}
		}
		else OkOffSince[i] = 0;

		if((now - OkLastAct[i]) > OKADA_IDLE_SECONDS)
		{
			Okada_End(i, "Your shift ended because nothing happened for too long.");
			continue;
		}

		// reached the marker but the checkpoint did not fire (or you were too fast before)
		if((OkState[i] == 1 || OkState[i] == 2) && GetPlayerVehicleID(i) == veh)
		{
			new Float:tx, Float:ty, Float:tz;
			if(OkState[i] == 1)
			{
				tx = OkFrom[i][0]; ty = OkFrom[i][1]; tz = OkFrom[i][2];
			}
			else
			{
				tx = OkTo[i][0]; ty = OkTo[i][1]; tz = OkTo[i][2];
			}
			if(IsPlayerInRangeOfPoint(i, 6.0, tx, ty, tz)) Okada_Arrive(i);
		}
	}
	return 1;
}

hook OnGameModeInit()
{
	SetTimer("Okada_Tick", 2000, true);
	return 1;
}

hook OnPlayerDisconnect(playerid, reason)
{
	Okada_End(playerid, "", true);
	return 1;
}
