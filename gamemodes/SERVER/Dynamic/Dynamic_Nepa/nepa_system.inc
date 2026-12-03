// ============================================================
//  NEPA light system (v2 core - works with nepa_extra.inc)
//  - Random power outages (or admin controlled)
//  - Screen goes dark during an outage: outdoors at night, and
//    always indoors (dark overlay textdraw + night sky)
//  - ATMs stop working during an outage (banks use generators,
//    so the GTBank teller still works)
//  Commands: /nepa (everyone), /setnepa (admin 4+)
// ============================================================
#include <YSI\y_hooks>

#define NEPA_TICK_MS            60000   // how often the grid is checked
#define NEPA_COOLDOWN_MIN       40      // minutes of light guaranteed after an outage
#define NEPA_CHANCE             3       // % chance per minute once the cooldown is over
#define NEPA_MIN_DURATION       5       // minutes
#define NEPA_MAX_DURATION       12      // minutes
#define NEPA_DARK_COLOR         0x000000B0  // overlay darkness (last 2 digits: 00 clear ... FF black)

// phone battery lives here so the phone code can read it (see nepa_extra.inc)
new NepaBattery[MAX_PLAYERS] = {100, ...};

// these are defined in nepa_extra.inc
forward Nepa_IndoorDark(playerid);
forward Nepa_ElectricianBoost();
forward Nepa_OnOutage();
forward Nepa_OnRestored();

new NepaOut,
	NepaAuto = 1,
	NepaUntil,
	NepaNextCheck,
	NepaDark[MAX_PLAYERS],
	NepaOverlay[MAX_PLAYERS],
	Text:NepaDarkTD;

stock Nepa_IsOut()
{
	return NepaOut;
}

stock Nepa_IsNight()
{
	new h, m, s;
	gettime(h, m, s);
	return (h >= 18 || h < 6);
}

stock Nepa_NeedsDark(playerid)
{
	// indoors: houses depend on their own meter/generator, other interiors follow the grid
	if(GetPlayerInterior(playerid) != 0 || GetPlayerVirtualWorld(playerid) != 0) return Nepa_IndoorDark(playerid);
	// outdoors: only dark at night during an outage
	if(NepaOut && Nepa_IsNight()) return 1;
	return 0;
}

stock Nepa_UpdatePlayer(playerid)
{
	if(!IsPlayerConnected(playerid)) return 0;

	// night sky outdoors
	if(NepaOut && Nepa_IsNight())
	{
		SetPlayerTime(playerid, 0, 0);
		NepaDark[playerid] = 1;
	}
	else if(NepaDark[playerid])
	{
		new h, m, s;
		gettime(h, m, s);
		SetPlayerTime(playerid, h, m);
		NepaDark[playerid] = 0;
	}

	// dark overlay (only changes when the state changes)
	new need = Nepa_NeedsDark(playerid);
	if(need && !NepaOverlay[playerid])
	{
		TextDrawShowForPlayer(playerid, NepaDarkTD);
		NepaOverlay[playerid] = 1;
	}
	else if(!need && NepaOverlay[playerid])
	{
		TextDrawHideForPlayer(playerid, NepaDarkTD);
		NepaOverlay[playerid] = 0;
	}
	return 1;
}

stock Nepa_UpdateAll()
{
	foreach(new i : Player) Nepa_UpdatePlayer(i);
	return 1;
}

stock Nepa_TakeLight(minutes)
{
	NepaOut = 1;
	NepaUntil = gettime() + (minutes * 60);
	SendClientMessageToAllEx(-1, ""YELLOW"[NEPA] "WHITE"Light don go! NEPA don take light again. Dem say dem dey work on am...");
	Nepa_OnOutage();
	Nepa_UpdateAll();
	return 1;
}

stock Nepa_BringLight()
{
	NepaOut = 0;
	NepaUntil = 0;
	NepaNextCheck = gettime() + (NEPA_COOLDOWN_MIN * 60);
	SendClientMessageToAllEx(-1, ""YELLOW"[NEPA] "WHITE"Up NEPA! Light don come back!");
	Nepa_OnRestored();
	Nepa_UpdateAll();
	return 1;
}

