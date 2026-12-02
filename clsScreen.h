#pragma once
#include <iostream>

#include "clsUser.h"
#include "clsGolobal.h"
#include "clsDate.h"

using namespace std;

class clsScreen
{
protected:
    static void _DrawScreenHeader(string Title, string SubTitle = "") {
        cout << "\t\t\t\t\t________________________________________________________\t\t\t\t\t\n";
        cout << "\n\t\t\t\t\t" << Title;
    
        if (SubTitle != "")
        {
            cout << "\n\t\t\t\t\t\t" << SubTitle;
        }
    
        cout << "\n\t\t\t\t\t________________________________________________________\n\n";
        cout << "\t\t\t\t\tUser: " << CurrentUser.UserName() << endl;
        cout << "\t\t\t\t\tDate: " << clsDate::DateToString(clsDate()) << "\n\n";
    }    

    static bool CheckAccessRights(clsUser::enPermissions Permissions) {
        if (!CurrentUser.CheckAccessPermission(Permissions))
        {
            cout << "\n\t\t\t\t\t_________________________________________________\n";
            cout << "\n\t\t\t\t\t\tAccess Denied! Contact Your Admin";
            cout << "\n\t\t\t\t\t_________________________________________________\n\n";
            return false;
        } else {
            return true;
        }
    }

};