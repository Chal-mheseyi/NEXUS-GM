CMD:tag(playerid, params[])
{
	new options[7];

	if (sscanf(params, "s[7]", options))
		return Syntax(playerid, "/tag [create/track/clean/info]");

	if(!strcmp(options, "create", true))
	{
		if(AccountData[playerid][pLevel] < 5)
			return Error(playerid, "Must be level 5 to use this command!");
        
        if(!PlayerHasItem(playerid, "Pilox"))
            return Error(playerid, "You don't have Pilox to make graffiti!");

		if(GetPlayerVirtualWorld(playerid) > 0 || GetPlayerInterior(playerid) > 0)
			return Error(playerid, "Cannot use this command inside interior!");

		if(Tags_GetCount(playerid) >= 3)
			return Error(playerid, "You already have 3 tags!");

		new Float:x, Float:y, Float:z, Float:angle;

		if(IsPlayerEditingTags(playerid))
			return Syntax(playerid, "Finish the tag creation process first!");

		GetPlayerPos(playerid, x, y, z);
		GetPlayerFacingAngle(playerid, angle);

		x += 0.5 * floatsin(-angle, degrees);
		y += 0.5 * floatcos(-angle, degrees);
		z += 0.5;
		angle += 90;

		Tags_Menu(playerid);
		SetPlayerEditingTags(playerid, true);
		Tags_DefaultVar(playerid, x, y, z, angle);

		editing_object[playerid] = CreateDynamicObject(18661, x, y, z, 0, 0, angle, 0, 0);
		SetDynamicObjectMaterialText(editing_object[playerid], 0, "TEXT", OBJECT_MATERIAL_SIZE_512x512, "Arial", TAGS_DEFAULT_SIZE, 1, RGBAToARGB(ColorList[1]), 0, OBJECT_MATERIAL_TEXT_ALIGN_CENTER);
	}
	else if (!strcmp(options, "clean", true))
	{
		new index;

		if((index = Tags_Nearest(playerid)) != -1)
		{
			if((AccountData[playerid][pFaction] != FACTION_POLISI) && (AccountData[playerid][pFaction] != FACTION_GOJEK) &&(AccountData[playerid][pFaction] != FACTION_PEMERINTAH) && (TagsData[index][tagPlayerID] != AccountData[playerid][pID]) && (GetAdminLevel(playerid) < 5))
				return ShowPlayerFooter(playerid, "~r~ERROR: ~w~This is not your tag!.");

			Tags_Delete(index);
			Info(playerid, "Spray tag near you has been removed!");
		}
		else Error(playerid, "There are no tags near you!");
	}
	else if (!strcmp(options, "info", true))
	{
		if (CheckAdmin(playerid, 1))
	        return PermissionError(playerid);

		static index;

		if((index = Tags_Nearest(playerid)) != -1) Dialog_Show(playerid, ShowOnly, DIALOG_STYLE_MSGBOX, "Spray Tag - Info", WHITE"Text: "YELLOW"%s\n"WHITE"Created by: "YELLOW"%s\n"WHITE"Expired Date: "YELLOW"%s", "Close", "", TagsData[index][tagText], TagsData[index][tagPlayerName], RemainingTimelapse(TagsData[index][tagExpired]));
		else Error(playerid, "There are no tags near you!");
	}
	else if (!strcmp(options, "track", true))
	{
		if(!Tags_GetCount(playerid))
			return Error(playerid, "You have no tags!");

		new output[128];

		strcat(output, "Index\tLocation\n");
		foreach(new i : Tags) if(TagsData[i][tagPlayerID] == AccountData[playerid][pID])
			strcat(output, sprintf("%d\t%s\n", i, GetLocation(TagsData[i][tagPosition][0], TagsData[i][tagPosition][1], TagsData[i][tagPosition][2])));

		Dialog_Show(playerid, TrackTags, DIALOG_STYLE_TABLIST_HEADERS, "My Tags", output, "Track", "Close");
	}
	else Syntax(playerid, "/tag [create/track/clean/info]");
	return 1;
}