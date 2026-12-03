#include <YSI\y_hooks>
#define MAX_DYNAMIC_FACTION_GARAGE (50)

enum e_factiongarage
{
    bool: fgExists,
    
    fgName[258],
    fgType,
    fgInterior,
    fgWorld,
    
    Float:fgaragePos[3],
    Float:fgarageSpawn[4],
    STREAMER_TAG_PICKUP:fgPickup,
    STREAMER_TAG_3D_TEXT_LABEL:fgLabel,
};
new FactionGarage[MAX_DYNAMIC_FACTION_GARAGE][e_factiongarage],
    Iterator:DynamicFactGarage<MAX_DYNAMIC_FACTION_GARAGE>;

FactGarageNearest(playerid)
{
    foreach(new i : DynamicFactGarage) if(IsPlayerInRangeOfPoint(playerid, 2.0, FactionGarage[i][fgaragePos][0], FactionGarage[i][fgaragePos][1], FactionGarage[i][fgaragePos][2]) && GetPlayerInterior(playerid) == FactionGarage[i][fgInterior] && GetPlayerVirtualWorld(playerid) == FactionGarage[i][fgWorld])
    {
        return i;
    }
    return -1;
}

FactGarageSave(id)
{
    new query[1218];
    mysql_format(g_SQL, query, sizeof(query), "UPDATE `factiongarage` SET `Name`='%s', `Type`=%d, `Interior`=%d, `World`=%d, `PosX`=%f, `PosY`=%f, `PosZ`=%f, `SpawnX`=%f, `SpawnY`=%f, `SpawnZ`=%f, `SpawnA`=%f WHERE `ID`=%d",
    FactionGarage[id][fgName], FactionGarage[id][fgType], FactionGarage[id][fgInterior], FactionGarage[id][fgWorld], FactionGarage[id][fgaragePos][0], FactionGarage[id][fgaragePos][1], FactionGarage[id][fgaragePos][2],
    FactionGarage[id][fgarageSpawn][0], FactionGarage[id][fgarageSpawn][1], FactionGarage[id][fgarageSpawn][2], FactionGarage[id][fgarageSpawn][3], id);
    mysql_tquery(g_SQL, query);
    return 1;
}

GetFactNameGarage(id)
{
    new frmtname[125];
    if(id != -1)
    {
        if(FactionGarage[id][fgType] == 1) //police
        {
            format(frmtname, sizeof(frmtname), ""ROYALBLUE1"[Nexus City Police Department]");
        }
        else if(FactionGarage[id][fgType] == 2) //government
        {
            format(frmtname, sizeof(frmtname), ""LIGHTSKYBLUE1"[Nexus City Regional Government]");
        }
        else if(FactionGarage[id][fgType] == 3) // EMS
        {
            format(frmtname, sizeof(frmtname), ""VIOLETRED1"[EMS Nexus City]");
        }
        else if(FactionGarage[id][fgType] == 4) // Trans
        {
            format(frmtname, sizeof(frmtname), ""YELLOW"[TRANS Nexus City]");
        }
        else if(FactionGarage[id][fgType] == 5) // Workshop
        {
            format(frmtname, sizeof(frmtname), ""LIGHTGREEN"[Nexus City Workshop]");
        }
        else if(FactionGarage[id][fgType] == 6) // Merchant
        {
            format(frmtname, sizeof(frmtname), ""TOMATO1"[Nexus City Merchant]");
        }
        else if(FactionGarage[id][fgType] == 7) // bank
        {
            format(frmtname, sizeof(frmtname), ""TOMATO1"[Nexus City Bank]");
        }
    }
    return frmtname;
}

GetFactGarageType(id)
{
    new frmtname[125];
    if(id != -1)
    {
        if(FactionGarage[id][fgType] == 1) //police
        {
            format(frmtname, sizeof(frmtname), "Police");
        }
        else if(FactionGarage[id][fgType] == 2) //government
        {
            format(frmtname, sizeof(frmtname), "Government");
        }
        else if(FactionGarage[id][fgType] == 3) // EMS
        {
            format(frmtname, sizeof(frmtname), "EMS");
        }
        else if(FactionGarage[id][fgType] == 4) // Trans
        {
            format(frmtname, sizeof(frmtname), "TRANS");
        }
        else if(FactionGarage[id][fgType] == 5) // Workshop
        {
            format(frmtname, sizeof(frmtname), "Workshop");
        }
        else if(FactionGarage[id][fgType] == 6) // Merchant
        {
            format(frmtname, sizeof(frmtname), "Merchant");
        }
    }
    return frmtname;
}

