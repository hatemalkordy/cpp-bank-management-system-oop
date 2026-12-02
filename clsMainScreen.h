#pragma once
#include <iostream>
#include <iomanip>

#include "clsInputValidate.h"
#include "clsBankClient.h"
#include "clsScreen.h"
#include "clsClientListScreen.h"
#include "clsAddNewClientScreen.h"
#include "clsDeleteClientScreen.h"
#include "clsUpdateClientScreen.h"
#include "clsFindClientScreen.h"
#include "clsTransactionsScreen.h"
#include "clsManageUsersScreen.h"
#include "clsCurrencyScreen.h"
#include "clsLoginRegisterScreen.h"
#include "clsGolobal.h"

using namespace std;

class clsMainScreen : protected clsScreen
{
private:
    enum enMainMenueOptions {eListClients = 1, eAddNewClient = 2, eDeleteClient = 3, eUpdateClient = 4, 
    eFindClient = 5, eShowTransactionsMenue = 6, eManageUsers = 7, eLoginRegister = 8, eCurrencyExchange = 9, eExit = 10};

    static short _ReadMainMenueOption() {
        cout << setw(37) << left << "" << "Choose What Do You Want To Do From (1 to 10) : ";
        short Choice = clsInputValidate::ReadShortNumberBetween(1, 10);
        return Choice;
    }

    static void _GoBackToMainMenue() {
        cout << "\nPress any key to go back to Main Menue...\n";
        system("pause>0");
        ShowMainMenue();
    }

    static void _ShowAllClientsScreen() {
        clsClientListScreen::ShowClientList();
    }

    static void _ShowAddNewClientScreen() {
        clsAddNewClientScreen::ShowAddNewClientScreen();
    }

    static void _ShowDeleteClientScreen() {
        clsDeleteClientScreen::ShowDeleteClientScreen();
    }

    static void _ShowUpdateClientScreen() {
        clsUpdateClientScreen::ShowUpdateClientScreen();
    }

    static void _ShowFindClientScreen() {
        clsFindClientScreen::ShowFindClientScreen();
    }

    static void _ShowTransactionsMenue() {
        clsTransactionsScreen::ShowTransactionsMenue();
    }

    static void _ShowManageUsersMenue() {
        clsManageUsersScreen::ShowManageUsersMenue();
    }

    static void _ShowCurrencyExchangeMenue() {
        clsCurrencyScreen::ShowCurrencyExchangeScreen();
    }

    static void _ShowLoginRegisterScreen() {
        clsLoginRegisterScreen::ShowLoginRegisterScreen();
    }

    static void _Logout() {
        CurrentUser = clsUser::Find("", "");
    }

    static void _PerformMainMenueObtion(enMainMenueOptions MainMenueOption) {
        switch (MainMenueOption)
        {
        case enMainMenueOptions::eListClients:
            system("cls");
            _ShowAllClientsScreen();
            _GoBackToMainMenue();
            break;

        case enMainMenueOptions::eAddNewClient:
            system("cls");
            _ShowAddNewClientScreen();
            _GoBackToMainMenue();
            break;

        case enMainMenueOptions::eDeleteClient:
            system("cls");
            _ShowDeleteClientScreen();
            _GoBackToMainMenue();
            break;

        case enMainMenueOptions::eUpdateClient:
            system("cls");
            _ShowUpdateClientScreen();
            _GoBackToMainMenue();
            break;

        case enMainMenueOptions::eFindClient:
            system("cls");
            _ShowFindClientScreen();
            _GoBackToMainMenue();
            break;

        case enMainMenueOptions::eShowTransactionsMenue:
            system("cls");
            _ShowTransactionsMenue();
            _GoBackToMainMenue();
            break;

        case enMainMenueOptions::eManageUsers:
            system("cls");
            _ShowManageUsersMenue();
            _GoBackToMainMenue();
            break;

        case enMainMenueOptions::eCurrencyExchange:
            system("cls");
            _ShowCurrencyExchangeMenue();
            _GoBackToMainMenue();
            break;

        case enMainMenueOptions::eLoginRegister:
            system("cls");
            _ShowLoginRegisterScreen();
            _GoBackToMainMenue();
            break;

        case enMainMenueOptions::eExit:
            system("cls");
            _Logout();
            break;
    
        }
    }

public:
    static void ShowMainMenue() {
        system("cls");
        _DrawScreenHeader("\t\t\tMain Screen");

        cout << setw(37) << left << "" << "\t========================================================\n";
        cout << setw(37) << left << "" << "\t\t\t\tMain Menue\n";
        cout << setw(37) << left << "" << "\t========================================================\n";
        cout << setw(37) << left << "" << "\t[1] Show Client List.\n";
        cout << setw(37) << left << "" << "\t[2] Add New Client.\n";
        cout << setw(37) << left << "" << "\t[3] Delete Client.\n";
        cout << setw(37) << left << "" << "\t[4] Update Client Info.\n";
        cout << setw(37) << left << "" << "\t[5] Find Client.\n";
        cout << setw(37) << left << "" << "\t[6] Transactions.\n";
        cout << setw(37) << left << "" << "\t[7] Manage Users.\n";
        cout << setw(37) << left << "" << "\t[8] Login Register.\n";
        cout << setw(37) << left << "" << "\t[9] Currency Exchange.\n";
        cout << setw(37) << left << "" << "\t[10] Logout.\n";
        cout << setw(37) << left << "" << "\t========================================================\n";

        cout <<"\t";
        _PerformMainMenueObtion((enMainMenueOptions)_ReadMainMenueOption());
    }

};