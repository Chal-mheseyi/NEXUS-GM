// ============================================================
//  Business shop handlers (include AFTER business_funcs.inc)
//  - /buy at the business point (inside) opens the shop menu
//  - /buy at the entrance of an unowned business buys it
//  - /bm owner menu: info, name, prices, product names, restock, radio
//  - /sellbisnis sells your business back (70%)
// ============================================================
#include <YSI\y_hooks>

#define BIZ_RESTOCK_UNIT_COST   3       // $ per missing unit when restocking
#define BIZ_MAX_STOCK           1000
#define BIZ_MAX_PRICE           200000
#define BIZ_SELL_PERCENT        70

new BizSlot[MAX_PLAYERS];

// -------- helpers
stock Biz_AtPoint(playerid, bid)
{
	if(BisnisData[bid][bPointX] == 0.0 && BisnisData[bid][bPointY] == 0.0 && BisnisData[bid][bPointZ] == 0.0) return 0;
	return IsPlayerInRangeOfPoint(playerid, 3.5, BisnisData[bid][bPointX], BisnisData[bid][bPointY], BisnisData[bid][bPointZ]);
}

stock Biz_BadText(const text[])
{
	// these would break the SQL queries
	if(strfind(text, "'") != -1 || strfind(text, "\"") != -1 || strfind(text, "\\") != -1 || strfind(text, "%") != -1) return 1;
	return 0;
}

// kind: 0 = inventory item, 1 = weapon, 2 = power bank, 3 = skin, 4 = not available
stock Biz_Product(type, slot, item[], len, &model, &kind, &extra)
{
	kind = 4; model = 0; extra = 0; item[0] = EOS;
	switch(type)
	{
		case 1:
		{
			kind = 0;
			switch(slot)
			{
				case 0: { format(item, len, "Puff Puff"); model = 19574; }
				case 1: { format(item, len, "Fried Rice"); model = 2355; }
				case 2: { format(item, len, "Jollof Rice"); model = 19567; }
				case 3: { format(item, len, "Chapman"); model = 19563; }
				default: kind = 4;
			}
		}
		case 2:
		{
			kind = 0;
			switch(slot)
			{
				case 0: { format(item, len, "Puff Puff"); model = 19574; }
				case 1: { format(item, len, "Pure Water"); model = 19570; }
				case 2: { format(item, len, "Bandage"); model = 11736; }
				case 3: { format(item, len, "Rokok"); model = 19896; }
				case 4: { format(item, len, "Medkit"); model = 11738; }
				default: kind = 4;
			}
		}
		case 3:
		{
			switch(slot)
			{
				case 0: kind = 3;
				case 3: { kind = 0; format(item, len, "Masker"); model = 19036; }
				default: kind = 4;
			}
		}
		case 4:
		{
			switch(slot)
			{
				case 0: { kind = 1; extra = 5; }   // baseball bat
				case 1: { kind = 1; extra = 6; }   // shovel
				case 2: { kind = 1; extra = 15; }  // cane
				case 3: { kind = 0; format(item, len, "Pancingan"); model = 18632; }
				case 4: { kind = 0; format(item, len, "Masker"); model = 19036; }
				default: kind = 4;
			}
		}
		case 5:
		{
			switch(slot)
			{
				case 0: { kind = 0; format(item, len, "Smartphone"); model = 18870; }
				case 1: { kind = 0; format(item, len, "Radio"); model = 19942; }
				case 2: { kind = 2; extra = 50; }
				case 3: { kind = 2; extra = 100; }
				case 4: { kind = 0; format(item, len, "Generator"); model = 920; }
				default: kind = 4;
			}
		}
	}
	return kind;
}

// the sale went through: stock, till and stats
stock Biz_Complete(bid, price)
{
	BisnisData[bid][bProd]--;
	BisnisData[bid][bMoney] += price;
	BisnisData[bid][bVisit]++;
	Bisnis_Save(bid);
	return 1;
}

