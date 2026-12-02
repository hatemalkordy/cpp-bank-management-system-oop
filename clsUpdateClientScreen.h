#pragma once
#include <iostream>
#include <iomanip>
#include "clsInputValidate.h"
#include "clsBankClient.h"
#include "clsScreen.h"

using namespace std;

class clsUpdateClientScreen : protected clsScreen
{
private:

    static void _ReadClientInfo(clsBankClient& Client) {

	    cout << "Enter Client FirstName : ";
	    Client.SetFirstName(clsInputValidate::ReadString());
	    cout << endl;
    
	    cout << "Enter Client LastName : ";
	    Client.SetLastName(clsInputValidate::ReadString());
	    cout << endl;
    
	    cout << "Enter Client Email : ";
	    Client.SetEmail(clsInputValidate::ReadString());
	    cout << endl;
    
	    cout << "Enter Client Phone Number : ";
	    Client.SetPhone(clsInputValidate::ReadString());
	    cout << endl;
    
	    cout << "Enter Client Password : ";
	    Client.SetPinCode(clsInputValidate::ReadString());
	    cout << endl;
    
	    cout << "Enter Client Account Balance : ";
	    Client.SetAccountBalance(clsInputValidate::ReadfloatNumber());
	    cout << endl;
    
    } 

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
    static void ShowUpdateClientScreen() {
		
        _DrawScreenHeader("\t\tUpdate Client Screen");

		if (!CheckAccessRights(clsUser::enPermissions::pUpdateClients))
        {
            return;
        }

    	string AccountNumber = "";
    	cout << "\nPlease Input Client Account Number : ";
    	AccountNumber = clsInputValidate::ReadString();
    
    	while (!clsBankClient::IsClientExist(AccountNumber))
    	{
    		cout << "\nAccount Number Is NOT Found, Pleas Try Again : ";
    		AccountNumber = clsInputValidate::ReadString();
    	}
    	clsBankClient Client1 = clsBankClient::Find(AccountNumber);
    	_PrintClient(Client1);
    	
    	cout << "\n\nUpdate Client Info :-";
    	cout << "\n-----------------------\n";
    	_ReadClientInfo(Client1);
    
    	cout << "\n-----------------------\n";
    
    	clsBankClient::enSaveResults SaveResult;
    	SaveResult = Client1.Save();
    
    	switch (SaveResult)
    	{
    	case clsBankClient::enSaveResults::svSucceeded:
    		cout << "\nAccount Updated Successfully :-)\n";
    		_PrintClient(Client1);
    		break;
    
    	case clsBankClient::enSaveResults::svFaildEmptyObject:
    		cout << "\nError Account Was NOT Updated Because It's Empty :-)\n";
    		break;
    	
    	}
    }

};
