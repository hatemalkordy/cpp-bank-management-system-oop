#pragma once
#include <iostream>
#include <iomanip>
#include "clsInputValidate.h"
#include "clsBankClient.h"
#include "clsScreen.h"

using namespace std;

class clsDeleteClientScreen : protected clsScreen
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

public:

    static void ShowDeleteClientScreen() {	
		
        _DrawScreenHeader("\t\tDelete Client Screen");
		
		if (!CheckAccessRights(clsUser::enPermissions::pDeleteClient))
        {
            return;
        }
    	
		string AccountNumber = "";
    	cout << "\nPlease Enter Account Number : ";
    	AccountNumber = clsInputValidate::ReadString();
    
    	while (!clsBankClient::IsClientExist(AccountNumber))
    	{
    		cout << "\nAccount Number Is NOT Found, Pleas Try Again : ";
    		AccountNumber = clsInputValidate::ReadString();
    	}
    	clsBankClient Client1 = clsBankClient::Find(AccountNumber);
    	_PrintClient(Client1);
    
    	cout << "\nAre You Sure You WantTo Delete This Client (Y  / N) : ";
    	char Answer = 'n';
    	cin >> Answer;
    
    	if (Answer == 'y' || Answer == 'Y')
    	{
    		if (Client1.Delete())
    		{
    		    cout << "\nClient Successfully Deleted :-)\n";
    			_PrintClient(Client1);
    
    	    } else {
    		    cout << "\nError Client Was NOT Deleted :-(\n";
    	    }
    	}
    	
    }
};