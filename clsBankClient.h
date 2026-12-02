#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <fstream>

#include "clsPerson.h"
#include "clsString.h"
#include "clsDate.h"

using namespace std;

class clsBankClient : public clsPerson
{
public:
    struct stTransferLogRecord
    {
        string DateTime;
        string SourceAccountNumber;
        string DestinationAccountNumber;
        double Amount;
        double SourceBalance;
        double DestinationBalance;
        string UserName;
    };
    
private:
    enum enMode {EmptyMode = 0, UpdateMode = 1, AddNewMode = 2};
    enMode _Mode;

    string _AccountNumber;
    string _PinCode;
    float _AccountBalance;

    bool _MarkedForDelete = false;


    static stTransferLogRecord _ConvertTransferLogLineToRecord(string Line, string seperator = "#//#") {
        stTransferLogRecord Record;
        vector <string> v = clsString::Split(Line, seperator);

        Record.DateTime = v[0];
        Record.SourceAccountNumber = v[1];
        Record.DestinationAccountNumber = v[2];
        Record.Amount = stod(v[3]);
        Record.SourceBalance = stod(v[4]);
        Record.DestinationBalance = stod(v[5]);
        Record.UserName = v[6];

        return Record;
    }
    

    static clsBankClient _ConvertLineToClientObject(string Line, string seperator = "#//#") {
        vector <string> vClientData = clsString::Split(Line, seperator);
    
        return clsBankClient(enMode::UpdateMode, vClientData[0], vClientData[1], vClientData[2],
            vClientData[3], vClientData[4], vClientData[5], stod(vClientData[6]));
    }

    static string _ConvertClientObjectToLine(clsBankClient Client, string seperator = "#//#") {
        string clsClientObject = "";

        clsClientObject += Client.FirstName() + seperator;
        clsClientObject += Client.LastName() + seperator;
        clsClientObject += Client.Email() + seperator;
        clsClientObject += Client.Phone() + seperator;
        clsClientObject += Client._AccountNumber + seperator;
        clsClientObject += Client._PinCode + seperator;
        clsClientObject += to_string(Client._AccountBalance);
    
        return clsClientObject;
    }

    static clsBankClient _GetEmptyClaientObject() {
        return clsBankClient(enMode::EmptyMode, "", "", "", "", "", "", 0);
    }

    static vector <clsBankClient> _LoadClientsDataFromFile() {
        vector <clsBankClient> vClaints;

        fstream MyFile;
        MyFile.open("Clients.txt", ios::in);
    
        if (MyFile.is_open())
        {
            string line;
            while (getline(MyFile, line))
            {
                if (line != "")
                {
                    clsBankClient claint = _ConvertLineToClientObject(line);
                    vClaints.push_back(claint);
                }
            }
            MyFile.close();
        }
        
        return vClaints;
    }

    static void _SaveClientsDataToFile(vector <clsBankClient> vClaints) {
        fstream MyFile;
        MyFile.open("Clients.txt", ios::out);
    
        string DataLine;
        if (MyFile.is_open())
        {
            for (clsBankClient c : vClaints)
            {
                if (c._MarkedForDelete == false)
                {
                    DataLine = _ConvertClientObjectToLine(c);
                    MyFile << DataLine << endl;
                }
            }
            MyFile.close();
        }
    }
    
    void _AddDataLineToFile(string stDataLine) {
        fstream MyFile;
    
        MyFile.open("Clients.txt", ios::out | ios::app);
    
        if (MyFile.is_open())
        {
            MyFile << stDataLine << endl;
            MyFile.close();
        }
    }

    void _Update() {
        vector <clsBankClient> _vClients;
        _vClients = _LoadClientsDataFromFile();

        for (clsBankClient &C : _vClients)
        {
            if (C.AccountNumber() == AccountNumber())
            {
                // هنا الاداة بتحفظ المعلومات الجديدة تاعت العميل كعنوان وبتحطه للعميل كمعلومات جديدة عنه
                C = *this;
                break;
            }
        }

        _SaveClientsDataToFile(_vClients);
    }

    void _AddNew() {
        _AddDataLineToFile(_ConvertClientObjectToLine(*this));
    }

    // start This is for Transfer Log Record
    string _PrepareTransferLogRecord(double Amount, clsBankClient DestinationClient, string UserName, string seperator = "#//#") {
        string TransferLogRecord = "";

        TransferLogRecord += clsDate::GetSystemDateTimeString() + seperator;
        TransferLogRecord += AccountNumber() + seperator;
        TransferLogRecord += DestinationClient.AccountNumber() + seperator;
        TransferLogRecord += to_string(Amount) + seperator;
        TransferLogRecord += to_string(AccountBalance()) + seperator;
        TransferLogRecord += to_string(DestinationClient.AccountBalance()) + seperator;
        TransferLogRecord += UserName;

        return TransferLogRecord;
    }

    void _RegisterTransferLog(double Amount, clsBankClient DestinationClient, string UserName) {
        string stDataLine = _PrepareTransferLogRecord(Amount, DestinationClient, UserName);

        fstream Myfile;
        Myfile.open("TransferLog.txt", ios::out | ios::app);

        if (Myfile.is_open())
        {
            Myfile << stDataLine << endl;
            Myfile.close();
        }
        
    }
    // End This is for Transfer Log Record

public:

