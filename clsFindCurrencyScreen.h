#pragma once
#include <iostream>

#include "clsInputValidate.h"
#include "clsScreen.h"
#include "clsCurrency.h"

using namespace std;


class clsFindCurrencyScreen : protected clsScreen
{
private:
    static void _PrintCurrency(clsCurrency Currency) {
        cout << "\nCurrency Card:\n";
        cout << "_____________________________\n";
        cout << "\nCountry    : " << Currency.GetCountry();
        cout << "\nCode       : " << Currency.GetCurrencyCode();
        cout << "\nName       : " << Currency.GetCurrencyName();
        cout << "\nRate(1$) = : " << Currency.GetRate();
        cout << "\n_____________________________\n";
    }

    static void _ShowResults(clsCurrency Currency) {
        if (Currency.IsEmpty())
        {
            cout << "\n Currency Is NOT Found!\n";
        } else {
            cout << "\nCurrency Found :-)\n";
            _PrintCurrency(Currency);
        }
    }

public:
    static void ShowFindCurrencyScreen() {
        _DrawScreenHeader("\t\tFind Currency Screen");

        cout << "\nFind Currency: [1] Code Or [2] Country : ";
        short Answer = clsInputValidate::ReadShortNumberBetween(1, 2);

        if (Answer == 1)
        {
            string CurrencyCode = "";
            cout << "\nPlease Enter CurrencyCode : ";
            CurrencyCode = clsInputValidate::ReadString();

            clsCurrency Currency = clsCurrency::FindByCode(CurrencyCode);
            _ShowResults(Currency);

        } else {
            string Country = "";
            cout << "\nEnter Country : ";
            Country = clsInputValidate::ReadString();
            clsCurrency Currency = clsCurrency::FindByCountry(Country);
            _ShowResults(Currency);
        }
    }
    
};