stock Biz_Sell(playerid, bid, slot)
{
	if(slot < 0 || slot > 10) return 0;
	if(BisnisData[bid][bProd] < 1) return ShowTDN(playerid, NOTIFICATION_ERROR, "This business is out of stock!");

	new price = BisnisData[bid][bP][slot];
	if(price < 1) return ShowTDN(playerid, NOTIFICATION_ERROR, "This product is not for sale.");

	new item[32], model, kind, extra;
	Biz_Product(BisnisData[bid][bType], slot, item, sizeof(item), model, kind, extra);

	if(kind == 4) return ShowTDN(playerid, NOTIFICATION_ERROR, "This product is not available yet.");
	if(AccountData[playerid][pMoney] < price) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have enough money!");

	switch(kind)
	{
		case 0:
		{
			if(GetTotalWeightFloat(playerid) >= 50) return ShowTDN(playerid, NOTIFICATION_ERROR, "Your inventory is full!");
			TakeMoney(playerid, price);
			Inventory_Add(playerid, item, model, 1);
			ShowItemBox(playerid, "Received 1x", item, model);
		}
		case 1:
		{
			TakeMoney(playerid, price);
			GivePlayerWeaponEx(playerid, extra, 1);
			ShowTDN(playerid, NOTIFICATION_SUKSES, "You bought a weapon.");
		}
		case 2:
		{
			if(NepaBattery[playerid] >= 100) return ShowTDN(playerid, NOTIFICATION_ERROR, "Your phone battery is already full!");
			TakeMoney(playerid, price);
			NepaBattery[playerid] += extra;
			if(NepaBattery[playerid] > 100) NepaBattery[playerid] = 100;
			ShowTDN(playerid, NOTIFICATION_SUKSES, sprintf("Power bank used! Phone battery: %d%%", NepaBattery[playerid]));
		}
		case 3:
		{
			BizSlot[playerid] = slot;
			Dialog_Show(playerid, BIZ_SKIN, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Clothes", "Enter the skin ID you want to wear (1-311):", "Buy", "Cancel");
			return 1; // charged after the skin is chosen
		}
	}

	Biz_Complete(bid, price);
	return 1;
}

// -------- /buy
CMD:buy(playerid, params[])
{
	if(!SQL_IsCharacterLogged(playerid)) return 0;

	new bid = AccountData[playerid][pInBiz];
	if(bid != -1 && Iter_Contains(Bisnis, bid))
	{
		if(!Biz_AtPoint(playerid, bid)) return Error(playerid, "You must stand at the business point (the counter) to buy.");
		if(BisnisData[bid][bProd] < 1) return Error(playerid, "This business is out of stock!");
		Bisnis_BuyMenu(playerid, bid);
		return 1;
	}

	// outside: buy an unowned business
	foreach(new b : Bisnis)
	{
		if(GetPlayerVirtualWorld(playerid) == BisnisData[b][bExtVw] && GetPlayerInterior(playerid) == BisnisData[b][bExtInt]
		&& IsPlayerInRangeOfPoint(playerid, 3.0, BisnisData[b][bExtposX], BisnisData[b][bExtposY], BisnisData[b][bExtposZ]))
		{
			if(strcmp(BisnisData[b][bOwner], "-")) return Error(playerid, "This business already has an owner.");
			if(GetOwnedBisnis(playerid) >= 2) return Error(playerid, "You can own at most 2 businesses.");

			BizSlot[playerid] = b;
			new str[200];
			format(str, sizeof(str), "Do you want to buy this business?\n\nName: %s\nPrice: %s", BisnisData[b][bName], FormatMoney(BisnisData[b][bPrice]));
			Dialog_Show(playerid, BIZ_BUY, DIALOG_STYLE_MSGBOX, ""TCRP"Nexus City "WHITE"- Buy Business", str, "Buy", "Cancel");
			return 1;
		}
	}
	return Error(playerid, "You are not at a business counter or at a business for sale.");
}

Dialog:BIZ_BUY(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;

	new b = BizSlot[playerid];
	if(!Iter_Contains(Bisnis, b)) return 1;
	if(strcmp(BisnisData[b][bOwner], "-")) return Error(playerid, "This business already has an owner.");
	if(GetOwnedBisnis(playerid) >= 2) return Error(playerid, "You can own at most 2 businesses.");
	if(!IsPlayerInRangeOfPoint(playerid, 4.0, BisnisData[b][bExtposX], BisnisData[b][bExtposY], BisnisData[b][bExtposZ])) return Error(playerid, "You moved away from the business.");
	if(AccountData[playerid][pMoney] < BisnisData[b][bPrice]) return Error(playerid, "You need %s in cash (withdraw it at an ATM or the bank).", FormatMoney(BisnisData[b][bPrice]));

	TakeMoney(playerid, BisnisData[b][bPrice]);
	format(BisnisData[b][bOwner], MAX_PLAYER_NAME, "%s", AccountData[playerid][pName]);
	BisnisData[b][bLocked] = 0;
	Bisnis_Refresh(b);
	Bisnis_Save(b);

	ShowTDN(playerid, NOTIFICATION_SUKSES, "You bought the business! Use /bm inside to manage it.");
	return 1;
}

CMD:sellbisnis(playerid, params[])
{
	if(!SQL_IsCharacterLogged(playerid)) return 0;

	new bid = AccountData[playerid][pInBiz];
	if(bid == -1 || !Iter_Contains(Bisnis, bid)) return Error(playerid, "You must be inside your business.");
	if(!Player_OwnsBisnis(playerid, bid)) return Error(playerid, "You don't own this business.");

	new refund = (BisnisData[bid][bPrice] / 100) * BIZ_SELL_PERCENT, till = BisnisData[bid][bMoney];
	GiveMoney(playerid, refund + till);

	BisnisData[bid][bMoney] = 0;
	Bisnis_Reset(bid);
	Bisnis_Save(bid);

	ShowTDN(playerid, NOTIFICATION_SUKSES, sprintf("Business sold for %s plus %s from the till.", FormatMoney(refund), FormatMoney(till)));
	return 1;
}

// -------- owner menu (/bm)
Dialog:BISNIS_MENU(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;

	new bid = AccountData[playerid][pInBiz];
	if(bid == -1 || !Iter_Contains(Bisnis, bid) || !Player_OwnsBisnis(playerid, bid)) return Error(playerid, "You don't own this business.");

	switch(listitem)
	{
		case 0:
		{
			new str[300];
			format(str, sizeof(str), ""WHITE"Name: "YELLOW"%s\n"WHITE"Stock: "YELLOW"%d\n"WHITE"Till (use /bwithdraw): "GREEN"%s\n"WHITE"Customers served: "YELLOW"%d\n"WHITE"Value: "GREEN"%s",
			BisnisData[bid][bName], BisnisData[bid][bProd], FormatMoney(BisnisData[bid][bMoney]), BisnisData[bid][bVisit], FormatMoney(BisnisData[bid][bPrice]));
			ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, ""TCRP"Nexus City "WHITE"- Business Info", str, "OK", "");
		}
		case 1:
		{
			Dialog_Show(playerid, BIZ_NAME, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Business Name", "Enter the new name of your business (3-40 characters):", "Set", "Cancel");
		}
		case 2: Bisnis_ProductMenu(playerid, bid);      // set prices
		case 3: Bisnis_ProductMenuName(playerid, bid);  // rename products
		case 4:
		{
			new missing = BIZ_MAX_STOCK - BisnisData[bid][bProd];
			if(missing < 1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Your stock is already full!");

			new cost = missing * BIZ_RESTOCK_UNIT_COST;
			if(BisnisData[bid][bMoney] < cost) return Error(playerid, "Restocking %d units costs %s from your till (you have %s).", missing, FormatMoney(cost), FormatMoney(BisnisData[bid][bMoney]));

			BisnisData[bid][bMoney] -= cost;
			BisnisData[bid][bProd] = BIZ_MAX_STOCK;
			Bisnis_Save(bid);
			ShowTDN(playerid, NOTIFICATION_SUKSES, sprintf("Restocked %d units for %s.", missing, FormatMoney(cost)));
		}
		case 5:
		{
			Dialog_Show(playerid, BIZ_STREAM, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Radio", "Enter the stream URL for your business music (or - to turn it off):", "Set", "Cancel");
		}
	}
	return 1;
}

Dialog:BIZ_NAME(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;

	new bid = AccountData[playerid][pInBiz];
	if(bid == -1 || !Iter_Contains(Bisnis, bid) || !Player_OwnsBisnis(playerid, bid)) return 1;
	if(strlen(inputtext) < 3 || strlen(inputtext) > 40) return ShowTDN(playerid, NOTIFICATION_ERROR, "The name must be 3-40 characters!");
	if(Biz_BadText(inputtext)) return ShowTDN(playerid, NOTIFICATION_ERROR, "The name has characters that are not allowed!");

	format(BisnisData[bid][bName], 128, "%s", inputtext);
	Bisnis_Refresh(bid);
	Bisnis_Save(bid);
	ShowTDN(playerid, NOTIFICATION_SUKSES, "Business name changed.");
	return 1;
}

Dialog:BIZ_STREAM(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;

	new bid = AccountData[playerid][pInBiz];
	if(bid == -1 || !Iter_Contains(Bisnis, bid) || !Player_OwnsBisnis(playerid, bid)) return 1;
	if(strlen(inputtext) < 1 || strlen(inputtext) > 120) return ShowTDN(playerid, NOTIFICATION_ERROR, "The URL must be 1-120 characters!");
	if(Biz_BadText(inputtext)) return ShowTDN(playerid, NOTIFICATION_ERROR, "The URL has characters that are not allowed!");

	format(BisnisData[bid][bStream], 128, "%s", inputtext);
	Bisnis_Save(bid);
	ShowTDN(playerid, NOTIFICATION_SUKSES, "Business radio updated.");
	return 1;
}

Dialog:BIZ_PRICE(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;

	new bid = AccountData[playerid][pInBiz], slot = BizSlot[playerid];
	if(bid == -1 || !Iter_Contains(Bisnis, bid) || !Player_OwnsBisnis(playerid, bid)) return 1;
	if(slot < 0 || slot > 10) return 1;
	if(isnull(inputtext) || !IsNumeric(inputtext) || strval(inputtext) < 1 || strval(inputtext) > BIZ_MAX_PRICE) return ShowTDN(playerid, NOTIFICATION_ERROR, sprintf("Enter a price between $1 and %s!", FormatMoney(BIZ_MAX_PRICE)));

	BisnisData[bid][bP][slot] = strval(inputtext);
	Bisnis_Save(bid);
	ShowTDN(playerid, NOTIFICATION_SUKSES, sprintf("Price set to %s.", FormatMoney(strval(inputtext))));
	return 1;
}

Dialog:BIZ_PNAME(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;

	new bid = AccountData[playerid][pInBiz], slot = BizSlot[playerid];
	if(bid == -1 || !Iter_Contains(Bisnis, bid) || !Player_OwnsBisnis(playerid, bid)) return 1;
	if(strlen(inputtext) < 1 || strlen(inputtext) > 30) return ShowTDN(playerid, NOTIFICATION_ERROR, "The name must be 1-30 characters!");
	if(Biz_BadText(inputtext)) return ShowTDN(playerid, NOTIFICATION_ERROR, "The name has characters that are not allowed!");

	switch(slot)
	{
		case 0: format(BisnisData[bid][bPName0], 128, "%s", inputtext);
		case 1: format(BisnisData[bid][bPName1], 128, "%s", inputtext);
		case 2: format(BisnisData[bid][bPName2], 128, "%s", inputtext);
		case 3: format(BisnisData[bid][bPName3], 128, "%s", inputtext);
		case 4: format(BisnisData[bid][bPName4], 128, "%s", inputtext);
		case 5: format(BisnisData[bid][bPName5], 128, "%s", inputtext);
		case 6: format(BisnisData[bid][bPName6], 128, "%s", inputtext);
		case 7: format(BisnisData[bid][bPName7], 128, "%s", inputtext);
		case 8: format(BisnisData[bid][bPName8], 128, "%s", inputtext);
		case 9: format(BisnisData[bid][bPName9], 128, "%s", inputtext);
		case 10: format(BisnisData[bid][bPName10], 128, "%s", inputtext);
		default: return 1;
	}
	Bisnis_Save(bid);
	ShowTDN(playerid, NOTIFICATION_SUKSES, "Product name changed.");
	return 1;
}

Dialog:BIZ_SKIN(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;

	new bid = AccountData[playerid][pInBiz], slot = BizSlot[playerid];
	if(bid == -1 || !Iter_Contains(Bisnis, bid) || !Biz_AtPoint(playerid, bid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "You are too far from the counter!");
	if(BisnisData[bid][bProd] < 1) return ShowTDN(playerid, NOTIFICATION_ERROR, "This business is out of stock!");
	if(isnull(inputtext) || !IsNumeric(inputtext) || strval(inputtext) < 1 || strval(inputtext) > 311 || strval(inputtext) == 74) return ShowTDN(playerid, NOTIFICATION_ERROR, "Enter a valid skin ID (1-311)!");

	new price = BisnisData[bid][bP][slot];
	if(price < 1 || AccountData[playerid][pMoney] < price) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have enough money!");

	TakeMoney(playerid, price);
	AccountData[playerid][pSkin] = strval(inputtext);
	SetPlayerSkin(playerid, AccountData[playerid][pSkin]);
	Biz_Complete(bid, price);
	ShowTDN(playerid, NOTIFICATION_SUKSES, "You bought new clothes!");
	return 1;
}

// -------- dialogs that business_funcs.inc shows with plain ShowPlayerDialog
hook OnDialogResponse(playerid, dialogid, response, listitem, inputtext[])
{
	if(dialogid == BISNIS_BUYPROD)
	{
		if(!response) return 1;

		new bid = AccountData[playerid][pInBiz];
		if(bid == -1 || !Iter_Contains(Bisnis, bid)) return 1;
		if(!Biz_AtPoint(playerid, bid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "You must stand at the business point (the counter)!");

		Biz_Sell(playerid, bid, listitem);
		return 1;
	}
	if(dialogid == BISNIS_EDITPROD)
	{
		if(!response) return 1;

		new bid = AccountData[playerid][pInBiz];
		if(bid == -1 || !Iter_Contains(Bisnis, bid) || !Player_OwnsBisnis(playerid, bid)) return 1;

		BizSlot[playerid] = listitem;
		Dialog_Show(playerid, BIZ_PRICE, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Product Price", "Enter the new price of this product:", "Set", "Cancel");
		return 1;
	}
	if(dialogid == BISNIS_EDITNAME)
	{
		if(!response) return 1;

		new bid = AccountData[playerid][pInBiz];
		if(bid == -1 || !Iter_Contains(Bisnis, bid) || !Player_OwnsBisnis(playerid, bid)) return 1;

		BizSlot[playerid] = listitem;
		Dialog_Show(playerid, BIZ_PNAME, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Product Name", "Enter the new name of this product (the item you sell stays the same):", "Set", "Cancel");
		return 1;
	}
	return 1;
}

// new players are not inside any business
hook OnPlayerConnect(playerid)
{
	AccountData[playerid][pInBiz] = -1;
	BizSlot[playerid] = 0;
	return 1;
}

hook OnPlayerSpawn(playerid)
{
	if(GetPlayerInterior(playerid) == 0 && GetPlayerVirtualWorld(playerid) == 0) AccountData[playerid][pInBiz] = -1;
	return 1;
}
