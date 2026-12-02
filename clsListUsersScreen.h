#pragma once
#include <iostream>
#include <iomanip>

#include "clsScreen.h"
#include "clsUser.h"

using namespace std;


class clsListUsersScreen : protected clsScreen
{
private:
    static void _PrintUserRecordLine(clsUser User) {
        cout << setw(12) << left << "" << "| " << left << setw(25) << User.FullName();
        cout << "| " << left << setw(12) << User.Phone();
        cout << "| " << left << setw(25) << User.Email();
        cout << "| " << left << setw(10) << User.Password();
        cout << "| " << left << setw(12) << User.Permissions();
    }    

public:

    static void ShowUsersList() {
        vector <clsUser> vUsers = clsUser::GetUsersList();

        string Title = "\t\tUsers List Screen";
        string SubTitle = "\t   (" + to_string(vUsers.size()) + ") User(s)";
        _DrawScreenHeader(Title, SubTitle);
    
        cout << "\n" << setw(12) << left << "" << "_______________________________________________________________________________________________\n\n";
        
        cout << setw(12) << left << "" << "| " << left << setw(25) << "Full Name";
        cout << "| " << left << setw(12) << "Phone";
        cout << "| " << left << setw(25) << "Email";
        cout << "| " << left << setw(10) << "Password";
        cout << "| " << left << setw(12) << "Permissions";
        
        cout << "\n" << setw(12) << left << "" << "_______________________________________________________________________________________________\n\n";
        
        if (vUsers.size() == 0)
        {
            cout << setw(12) << left << "" << "\t\t\t\tNo Users Available In The System!";
        }
        else
        {
            for (clsUser U : vUsers)
            {
                _PrintUserRecordLine(U);
                cout << endl;
            }
        }
        
        cout << "\n" << setw(12) << left << "" << "_______________________________________________________________________________________________\n\n";

        cout << "\n\n";
    }
    
};