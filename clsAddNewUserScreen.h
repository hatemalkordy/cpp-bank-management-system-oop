#pragma once
#include <iostream>
#include <limits>

#include "clsScreen.h"
#include "clsUser.h"
#include "clsInputValidate.h"

class clsAddNewUserScreen : protected clsScreen
{
private:

    static bool _AskYesNo(string message) {
        char c;
        cout << message;
        cin >> c;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return toupper(c) == 'Y';
    }

    static int _ReadPermissionsToSet() {
        if (_AskYesNo("Do you want to give him Full Access (Y/N) : "))
        return -1;

        int Permissions = 0;
        cout << "\nDo You Want To Give Access to :\n";
    
        // one line functions for Abstraction
        if (_AskYesNo("Show Client List (Y/N) : "))  Permissions += clsUser::enPermissions::pListClients;
        if (_AskYesNo("Add New Client (Y/N) : "))    Permissions += clsUser::enPermissions::pAddNewClient;
        if (_AskYesNo("Delete Client (Y/N) : "))     Permissions += clsUser::enPermissions::pDeleteClient;
        if (_AskYesNo("Update Client (Y/N) : "))     Permissions += clsUser::enPermissions::pUpdateClients;
        if (_AskYesNo("Find Client (Y/N) : "))       Permissions += clsUser::enPermissions::pFindClient;
        if (_AskYesNo("Transactions (Y/N) : "))      Permissions += clsUser::enPermissions::pTranactions;
        if (_AskYesNo("Manage Users (Y/N) : "))      Permissions += clsUser::enPermissions::pManageUsers;
        if (_AskYesNo("Login Register Data (Y/N) : "))      Permissions += clsUser::enPermissions::pShowLogInRegister;
    
        return Permissions;
    }

    static void _ReadUserInfo(clsUser& User) {

        cout << "\nEnter FirstName: ";
        User.SetFirstName(clsInputValidate::ReadString());

        cout << "\nEnter LastName: ";
        User.SetLastName(clsInputValidate::ReadString());

        cout << "\nEnter Email: ";
        User.SetEmail(clsInputValidate::ReadString());

        cout << "\nEnter Phone: ";
        User.SetPhone(clsInputValidate::ReadString());

        cout << "\nEnter Password: ";
        User.SetPassword(clsInputValidate::ReadString());

        cout << "\nEnter Permissions: ";
        User.SetPermissions(_ReadPermissionsToSet());

    }

    static void _PrintUser(clsUser User) {
        cout << "\nUser Card:";
        cout << "\n___________________";
        cout << "\nFirstName   : " << User.FirstName();
        cout << "\nLastName    : " << User.LastName();
        cout << "\nFull Name   : " << User.FullName();
        cout << "\nPhone       : " << User.Phone();
        cout << "\nEmail       : " << User.Email();
        cout << "\nUserName    : " << User.UserName();
        cout << "\nPassword    : " << User.Password();
        cout << "\nPermissions : " << User.Permissions();
        cout << "\n___________________\n";
    }

public:  

    static void ShowAddNewUserScreen() {
        string UserName = "";

        _DrawScreenHeader("\t\tAdd New User Screen");

        cout << "\nEnter UserName : ";
        UserName = clsInputValidate::ReadString();
        cout << endl;
    
        while (clsUser::IsUserExist(UserName))
        {
            cout << "\nUser With UserName ( " << UserName << " ) Already Exists, Enter Another UserName : ";
            UserName = clsInputValidate::ReadString();
            cout << endl;
        }

        clsUser NewUser = clsUser::GetAddNewUserObject(UserName);
        _ReadUserInfo(NewUser);

        clsUser::enSaveResults SaveResult;
        SaveResult = NewUser.Save();

        switch (SaveResult)
        {
        case clsUser::enSaveResults::svSucceeded:
    		cout << "\nUser Addeded Successfully :-)\n";
    		_PrintUser(NewUser);
    		break;
    
    	case clsUser::enSaveResults::svFaildEmptyObject:
    		cout << "\nError User Was NOT Saved Because It's Empty :-(\n";
    		break;
    
    	case clsUser::enSaveResults::svFaildUserExists:
    		cout << "\nError, User Is Already Exist :-(\n";
    		break;
        
        }

        cout << "\n-------------------------------------------------------------------------------------------------------------------\n";
    }

};