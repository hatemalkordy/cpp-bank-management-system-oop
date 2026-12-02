#pragma once
#include <iostream>
#include "clsInputValidate.h"
#include "clsBankClient.h"
#include "clsScreen.h"

using namespace std;

class clsTransferScreen : protected clsScreen
{
private:
    static void _PrintClient(clsBankClient Client) {
        cout << "\n______________Client Card_________________:-";
        cout << "\n---------------------------------";
        cout << "\nFull Name : " << Client.FullName();
        cout << "\nAccountNumber : " << Client.AccountNumber();
        cout << "\nAccountBalance : " << Client.AccountBalance();
        cout << "\n---------------------------------\n";
    }

    static string _ReadAccountNumber(string Messege) {
        string AccountNumber;
    	cout << "\n" << Messege;
    	AccountNumber = clsInputValidate::ReadString();
    
    	while (!clsBankClient::IsClientExist(AccountNumber))
    	{
    		cout << "\nAccount Number Is NOT Found, Pleas Try Again : ";
    		AccountNumber = clsInputValidate::ReadString();
    	}
        
        return AccountNumber;
    }

    static double _ReadAmount(clsBankClient SourceClient) {
        double Amount;
    	cout << "\nEnter Transfer Amount : ";
    	Amount = clsInputValidate::ReadDblNumber();
    
    	while (Amount <= 0 || Amount > SourceClient.AccountBalance())
        {
            cout << "\nInvalid amount or exceeds the available balance, Enter Another Amount : ";
            Amount = clsInputValidate::ReadDblNumber();
        }

        return Amount;
    }

public:

    static void ShowTransferScreen() {
        _DrawScreenHeader("\t\t    Transfer Screen");

    	clsBankClient SourceClient = clsBankClient::Find(_ReadAccountNumber("Please Enter Account Number To Transfer FROM : "));
    	_PrintClient(SourceClient);

        cout << "\n------------------------------\n";

    	clsBankClient DestinationClient = clsBankClient::Find(_ReadAccountNumber("Please Enter Account Number To Transfer TO : "));
    	_PrintClient(DestinationClient);
    
        cout << "\n------------------------------\n";

        double Amount = _ReadAmount(SourceClient);

        cout << "\n------------------------------\n";

        char Answer = 'n';
        cout << "\nAre you sure you want to perform this Operation ? (y/n): ";
        cin >> Answer;

        if (Answer == 'Y' || Answer == 'y')
        {
            SourceClient.Transfer(Amount, DestinationClient, CurrentUser.UserName());
            cout << "\nTransfer Done Successfully ." << endl;
        } else {
            cout << "\nTransfer Faild.\n";
        }

        cout << "\n-----------------------------------------------------------------------------\n";

        _PrintClient(SourceClient);

        cout << "\n------------------------------\n";

        _PrintClient(DestinationClient);

        cout << "\n\n";

    }

};