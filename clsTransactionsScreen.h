#pragma once
#include <iostream>
#include <iomanip>

#include "clsInputValidate.h"
#include "clsBankClient.h"
#include "clsScreen.h"
#include "clsDepositScreen.h"
#include "clsWithdrawScreen.h"
#include "clsTotalBalancesScreen.h"
#include "clsTransferScreen.h"
#include "clsTransferLogScreen.h"

using namespace std;

class clsTransactionsScreen : protected clsScreen
{
private:
    enum enTransactionsMenueOptions {eDeposit = 1, eWithdraw = 2, eTotalBalances = 3, eTransfer = 4, eTransferLogScreen = 5, eMainMenue = 6};

    static short _ReadTransactionsMenueOption() {
        cout << setw(37) << left << "" << "Choose What Do You Want To Do From (1 to 6) : ";
        short Choice = clsInputValidate::ReadShortNumberBetween(1, 6);
        return Choice;
    }

    static void _GoBackToTransactionsMenue() {
        cout << "\nPress any key to go back to Transactions Menue...\n";
        system("pause>0");
        ShowTransactionsMenue();
    }

    static void _ShowDepositScreen() {
        clsDepositScreen::ShowDepositScreen();
    }

    static void _ShowWithdrawScreen() {
        clsWithdrawScreen::ShowWithdrawScreen();
    }

    static void _ShowTotalBalancesScreen() {
        clsTotalBalancesScreen::ShowTotalBalances();
    }

    static void _ShowTransferScreen() {
        clsTransferScreen::ShowTransferScreen();
    }

    static void _ShowTransferLogScreencreen() {
        clsTransferLogScreen::ShowTransferLogScreen();
    }

    static void _PerformTransactionsMenueObtion(enTransactionsMenueOptions TransactionsMenueOption) {
        switch (TransactionsMenueOption)
        {
        case enTransactionsMenueOptions::eDeposit:
            system("cls");
            _ShowDepositScreen();
            _GoBackToTransactionsMenue();
            break;

        case enTransactionsMenueOptions::eWithdraw:
            system("cls");
            _ShowWithdrawScreen();
            _GoBackToTransactionsMenue();
            break;

        case enTransactionsMenueOptions::eTotalBalances:
            system("cls");
            _ShowTotalBalancesScreen();
            _GoBackToTransactionsMenue();
            break;

        case enTransactionsMenueOptions::eTransfer:
            system("cls");
            _ShowTransferScreen();
            _GoBackToTransactionsMenue();
            break;

        case enTransactionsMenueOptions::eTransferLogScreen:
            system("cls");
            _ShowTransferLogScreencreen();
            _GoBackToTransactionsMenue();
            break;

        case enTransactionsMenueOptions::eMainMenue:
            // do nothing here
            break;

        }
    }

public:

        static void ShowTransactionsMenue() {
            
        system("cls");
        _DrawScreenHeader("\t\ttransactions Screen");

        if (!CheckAccessRights(clsUser::enPermissions::pTranactions))
        {
            return;
        }

        cout << setw(37) << left << "" << "\t========================================================\n";
        cout << setw(37) << left << "" << "\t\t\tTransactions Menue\n";
        cout << setw(37) << left << "" << "\t========================================================\n";
        cout << setw(37) << left << "" << "\t[1] Deposit.\n";
        cout << setw(37) << left << "" << "\t[2] Withdraw.\n";
        cout << setw(37) << left << "" << "\t[3] Total Balances.\n";
        cout << setw(37) << left << "" << "\t[4] Transfer.\n";
        cout << setw(37) << left << "" << "\t[5] Transfer List.\n";
        cout << setw(37) << left << "" << "\t[6] Main Menue.\n";
        cout << setw(37) << left << "" << "\t========================================================\n";

        cout <<"\t";
        _PerformTransactionsMenueObtion((enTransactionsMenueOptions)_ReadTransactionsMenueOption());
    }
};