    clsBankClient(enMode Mode, string FirstName, string LastName, string Email, string Phone,
    string AccountNumber, string PinCode, float AccountBalance)
    : clsPerson(FirstName, LastName, Email, Phone) {
        _Mode = Mode;
        _AccountNumber = AccountNumber;
        _PinCode = PinCode;
        _AccountBalance = AccountBalance;
    };

    bool IsEmpty() {
        return (_Mode == enMode::EmptyMode);
    }

    string AccountNumber() {
        return _AccountNumber;
    }

    void SetPinCode(string PinCode) {
        _PinCode = PinCode;
    }
    string PinCode() {
        return _PinCode;
    }

    void SetAccountBalance(float AccountBalance) {
        _AccountBalance = AccountBalance;
    }
    float AccountBalance() {
        return _AccountBalance;
    }

    static clsBankClient Find(string AccountNumber) {
        vector <clsBankClient> vClients;
        fstream MyFile;
        MyFile.open("Clients.txt", ios::in);

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                if (Line == "")
                continue;
                
                clsBankClient Client = _ConvertLineToClientObject(Line);
                if (Client.AccountNumber() == AccountNumber)
                {
                    MyFile.close();
                    return Client;
                }
                vClients.push_back(Client);
            }
            MyFile.close();
        }
        return _GetEmptyClaientObject();
    }

    static clsBankClient Find(string AccountNumber, string PinCode) {
        vector <clsBankClient> vClients;
        fstream MyFile;
        MyFile.open("Clients.txt", ios::in);

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                if (Line == "")
                continue;

                clsBankClient Client = _ConvertLineToClientObject(Line);
                if (Client.AccountNumber() == AccountNumber && Client.PinCode() == PinCode)
                {
                    MyFile.close();
                    return Client;
                }
                vClients.push_back(Client);
            }
            MyFile.close();
        }
        return _GetEmptyClaientObject();
    }

    enum enSaveResults {svFaildEmptyObject = 0, svSucceeded = 1, svFaildAccountNumberExists = 2};
    enSaveResults Save() {
        switch (_Mode)
        {
            case enMode::EmptyMode:
            {
                if (IsEmpty())
                {
                    return enSaveResults::svFaildEmptyObject;
                }
            }
            case enMode::UpdateMode:
            {
                _Update();
                return enSaveResults::svSucceeded;

            }
            case enMode::AddNewMode:
            {
                if (clsBankClient::IsClientExist(_AccountNumber))
                {
                    return enSaveResults::svFaildAccountNumberExists;
                } else
                {
                    _AddNew();
                    return enSaveResults::svSucceeded;
                }
            }
            default:
            {
                return enSaveResults::svFaildEmptyObject;
            }
        }
   }

    static bool IsClientExist(string AccountNumber) {
        clsBankClient Client = Find(AccountNumber);
        return (!Client.IsEmpty());
    }

    bool Delete() {
        vector <clsBankClient> _vClients;
        _vClients = _LoadClientsDataFromFile();

        for (clsBankClient &C : _vClients)
        {
            if (C.AccountNumber() == AccountNumber())
            {
                C._MarkedForDelete = true;
                break;
            }
        }

        _SaveClientsDataToFile(_vClients);

        *this = _GetEmptyClaientObject();
        return true;
    }

    static clsBankClient GetAddNewClientObject(string AccountNumber) {
        return clsBankClient(enMode::AddNewMode, "", "", "", "", AccountNumber, "", 0);
    }

    static vector <clsBankClient> GetClientsList() {
        return _LoadClientsDataFromFile();
    }

    void Deposit(double Amount) {
        _AccountBalance += Amount;
        Save();
    }

    bool Withdraw(double Amount) {
        if (Amount > _AccountBalance)
        {
            return false;
        } else {
            _AccountBalance -= Amount;
            Save();
            return true;
        }
    }

    static double GetTotalBalances() {
        vector <clsBankClient> vClients = GetClientsList();
        double TotalBalance = 0;

        for (clsBankClient Client : vClients)
        {
            TotalBalance += Client.AccountBalance();
        }
       return TotalBalance;
    }

    bool Transfer(double Amount, clsBankClient& DestinationClient, string UserName) {
        if (Amount > AccountBalance() || Amount <= 0)
        {
            return false;
        }

        Withdraw(Amount);
        DestinationClient.Deposit(Amount);
        _RegisterTransferLog(Amount, DestinationClient, UserName);
        return true;
    }

    static vector <stTransferLogRecord> GetTransferLogList() {
        vector <stTransferLogRecord> vRecords;

        fstream MyFile;
        MyFile.open("TransferLog.txt", ios::in);

        if (MyFile.is_open())
        {
            string line;
            while (getline(MyFile, line))
            {
                if (line != "")
                    vRecords.push_back(_ConvertTransferLogLineToRecord(line));
            }
            MyFile.close();
        }
        return vRecords;
    }

};