forward Nepa_Tick();
public Nepa_Tick()
{
	new now = gettime();

	if(NepaOut)
	{
		// working electricians cut the outage short (max 3 count)
		NepaUntil -= Nepa_ElectricianBoost() * 60;
		if(now >= NepaUntil) Nepa_BringLight();
		else Nepa_UpdateAll(); // keeps the darkness in sync when night starts or ends
	}
	else if(NepaAuto && now >= NepaNextCheck)
	{
		if(random(100) < NEPA_CHANCE)
		{
			Nepa_TakeLight(NEPA_MIN_DURATION + random(NEPA_MAX_DURATION - NEPA_MIN_DURATION + 1));
		}
	}
	return 1;
}

forward Nepa_Fast();
public Nepa_Fast()
{
	// keep the darkness right when players enter/leave houses or the grid/meters change
	Nepa_UpdateAll();
	return 1;
}

hook OnGameModeInit()
{
	NepaDarkTD = TextDrawCreate(-2.0, -2.0, "_");
	TextDrawLetterSize(NepaDarkTD, 0.0, 50.5);
	TextDrawTextSize(NepaDarkTD, 642.0, 0.0);
	TextDrawAlignment(NepaDarkTD, 1);
	TextDrawFont(NepaDarkTD, 1);
	TextDrawUseBox(NepaDarkTD, 1);
	TextDrawBoxColor(NepaDarkTD, NEPA_DARK_COLOR);
	TextDrawSetShadow(NepaDarkTD, 0);
	TextDrawSetOutline(NepaDarkTD, 0);

	NepaNextCheck = gettime() + (NEPA_COOLDOWN_MIN * 60);
	SetTimer("Nepa_Tick", NEPA_TICK_MS, true);
	SetTimer("Nepa_Fast", 1000, true);
	return 1;
}

hook OnPlayerSpawn(playerid)
{
	Nepa_UpdatePlayer(playerid);
	return 1;
}

hook OnPlayerDisconnect(playerid, reason)
{
	NepaDark[playerid] = 0;
	NepaOverlay[playerid] = 0;
	return 1;
}

CMD:nepa(playerid, params[])
{
	if(NepaOut) SendClientMessageEx(playerid, -1, ""YELLOW"[NEPA] "WHITE"NEPA don take light. Dem dey work on am.");
	else SendClientMessageEx(playerid, -1, ""YELLOW"[NEPA] "WHITE"Light dey. Make you enjoy am!");
	return 1;
}

CMD:setnepa(playerid, params[])
{
	if(!SQL_IsCharacterLogged(playerid)) return 0;
	if(AccountData[playerid][pAdmin] < 4) return PermissionError(playerid);

	new opt[16], minutes = 10;
	if(sscanf(params, "s[16]I(10)", opt, minutes)) return Syntax(playerid, "/setnepa [out (minutes) / on / auto]");

	if(!strcmp(opt, "out", true))
	{
		if(NepaOut) return Error(playerid, "The light is already out.");
		if(minutes < 1 || minutes > 120) return Error(playerid, "Minutes must be 1-120.");

		Nepa_TakeLight(minutes);
		SendStaffMessage(X11_ARWIN, ""RED"%s"ARWIN1" took the light for %d minute(s).", AccountData[playerid][pAdminname], minutes);
	}
	else if(!strcmp(opt, "on", true))
	{
		if(!NepaOut) return Error(playerid, "The light is already on.");

		Nepa_BringLight();
		SendStaffMessage(X11_ARWIN, ""RED"%s"ARWIN1" restored the light.", AccountData[playerid][pAdminname]);
	}
	else if(!strcmp(opt, "auto", true))
	{
		NepaAuto = !NepaAuto;
		SendStaffMessage(X11_ARWIN, ""RED"%s"ARWIN1" turned automatic NEPA outages %s.", AccountData[playerid][pAdminname], NepaAuto ? "ON" : "OFF");
	}
	else return Syntax(playerid, "/setnepa [out (minutes) / on / auto]");
	return 1;
}
