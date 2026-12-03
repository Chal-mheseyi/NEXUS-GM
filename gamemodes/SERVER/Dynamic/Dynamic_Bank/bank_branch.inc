// ============================================================
//  GTBank Branch + Teller system
//  - Admin creates branches with /addbank (a teller NPC appears)
//  - Players press Y next to the teller to open the menu
//  - Cash deposit/withdrawal (no ATM level limit), savings with
//    daily interest, and loans that must be repaid
//  Tables: bank_branches, bank_accounts  (see bank_tables.sql)
// ============================================================
#include <YSI\y_hooks>

#define MAX_BANK_BRANCH         30
#define BANK_SAVINGS_RATE       1           // percent per day
#define BANK_SAVINGS_MAX        5000000     // max savings per player
#define BANK_LOAN_FEE           10          // percent added to the loan
#define BANK_LOAN_PER_LEVEL     5000        // max loan = level * this
#define BANK_LOAN_MAX           500000
#define BANK_LOAN_DAYS          7           // days until the loan is due

#define DIALOG_BANK_MENU        29101
#define DIALOG_BANK_DEPOSIT     29102
#define DIALOG_BANK_WITHDRAW    29103
#define DIALOG_BANK_SAVE_IN     29104
#define DIALOG_BANK_SAVE_OUT    29105
#define DIALOG_BANK_LOAN        29106
#define DIALOG_BANK_REPAY       29107

enum E_BANKBRANCH
{
	Float:bbX,
	Float:bbY,
	Float:bbZ,
	Float:bbA,
	bbSkin,
	bbInt,
	bbWorld,
	// temp
	STREAMER_TAG_ACTOR:bbActor,
	STREAMER_TAG_3D_TEXT_LABEL:bbLabel
}

new BankBranch[MAX_BANK_BRANCH][E_BANKBRANCH],
	Iterator:BANKBRANCH<MAX_BANK_BRANCH>;

new BankSavings[MAX_PLAYERS],
	BankLoan[MAX_PLAYERS],
	BankLoanDue[MAX_PLAYERS],
	BankLastInt[MAX_PLAYERS],
	BankBusy[MAX_PLAYERS];

// ---------------------------------------------------------------
//  Helpers
// ---------------------------------------------------------------
stock Bank_Nearest(playerid)
{
	foreach(new i : BANKBRANCH)
	{
		if(GetPlayerInterior(playerid) == BankBranch[i][bbInt] && GetPlayerVirtualWorld(playerid) == BankBranch[i][bbWorld]
		&& IsPlayerInRangeOfPoint(playerid, 3.0, BankBranch[i][bbX], BankBranch[i][bbY], BankBranch[i][bbZ]))
		{
			return i;
		}
	}
	return -1;
}

stock Bank_CheckNear(playerid)
{
	if(Bank_Nearest(playerid) == -1)
	{
		ShowTDN(playerid, NOTIFICATION_ERROR, "You are too far from the teller!");
		return 0;
	}
	return 1;
}

stock Bank_ParseAmount(playerid, inputtext[], &value)
{
	if(isnull(inputtext) || !IsNumeric(inputtext) || strlen(inputtext) > 9)
	{
		ShowTDN(playerid, NOTIFICATION_ERROR, "Please enter a valid amount!");
		return 0;
	}
	value = strval(inputtext);
	if(value < 1)
	{
		ShowTDN(playerid, NOTIFICATION_ERROR, "The amount must be at least $1!");
		return 0;
	}
	return 1;
}

stock Bank_SaveMoney(playerid)
{
	new query[200];
	mysql_format(g_SQL, query, sizeof(query), "UPDATE `player_characters` SET `Char_BankMoney`=%d, `Char_Money`=%d WHERE `pID`=%d", AccountData[playerid][pBankMoney], AccountData[playerid][pMoney], AccountData[playerid][pID]);
	mysql_tquery(g_SQL, query);
	return 1;
}

stock Bank_Save(playerid)
{
	new query[256];
	mysql_format(g_SQL, query, sizeof(query), "UPDATE `bank_accounts` SET `savings`=%d, `loan`=%d, `loandue`=%d, `lastinterest`=%d WHERE `pID`=%d", BankSavings[playerid], BankLoan[playerid], BankLoanDue[playerid], BankLastInt[playerid], AccountData[playerid][pID]);
	mysql_tquery(g_SQL, query);
	return 1;
}

