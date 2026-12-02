#pragma once
#include <iostream>

#include "clsInputValidate.h"
#include "clsUser.h"
#include "clsScreen.h"
#include "clsMainScreen.h"
#include "clsGolobal.h"

using namespace std;

class clsLoginRegisterScreen : protected clsScreen
{
private:
    static void _PrintLoginRegistrRecordLine(clsUser::stLoginRegisterRecord Record) {
    	cout << "| " << left << setw(40) << Record.DateTime;
    	cout << "| " << left << setw(25) << Record.UserName;
    	cout << "| " << left << setw(15) << Record.Password;
    	cout << "| " << left << setw(10) << Record.Permissions;
    }

public:
    static void ShowLoginRegisterScreen() {

		vector <clsUser::stLoginRegisterRecord> vLoginRegisterRecord = clsUser::GetLoginRegiterList();

		string Title = "\t\tLogin Register List Screen";
        string SubTitle = "\t\t(" + to_string(vLoginRegisterRecord.size()) + ") Record(s)";
        _DrawScreenHeader(Title, SubTitle);

        if (!CheckAccessRights(clsUser::enPermissions::pShowLogInRegister))
        {
            return;
        }

	    cout << "\n-------------------------------------------------------------------------------------------------------------------\n";
    
    	cout << "| " << left << setw(40) << "Date/Time";
        cout << "| " << left << setw(25) << "UserName";
    	cout << "| " << left << setw(15) << "Password";
    	cout << "| " << left << setw(10) << "Permission";

        cout << "\n-------------------------------------------------------------------------------------------------------------------\n";
    
    	if (vLoginRegisterRecord.size() == 0)
    	{
    		cout << "\t\t\t\tNO Logins Available In The System!";
    	} else {
    		for (clsUser::stLoginRegisterRecord Record : vLoginRegisterRecord)
    		{
    			_PrintLoginRegistrRecordLine(Record);
    			cout << endl;
    		}
    	}

        cout << "\n-------------------------------------------------------------------------------------------------------------------\n";
    	cout << "\n-------------------------------------------------------------------------------------------------------------------\n";
    }
};