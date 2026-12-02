#include <iostream>
#include <iomanip>

#include "clsScreen.h"
#include "clsPerson.h"
#include "clsInputValidate.h"
#include "clsBankClient.h"

using namespace std;

class clsFindClientScreen : protected clsScreen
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
    static void ShowFindClientScreen() {
        
        _DrawScreenHeader("\t\tFind Client Screen");

        if (!CheckAccessRights(clsUser::enPermissions::pFindClient))
        {
            return;
        }

        string AccountNumber;
        cout << "\nPlease Enter Account Number: ";
        AccountNumber = clsInputValidate::ReadString();
    
        if (!clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "\nAccount Number Is NOT Found, Please Try Again : ";
            AccountNumber = clsInputValidate::ReadString();
        }

        clsBankClient Client = clsBankClient::Find(AccountNumber);

        if (!Client.IsEmpty())
        {
            cout << "\nClient Found :-)\n";
        } else {
            cout << "\nClient Was NOT Found :-(\n";
        } 

        _PrintClient(Client); 
    }
};