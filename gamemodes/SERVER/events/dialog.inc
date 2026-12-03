#include <YSI\y_hooks>

Dialog:eventWeapon(playerid, response, listitem, inputtext[])
{
	if(response) {
		SetPVarInt(playerid, "selectWeapon", listitem);
		Dialog_Show(playerid, editWeaponId, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Weapon ID", "Enter Weapon ID:", "Set", "Back");
	}
	return 1;
}

Dialog:editWeaponId(playerid, response, listitem, inputtext[])
{
	if(response) {
		new id = GetPVarInt(playerid, "selectWeapon");

		if(strval(inputtext) <= 0 || strval(inputtext) > 46 || (strval(inputtext) >= 19 && strval(inputtext) <= 21))
			return Dialog_Show(playerid, editWeaponId, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Weapon ID", "You have specified an invalid weapon!\n\nEnter Weapon ID:", "Set", "Back");

		EventData[eventWeapons][id] = strval(inputtext);
		Dialog_Show(playerid, editWeaponAmmo, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Weapon Ammo", "Enter the ammo for %s:", "Set", "Back", ReturnWeaponName(EventData[eventWeapons][id]));
	}
	else callcmd::event(playerid, "weapon");
	return 1;
}

Dialog:editWeaponAmmo(playerid, response, listitem, inputtext[])
{
	if(response) {
		new id = GetPVarInt(playerid, "selectWeapon");

		if(strval(inputtext) < 1 || strval(inputtext) > 1000)
			return Dialog_Show(playerid, editWeaponId, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Weapon ID", "You have specified an invalid weapon ammo, 1 - 1,000!\n\nEnter the ammo for %s:", "Set", "Back", EventData[eventWeapons][id]);

		EventData[eventAmmo][id] = strval(inputtext);
		DeletePVar(playerid, "selectWeapon");

		callcmd::event(playerid, "weapon");
	}
	else Dialog_Show(playerid, editWeaponId, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Weapon ID", "Enter Weapon ID:", "Set", "Back");
	return 1;
}

DialogTDMShow(playerid)
{
	new 
		list[1046],
		status1[128],
		status2[128];
	
	if(EventData[eventSpawnX][0] != 0.0 || EventData[eventSpawnY][0] != 0.0 || EventData[eventSpawnZ][0] != 0.0)
	{
		status1 = ""GREEN"Assigned";
	}
	else status1 = ""RED"Unassigned";

	if(EventData[eventSpawnX][1] != 0.0 || EventData[eventSpawnY][1] != 0.0 || EventData[eventSpawnZ][1] != 0.0)
	{
		status2 = ""GREEN"Assigned";
	}
	else status2 = ""RED"Unassigned";

	format(list, sizeof(list), "Configuration\tStatus\n");
    format(list, sizeof(list), "%sRed Team Skin\t%d\n", list, EventData[eventSkin][0]);
    format(list, sizeof(list), "%sRed Team spawn point\t%s\n", list, status1);
    format(list, sizeof(list), "%sBlue Team Skin\t%d\n", list, EventData[eventSkin][1]);
    format(list, sizeof(list), "%sBlue Team spawn point\t%s\n", list, status2);
    format(list, sizeof(list), "%sArena WWID\t%d\n", list, EventData[eventWorld]);
    format(list, sizeof(list), "%sArena Interior\t%d\n", list, EventData[eventInt]);
    format(list, sizeof(list), "%sTarget Score\t%d\n", list, EventData[eventTarget]);
    format(list, sizeof(list), "%sEvent Health\t%.2f\n", list, EventData[eventHealth]);
    format(list, sizeof(list), "%sEvent Armour\t%.2f\n", list, EventData[eventArmor]);
    format(list, sizeof(list), "%sEvent Weapon #1\t%s - %d Ammo\n", list, ReturnWeaponName(EventData[eventWeapons][0]), EventData[eventAmmo][0]);
    format(list, sizeof(list), "%sEvent Weapon #2\t%s - %d Ammo\n", list, ReturnWeaponName(EventData[eventWeapons][1]), EventData[eventAmmo][1]);
    format(list, sizeof(list), "%sEvent Weapon #3\t%s - %d Ammo\n", list, ReturnWeaponName(EventData[eventWeapons][2]), EventData[eventAmmo][2]);
    format(list, sizeof(list), "%sParticipation Prize\t"GREEN"%s\n", list, FormatMoney(EventData[eventBonus]));
    format(list, sizeof(list), "%sWinner Prize\t"GREEN"%s\n", list, FormatMoney(EventData[eventWinnerPrice]));
	format(list, sizeof(list), "%sFinish Event Setup\n", list);
	format(list, sizeof(list), "%sCancel Event Setup", list);
	Dialog_Show(playerid, eventTdmSetups, DIALOG_STYLE_TABLIST_HEADERS, ""TCRP"Nexus City "WHITE"- Event TDM Setup", list, "Set", "Cancel");
	return 1;
}

/* TDM Event Dialog */
Dialog:eventTdmSetups(playerid, response, listitem, inputtext[])
{
	if(AccountData[playerid][pAdmin] < 3) return PermissionError(playerid);
	if(!response) return Info(playerid, "You have canceled the selection!");
	switch(listitem)
	{
		case 0: // Red Team Skin
		{
			Dialog_Show(playerid, TdmRedSkin, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Red Team Skin", "Please enter the Skin ID to be used for the Red Team in the Event:", "Set", "Cancel");
		}
		case 1: // Red Team Position
		{
			GetPlayerPos(playerid, EventData[eventSpawnX][0], EventData[eventSpawnY][0], EventData[eventSpawnZ][0]);
			GetPlayerFacingAngle(playerid, EventData[eventSpawnA][0]);
			Info(playerid, "You have set the spawn for "RED"Team A");
			DialogTDMShow(playerid);
		}
		case 2: // Blue Team Skin
		{
			Dialog_Show(playerid, TdmBlueSkin, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Blue Team Skin", "Please enter the Skin ID to be used for the Blue Team in the Event:", "Set", "Cancel");
		}
		case 3: // Blue Team Position
		{
			GetPlayerPos(playerid, EventData[eventSpawnX][1], EventData[eventSpawnY][1], EventData[eventSpawnZ][1]);
			GetPlayerFacingAngle(playerid, EventData[eventSpawnA][1]);
			Info(playerid, "You have set the spawn for {0049FF}Team B");
			DialogTDMShow(playerid);
		}
		case 4: // Arena WWID
		{
			Dialog_Show(playerid, TdmWorld, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Event World", "Please enter the World ID to be used for the TDM Event:", "Set", "Cancel");
		}
		case 5: // Interior 
		{
			Dialog_Show(playerid, TdmInterior, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Event Interior", "Please enter the Interior ID to be used for the TDM Event:", "Set", "Cancel");
		}
		case 6: // Target Score
		{
			Dialog_Show(playerid, TdmTargetScore, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Event Target Score", "Please enter the target score for the Event:", "Set", "Cancel");
		}
		case 7: // Event Health
		{
			Dialog_Show(playerid, TdmHealth, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Event Health", "Please enter the health value to be used in the Event:", "Set", "Cancel");
		}
		case 8 : // Armour
		{
			Dialog_Show(playerid, TdmArmour, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Event Armour", "Please enter the armour value to be used in the Event:", "Set", "Cancel");
		}
		case 9: // Weapon 1
		{
			Dialog_Show(playerid, TdmWeap1, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Weapon 1", "Please enter the Weapon ID to be used for the Event:", "Set", "Cancel");
		}
		case 10: // Weapon 2
		{
			Dialog_Show(playerid, TdmWeap2, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Weapon 2", "Please enter the Weapon ID to be used for the Event:", "Set", "Cancel");
		}
		case 11: // Weapon 3
		{
			Dialog_Show(playerid, TdmWeap3, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Weapon 3", "Please enter the Weapon ID to be used for the Event:", "Set", "Cancel");
		}
		case 12: // Participation Prize
		{
			Dialog_Show(playerid, TdmPartisiFee, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Participation Prize", "Please enter the prize amount for event participants:", "Set", "Cancel");
		}
		case 13: // Winner Prize
		{
			Dialog_Show(playerid, TdmWinnerFee, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Winner Prize", "Please enter the prize amount for the event winner:", "Set", "Cancel");
		}
		case 14: // Finish Setup
		{
			if(!EventData[eventSkin][0]) return Error(playerid, "Red Team Skin has not been set!"), DialogTDMShow(playerid);
			if(EventData[eventSpawnX][0] == 0.0 || EventData[eventSpawnY][0] == 0.0 || EventData[eventSpawnZ][0] == 0.0) return Error(playerid, "You have not set the Spawn for "RED"Red Team!"), DialogTDMShow(playerid);
			if(EventData[eventSpawnX][1] == 0.0 || EventData[eventSpawnY][1] == 0.0 || EventData[eventSpawnZ][1] == 0.0) return Error(playerid, "You have not set the Spawn for {0049FF}Blue Team!"), DialogTDMShow(playerid);
			if(!EventData[eventTarget]) return Error(playerid, "You must set the Target Score first!"), DialogTDMShow(playerid);
			if(!EventData[eventHealth]) return Error(playerid, "You must set the Health value first!"), DialogTDMShow(playerid);
			if(!EventData[eventBonus]) return Error(playerid, "You must set the participation prize first!"), DialogTDMShow(playerid);
			if(!EventData[eventWinnerPrice]) return Error(playerid, "You must set the winner prize first!"), DialogTDMShow(playerid);

			EventData[eventCreated] = 1;
			Info(playerid, "You have created a TDM Event, use "YELLOW"'/event open'"WHITE" to open the event");
		}
		case 15: // Cancel Setup
		{
			SetPVarInt(playerid, "EventTDM", 0);
			EventData[eventSkin][0] = EventData[eventSkin][1] = 0;
			EventData[eventSpawnX][0] = EventData[eventSpawnY][0] = EventData[eventSpawnZ][0] = 0.0;
			EventData[eventSpawnX][1] = EventData[eventSpawnY][1] = EventData[eventSpawnZ][1] = 0.0;
			EventData[eventWorld] = EventData[eventInt] = EventData[eventTarget] = 0;
			EventData[eventHealth] = EventData[eventArmor] = 0;
			EventData[eventWeapons][0] = EventData[eventWeapons][1] = EventData[eventWeapons][2] = 0;
			EventData[eventAmmo][0] = EventData[eventAmmo][1] = EventData[eventAmmo][2] = 0;
			EventData[eventBonus] = EventData[eventWinnerPrice] = 0;
			Info(playerid, "You have successfully canceled creating the Team Deathmatch Event");
		}
	}
	return 1;
}

Dialog:TdmRedSkin(playerid, response, listitem, inputtext[])
{
	if(response) {
		if(strval(inputtext) < 1 || strval(inputtext) > 311)
			return Dialog_Show(playerid, TdmRedSkin, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Red Team Skin", "Error: Invalid Skin ID!\nPlease enter the Skin ID to be used for the Red Team in the Event:", "Set", "Cancel");

		EventData[eventSkin][0] = strval(inputtext);
		DialogTDMShow(playerid);
		// Dialog_Show(playerid, eventSkin, DIALOG_STYLE_LIST, ""TCRP"Nexus City "WHITE"- Event Skin", "Team 1: %d\nTeam 2: %d\nNext", "Set", "Back", EventData[eventSkin][0], EventData[eventSkin][1]);	
	}
	else DialogTDMShow(playerid);
	return 1;
}

Dialog:TdmBlueSkin(playerid, response, listitem, inputtext[])
{
	if(response) {
		if(strval(inputtext) < 1 || strval(inputtext) > 311)
			return Dialog_Show(playerid, TdmBlueSkin, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Blue Team Skin", "Error: Invalid Skin ID!\nPlease enter the Skin ID to be used for the Blue Team in the Event:", "Set", "Cancel");

		EventData[eventSkin][1] = strval(inputtext);
		DialogTDMShow(playerid);
		// Dialog_Show(playerid, eventSkin, DIALOG_STYLE_LIST, ""TCRP"Nexus City "WHITE"- Event Skin", "Team 1: %d\nTeam 2: %d\nNext", "Set", "Back", EventData[eventSkin][0], EventData[eventSkin][1]);	
	}
	else DialogTDMShow(playerid);
	return 1;
}

Dialog:TdmWorld(playerid, response, listitem, inputtext[])
{
	if(response) {
		if(strval(inputtext) < 1 || strval(inputtext) > 100)
			return Dialog_Show(playerid, TdmWorld, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Event World", "Error: World ID cannot be below 1 or above 100!\nPlease enter the World ID to be used for the TDM Event:", "Set", "Cancel");

		EventData[eventWorld] = strval(inputtext);
		DialogTDMShow(playerid);
	}
	else DialogTDMShow(playerid);
	return 1;
}

Dialog:TdmInterior(playerid, response, listitem, inputtext[])
{
	if(response) {
		if(strval(inputtext) < 0 || strval(inputtext) > 100)
			return Dialog_Show(playerid, TdmInterior, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Event Interior", "Error: Interior ID cannot be below 0 or above 100!\nPlease enter the World ID to be used for the TDM Event:", "Set", "Cancel");

		EventData[eventInt] = strval(inputtext);
		DialogTDMShow(playerid);
	}
	else DialogTDMShow(playerid);
	return 1;
}

Dialog:TdmTargetScore(playerid, response, listitem, inputtext[])
{
	if(response) 
	{
		if(strval(inputtext) < 1 || strval(inputtext) > 150)
			return Dialog_Show(playerid, TdmTargetScore, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Event Target Score", "Error: Target score must be between 1 - 150!\nPlease enter the target score for the Event:", "Set", "Cancel");

		EventData[eventTarget] = strval(inputtext);
		DialogTDMShow(playerid);
	}
	else DialogTDMShow(playerid);
	return 1;
}

Dialog:TdmHealth(playerid, response, listitem, inputtext[])
{
	if(response) {
		if(strval(inputtext) < 1 || strval(inputtext) > 100)
			return Dialog_Show(playerid, TdmHealth, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Event Health", "Error: Health must be between 1 - 100%%!\nPlease enter the health value to be used in the Event:", "Set", "Cancel");

		EventData[eventHealth] = floatstr(inputtext);
		DialogTDMShow(playerid);
	}
	else DialogTDMShow(playerid);
	return 1;
}

Dialog:TdmArmour(playerid, response, listitem, inputtext[])
{
	if(response) {
		if(strval(inputtext) < 1 || strval(inputtext) > 99)
			return Dialog_Show(playerid, TdmArmour, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Event Armour", "Error: Armour must be between 1 - 100%%!\nPlease enter the armour value to be used in the Event:", "Set", "Cancel");

		EventData[eventArmor] = floatstr(inputtext);
		DialogTDMShow(playerid);
	}
	else DialogTDMShow(playerid);
	return 1;
}

Dialog:TdmWeap1(playerid, response, listitem, inputtext[])
{
	if(response) {
		if(strval(inputtext) <= 0 || strval(inputtext) > 46 || (strval(inputtext) >= 19 && strval(inputtext) <= 21))
			return Dialog_Show(playerid, TdmWeap1, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Weapon 1", "Error: Invalid Weapon ID For Event!\nPlease enter the Weapon ID to be used for the Event:", "Set", "Cancel");

		EventData[eventWeapons][0] = strval(inputtext);
		Dialog_Show(playerid, editWeaponAmmo1, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Weapon Ammo", "Enter the ammo amount for %s:", "Set", "Back", ReturnWeaponName(EventData[eventWeapons][0]));
	}
	else DialogTDMShow(playerid);
	return 1;
}

Dialog:editWeaponAmmo1(playerid, response, listitem, inputtext[])
{
	if(response) {
		if(strval(inputtext) < 1 || strval(inputtext) > 1000)
			return Dialog_Show(playerid, editWeaponAmmo1, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Weapon ID", "Error: Ammo can only be 1 - 1,000!\n\nEnter the ammo amount for %s:", "Set", "Back", EventData[eventWeapons][0]);

		EventData[eventAmmo][0] = strval(inputtext);
		DialogTDMShow(playerid);
	}
	else DialogTDMShow(playerid);
	return 1;
}

Dialog:TdmWeap2(playerid, response, listitem, inputtext[])
{
	if(response) {
		if(strval(inputtext) <= 0 || strval(inputtext) > 46 || (strval(inputtext) >= 19 && strval(inputtext) <= 21))
			return Dialog_Show(playerid, TdmWeap2, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Weapon 2", "Error: Invalid Weapon ID For Event!\nPlease enter the Weapon ID to be used for the Event:", "Set", "Cancel");

		EventData[eventWeapons][1] = strval(inputtext);
		Dialog_Show(playerid, editWeaponAmmo2, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Weapon Ammo", "Enter the ammo amount for %s:", "Set", "Back", ReturnWeaponName(EventData[eventWeapons][1]));
	}
	else DialogTDMShow(playerid);
	return 1;
}

Dialog:editWeaponAmmo2(playerid, response, listitem, inputtext[])
{
	if(response) {
		if(strval(inputtext) < 1 || strval(inputtext) > 1000)
			return Dialog_Show(playerid, editWeaponAmmo2, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Weapon ID", "Error: Ammo can only be 1 - 1,000!\n\nEnter the ammo amount for %s:", "Set", "Back", EventData[eventWeapons][1]);

		EventData[eventAmmo][1] = strval(inputtext);
		DialogTDMShow(playerid);
	}
	else DialogTDMShow(playerid);
	return 1;
}

Dialog:TdmWeap3(playerid, response, listitem, inputtext[])
{
	if(response) {
		if(strval(inputtext) <= 0 || strval(inputtext) > 46 || (strval(inputtext) >= 19 && strval(inputtext) <= 21))
			return Dialog_Show(playerid, TdmWeap3, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Weapon 2", "Error: Invalid Weapon ID For Event!\nPlease enter the Weapon ID to be used for the Event:", "Set", "Cancel");

		EventData[eventWeapons][2] = strval(inputtext);
		Dialog_Show(playerid, editWeaponAmmo3, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Weapon Ammo", "Enter the ammo amount for %s:", "Set", "Back", ReturnWeaponName(EventData[eventWeapons][2]));
	}
	else DialogTDMShow(playerid);
	return 1;
}

Dialog:editWeaponAmmo3(playerid, response, listitem, inputtext[])
{
	if(response) {
		if(strval(inputtext) < 1 || strval(inputtext) > 1000)
			return Dialog_Show(playerid, editWeaponAmmo3, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Weapon ID", "Error: Ammo can only be 1 - 1,000!\n\nEnter the ammo amount for %s:", "Set", "Back", EventData[eventWeapons][2]);

		EventData[eventAmmo][2] = strval(inputtext);
		DialogTDMShow(playerid);
	}
	else DialogTDMShow(playerid);
	return 1;
}

Dialog:TdmPartisiFee(playerid, response, listitem, inputtext[])
{
	if(response) {
		if(strval(inputtext) < 1)
			return Dialog_Show(playerid, TdmPartisiFee, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Participation Prize", "Error: Cannot enter an amount less than $1!\nPlease enter the prize amount for event participants:", "Set", "Cancel");

		EventData[eventBonus] = strval(inputtext);
		DialogTDMShow(playerid);
	}
	else DialogTDMShow(playerid);
	return 1;
}

Dialog:TdmWinnerFee(playerid, response, listitem, inputtext[])
{
	if(response) {
		if(strval(inputtext) < 1)
			return Dialog_Show(playerid, TdmWinnerFee, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Winner Prize", "Error: Cannot enter an amount less than $1!\nPlease enter the prize amount for the event winner:", "Set", "Cancel");

		EventData[eventWinnerPrice] = strval(inputtext);
		DialogTDMShow(playerid);
	}
	else DialogTDMShow(playerid);
	return 1;
}

// -------------------------------------------------------------
Dialog:eventType(playerid, response, listitem, inputtext[])
{
	if(response) 
	{
		EventData[eventType] = (listitem+1);

		if(EventData[eventType] == TYPE_TDM)
			DialogTDMShow(playerid), SetPVarInt(playerid, "EventTDM", 1); //Dialog_Show(playerid, eventTarget, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Target Score", "Enter the target score for the event:", "Set", "Back");

		if(EventData[eventType] == TYPE_JETPACK)
			Dialog_Show(playerid, eventBonus, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Event Bonus", "Enter the bonus amount to be given:", "Set", "Back");

		if(EventData[eventType] == TYPE_DM)
			Dialog_Show(playerid, eventTarget, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Target Score", "Enter the target score for the event:", "Set", "Back");
	}
	return 1;
}

Dialog:eventTarget(playerid, response, listitem, inputtext[])
{
	if(response) 
	{
		if(strval(inputtext) < 1 || strval(inputtext) > 150)
			return Dialog_Show(playerid, eventTarget, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Target Score", "Target score must be between 1 - 150\n\nEnter the target score for the event:", "Set", "Back");

		EventData[eventTarget] = strval(inputtext);

		if(EventData[eventType] == TYPE_TDM)
			Dialog_Show(playerid, eventSkin, DIALOG_STYLE_LIST, ""TCRP"Nexus City "WHITE"- Event Skin", "Team 1: %d\nTeam 2: %d\nNext", "Set", "Back", EventData[eventSkin][0], EventData[eventSkin][1]);
		else if(EventData[eventType] == TYPE_DM)
			Dialog_Show(playerid, eventHealth, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Event Health", "Enter the health value to be given:", "Set", "Back");

	}
	else callcmd::event(playerid, "create");
	return 1;
}

Dialog:eventSkin(playerid, response, listitem, inputtext[])
{
	if(response) {
		switch(listitem)
		{
			case 0: Dialog_Show(playerid, eventSkin1, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Team 1 Skin", "Enter skin ID:", "Set", "Back");
			case 1: Dialog_Show(playerid, eventSkin2, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Team 2 Skin", "Enter skin ID:", "Set", "Back");
			case 2: 
			{
				if(!EventData[eventSkin][0] || !EventData[eventSkin][1])
					return Dialog_Show(playerid, eventSkin, DIALOG_STYLE_LIST, ""TCRP"Nexus City "WHITE"- Skin can't 0", "Team 1: %d\nTeam 2: %d\nNext", "Set", "Back", EventData[eventSkin][0], EventData[eventSkin][1]);

				Dialog_Show(playerid, eventHealth, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Event Health", "Enter the health value to be given:", "Set", "Back");
			}
		}
	}
	else Dialog_Show(playerid, eventTarget, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Target Score", "Enter the target score for the event:", "Set", "Back");
	return 1;
}

Dialog:eventSkin1(playerid, response, listitem, inputtext[])
{
	if(response) {
		if(strval(inputtext) < 1 || strval(inputtext) > 311)
			return Dialog_Show(playerid, eventSkin1, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Team 1 Skin", "Invalid skin ID\n\nEnter skin ID:", "Set", "Back");

		EventData[eventSkin][0] = strval(inputtext);
		Dialog_Show(playerid, eventSkin, DIALOG_STYLE_LIST, ""TCRP"Nexus City "WHITE"- Event Skin", "Team 1: %d\nTeam 2: %d\nNext", "Set", "Back", EventData[eventSkin][0], EventData[eventSkin][1]);	
	}
	else Dialog_Show(playerid, eventSkin, DIALOG_STYLE_LIST, ""TCRP"Nexus City "WHITE"- Event Skin", "Team 1: %d\nTeam 2: %d\nNext", "Set", "Back", EventData[eventSkin][0], EventData[eventSkin][1]);
	return 1;
}

Dialog:eventSkin2(playerid, response, listitem, inputtext[])
{
	if(response) {
		if(strval(inputtext) < 1 || strval(inputtext) > 311)
			return Dialog_Show(playerid, eventSkin2, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Team 2 Skin", "Invalid skin ID\n\nEnter skin ID:", "Set", "Back");

		EventData[eventSkin][1] = strval(inputtext);
		Dialog_Show(playerid, eventSkin, DIALOG_STYLE_LIST, ""TCRP"Nexus City "WHITE"- Event Skin", "Team 1: %d\nTeam 2: %d\nNext", "Set", "Back", EventData[eventSkin][0], EventData[eventSkin][1]);	
	}
	else Dialog_Show(playerid, eventSkin, DIALOG_STYLE_LIST, ""TCRP"Nexus City "WHITE"- Event Skin", "Team 1: %d\nTeam 2: %d\nNext", "Set", "Back", EventData[eventSkin][0], EventData[eventSkin][1]);
	return 1;
}

Dialog:eventHealth(playerid, response, listitem, inputtext[])
{
	if(response) {
		if(strval(inputtext) < 1 || strval(inputtext) > 100)
			return Dialog_Show(playerid, eventHealth, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Event Health", "Health must be between 0 - 100\n\nEnter the health value to be given:", "Set", "Back");

		EventData[eventHealth] = floatstr(inputtext);
		Dialog_Show(playerid, eventArmor, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Event Armor", "Enter the armour value:", "Set", "Back");

	}
	else 
	{
		if(EventData[eventType] == TYPE_TDM)
			Dialog_Show(playerid, eventSkin, DIALOG_STYLE_LIST, ""TCRP"Nexus City "WHITE"- Event Skin", "Team 1: %d\nTeam 2: %d\nNext", "Set", "Back", EventData[eventSkin][0], EventData[eventSkin][1]);
		else if(EventData[eventType] == TYPE_DM)
			Dialog_Show(playerid, eventHealth, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Event Health", "Enter the health value to be given:", "Set", "Back");
	}
	return 1;
}

Dialog:eventArmor(playerid, response, listitem, inputtext[])
{
	if(response) {
		if(strval(inputtext) < 1 || strval(inputtext) > 100)
			return Dialog_Show(playerid, eventArmor, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Event Armor", "Armour must be between 0 - 100\n\nEnter the armour value:", "Set", "Back");

		EventData[eventArmor] = floatstr(inputtext);
		Dialog_Show(playerid, eventBonus, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Event Bonus", "Enter the bonus amount to be given:", "Set", "Back");
	}
	else Dialog_Show(playerid, eventHealth, DIALOG_STYLE_LIST, ""TCRP"Nexus City "WHITE"- Event Health", "Enter the health value to be given:", "Set", "Back");
	return 1;
}

Dialog:eventBonus(playerid, response, listitem, inputtext[])
{
	if(response) {
		if(strval(inputtext) < 1 || strval(inputtext) > 1000)
			return Dialog_Show(playerid, eventBonus, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Event Bonus", "Bonus value must be between 0 - 1,000\n\nEnter the bonus amount to be given:", "Set", "Back");

		EventData[eventBonus] = strval(inputtext);

		if(EventData[eventType] == TYPE_TDM)
		{
			Dialog_Show(playerid, eventFinal, DIALOG_STYLE_LIST, ""TCRP"Nexus City "WHITE"- Event Information", "Score Target\t"YELLOW"%d"WHITE"\nTeam 1 Skin\t"YELLOW"%d"WHITE"\nTeam 2 Skin\t"YELLOW"%d"WHITE"\nHealth Spawn\t"YELLOW"%.1f"WHITE"\nArmor Spawn\t"YELLOW"%.1f\n"WHITE"Event Bonus\t"GREEN"%s", "Start", "Back", 
				EventData[eventTarget],
				EventData[eventSkin][0],
				EventData[eventSkin][1],
				EventData[eventHealth],
				EventData[eventArmor],
				FormatMoney(EventData[eventBonus])
			);
		}

		if(EventData[eventType] == TYPE_JETPACK)
			Dialog_Show(playerid, jetpackLoc, DIALOG_STYLE_LIST, ""TCRP"Nexus City "WHITE"- Jetpack Location", "Los Santos\nSan Fierro\nLas Venturas", "Select", "Back");

		if(EventData[eventType] == TYPE_DM)
		{
			Dialog_Show(playerid, eventFinal, DIALOG_STYLE_LIST, ""TCRP"Nexus City "WHITE"- Event Information", "Score Target\t"YELLOW"%d"WHITE"\nHealth Spawn\t"YELLOW"%.1f"WHITE"\nArmor Spawn\t"YELLOW"%.1f\n"WHITE"Event Bonus\t"GREEN"%s", "Start", "Back", 
				EventData[eventTarget],
				EventData[eventHealth],
				EventData[eventArmor],
				FormatMoney(EventData[eventBonus])
			);
		}
	}
	else 
	{
		if(EventData[eventType] == TYPE_TDM) 
			Dialog_Show(playerid, eventHealth, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Event Health", "Enter the health value to be given:", "Set", "Back");
		else if(EventData[eventType] == TYPE_DM)
			Dialog_Show(playerid, eventHealth, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Event Health", "Enter the health value to be given:", "Set", "Back");
		else Dialog_Show(playerid, eventType, DIALOG_STYLE_LIST, ""TCRP"Nexus City "WHITE"- Event Type", "Team DeathMatch\n"GRAY"Jetpack Race\nDeathMatch", "Select", "Close");
	}
	return 1;
}

Dialog:jetpackLoc(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		switch(listitem)
		{
			case 0: SetPlayerPos(playerid,725.12,-1460.74,22.21); 
			case 1: SetPlayerPos(playerid, -1513.53,-397.74,7.07);
			case 2: SetPlayerPos(playerid, 1749.01, 2318.74, 22.82);
		}
		EventData[eventInt] = GetPlayerInterior(playerid);
		EventData[eventWorld] = GetPlayerVirtualWorld(playerid);

		SetPlayerInterior(playerid, EventData[eventInt]);
		SetPlayerVirtualWorld(playerid, EventData[eventWorld]);

		EventData[eventJetpackType] = (listitem+1);
		Info(playerid, "~b~[INFO]~n~~w~You have been placed at the first jetpack spawn.");

		new loc[13];

		switch(EventData[eventJetpackType])
		{
			case 1: loc = "Los Santos";
			case 2: loc = "San Fierro";
			case 3: loc = "Las Venturas";
		}

		Dialog_Show(playerid, eventFinal, DIALOG_STYLE_LIST, ""TCRP"Nexus City "WHITE"- Event Information", "Event Type\t"YELLOW"Jetpack"WHITE"\nEvent Location\t"YELLOW"%s"WHITE"\nEvent Bonus\t"GREEN"%s", "Start", "Back", 
			loc,
			FormatMoney(EventData[eventBonus])
		);
	}
	else Dialog_Show(playerid, eventBonus, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Event Bonus", ""GREEN"For jetpack events, bonus is only for participation, winner prize is given manually by admin\n\n"WHITE"Enter the bonus amount to be given:", "Set", "Back");
	return 1;
}

Dialog:eventFinal(playerid, response, listitem, inputtext[])
{
	if(response) {
		EventData[eventCreated] = 1;
		EventData[eventWorld] = GetPlayerVirtualWorld(playerid);
		EventData[eventInt] = GetPlayerInterior(playerid);

		Info(playerid, "You've created the event, use /event open to open the event.");
	}
	else Dialog_Show(playerid, eventBonus, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Event Bonus", "Enter the bonus amount to be given:", "Set", "Back");
	return 1;
}
