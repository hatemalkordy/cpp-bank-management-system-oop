#pragma once
#include <iostream>
#include <iomanip>
#include <vector>

#include "clsInputValidate.h"
#include "clsBankClient.h"
#include "clsScreen.h"

using namespace std;

class clsTransferLogScreen : protected clsScreen
{
private:
    static void _PrintTransferLogRecordLine(clsBankClient::stTransferLogRecord Record) {
        cout << "| " << left << setw(25) << Record.DateTime;
        cout << "| " << left << setw(12) << Record.SourceAccountNumber;
        cout << "| " << left << setw(12) << Record.DestinationAccountNumber;
        cout << "| " << left << setw(12) << Record.Amount;
        cout << "| " << left << setw(15) << Record.SourceBalance;
        cout << "| " << left << setw(15) << Record.DestinationBalance;
        cout << "| " << left << setw(12) << Record.UserName;
    }

public:
    static void ShowTransferLogScreen() {

        vector <clsBankClient::stTransferLogRecord> vRecords = clsBankClient::GetTransferLogList();

        string Title = "\t\tTransfer Log List Screen";
        string SubTitle = "\t\t(" + to_string(vRecords.size()) + ") Record(s)";
        _DrawScreenHeader(Title, SubTitle);

        cout << "\n_________________________________________________________________________________________________________________\n";

        cout << "| " << left << setw(25) << "Date/Time";
        cout << "| " << left << setw(12) << "Src Acc";
        cout << "| " << left << setw(12) << "Dest Acc";
        cout << "| " << left << setw(12) << "Amount";
        cout << "| " << left << setw(15) << "Src Balance";
        cout << "| " << left << setw(15) << "Dest Balance";
        cout << "| " << left << setw(12) << "User";

        cout << "\n_________________________________________________________________________________________________________________\n";

        if (vRecords.size() == 0)
        {
            cout << "\t\t\t\tNo Transfers Available In The System!";
        }
        else
        {
            for (clsBankClient::stTransferLogRecord Record : vRecords)
            {
                _PrintTransferLogRecordLine(Record);
                cout << "\n\n";
            }
        }

        cout << "\n_________________________________________________________________________________________________________________\n";
    }
};