stock Bank_MaxLoan(playerid)
{
	new maxloan = AccountData[playerid][pLevel] * BANK_LOAN_PER_LEVEL;
	if(maxloan > BANK_LOAN_MAX) maxloan = BANK_LOAN_MAX;
	return maxloan;
}

stock Bank_Refresh(id)
{
	if(!Iter_Contains(BANKBRANCH, id)) return 0;

	if(IsValidDynamicActor(BankBranch[id][bbActor])) DestroyDynamicActor(BankBranch[id][bbActor]);
	if(IsValidDynamic3DTextLabel(BankBranch[id][bbLabel])) DestroyDynamic3DTextLabel(BankBranch[id][bbLabel]);

	BankBranch[id][bbActor] = CreateDynamicActor(BankBranch[id][bbSkin], BankBranch[id][bbX], BankBranch[id][bbY], BankBranch[id][bbZ], BankBranch[id][bbA], true, 100.0, BankBranch[id][bbWorld], BankBranch[id][bbInt], -1, 30.0, -1, 1);
	BankBranch[id][bbLabel] = CreateDynamic3DTextLabel(""GREEN"[Y] "WHITE"GTBank Teller\nPress Y to speak to the teller", -1, BankBranch[id][bbX], BankBranch[id][bbY], BankBranch[id][bbZ] + 1.0, 8.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, BankBranch[id][bbWorld], BankBranch[id][bbInt]);
	return 1;
}

// ---------------------------------------------------------------
//  Loading branches (called from Main.pwn at startup)
// ---------------------------------------------------------------
forward LoadBankBranches();
public LoadBankBranches()
{
	new rows = cache_num_rows(), id;
	for(new i = 0; i < rows; i++)
	{
		cache_get_value_name_int(i, "id", id);
		if(id < 0 || id >= MAX_BANK_BRANCH) continue;

		cache_get_value_name_float(i, "posx", BankBranch[id][bbX]);
		cache_get_value_name_float(i, "posy", BankBranch[id][bbY]);
		cache_get_value_name_float(i, "posz", BankBranch[id][bbZ]);
		cache_get_value_name_float(i, "posa", BankBranch[id][bbA]);
		cache_get_value_name_int(i, "skin", BankBranch[id][bbSkin]);
		cache_get_value_name_int(i, "interior", BankBranch[id][bbInt]);
		cache_get_value_name_int(i, "world", BankBranch[id][bbWorld]);

		Iter_Add(BANKBRANCH, id);
		Bank_Refresh(id);
	}
	printf("[Dynamic Bank]: Total bank branches loaded %d", rows);
	return 1;
}

