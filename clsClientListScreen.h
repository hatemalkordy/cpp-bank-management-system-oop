#pragma once
#include <iostream>
#include <iomanip>
#include "clsScreen.h"
#include "clsBankClient.h"

using namespace std;

class clsClientListScreen : protected clsScreen
{
private:
    static void _PrintClientRecordLine(clsBankClient Client) {
    	cout << "| " << left << setw(15) << Client.AccountNumber();
    	cout << "| " << left << setw(25) << Client.FullName();
    	cout << "| " << left << setw(12) << Client.Phone();
    	cout << "| " << left << setw(25) << Client.Email();
    	cout << "| " << left << setw(10) << Client.PinCode();
    	cout << "| " << left << setw(12) << Client.AccountBalance();
    }

public:

    static void ShowClientList() {

		if (!CheckAccessRights(clsUser::enPermissions::pListClients))
        {
            return;
        }

    	vector <clsBankClient> vClients = clsBankClient::GetClientsList();
        string Title = "\t\tClient List Screen";
        string SubTitle = "\t ( " + to_string(vClients.size()) + " ) Client(s)";

        _DrawScreenHeader(Title, SubTitle);

	    cout << "\n-------------------------------------------------------------------------------------------------------------------\n";
    
    	cout << "| " << left << setw(15) << "Account Number";
    	cout << "| " << left << setw(25) << "Client Name";
    	cout << "| " << left << setw(12) << "Phone";
    	cout << "| " << left << setw(25) << "Email";
    	cout << "| " << left << setw(10) << "Pin Code";
    	cout << "| " << left << setw(12) << "Account Balance";

        cout << "\n-------------------------------------------------------------------------------------------------------------------\n";
    
    	if (vClients.size() == 0)
    	{
    		cout << "\t\t\t\tNO Clients Available In The System!";
    	} else {
    		for (clsBankClient Client : vClients)
    		{
    			_PrintClientRecordLine(Client);
    			cout << endl;
    		}
    	}
    
    	cout << "\n-------------------------------------------------------------------------------------------------------------------\n";
    	cout << "\n-------------------------------------------------------------------------------------------------------------------\n";
    	
    }
};

