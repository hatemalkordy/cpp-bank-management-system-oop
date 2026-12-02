#pragma once
#include <iostream>

#include "clsInputValidate.h"
#include "clsUser.h"
#include "clsScreen.h"
#include "clsMainScreen.h"
#include "clsGolobal.h"

using namespace std;


class clsLoginScreen : protected clsScreen
{
private:
    static bool _Login() {

        bool LoginFaild = false;
        short FaildLoginCount = 0;

        string UserName, Password;

        do 
        {
            if (LoginFaild)
            {
                FaildLoginCount++;
                cout << "\nInvalid UserName/Password!";
                cout << "\nYou have " << (3 - FaildLoginCount) << " Trial(s) to login.\n\n";
            }
            if (FaildLoginCount == 3)
            {
                cout << "\nYou are Locked after 3 Faild Trials\n\n";
                return false;
            }
            

            cout << "\nEnter UserName : ";
            UserName = clsInputValidate::ReadString();
    
            cout << "\nEnter Password : ";
            Password = clsInputValidate::ReadString();

            CurrentUser = clsUser::Find(UserName, Password);

            LoginFaild = CurrentUser.IsEmpty();
        
        } while (LoginFaild);

        CurrentUser.RegisterLogIn();
        clsMainScreen::ShowMainMenue();
        return true;
    }

public:

    static bool ShowLoginScreen() {

        system("cls");
        _DrawScreenHeader("\t\t\tLOGIN SCREEN");
        return _Login();

    }

};