FactGarage_Rebuild(id)
{
    if(id != -1)
    {
        if(DestroyDynamicPickup(FactionGarage[id][fgPickup]))
            FactionGarage[id][fgPickup] = STREAMER_TAG_PICKUP: INVALID_STREAMER_ID;
        
        if(DestroyDynamic3DTextLabel(FactionGarage[id][fgLabel]))
            FactionGarage[id][fgLabel] = STREAMER_TAG_3D_TEXT_LABEL: INVALID_STREAMER_ID;
        
        if(FactionGarage[id][fgaragePos][0] != 0.0)
        {
            new shstr[598];
            format(shstr, sizeof(shstr), "%s\n"GREEN"%s"WHITE"\nFaction Garage\nPress "YELLOW"'[Y]'"WHITE" to access garage menu", GetFactNameGarage(id), FactionGarage[id][fgName]);
            FactionGarage[id][fgPickup] = CreateDynamicPickup(2485, 23, FactionGarage[id][fgaragePos][0], FactionGarage[id][fgaragePos][1], FactionGarage[id][fgaragePos][2], FactionGarage[id][fgWorld], FactionGarage[id][fgInterior], -1, 20.0);
            FactionGarage[id][fgLabel] = CreateDynamic3DTextLabel(shstr, -1, FactionGarage[id][fgaragePos][0], FactionGarage[id][fgaragePos][1], FactionGarage[id][fgaragePos][2] + 0.65, 10.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, FactionGarage[id][fgWorld], FactionGarage[id][fgInterior], -1);
        }
    }
    return 1;
}

forward LoadFactionGarage();
public LoadFactionGarage()
{
    new Cache:Fctcache;
    if(cache_num_rows())
    {
        Fctcache = cache_save();

        new fid;
        for(new x; x < cache_num_rows(); x ++)
        {
            cache_get_value_name_int(x, "ID", fid);
            cache_get_value_name(x, "Name", FactionGarage[fid][fgName]);
            cache_get_value_name_int(x, "Type", FactionGarage[fid][fgType]);
            cache_get_value_name_int(x, "Interior", FactionGarage[fid][fgWorld]);
            cache_get_value_name_int(x, "World", FactionGarage[fid][fgInterior]);

            cache_get_value_name_float(x, "PosX", FactionGarage[fid][fgaragePos][0]);
            cache_get_value_name_float(x, "PosY", FactionGarage[fid][fgaragePos][1]);
            cache_get_value_name_float(x, "PosZ", FactionGarage[fid][fgaragePos][2]);
            
            cache_get_value_name_float(x, "SpawnX", FactionGarage[fid][fgarageSpawn][0]);
            cache_get_value_name_float(x, "SpawnY", FactionGarage[fid][fgarageSpawn][1]);
            cache_get_value_name_float(x, "SpawnZ", FactionGarage[fid][fgarageSpawn][2]);
            cache_get_value_name_float(x, "SpawnA", FactionGarage[fid][fgarageSpawn][3]);

            FactionGarage[fid][fgExists] = true;
            FactGarage_Rebuild(fid);
            Iter_Add(DynamicFactGarage, fid);
        }
        printf("[Dynamic Faction Garage]: Total faction garages loaded: %d", cache_num_rows());

        if(cache_is_valid(Fctcache))
        {
            cache_delete(Fctcache);
            printf("[Dynamic Faction Garage]: Cache successfully deleted.");
        }
        else
        {
            printf("[Dynamic Faction Garage]: Cache invalid or already deleted.");
        }
    }
}

FUNC::OnFactionGarageCreated(playerid, id)
{
    FactGarageSave(id);
    Info(playerid, "Successfully created Dynamic Faction Garage ID: %d With Faction ID: %d", id, FactionGarage[id][fgType]);
    Info(playerid, "Use "YELLOW"/editfgarage "WHITE"to adjust faction vehicle spawn!");
    return 1;
}

