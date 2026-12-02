#pragma once
#include <iostream>

#include "clsInputValidate.h"
#include "clsScreen.h"
#include "clsCurrency.h"

using namespace std;


class clsCurrencyCalculatorScreen : protected clsScreen
{
private:

    static clsCurrency _ReadCurrency(string Messege) {
        string CurrencyCode;
        cout << Messege;

        CurrencyCode = clsInputValidate::ReadString();
    
        while (!clsCurrency::IsCurrencyExist(CurrencyCode))
        {
            cout << "\nCurrency Code Is NOT Found, Please Try Again : ";
            CurrencyCode = clsInputValidate::ReadString();
        }

        clsCurrency Currency = clsCurrency::FindByCode(CurrencyCode);
        return Currency;
    }

    static float _ReadAmount() {
        cout << "\nEnter Amount To Exchange : ";
        return clsInputValidate::ReadfloatNumber();
    }

    static void _PrintCurrencyCard(clsCurrency Currency, string Title) {
        cout << "\n" << Title << "\n";
        cout << "_____________________________\n";
        cout << "\nCountry    : " << Currency.GetCountry();
        cout << "\nCode       : " << Currency.GetCurrencyCode();
        cout << "\nName       : " << Currency.GetCurrencyName();
        cout << "\nRate(1$) = : " << Currency.GetRate();
        cout << "\n_____________________________\n";
    }

    static void _PrintCalculationResult(float Amount, clsCurrency CurrencyFrom, clsCurrency CurrencyTo) {
        _PrintCurrencyCard(CurrencyFrom, "Convert From: ");
        cout << endl;

        float AmountInUSD = CurrencyFrom.ConvertToUSD(Amount);
        cout << Amount << " " << CurrencyFrom.GetCurrencyCode() << " = " << AmountInUSD << " USD\n";

        if (CurrencyTo.GetCurrencyCode() == "USD")
        {
            return;
        }

        cout << "\nConverting From USD To : \n";

        _PrintCurrencyCard(CurrencyTo, "Convert To: ");
        cout << endl;
        float AmountInCurrency2 = CurrencyFrom.ConvertToOtherCurrency(Amount, CurrencyTo);
        cout << Amount << " " << CurrencyFrom.GetCurrencyCode() << " = " << AmountInCurrency2 << " " << CurrencyTo.GetCurrencyCode() << endl;
        
    }

public:
    static void ShowCurrencyCalculatorScreen() {
        char Continue = 'y';

        while (Continue == 'y' || Continue == 'Y')
        {
            system("cls");
            _DrawScreenHeader("\t\tCurrency Calculator Screen");

            clsCurrency CurrencyFrom = _ReadCurrency("\nPlesae Enter Currency1 Code : ");
            clsCurrency CurrencyTo = _ReadCurrency("\nPlesae Enter Currency2 Code : ");
            float Amount = _ReadAmount();
        
            _PrintCalculationResult(Amount, CurrencyFrom, CurrencyTo);
    
            cout << "\nDo you want to perform another calculation? (y/n) : ";
            cin >> Continue;
        };
        
    }

};