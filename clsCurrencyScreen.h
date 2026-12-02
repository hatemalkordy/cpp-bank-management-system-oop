#pragma once
#include <iostream>
#include <iomanip>

#include "clsInputValidate.h"
#include "clsScreen.h"
#include "clsCurrency.h"
#include "clsListCurrenciesScreen.h"
#include "clsFindCurrencyScreen.h"
#include "clsUpdateCurrencyScreen.h"
#include "clsCurrencyCalculatorScreen.h"

using namespace std;

class clsCurrencyScreen : protected clsScreen
{
private:

    enum enCurrencyExchangeOptions {eListCurrencies = 1, eFindCurrency = 2, eUpdateRate = 3, eCurrencyCalculator = 4, eMainMenue = 5};

    static short _ReadCurrencyExchangeMenueOption() {
        cout << setw(37) << left << "" << "Choose What Do You Want To Do From (1 to 5) : ";
        short Choice = clsInputValidate::ReadShortNumberBetween(1, 5);
        return Choice;
    }

    static void _GoBackToCurrencyExchangeMenue() {
        cout << "\nPress any key to go back to Currency Exchange Menue...\n";
        system("pause>0");
        ShowCurrencyExchangeScreen();
    }

    static void _ShowListCurrenciesScreen() {
        clsListCurrenciesScreen::ShowCurrenciesListScreen();
    }

    static void _ShowFindCurrencyScreen() {
        clsFindCurrencyScreen::ShowFindCurrencyScreen();
    }

    static void _ShowUpdateRateScreen() {
        clsUpdateCurrencyScreen::ShowUpdateCurrencyScreen();
    }

    static void _ShowCurrencyCalculatorScreen() {
        clsCurrencyCalculatorScreen::ShowCurrencyCalculatorScreen();
    }

    static void _PerformCurrencyExchangeMenueObtion(enCurrencyExchangeOptions CurrencyExchangeOption) {
        switch (CurrencyExchangeOption)
        {
        case enCurrencyExchangeOptions::eListCurrencies:
            system("cls");
            _ShowListCurrenciesScreen();
            _GoBackToCurrencyExchangeMenue();
            break;

        case enCurrencyExchangeOptions::eFindCurrency:
            system("cls");
            _ShowFindCurrencyScreen();
            _GoBackToCurrencyExchangeMenue();
            break;

        case enCurrencyExchangeOptions::eUpdateRate:
            system("cls");
            _ShowUpdateRateScreen();
            _GoBackToCurrencyExchangeMenue();
            break;

        case enCurrencyExchangeOptions::eCurrencyCalculator:
            system("cls");
            _ShowCurrencyCalculatorScreen();
            _GoBackToCurrencyExchangeMenue();
            break;

        case enCurrencyExchangeOptions::eMainMenue:
        // Do Nothing here
            break;
    
        }
    }

public:

    static void ShowCurrencyExchangeScreen() {
        system("cls");
        _DrawScreenHeader("\t     Currency Exchange Main Screen");

        cout << setw(37) << left << "" << "\t========================================================\n";
        cout << setw(37) << left << "" << "\t\t\tCurrency Exchange Menue\n";
        cout << setw(37) << left << "" << "\t========================================================\n";
        cout << setw(37) << left << "" << "\t[1] List Currencies.\n";
        cout << setw(37) << left << "" << "\t[2] Find Currency.\n";
        cout << setw(37) << left << "" << "\t[3] Update Rate.\n";
        cout << setw(37) << left << "" << "\t[4] Currency Calculator.\n";
        cout << setw(37) << left << "" << "\t[5] Main Menue.\n";
        cout << setw(37) << left << "" << "\t========================================================\n";

        cout <<"\t";
        _PerformCurrencyExchangeMenueObtion((enCurrencyExchangeOptions)_ReadCurrencyExchangeMenueOption());
    }

};