CMD:addfgarage(playerid, params[])
{
    if(AccountData[playerid][pAdmin] < 5) return PermissionError(playerid);

    new id = Iter_Free(DynamicFactGarage);
    if(id == -1) return Error(playerid, "Cannot add more Dynamic Fact Garages!");
    
    new type, frmxt[258];
    if(sscanf(params, "ds[258]", type, frmxt)) return Syntax(playerid, "/addfgarage [faction id] [name] (1.Police 2.Government 3.EMS 4.Trans 5.Workshop 6.Merchant)");
    if(type < 1 || type > 6) return Error(playerid, "Invalid Faction ID!");

    GetPlayerPos(playerid, FactionGarage[id][fgaragePos][0], FactionGarage[id][fgaragePos][1], FactionGarage[id][fgaragePos][2]);
    FactionGarage[id][fgType] = type;
    strunpack(FactionGarage[id][fgName], frmxt, sizeof(frmxt));
    FactionGarage[id][fgInterior] = GetPlayerInterior(playerid);
    FactionGarage[id][fgWorld] = GetPlayerVirtualWorld(playerid);
    FactionGarage[id][fgarageSpawn][0] = 0.0;
    FactionGarage[id][fgarageSpawn][1] = 0.0;
    FactionGarage[id][fgarageSpawn][2] = 0.0;
    FactionGarage[id][fgarageSpawn][3] = 0.0;
    FactionGarage[id][fgExists] = true;

    FactGarage_Rebuild(id);
    Iter_Add(DynamicFactGarage, id);

    new query[712];
    mysql_format(g_SQL, query, sizeof(query), "INSERT INTO `factiongarage` SET `ID`=%d, `Name`='%s', `Type`=%d, `Interior`=%d, `World`=%d, `PosX`=%f, `PosY`=%f, `PosZ`=%f, `SpawnX`=%f, `SpawnY`=%f, `SpawnZ`=%f, `SpawnA`=%f",
    id, FactionGarage[id][fgName], FactionGarage[id][fgType], FactionGarage[id][fgInterior], FactionGarage[id][fgWorld], FactionGarage[id][fgaragePos][0], FactionGarage[id][fgaragePos][1], FactionGarage[id][fgaragePos][2],
    FactionGarage[id][fgarageSpawn][0], FactionGarage[id][fgarageSpawn][1], FactionGarage[id][fgarageSpawn][2], FactionGarage[id][fgarageSpawn][3]);
    mysql_tquery(g_SQL, query, "OnFactionGarageCreated", "dd", playerid, id);
    return 1;
}

CMD:removefgarage(playerid, params[])
{
    if(AccountData[playerid][pAdmin] < 5) return PermissionError(playerid);

    new id;
    if(id < 0 || id >= MAX_DYNAMIC_FACTION_GARAGE) return Error(playerid, "Invalid Faction Garage ID!");
    if(sscanf(params, "d", id)) return Syntax(playerid, "/removefgarage [id]");
    if(!Iter_Contains(DynamicFactGarage, id)) return Error(playerid, "Faction Garage ID does not exist!");

    FactionGarage[id][fgExists] = false;
    FactionGarage[id][fgType] = FactionGarage[id][fgInterior] = FactionGarage[id][fgWorld] = 0;
    FactionGarage[id][fgarageSpawn][0] = FactionGarage[id][fgarageSpawn][1] = FactionGarage[id][fgarageSpawn][2] = FactionGarage[id][fgarageSpawn][3] = 0.0;
    FactionGarage[id][fgaragePos][0] = FactionGarage[id][fgaragePos][1] = FactionGarage[id][fgaragePos][2] = 0.0;
    format(FactionGarage[id][fgName], 32, "None");
    
    FactGarage_Rebuild(id);
    Iter_Remove(DynamicFactGarage, id);
    SendStaffMessage(X11_ARWIN, ""RED"%s"ARWIN1" Deleted Faction Garage ID %d", AccountData[playerid][pAdminname], id);

    new query[125];
    mysql_format(g_SQL, query, sizeof(query), "DELETE FROM `factiongarage` WHERE `ID`=%d", id);
    mysql_tquery(g_SQL, query);
    return 1;
}

