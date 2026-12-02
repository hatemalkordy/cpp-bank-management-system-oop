#pragma once
#include <iostream>
#include <iomanip>
#include "clsInputValidate.h"
#include "clsBankClient.h"
#include "clsScreen.h"

using namespace std;

class clsDepositScreen : protected clsScreen
{
private:

    static void _PrintClient(clsBankClient Client) {
        cout << "\n______________Client Card_________________:-";
        cout << "\n---------------------------------";
        cout << "\nFirst Name : " << Client.FirstName();
        cout << "\nLast Name : " << Client.LastName();
        cout << "\nFull Name : " << Client.FullName();
        cout << "\nEmail : " << Client.Email();
        cout << "\nPhone : " << Client.Phone();
        cout << "\nAccountNumber : " << Client.AccountNumber();
        cout << "\nPassword : " << Client.PinCode();
        cout << "\nAccountBalance : " << Client.AccountBalance();
        cout << "\n---------------------------------\n";
    }

    static string _ReadAccountNumber() {
        string AccountNumber = "";
        cout << "\nPlease Enter AccountNumber : ";
        cin >> AccountNumber;
        return AccountNumber;
    }

public:

    static void ShowDepositScreen() {	
        _DrawScreenHeader("\t\tDeposit Screen");
        string AccountNumber = _ReadAccountNumber();

        while (!clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "\nClient With  Account Number ( " << AccountNumber << " ) Does NOT Found.\n";
            AccountNumber = _ReadAccountNumber();
        }

        clsBankClient Client = clsBankClient::Find(AccountNumber);
        _PrintClient(Client);

        double Amount = 0;
        cout << "\nPlease Enter Deposit Amount ? ";
        Amount = clsInputValidate::ReadDblNumber();

        char Answer = 'n';
        cout << "Are you sure you want to perform this transaction ? ";
        cin >> Answer;
    
        if (Answer != 'Y' || Answer != 'y')
        {
            Client.Deposit(Amount);
            cout << "\nAmount Deposit Successfully ." << endl;
            cout << "New Balance Is = " << Client.AccountBalance();
        } else {
            cout << "\nOperation Was Cancelled.\n";
        }
        
        cout << "\n\n";
    
    }
};