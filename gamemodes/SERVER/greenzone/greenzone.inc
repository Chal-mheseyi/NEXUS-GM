#include <YSI\y_hooks>

// ============================================================
//  GREEN ZONE SYSTEM
//  Admin (level 6+) commands:
//    /creategz [radius]   - creates a green zone at your position
//    /delgz [id]          - deletes a green zone
//    /gzlist              - lists all green zones
//    /gotogz [id]         - teleport to a green zone
//  Inside a green zone players cannot punch or shoot.
//  After GZ_MAX_WARN warnings they are kicked (same as the airport zone).
// ============================================================
#define MAX_GREENZONES      (50)
#define GZ_MAX_WARN         (5)
#define GZ_MAP_COLOR        (0x00FF0066)

enum e_greenzone
{
	Float:grnX,
	Float:grnY,
	Float:grnZ,
	Float:grnRadius,

	STREAMER_TAG_AREA:grnArea,
	grnGang
}
new GreenZoneData[MAX_GREENZONES][e_greenzone],
	Iterator:GreenZones<MAX_GREENZONES>,
	InGreenZone[MAX_PLAYERS] = {-1, ...};

GZ_Refresh(id)
{
	if(IsValidDynamicArea(GreenZoneData[id][grnArea]))
		DestroyDynamicArea(GreenZoneData[id][grnArea]);
	if(GreenZoneData[id][grnGang] != -1)
		GangZoneDestroy(GreenZoneData[id][grnGang]);

	GreenZoneData[id][grnArea] = STREAMER_TAG_AREA:INVALID_STREAMER_ID;
	GreenZoneData[id][grnGang] = -1;

	if(GreenZoneData[id][grnRadius] > 0.0)
	{
		GreenZoneData[id][grnArea] = CreateDynamicCircle(GreenZoneData[id][grnX], GreenZoneData[id][grnY], GreenZoneData[id][grnRadius], -1, -1);
		GreenZoneData[id][grnGang] = GangZoneCreate(GreenZoneData[id][grnX] - GreenZoneData[id][grnRadius], GreenZoneData[id][grnY] - GreenZoneData[id][grnRadius], GreenZoneData[id][grnX] + GreenZoneData[id][grnRadius], GreenZoneData[id][grnY] + GreenZoneData[id][grnRadius]);
		GangZoneShowForAll(GreenZoneData[id][grnGang], GZ_MAP_COLOR);
	}
	return 1;
}

forward GZ_OnTableReady();
public GZ_OnTableReady()
{
	mysql_tquery(g_SQL, "SELECT * FROM `greenzones`", "GZ_Load");
	return 1;
}

forward GZ_Load();
public GZ_Load()
{
	new rows = cache_num_rows(), id;
	for(new i = 0; i < rows; i ++)
	{
		cache_get_value_name_int(i, "gzID", id);
		if(id < 0 || id >= MAX_GREENZONES) continue;

		cache_get_value_name_float(i, "gzX", GreenZoneData[id][grnX]);
		cache_get_value_name_float(i, "gzY", GreenZoneData[id][grnY]);
		cache_get_value_name_float(i, "gzZ", GreenZoneData[id][grnZ]);
		cache_get_value_name_float(i, "gzRadius", GreenZoneData[id][grnRadius]);

		GreenZoneData[id][grnGang] = -1;
		GZ_Refresh(id);
		Iter_Add(GreenZones, id);
	}
	printf("[Green Zone]: Total Green Zones loaded: %d", rows);
	return 1;
}

hook OnPlayerConnect(playerid)
{
	InGreenZone[playerid] = -1;
	return 1;
}

hook OnPlayerSpawn(playerid)
{
	// show the green zones on the player's map
	foreach(new i : GreenZones)
	{
		if(GreenZoneData[i][grnGang] != -1)
			GangZoneShowForPlayer(playerid, GreenZoneData[i][grnGang], GZ_MAP_COLOR);
	}
	return 1;
}

hook OnPlayerEnterDynArea(playerid, STREAMER_TAG_AREA:areaid)
{
	foreach(new i : GreenZones)
	{
		if(areaid == GreenZoneData[i][grnArea])
		{
			InGreenZone[playerid] = i;
			ShowTDN(playerid, NOTIFICATION_INFO, "You entered a Green Zone. Fighting is not allowed here!");
			break;
		}
	}
	return 1;
}

hook OnPlayerLeaveDynArea(playerid, STREAMER_TAG_AREA:areaid)
{
	new zid = InGreenZone[playerid];
	if(zid != -1 && areaid == GreenZoneData[zid][grnArea])
	{
		InGreenZone[playerid] = -1;
		ShowTDN(playerid, NOTIFICATION_INFO, "You left the Green Zone.");
	}
	return 1;
}