CMD:editfgarage(playerid, params[])
{
    if(AccountData[playerid][pAdmin] < 5) return PermissionError(playerid);

    static
        id, 
        option[24],
        nextParams[128];
    
    if(id < 0 || id >= MAX_DYNAMIC_FACTION_GARAGE) return Error(playerid, "Invalid Faction Garage ID!");
    if(sscanf(params, "ds[24]S()[128]", id, option, nextParams))
    {
        Syntax(playerid, "/editfgarage [id] [name] (position, spawnveh, name, faction)");
        return 1;
    }
    if(!Iter_Contains(DynamicFactGarage, id)) return Error(playerid, "Faction Garage ID does not exist!");
    if(!strcmp(option, "position", true))
    {
        GetPlayerPos(playerid, FactionGarage[id][fgaragePos][0], FactionGarage[id][fgaragePos][1], FactionGarage[id][fgaragePos][2]);
        FactionGarage[id][fgInterior] = GetPlayerInterior(playerid);
        FactionGarage[id][fgWorld] = GetPlayerVirtualWorld(playerid);

        FactGarage_Rebuild(id);
        FactGarageSave(id);
        Info(playerid, "You have changed the position of Faction Garage ID %d", id);
    }
    else if(!strcmp(option, "spawnveh", true))
    {
        GetPlayerPos(playerid, FactionGarage[id][fgarageSpawn][0], FactionGarage[id][fgarageSpawn][1], FactionGarage[id][fgarageSpawn][2]);
        GetPlayerFacingAngle(playerid, FactionGarage[id][fgarageSpawn][3]);
        FactionGarage[id][fgInterior] = GetPlayerInterior(playerid);
        FactionGarage[id][fgWorld] = GetPlayerVirtualWorld(playerid);

        FactGarage_Rebuild(id);
        FactGarageSave(id);
        Info(playerid, "You have changed the vehicle spawn position of Faction Garage ID %d", id);
    }
    else if(!strcmp(option, "name", true))
    {
        new frmxt[258];
        if(sscanf(nextParams, "s[258]", frmxt)) return Syntax(playerid, "/editfgarage [id] [name] [new name]");
        if(strlen(frmxt) < 1) return Error(playerid, "Name cannot be less than 1 character!");

        strunpack(FactionGarage[id][fgName], frmxt, sizeof(frmxt));
        FactGarage_Rebuild(id);
        FactGarageSave(id);
        Info(playerid, "You have changed the name of Faction Garage ID %d to %s", id, frmxt);
    }
    else if(!strcmp(option, "faction", true))
    {
        new type;
        if(sscanf(nextParams, "d", type)) return Syntax(playerid, "/editfgarage [id] [faction] [new faction] (1.Police 2.Government 3.EMS 4.Trans 5.Workshop 6.Merchant)");

        FactionGarage[id][fgType] = type;
        FactGarage_Rebuild(id);
        FactGarageSave(id);
        Info(playerid, "You have changed the faction of Dynamic Faction Garage ID %d to %d", id, type);
    }
    return 1;
}

/* Command */
/*CMD:fgarage(playerid, params[])
{
    if(!SQL_IsCharacterLogged(playerid)) return 0;
    new fgid = FactGarageNearest(playerid);
    if(fgid != -1)
    {
        if(AccountData[playerid][pFaction] != FactionGarage[fgid][fgType]) return ShowTDN(playerid, NOTIFICATION_ERROR, "This garage is for faction members only!");
        if(AccountData[playerid][pInjured]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are injured!");
        ShowPlayerDialog(playerid, DIALOG_FACTION_GARAGE_MENU, DIALOG_STYLE_LIST, sprintf(""TCRP"Nexus City "WHITE"- %s Garage", GetFactGarageType(fgid)), "Take Out Vehicle\n"GRAY"Store Vehicle", "Select", "Cancel");
    }
    else ShowTDN(playerid, NOTIFICATION_ERROR, "You are not near a faction garage!");
    return 1;
}*/