// ---------------------------------------------------------------
//  Admin commands
// ---------------------------------------------------------------
CMD:addbank(playerid, params[])
{
	if(!SQL_IsCharacterLogged(playerid)) return 0;
	if(AccountData[playerid][pAdmin] < 5) return PermissionError(playerid);

	new skin = 150;
	sscanf(params, "I(150)", skin);
	if(skin < 0 || skin > 311) return Error(playerid, "Invalid skin ID (0-311).");

	new id = Iter_Free(BANKBRANCH);
	if(id == -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Can't add any more bank branches!");

	new Float:x, Float:y, Float:z, Float:a;
	GetPlayerPos(playerid, x, y, z);
	GetPlayerFacingAngle(playerid, a);

	BankBranch[id][bbX] = x;
	BankBranch[id][bbY] = y;
	BankBranch[id][bbZ] = z;
	BankBranch[id][bbA] = a;
	BankBranch[id][bbSkin] = skin;
	BankBranch[id][bbInt] = GetPlayerInterior(playerid);
	BankBranch[id][bbWorld] = GetPlayerVirtualWorld(playerid);

	Iter_Add(BANKBRANCH, id);
	Bank_Refresh(id);

	new query[300];
	mysql_format(g_SQL, query, sizeof(query), "INSERT INTO `bank_branches` (`id`,`posx`,`posy`,`posz`,`posa`,`skin`,`interior`,`world`) VALUES (%d,%f,%f,%f,%f,%d,%d,%d)", id, x, y, z, a, skin, BankBranch[id][bbInt], BankBranch[id][bbWorld]);
	mysql_tquery(g_SQL, query);

	SendStaffMessage(X11_ARWIN, ""RED"%s"ARWIN1" created Bank Branch ID: %d", AccountData[playerid][pAdminname], id);
	return 1;
}

CMD:removebank(playerid, params[])
{
	if(!SQL_IsCharacterLogged(playerid)) return 0;
	if(AccountData[playerid][pAdmin] < 5) return PermissionError(playerid);

	new id;
	if(sscanf(params, "i", id)) return Syntax(playerid, "/removebank [id]");
	if(!Iter_Contains(BANKBRANCH, id)) return Error(playerid, "Invalid bank branch ID.");

	if(IsValidDynamicActor(BankBranch[id][bbActor])) DestroyDynamicActor(BankBranch[id][bbActor]);
	if(IsValidDynamic3DTextLabel(BankBranch[id][bbLabel])) DestroyDynamic3DTextLabel(BankBranch[id][bbLabel]);

	BankBranch[id][bbX] = BankBranch[id][bbY] = BankBranch[id][bbZ] = BankBranch[id][bbA] = 0.0;
	BankBranch[id][bbSkin] = BankBranch[id][bbInt] = BankBranch[id][bbWorld] = 0;
	Iter_Remove(BANKBRANCH, id);

	new query[96];
	mysql_format(g_SQL, query, sizeof(query), "DELETE FROM `bank_branches` WHERE `id`=%d", id);
	mysql_tquery(g_SQL, query);

	SendStaffMessage(X11_ARWIN, ""RED"%s"ARWIN1" removed Bank Branch ID: %d", AccountData[playerid][pAdminname], id);
	return 1;
}

CMD:gotobank(playerid, params[])
{
	if(!SQL_IsCharacterLogged(playerid)) return 0;
	if(AccountData[playerid][pAdmin] < 5) return PermissionError(playerid);

	new id;
	if(sscanf(params, "i", id)) return Syntax(playerid, "/gotobank [id]");
	if(!Iter_Contains(BANKBRANCH, id)) return Error(playerid, "Invalid bank branch ID.");

	SetPlayerPos(playerid, BankBranch[id][bbX], BankBranch[id][bbY], BankBranch[id][bbZ] + 0.5);
	SetPlayerInterior(playerid, BankBranch[id][bbInt]);
	SetPlayerVirtualWorld(playerid, BankBranch[id][bbWorld]);
	return 1;
}

// ---------------------------------------------------------------
//  Opening the teller menu
// ---------------------------------------------------------------
stock Bank_OpenTeller(playerid)
{
	if(!SQL_IsCharacterLogged(playerid)) return 0;
	if(BankBusy[playerid]) return 1;

	BankBusy[playerid] = 1;
	new query[160];
	mysql_format(g_SQL, query, sizeof(query), "SELECT `savings`,`loan`,`loandue`,`lastinterest` FROM `bank_accounts` WHERE `pID`=%d LIMIT 1", AccountData[playerid][pID]);
	mysql_tquery(g_SQL, query, "OnBankAccountLoaded", "i", playerid);
	return 1;
}

stock Bank_ApplyInterest(playerid)
{
	new now = gettime(), elapsed = (now - BankLastInt[playerid]) / 86400;
	if(elapsed < 1) return 0;

	new days = elapsed;
	if(days > 30) days = 30;

	if(BankSavings[playerid] > 0)
	{
		new interest = (BankSavings[playerid] / 100) * BANK_SAVINGS_RATE * days;
		if(BankSavings[playerid] + interest > BANK_SAVINGS_MAX) interest = BANK_SAVINGS_MAX - BankSavings[playerid];
		if(interest > 0)
		{
			BankSavings[playerid] += interest;
			ShowTDN(playerid, NOTIFICATION_SUKSES, sprintf("Your savings earned %s in interest!", FormatMoney(interest)));
		}
	}
	BankLastInt[playerid] += elapsed * 86400;
	Bank_Save(playerid);
	return 1;
}

stock Bank_ShowMenu(playerid)
{
	ShowPlayerDialog(playerid, DIALOG_BANK_MENU, DIALOG_STYLE_LIST, ""TCRP"Nexus City "WHITE"- GTBank Teller",
	"Account Balance\nCash Deposit (no limit)\nCash Withdrawal\nSavings Deposit\nSavings Withdrawal\nTake a Loan\nRepay Loan", "Select", "Close");
	return 1;
}

forward OnBankAccountLoaded(playerid);
public OnBankAccountLoaded(playerid)
{
	BankBusy[playerid] = 0;
	if(!IsPlayerConnected(playerid)) return 1;
	if(!Bank_CheckNear(playerid)) return 1;

	if(cache_num_rows())
	{
		cache_get_value_name_int(0, "savings", BankSavings[playerid]);
		cache_get_value_name_int(0, "loan", BankLoan[playerid]);
		cache_get_value_name_int(0, "loandue", BankLoanDue[playerid]);
		cache_get_value_name_int(0, "lastinterest", BankLastInt[playerid]);
	}
	else
	{
		BankSavings[playerid] = 0;
		BankLoan[playerid] = 0;
		BankLoanDue[playerid] = 0;
		BankLastInt[playerid] = gettime();

		new query[200];
		mysql_format(g_SQL, query, sizeof(query), "INSERT INTO `bank_accounts` (`pID`,`savings`,`loan`,`loandue`,`lastinterest`) VALUES (%d,0,0,0,%d)", AccountData[playerid][pID], BankLastInt[playerid]);
		mysql_tquery(g_SQL, query);
	}

	Bank_ApplyInterest(playerid);
	Bank_ShowMenu(playerid);
	return 1;
}

// ---------------------------------------------------------------
//  Overdue loans: recovered from the bank balance when you spawn
// ---------------------------------------------------------------
hook OnPlayerSpawn(playerid)
{
	if(SQL_IsCharacterLogged(playerid))
	{
		new query[200];
		mysql_format(g_SQL, query, sizeof(query), "SELECT `loan` FROM `bank_accounts` WHERE `pID`=%d AND `loan`>0 AND `loandue`<%d LIMIT 1", AccountData[playerid][pID], gettime());
		mysql_tquery(g_SQL, query, "OnBankLoanCheck", "i", playerid);
	}
	return 1;
}

forward OnBankLoanCheck(playerid);
public OnBankLoanCheck(playerid)
{
	if(!IsPlayerConnected(playerid) || !cache_num_rows()) return 1;

	new loan;
	cache_get_value_name_int(0, "loan", loan);

	new take = loan;
	if(take > AccountData[playerid][pBankMoney]) take = AccountData[playerid][pBankMoney];
	if(take < 1)
	{
		SendClientMessageEx(playerid, -1, "[i] GTBank: Your loan is overdue and your account is empty. Please repay it at the teller!");
		return 1;
	}

	AccountData[playerid][pBankMoney] -= take;
	loan -= take;

	new query[200];
	mysql_format(g_SQL, query, sizeof(query), "UPDATE `bank_accounts` SET `loan`=%d WHERE `pID`=%d", loan, AccountData[playerid][pID]);
	mysql_tquery(g_SQL, query);
	Bank_SaveMoney(playerid);

	SendClientMessageEx(playerid, -1, "[i] GTBank: Your loan is overdue. We recovered %s from your bank account. Remaining loan: %s", FormatMoney(take), FormatMoney(loan));
	return 1;
}

// ---------------------------------------------------------------
//  Key press + disconnect
// ---------------------------------------------------------------
hook OnPlayerKeyStateChange(playerid, newkeys, oldkeys)
{
	if((newkeys & KEY_YES) && GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
	{
		if(Bank_Nearest(playerid) != -1) Bank_OpenTeller(playerid);
	}
	return 1;
}

hook OnPlayerDisconnect(playerid, reason)
{
	BankSavings[playerid] = 0;
	BankLoan[playerid] = 0;
	BankLoanDue[playerid] = 0;
	BankLastInt[playerid] = 0;
	BankBusy[playerid] = 0;
	return 1;
}

// ---------------------------------------------------------------
//  Dialogs
// ---------------------------------------------------------------
hook OnDialogResponse(playerid, dialogid, response, listitem, inputtext[])
{
	switch(dialogid)
	{
		case DIALOG_BANK_MENU:
		{
			if(!response) return 1;
			if(!Bank_CheckNear(playerid)) return 1;

			switch(listitem)
			{
				case 0:
				{
					new str[512], loanstr[64];
					if(BankLoan[playerid] > 0)
					{
						new left = (BankLoanDue[playerid] - gettime()) / 86400;
						if(BankLoanDue[playerid] <= gettime()) format(loanstr, sizeof(loanstr), ""RED"OVERDUE");
						else format(loanstr, sizeof(loanstr), ""WHITE"due in %d day(s)", left + 1);
					}
					else format(loanstr, sizeof(loanstr), ""WHITE"no loan");

					format(str, sizeof(str), ""WHITE"Cash on hand: "GREEN"%s\n"WHITE"Bank balance: "GREEN"%s\n"WHITE"Savings: "GREEN"%s "WHITE"(%d%% interest per day, max %s)\n"WHITE"Loan owed: "RED"%s "WHITE"(%s)",
					FormatMoney(AccountData[playerid][pMoney]), FormatMoney(AccountData[playerid][pBankMoney]), FormatMoney(BankSavings[playerid]), BANK_SAVINGS_RATE, FormatMoney(BANK_SAVINGS_MAX), FormatMoney(BankLoan[playerid]), loanstr);
					ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, ""TCRP"Nexus City "WHITE"- Account Balance", str, "OK", "");
				}
				case 1:
				{
					ShowPlayerDialog(playerid, DIALOG_BANK_DEPOSIT, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Cash Deposit", "Enter the amount of cash you want to deposit into your bank account:", "Deposit", "Cancel");
				}
				case 2:
				{
					ShowPlayerDialog(playerid, DIALOG_BANK_WITHDRAW, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Cash Withdrawal", "Enter the amount you want to withdraw from your bank account:", "Withdraw", "Cancel");
				}
				case 3:
				{
					ShowPlayerDialog(playerid, DIALOG_BANK_SAVE_IN, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Savings Deposit", "Enter the amount to move from your bank account into savings\nSavings earn daily interest:", "Save", "Cancel");
				}
				case 4:
				{
					ShowPlayerDialog(playerid, DIALOG_BANK_SAVE_OUT, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Savings Withdrawal", "Enter the amount to move from savings back to your bank account:", "Withdraw", "Cancel");
				}
				case 5:
				{
					if(BankLoan[playerid] > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "You must repay your current loan first!");

					new str[256];
					format(str, sizeof(str), "You can borrow up to %s.\nA %d%% fee is added and the loan is due in %d days.\nIf you don't repay in time, the bank takes it from your account.\n\nEnter the amount you want to borrow:", FormatMoney(Bank_MaxLoan(playerid)), BANK_LOAN_FEE, BANK_LOAN_DAYS);
					ShowPlayerDialog(playerid, DIALOG_BANK_LOAN, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Loan", str, "Borrow", "Cancel");
				}
				case 6:
				{
					if(BankLoan[playerid] < 1) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have a loan!");

					new str[200];
					format(str, sizeof(str), "You owe %s.\nThe money is taken from your bank account.\n\nEnter the amount you want to repay:", FormatMoney(BankLoan[playerid]));
					ShowPlayerDialog(playerid, DIALOG_BANK_REPAY, DIALOG_STYLE_INPUT, ""TCRP"Nexus City "WHITE"- Repay Loan", str, "Repay", "Cancel");
				}
			}
		}
		case DIALOG_BANK_DEPOSIT:
		{
			if(!response) return 1;
			if(!Bank_CheckNear(playerid)) return 1;

			new value;
			if(!Bank_ParseAmount(playerid, inputtext, value)) return 1;
			if(value > AccountData[playerid][pMoney]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have that much cash!");

			TakeMoney(playerid, value);
			AccountData[playerid][pBankMoney] += value;
			Bank_SaveMoney(playerid);
			ShowTDN(playerid, NOTIFICATION_SUKSES, sprintf("Deposited %s. Bank balance: %s", FormatMoney(value), FormatMoney(AccountData[playerid][pBankMoney])));
		}
		case DIALOG_BANK_WITHDRAW:
		{
			if(!response) return 1;
			if(!Bank_CheckNear(playerid)) return 1;

			new value;
			if(!Bank_ParseAmount(playerid, inputtext, value)) return 1;
			if(value > AccountData[playerid][pBankMoney]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Your balance is insufficient!");

			AccountData[playerid][pBankMoney] -= value;
			GiveMoney(playerid, value);
			Bank_SaveMoney(playerid);
			ShowTDN(playerid, NOTIFICATION_SUKSES, sprintf("Withdrew %s. Bank balance: %s", FormatMoney(value), FormatMoney(AccountData[playerid][pBankMoney])));
		}
		case DIALOG_BANK_SAVE_IN:
		{
			if(!response) return 1;
			if(!Bank_CheckNear(playerid)) return 1;

			new value;
			if(!Bank_ParseAmount(playerid, inputtext, value)) return 1;
			if(value > AccountData[playerid][pBankMoney]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Your bank balance is insufficient!");
			if(BankSavings[playerid] + value > BANK_SAVINGS_MAX) return ShowTDN(playerid, NOTIFICATION_ERROR, sprintf("Savings are limited to %s!", FormatMoney(BANK_SAVINGS_MAX)));

			AccountData[playerid][pBankMoney] -= value;
			BankSavings[playerid] += value;
			Bank_SaveMoney(playerid);
			Bank_Save(playerid);
			ShowTDN(playerid, NOTIFICATION_SUKSES, sprintf("Moved %s into savings. Savings: %s", FormatMoney(value), FormatMoney(BankSavings[playerid])));
		}
		case DIALOG_BANK_SAVE_OUT:
		{
			if(!response) return 1;
			if(!Bank_CheckNear(playerid)) return 1;

			new value;
			if(!Bank_ParseAmount(playerid, inputtext, value)) return 1;
			if(value > BankSavings[playerid]) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have that much in savings!");

			BankSavings[playerid] -= value;
			AccountData[playerid][pBankMoney] += value;
			Bank_SaveMoney(playerid);
			Bank_Save(playerid);
			ShowTDN(playerid, NOTIFICATION_SUKSES, sprintf("Moved %s to your bank account. Savings: %s", FormatMoney(value), FormatMoney(BankSavings[playerid])));
		}
		case DIALOG_BANK_LOAN:
		{
			if(!response) return 1;
			if(!Bank_CheckNear(playerid)) return 1;
			if(BankLoan[playerid] > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "You must repay your current loan first!");

			new value;
			if(!Bank_ParseAmount(playerid, inputtext, value)) return 1;
			if(value > Bank_MaxLoan(playerid)) return ShowTDN(playerid, NOTIFICATION_ERROR, sprintf("The maximum loan for you is %s!", FormatMoney(Bank_MaxLoan(playerid))));

			BankLoan[playerid] = value + (value * BANK_LOAN_FEE) / 100;
			BankLoanDue[playerid] = gettime() + (BANK_LOAN_DAYS * 86400);
			AccountData[playerid][pBankMoney] += value;
			Bank_SaveMoney(playerid);
			Bank_Save(playerid);
			ShowTDN(playerid, NOTIFICATION_SUKSES, sprintf("Loan approved: %s paid into your bank account. You owe %s.", FormatMoney(value), FormatMoney(BankLoan[playerid])));
		}
		case DIALOG_BANK_REPAY:
		{
			if(!response) return 1;
			if(!Bank_CheckNear(playerid)) return 1;
			if(BankLoan[playerid] < 1) return ShowTDN(playerid, NOTIFICATION_ERROR, "You don't have a loan!");

			new value;
			if(!Bank_ParseAmount(playerid, inputtext, value)) return 1;
			if(value > BankLoan[playerid]) value = BankLoan[playerid];
			if(value > AccountData[playerid][pBankMoney]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Your bank balance is insufficient!");

			AccountData[playerid][pBankMoney] -= value;
			BankLoan[playerid] -= value;
			if(BankLoan[playerid] < 1) BankLoanDue[playerid] = 0;
			Bank_SaveMoney(playerid);
			Bank_Save(playerid);
			ShowTDN(playerid, NOTIFICATION_SUKSES, sprintf("Repaid %s. Remaining loan: %s", FormatMoney(value), FormatMoney(BankLoan[playerid])));
		}
	}
	return 1;
}
