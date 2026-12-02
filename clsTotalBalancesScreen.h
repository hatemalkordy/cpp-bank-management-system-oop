#pragma once
#include <iostream>
#include <iomanip>
#include "clsInputValidate.h"
#include "clsUtil.h"
#include "clsBankClient.h"
#include "clsScreen.h"

using namespace std;

class clsTotalBalancesScreen : protected clsScreen
{
private:
    static void PrintClientRecordBalanceLine(clsBankClient Client) {
    	cout << "\t\t| " << left << setw(15) << Client.AccountNumber();
    	cout << "\t\t| " << left << setw(25) << Client.FullName();
    	cout << "\t\t| " << left << setw(12) << Client.AccountBalance();
    }

public:
    static void ShowTotalBalances() {
        vector <clsBankClient> vClients = clsBankClient::GetClientsList();
        string Title = "\t\tBalances List Screen";
        string SubTitle = "\t ( " + to_string(vClients.size()) + " ) Client(s)";

        _DrawScreenHeader(Title, SubTitle);

	    cout << "\n\t\t--------------------------------------------------------------------------------------------------\n";
    
    	cout << "\t\t| " << left << setw(15) << "Account Number";
    	cout << "\t\t| " << left << setw(25) << "Client Name";
    	cout << "\t\t| " << left << setw(12) << "Account Balance";

	    cout << "\n\t\t--------------------------------------------------------------------------------------------------\n";
    
        double TotalBalances = clsBankClient::GetTotalBalances();

    	if (vClients.size() == 0)
    	{
    		cout << "\t\t\t\tNO Clients Available In The System!";
    	} else {
    		for (clsBankClient Client : vClients)
    		{
    			PrintClientRecordBalanceLine(Client);
    			cout << endl;
    		}
    	}
    
	    cout << "\n\t\t--------------------------------------------------------------------------------------------------\n";
	    cout << "\n\t\t--------------------------------------------------------------------------------------------------\n";
    	
        cout << "\n\t\tTotal Balances = ( " << TotalBalances << " )\n";
        cout << "\n\t\t" << clsUtil::NumberToText(TotalBalances) << "\n";
        cout << "\n\t\t--------------------------------------------------------------------------------------------------\n";
    
        cout << "\n\n";
    }

};