hook OnPlayerKeyStateChange(playerid, newkeys, oldkeys)
{
    if(newkeys & KEY_YES && GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
    {
        if(!SQL_IsCharacterLogged(playerid)) return 0;
        new fgid = FactGarageNearest(playerid);
        if(fgid != -1)
        {
            if(AccountData[playerid][pFaction] != FactionGarage[fgid][fgType]) return ShowTDN(playerid, NOTIFICATION_ERROR, "This garage is for faction members only!");
            if(AccountData[playerid][pInjured]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are injured!");
            ShowPlayerDialog(playerid, DIALOG_FACTION_GARAGE_MENU, DIALOG_STYLE_LIST, sprintf(""TCRP"Nexus City "WHITE"- %s Garage", GetFactGarageType(fgid)), "Take Out Vehicle\n"GRAY"Store Vehicle", "Select", "Cancel");
        }
        //else ShowTDN(playerid, NOTIFICATION_ERROR, "You are not near a faction garage!");
    }
    return 1;
}

hook OnDialogResponse(playerid, dialogid, response, listitem, inputtext[])
{
    switch(dialogid)
    {
        case DIALOG_FACTION_GARAGE1:
        {
            new id = FactGarageNearest(playerid);
            if(id == -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not near a faction garage!");
            if(!response) return 1;
            if(AccountData[playerid][pFaction] != FactionGarage[id][fgType]) return ShowTDN(playerid, NOTIFICATION_ERROR, "This garage is for faction members only!");
            if(AccountData[playerid][pInjured]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are injured!");
            if(CountPlayerFactVeh(playerid) >= 1) return ShowTDN(playerid, NOTIFICATION_ERROR, "You have already taken out a vehicle!");
            switch(listitem)
            {
                case 0: //sultan
                {
                    VehicleFaction_Create(playerid, 560, FACTION_POLISI, FactionGarage[id][fgarageSpawn][0], FactionGarage[id][fgarageSpawn][1], FactionGarage[id][fgarageSpawn][2], FactionGarage[id][fgarageSpawn][3], 36, 36);
                }
                case 1: //Sanchez
                {
                    VehicleFaction_Create(playerid, 468, FACTION_POLISI, FactionGarage[id][fgarageSpawn][0], FactionGarage[id][fgarageSpawn][1], FactionGarage[id][fgarageSpawn][2], FactionGarage[id][fgarageSpawn][3], 36, 36);
                }
                case 2: //
                {
                    VehicleFaction_Create(playerid, 490, FACTION_POLISI, FactionGarage[id][fgarageSpawn][0], FactionGarage[id][fgarageSpawn][1], FactionGarage[id][fgarageSpawn][2], FactionGarage[id][fgarageSpawn][3], 36, 36);
                }
                case 3: //
                {
                    VehicleFaction_Create(playerid, 427, FACTION_POLISI, FactionGarage[id][fgarageSpawn][0], FactionGarage[id][fgarageSpawn][1], FactionGarage[id][fgarageSpawn][2], FactionGarage[id][fgarageSpawn][3], 36, 36);
                }
                case 4: //
                {
                    VehicleFaction_Create(playerid, 523, FACTION_POLISI, FactionGarage[id][fgarageSpawn][0], FactionGarage[id][fgarageSpawn][1], FactionGarage[id][fgarageSpawn][2], FactionGarage[id][fgarageSpawn][3], 36, 36);
                }
                case 5: //
                {
                    VehicleFaction_Create(playerid, 426, FACTION_POLISI, FactionGarage[id][fgarageSpawn][0], FactionGarage[id][fgarageSpawn][1], FactionGarage[id][fgarageSpawn][2], FactionGarage[id][fgarageSpawn][3], 36, 36);
                }
                case 6: //
                {
                    VehicleFaction_Create(playerid, 601, FACTION_POLISI, FactionGarage[id][fgarageSpawn][0], FactionGarage[id][fgarageSpawn][1], FactionGarage[id][fgarageSpawn][2], FactionGarage[id][fgarageSpawn][3], 36, 36);
                }
                case 7: //
                {
                    VehicleFaction_Create(playerid, 528, FACTION_POLISI, FactionGarage[id][fgarageSpawn][0], FactionGarage[id][fgarageSpawn][1], FactionGarage[id][fgarageSpawn][2], FactionGarage[id][fgarageSpawn][3], 36, 36);
                }
            }
        }
        case DIALOG_FACTION_GARAGE2:
        {
            new id = FactGarageNearest(playerid);
            if(id == -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not near a faction garage!");
            if(!response) return 1;
            if(AccountData[playerid][pFaction] != FactionGarage[id][fgType]) return ShowTDN(playerid, NOTIFICATION_ERROR, "This garage is for faction members only!");
            if(AccountData[playerid][pInjured]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are injured!");
            if(CountPlayerFactVeh(playerid) >= 1) return ShowTDN(playerid, NOTIFICATION_ERROR, "You have already taken out a vehicle!");
            switch(listitem)
            {
                case 0: //Stretch
                {
                    VehicleFaction_Create(playerid, 409, FACTION_PEMERINTAH, FactionGarage[id][fgarageSpawn][0], FactionGarage[id][fgarageSpawn][1], FactionGarage[id][fgarageSpawn][2], FactionGarage[id][fgarageSpawn][3], 36, 36);
                }
                case 1: //Admiral
                {
                    VehicleFaction_Create(playerid, 445, FACTION_PEMERINTAH, FactionGarage[id][fgarageSpawn][0], FactionGarage[id][fgarageSpawn][1], FactionGarage[id][fgarageSpawn][2], FactionGarage[id][fgarageSpawn][3], 36, 36);
                }
                case 2: //Romero
                {
                    VehicleFaction_Create(playerid, 442, FACTION_PEMERINTAH, FactionGarage[id][fgarageSpawn][0], FactionGarage[id][fgarageSpawn][1], FactionGarage[id][fgarageSpawn][2], FactionGarage[id][fgarageSpawn][3], 36, 36);
                }
            }
        }
        case DIALOG_FACTION_GARAGE3:
        {
            new id = FactGarageNearest(playerid);
            if(id == -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not near a faction garage!");
            if(!response) return 1;
            if(AccountData[playerid][pFaction] != FactionGarage[id][fgType]) return ShowTDN(playerid, NOTIFICATION_ERROR, "This garage is for faction members only!");
            if(AccountData[playerid][pInjured]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are injured!");
            if(CountPlayerFactVeh(playerid) >= 1) return ShowTDN(playerid, NOTIFICATION_ERROR, "You have already taken out a vehicle!");
            switch(listitem)
            {
                case 0: //Ambulance
                {
                    VehicleFaction_Create(playerid, 416, FACTION_EMS, FactionGarage[id][fgarageSpawn][0], FactionGarage[id][fgarageSpawn][1], FactionGarage[id][fgarageSpawn][2], FactionGarage[id][fgarageSpawn][3], 36, 36);
                }
                case 1: //FBI Rancher
                {
                    VehicleFaction_Create(playerid, 490, FACTION_EMS, FactionGarage[id][fgarageSpawn][0], FactionGarage[id][fgarageSpawn][1], FactionGarage[id][fgarageSpawn][2], FactionGarage[id][fgarageSpawn][3], 36, 36);
                }
                case 2: //Sanchez EMS
                {
                    VehicleFaction_Create(playerid, 468, FACTION_EMS, FactionGarage[id][fgarageSpawn][0], FactionGarage[id][fgarageSpawn][1], FactionGarage[id][fgarageSpawn][2], FactionGarage[id][fgarageSpawn][3], 36, 36);
                }
                case 3: //Hearse
                {
                    VehicleFaction_Create(playerid, 442, FACTION_EMS, FactionGarage[id][fgarageSpawn][0], FactionGarage[id][fgarageSpawn][1], FactionGarage[id][fgarageSpawn][2], FactionGarage[id][fgarageSpawn][3], 36, 36);
                }
            }
        }
        case DIALOG_FACTION_GARAGE4:
        {
            new id = FactGarageNearest(playerid);
            if(id == -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not near a faction garage!");
            if(!response) return 1;
            if(AccountData[playerid][pFaction] != FactionGarage[id][fgType]) return ShowTDN(playerid, NOTIFICATION_ERROR, "This garage is for faction members only!");
            if(AccountData[playerid][pInjured]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are injured!");
            if(CountPlayerFactVeh(playerid) >= 1) return ShowTDN(playerid, NOTIFICATION_ERROR, "You have already taken out a vehicle!");
            switch(listitem)
            {
                case 0: //Taxi
                {
                    VehicleFaction_Create(playerid, 420, FACTION_TRANS, FactionGarage[id][fgarageSpawn][0], FactionGarage[id][fgarageSpawn][1], FactionGarage[id][fgarageSpawn][2], FactionGarage[id][fgarageSpawn][3], 36, 36);
                }
                case 1: //Cabbie
                {
                    VehicleFaction_Create(playerid, 438, FACTION_TRANS, FactionGarage[id][fgarageSpawn][0], FactionGarage[id][fgarageSpawn][1], FactionGarage[id][fgarageSpawn][2], FactionGarage[id][fgarageSpawn][3], 36, 36);
                }
                case 2: //Premier Trans
                {
                    VehicleFaction_Create(playerid, 561, FACTION_TRANS, FactionGarage[id][fgarageSpawn][0], FactionGarage[id][fgarageSpawn][1], FactionGarage[id][fgarageSpawn][2], FactionGarage[id][fgarageSpawn][3], 36, 36);
                }
                case 3: //Premier Trans
                {
                    VehicleFaction_Create(playerid, 405, FACTION_TRANS, FactionGarage[id][fgarageSpawn][0], FactionGarage[id][fgarageSpawn][1], FactionGarage[id][fgarageSpawn][2], FactionGarage[id][fgarageSpawn][3], 36, 36);
                }
            }
        }
        case DIALOG_FACTION_GARAGE5:
        {
            new id = FactGarageNearest(playerid);
            if(id == -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not near a faction garage!");
            if(!response) return 1;
            if(AccountData[playerid][pFaction] != FactionGarage[id][fgType]) return ShowTDN(playerid, NOTIFICATION_ERROR, "This garage is for faction members only!");
            if(AccountData[playerid][pInjured]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are injured!");
            if(CountPlayerFactVeh(playerid) >= 1) return ShowTDN(playerid, NOTIFICATION_ERROR, "You have already taken out a vehicle!");
            switch(listitem)
            {
                case 0: //Tow Truck
                {
                    VehicleFaction_Create(playerid, 525, FACTION_BENGKEL, FactionGarage[id][fgarageSpawn][0], FactionGarage[id][fgarageSpawn][1], FactionGarage[id][fgarageSpawn][2], FactionGarage[id][fgarageSpawn][3], 36, 36);
                }
                case 1: //Rumpo
                {
                    VehicleFaction_Create(playerid, 440, FACTION_BENGKEL, FactionGarage[id][fgarageSpawn][0], FactionGarage[id][fgarageSpawn][1], FactionGarage[id][fgarageSpawn][2], FactionGarage[id][fgarageSpawn][3], 36, 36);
                }
                case 2: //Sanchez
                {
                    VehicleFaction_Create(playerid, 468, FACTION_BENGKEL, FactionGarage[id][fgarageSpawn][0], FactionGarage[id][fgarageSpawn][1], FactionGarage[id][fgarageSpawn][2], FactionGarage[id][fgarageSpawn][3], 36, 36);
                }
                case 3: //Bloody
                {
                    VehicleFaction_Create(playerid, 504, FACTION_BENGKEL, FactionGarage[id][fgarageSpawn][0], FactionGarage[id][fgarageSpawn][1], FactionGarage[id][fgarageSpawn][2], FactionGarage[id][fgarageSpawn][3], 36, 36);
                }
            }
        }
        case DIALOG_FACTION_GARAGE6:
        {
            new id = FactGarageNearest(playerid);
            if(id == -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are not near a faction garage!");
            if(!response) return 1;
            if(AccountData[playerid][pFaction] != FactionGarage[id][fgType]) return ShowTDN(playerid, NOTIFICATION_ERROR, "This garage is for faction members only!");
            if(AccountData[playerid][pInjured]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are injured!");
            if(CountPlayerFactVeh(playerid) >= 1) return ShowTDN(playerid, NOTIFICATION_ERROR, "You have already taken out a vehicle!");
            switch(listitem)
            {
                case 0: //Rancher
                {
                    VehicleFaction_Create(playerid, 489, FACTION_PEDAGANG, FactionGarage[id][fgarageSpawn][0], FactionGarage[id][fgarageSpawn][1], FactionGarage[id][fgarageSpawn][2], FactionGarage[id][fgarageSpawn][3], 36, 36);
                }
                case 1: //Sanchez
                {
                    VehicleFaction_Create(playerid, 468, FACTION_PEDAGANG, FactionGarage[id][fgarageSpawn][0], FactionGarage[id][fgarageSpawn][1], FactionGarage[id][fgarageSpawn][2], FactionGarage[id][fgarageSpawn][3], 36, 36);
                }
                case 2: //Hotdog
                {
                    VehicleFaction_Create(playerid, 588, FACTION_PEDAGANG, FactionGarage[id][fgarageSpawn][0], FactionGarage[id][fgarageSpawn][1], FactionGarage[id][fgarageSpawn][2], FactionGarage[id][fgarageSpawn][3], 36, 36);
                }
                case 3: //Camper Delivery
                {
                    VehicleFaction_Create(playerid, 483, FACTION_PEDAGANG, FactionGarage[id][fgarageSpawn][0], FactionGarage[id][fgarageSpawn][1], FactionGarage[id][fgarageSpawn][2], FactionGarage[id][fgarageSpawn][3], 36, 36);
                }
            }
        }
        case DIALOG_FACTION_GARAGE_MENU:
        {
            new fgid = FactGarageNearest(playerid);
            if(fgid == -1) return 0;
            if(!response) return 1;
            if(AccountData[playerid][pFaction] != FactionGarage[fgid][fgType]) return ShowTDN(playerid, NOTIFICATION_ERROR, "This garage is for faction members only!");
            if(AccountData[playerid][pInjured]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are injured!");
            switch(listitem)
            {
                case 0: //take out
                {
                    switch(FactionGarage[fgid][fgType])
                    {
                        case 1: //police
                        {
                            ShowPlayerDialog(playerid, DIALOG_FACTION_GARAGE1, DIALOG_STYLE_LIST, ""TCRP"Nexus City "WHITE"- Take Out Vehicle",
                            "Sultan Sabhara\
                            \n"GRAY"Sanchez Sabhara\
                            \nFBI Rancher\
                            \n"GRAY"Prisoner Transport\
                            \nHPV 1000\
                            \n"GRAY"Patrol Vehicle\
                            \nBarracuda\
                            \n"GRAY"Insurgent", "Select", "Cancel");
                        }
                        case 2: //government
                        {
                            ShowPlayerDialog(playerid, DIALOG_FACTION_GARAGE2, DIALOG_STYLE_LIST, ""TCRP"Nexus City "WHITE"- Take Out Vehicle",
                            "Governor's Stretch\
                            \n"GRAY"Admiral\
                            \nRomero", "Select", "Cancel");
                        }
                        case 3: //EMS
                        {
                            ShowPlayerDialog(playerid, DIALOG_FACTION_GARAGE3, DIALOG_STYLE_LIST, ""TCRP"Nexus City "WHITE"- Take Out Vehicle",
                            "Ambulance\
                            \n"GRAY"FBI Rancher\
                            \nSanchez EMS\
                            \n"GRAY"Hearse", "Select", "Cancel");
                        }
                        case 4: //Trans
                        {
                            ShowPlayerDialog(playerid, DIALOG_FACTION_GARAGE4, DIALOG_STYLE_LIST, ""TCRP"Nexus City "WHITE"- Take Out Vehicle",
                            "Taxi\
                            \n"GRAY"Cabbie\
                            \n"GRAY"Stratum Trans\
                            \n"GRAY"Sentinel", "Select", "Cancel");
                        }
                        case 5: // Workshop
                        {
                            ShowPlayerDialog(playerid, DIALOG_FACTION_GARAGE5, DIALOG_STYLE_LIST, ""TCRP"Nexus City "WHITE"- Take Out Vehicle",
                            "Tow Truck\
                            \n"GRAY"Rumpo\
                            \n"GRAY"Sanchez\
                            \n"GRAY"Bloody", "Select", "Cancel");
                        }
                        case 6: //merchant
                        {
                            ShowPlayerDialog(playerid, DIALOG_FACTION_GARAGE6, DIALOG_STYLE_LIST, ""TCRP"Nexus City "WHITE"- Take Out Vehicle",
                            "Rancher\
                            \n"GRAY"Sanchez\
                            \n"GRAY"Hotdog\
                            \n"GRAY"Camper Delivery", "Select", "Cancel");
                        }
                    }
                }
                case 1: // Store vehicle
                {
                    if(!CountPlayerFactVeh(playerid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "You haven't taken out any vehicle!");
                    VehicleFaction_Delete(playerid);
                    ShowTDN(playerid, NOTIFICATION_SUKSES, "Vehicle successfully returned to the faction garage.");
                }
            }
        }
    }
    return 1;
}