#pragma once
#include <iostream>
#include <iomanip>

#include "clsInputValidate.h"
#include "clsScreen.h"
#include "clsCurrency.h"

using namespace std;


class clsListCurrenciesScreen : protected clsScreen
{
private:
     static void _PrintCurrency(clsCurrency Currency) {
        cout << setw(8) << left << "" << "| " << left << setw(30) << Currency.GetCountry();
        cout << "| " << left << setw(8) << Currency.GetCurrencyCode();
        cout << "| " << left << setw(40) << Currency.GetCurrencyName();
        cout << "| " << left << setw(10) << Currency.GetRate();
    }

public:

    static void ShowCurrenciesListScreen() {
        vector <clsCurrency> vCurrencies = clsCurrency::GetCurrenciesList();

        string Title = "\t\tList Currencies Screen";
        string SubTitle = "\t\t(" + to_string(vCurrencies.size()) + ") Currency(ies)";
        _DrawScreenHeader(Title, SubTitle);

        string Line = "\n" + string(8, ' ') + string(98, '_') + "\n\n";

        cout << Line;

        cout << setw(8) << left << "" << "| " << left << setw(30) << "Country";
        cout << "| " << left << setw(8) << "Code";
        cout << "| " << left << setw(40) << "Currency Name";
        cout << "| " << left << setw(10) << "Rate";

        cout << Line;

        if (vCurrencies.size() == 0)
        {
            cout << "\t\t\t\tNo Currencies Available In The System!";
        }
        else
        {
            for (clsCurrency& C : vCurrencies)
            {
                _PrintCurrency(C);
                cout << endl;
            }
        }

        cout << Line;
    }

};