hook OnPlayerKeyStateChange(playerid, newkeys, oldkeys)
{
	if((newkeys & KEY_FIRE) && InGreenZone[playerid] != -1 && GetPlayerState(playerid) == PLAYER_STATE_ONFOOT && !AccountData[playerid][pAdminDuty])
	{
		ClearAnimations(playerid, 1);
		SetPlayerArmedWeapon(playerid, 0);

		SetPVarInt(playerid, "GreenzoneWarning", GetPVarInt(playerid, "GreenzoneWarning") + 1);
		Info(playerid, "You can't hit/shoot in a Greenzone. "RED"%d/%d"WHITE" you will be kicked from the server.", GetPVarInt(playerid, "GreenzoneWarning"), GZ_MAX_WARN);

		if(GetPVarInt(playerid, "GreenzoneWarning") >= GZ_MAX_WARN)
		{
			Warning(playerid, "You have been kicked from the server for getting "RED"%d"WHITE" Greenzone warnings!", GZ_MAX_WARN);
			DeletePVar(playerid, "GreenzoneWarning");
			KickEx(playerid);
		}
	}
	return 1;
}

CMD:creategz(playerid, params[])
{
	if(AccountData[playerid][pAdmin] < 6)
		return PermissionError(playerid);

	new Float:radius;
	if(sscanf(params, "f", radius))
		return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/creategz [radius 10 - 500]");
	if(radius < 10.0 || radius > 500.0)
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Radius must be between 10 and 500!");

	new id = Iter_Free(GreenZones);
	if(id == -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Cannot create more green zones!");

	GetPlayerPos(playerid, GreenZoneData[id][grnX], GreenZoneData[id][grnY], GreenZoneData[id][grnZ]);
	GreenZoneData[id][grnRadius] = radius;
	GreenZoneData[id][grnGang] = -1;
	GZ_Refresh(id);
	Iter_Add(GreenZones, id);

	new query[256];
	mysql_format(g_SQL, query, sizeof(query), "INSERT INTO `greenzones` SET `gzID`=%d, `gzX`=%f, `gzY`=%f, `gzZ`=%f, `gzRadius`=%f", id, GreenZoneData[id][grnX], GreenZoneData[id][grnY], GreenZoneData[id][grnZ], radius);
	mysql_tquery(g_SQL, query);

	ShowTDN(playerid, NOTIFICATION_SUKSES, sprintf("Green Zone ID %d created (radius %.0f).", id, radius));
	SendStaffMessage(X11_ARWIN, ""RED"%s"ARWIN1" has created Green Zone ID: %d (radius %.0f).", GetAdminName(playerid), id, radius);
	return 1;
}

CMD:delgz(playerid, params[])
{
	if(AccountData[playerid][pAdmin] < 6)
		return PermissionError(playerid);

	new id;
	if(sscanf(params, "d", id)) return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/delgz [id]");
	if(!Iter_Contains(GreenZones, id)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Green Zone ID not found!");

	foreach(new p : Player) if(InGreenZone[p] == id) InGreenZone[p] = -1;

	GreenZoneData[id][grnRadius] = 0.0;
	GZ_Refresh(id);
	Iter_Remove(GreenZones, id);

	new query[96];
	mysql_format(g_SQL, query, sizeof(query), "DELETE FROM `greenzones` WHERE `gzID`=%d", id);
	mysql_tquery(g_SQL, query);

	ShowTDN(playerid, NOTIFICATION_SUKSES, sprintf("Green Zone ID %d deleted.", id));
	SendStaffMessage(X11_ARWIN, ""RED"%s"ARWIN1" has deleted Green Zone ID: %d.", GetAdminName(playerid), id);
	return 1;
}

CMD:gzlist(playerid, params[])
{
	if(AccountData[playerid][pAdmin] < 1)
		return PermissionError(playerid);

	new count = 0;
	foreach(new i : GreenZones)
	{
		SendClientMessageEx(playerid, -1, "{00FF00}[GreenZone %d]{FFFFFF} X: %.1f Y: %.1f Z: %.1f | Radius: %.0f", i, GreenZoneData[i][grnX], GreenZoneData[i][grnY], GreenZoneData[i][grnZ], GreenZoneData[i][grnRadius]);
		count ++;
	}
	if(!count) ShowTDN(playerid, NOTIFICATION_INFO, "There are no green zones yet.");
	return 1;
}

CMD:gotogz(playerid, params[])
{
	if(AccountData[playerid][pAdmin] < 1)
		return PermissionError(playerid);

	new id;
	if(sscanf(params, "d", id)) return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/gotogz [id]");
	if(!Iter_Contains(GreenZones, id)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Green Zone ID not found!");

	SetPlayerPos(playerid, GreenZoneData[id][grnX], GreenZoneData[id][grnY], GreenZoneData[id][grnZ] + 1.0);
	SetPlayerInterior(playerid, 0);
	SetPlayerVirtualWorld(playerid, 0);
	return 1;
}
