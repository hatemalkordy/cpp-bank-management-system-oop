#pragma once
#include <iostream>
#include <iomanip>
#include "clsInputValidate.h"
#include "clsBankClient.h"
#include "clsScreen.h"

using namespace std;

class clsAddNewClientScreen : protected clsScreen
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

public:
    static void ShowAddNewClientScreen() {

        _DrawScreenHeader("\t\t Add New Client Screen");

		if (!CheckAccessRights(clsUser::enPermissions::pAddNewClient))
        {
            return;
        }
		
    	string AccountNumber = "";
    	cout << "\nPlease Enter Account Number : ";
    	AccountNumber = clsInputValidate::ReadString();
        cout << endl;
    
    	while (clsBankClient::IsClientExist(AccountNumber))
    	{
    		cout << "\nAccount Number Is Exist, Pleas Try Again : ";
    		AccountNumber = clsInputValidate::ReadString();
    	}
    
    	clsBankClient NewClient = clsBankClient::GetAddNewClientObject(AccountNumber);
    	_ReadClientInfo(NewClient);
    
    	clsBankClient::enSaveResults SaveResult;
    	SaveResult = NewClient.Save();
    
    	switch (SaveResult)
    	{
    	case clsBankClient::enSaveResults::svSucceeded:
    		cout << "\nAccount Addeded Successfully :-)\n";
    		_PrintClient(NewClient);
    		break;
    
    	case clsBankClient::enSaveResults::svFaildEmptyObject:
    		cout << "\nError Account Was NOT Saved Because It's Empty :-(\n";
    		break;
    
    	case clsBankClient::enSaveResults::svFaildAccountNumberExists:
    		cout << "\nError Account Nuber Is Already Exist :-(\n";
    		break;
    	
    	}
    
    }
};

