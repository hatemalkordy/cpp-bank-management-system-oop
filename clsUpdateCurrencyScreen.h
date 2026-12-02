#pragma once
#include <iostream>

#include "clsInputValidate.h"
#include "clsScreen.h"
#include "clsCurrency.h"

using namespace std;


class clsUpdateCurrencyScreen : protected clsScreen
{
private:
    static float _ReadRate() {
        float NewRate = 0;
        cout << "\nEnter New Rate : ";
        NewRate = clsInputValidate::ReadfloatNumber();
        return NewRate;
    }

    static void _PrintCurrency(clsCurrency Currency) {
        cout << "\nCurrency Card:\n";
        cout << "_____________________________\n";
        cout << "\nCountry    : " << Currency.GetCountry();
        cout << "\nCode       : " << Currency.GetCurrencyCode();
        cout << "\nName       : " << Currency.GetCurrencyName();
        cout << "\nRate(1$) = : " << Currency.GetRate();
        cout << "\n_____________________________\n";
    }

public:

    static void ShowUpdateCurrencyScreen() {

        _DrawScreenHeader("\t\tUpdate Currency Screen");
    
        string CurrencyCode = "";
        cout << "\nPlease Enter CurrencyCode : ";
        CurrencyCode = clsInputValidate::ReadString();
    
        while (!clsCurrency::IsCurrencyExist(CurrencyCode))
        {
            cout << "\nCurrency Code Is NOT Found, Please Try Again : ";
            CurrencyCode = clsInputValidate::ReadString();
        }
    
        clsCurrency Currency = clsCurrency::FindByCode(CurrencyCode);
        _PrintCurrency(Currency);
    
        char Answer = 'n';
        cout << "\nAre you sure you want to update the rate of this currency ? (y/n): ";
        cin >> Answer;
    
        if (Answer == 'y' || Answer == 'Y')
        {
            cout << "\nUpdate Currency Rate:";
            cout << "\n_____________________________\n";
            float NewRate = _ReadRate();
    
            Currency.UpdateRate(NewRate);
    
            cout << "\nCurrency Rate Updated Successfully :-)\n";
            _PrintCurrency(Currency);
        }
        else
        {
            cout << "\nOperation cancelled.\n";
        }
    }

};