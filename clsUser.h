#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <fstream>

#include "clsPerson.h"
#include "clsString.h"
#include "clsUtil.h"

using namespace std;

class clsUser : public  clsPerson
{
public:
    struct stLoginRegisterRecord
    {
        string DateTime;
        string UserName;
        string Password;
        int Permissions;
    };

private:
    enum enMode {EmptyMode = 0, UpdateMode = 1, AddNewMode = 2};
    enMode _Mode;
    string _UserName;
    string _Password;
    int _Permissions;

    bool _MarkedForDelete = false;

    static stLoginRegisterRecord _ConvertLoginRegisterLineToRecord(string Line, string seperator = "#//#") {
        stLoginRegisterRecord LoginRegisterRecord;
        vector <string> LoginRegisterDataLine = clsString::Split(Line, seperator);
    
        LoginRegisterRecord.DateTime = LoginRegisterDataLine[0];
        LoginRegisterRecord.UserName = LoginRegisterDataLine[1];
        LoginRegisterRecord.Password = clsUtil::DecryptText(LoginRegisterDataLine[2]);
        LoginRegisterRecord.Permissions = stoi(LoginRegisterDataLine[3]);

        return LoginRegisterRecord;
    }

    string _PrepareLogInRecord(string seperator = "#//#") {
        string LoginRecord = "";

        LoginRecord += clsDate::GetSystemDateTimeString() + seperator;
        LoginRecord += UserName() + seperator;
        // Here Encryption Is
        LoginRecord += clsUtil::EncryptText(Password())  + seperator;
        LoginRecord += to_string(Permissions());
    
        return LoginRecord;
    }

    static clsUser _ConvertLineToUserObject(string Line, string seperator = "#//#") {
        vector <string> vUserData = clsString::Split(Line, seperator);
    
        return clsUser(enMode::UpdateMode, vUserData[0], vUserData[1], vUserData[2],
            vUserData[3], vUserData[4], clsUtil::DecryptText(vUserData[5]), stoi(vUserData[6]));
    }

    static string _ConvertUserObjectToLine(clsUser User, string seperator = "#//#") {
        string UserObject = "";

        UserObject += User.FirstName() + seperator;
        UserObject += User.LastName() + seperator;
        UserObject += User.Email() + seperator;
        UserObject += User.Phone() + seperator;
        UserObject += User._UserName + seperator;
        // Here the Encryption
        UserObject += clsUtil::EncryptText(User._Password) + seperator;
        UserObject += to_string(User._Permissions);
    
        return UserObject;
    }

    static clsUser _GetEmptyUserObject() {
        return clsUser(enMode::EmptyMode, "", "", "", "", "", "", 0);
    }

    static vector <clsUser> _LoadUsersDataFromFile() {
        vector <clsUser> vUsers;

        fstream MyFile;
        MyFile.open("Users.txt", ios::in);
    
        if (MyFile.is_open())
        {
            string line;
            while (getline(MyFile, line))
            {
                if (line != "")
                {
                    clsUser User = _ConvertLineToUserObject(line);
                    vUsers.push_back(User);
                }
            }
            MyFile.close();
        }
        
        return vUsers;
    }

    static void _SaveUsersDataToFile(vector <clsUser> vUsers) {
        fstream MyFile;
        MyFile.open("Users.txt", ios::out);
    
        string DataLine;
        if (MyFile.is_open())
        {
            for (clsUser U : vUsers)
            {
                if (U._MarkedForDelete == false)
                {
                    DataLine = _ConvertUserObjectToLine(U);
                    MyFile << DataLine << endl;
                }
            }
            MyFile.close();
        }
    }

    void _AddDataLineToFile(string stDataLine) {
        fstream MyFile;
    
        MyFile.open("Users.txt", ios::out | ios::app);
    
        if (MyFile.is_open())
        {
            cout << endl;
            MyFile << stDataLine << endl;
            MyFile.close();
        }
    }

    void _Update() {
        vector <clsUser> _vUser;
        _vUser = _LoadUsersDataFromFile();

        for (clsUser &U : _vUser)
        {
            if (U.UserName() == UserName())
            {
                // هنا الاداة بتحفظ المعلومات الجديدة تاعت العميل كعنوان وبتحطه للعميل كمعلومات جديدة عنه
                U = *this;
                break;
            }
        }

        _SaveUsersDataToFile(_vUser);
    }

    void _AddNew() {
        _AddDataLineToFile(_ConvertUserObjectToLine(*this));
    }

public:

    enum enPermissions {eAll = -1, pListClients = 1, pAddNewClient = 2, pDeleteClient = 4,
    pUpdateClients = 8, pFindClient = 16, pTranactions = 32, pManageUsers = 64, pShowLogInRegister = 128};   
    
    clsUser(enMode Mode, string FirstName, string LastName, string Email, string Phone,
    string UserName, string Password, int Permissions)
    : clsPerson(FirstName, LastName, Email, Phone) {
        _Mode = Mode;
        _UserName = UserName;
        _Password = Password;
        _Permissions = Permissions;
    };

    bool IsEmpty() {
        return (_Mode == enMode::EmptyMode);
    }

    bool MarkedForDelete() {
        return _MarkedForDelete;
    }

    void SetUserName(string UserName) {
        _UserName = UserName;
    }
    string UserName() {
        return _UserName;
    }

    void SetPassword(string Password) {
        _Password = Password;
    }
    string Password() {
        return _Password;
    }

    void SetPermissions(int Permissions) {
        _Permissions = Permissions;
    }
    int Permissions() {
        return _Permissions;
    }

    static clsUser Find(string UserName) {
        fstream MyFile;
        MyFile.open("Users.txt", ios::in);

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                if (Line == "")
                continue;

                clsUser User = _ConvertLineToUserObject(Line);
                if (User.UserName() == UserName)
                {
                    MyFile.close();
                    return User;
                }
            }
            MyFile.close();
        }
        return _GetEmptyUserObject();
    }

    static clsUser Find(string UserName, string Password) {
        fstream MyFile;
        MyFile.open("Users.txt", ios::in);

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                if (Line == "")
                continue;
                
                clsUser User = _ConvertLineToUserObject(Line);
                if (User.UserName() == UserName && User.Password() == Password)
                {
                    MyFile.close();
                    return User;
                }
            }
            MyFile.close();
        }
        return _GetEmptyUserObject();
    }

    enum enSaveResults {svFaildEmptyObject = 0, svSucceeded = 1, svFaildUserExists = 2};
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
                if (clsUser::IsUserExist(_UserName))
                {
                    return enSaveResults::svFaildUserExists;
                } else
                {
                    _AddNew();
                    _Mode = enMode::UpdateMode;
                    return enSaveResults::svSucceeded;
                }
            }
            default:
            {
                return enSaveResults::svFaildEmptyObject;
            }
        }
   }

    static bool IsUserExist(string UserName) {
        clsUser User = Find(UserName);
        return (!User.IsEmpty());
    }

    bool Delete() {
        vector <clsUser> _vUsers;
        _vUsers = _LoadUsersDataFromFile();

        for (clsUser &U : _vUsers)
        {
            if (U.UserName() == _UserName)
            {
                U._MarkedForDelete = true;
                break;
            }
        }

        _SaveUsersDataToFile(_vUsers);

        *this = _GetEmptyUserObject();
        return true;
    }

    static clsUser GetAddNewUserObject(string UserName) {
        return clsUser(enMode::AddNewMode, "", "", "", "", UserName, "", 0);
    }

    static vector <clsUser> GetUsersList() {
        return _LoadUsersDataFromFile();
    }

    bool CheckAccessPermission(enPermissions Permission)
    {    
        if (this->Permissions() == enPermissions::eAll)
            return true;
    
        if ((Permission & this->Permissions()) == Permission)
            return true;
        else
            return false;
    }  
    
    void RegisterLogIn() {
        string stDataLine = _PrepareLogInRecord();

        fstream MyFile;
        MyFile.open("LoginRegister.txt", ios::out | ios::app);

        if (MyFile.is_open())
        {
            MyFile << stDataLine << endl;
            MyFile.close();
        }
    }

    static vector <stLoginRegisterRecord> GetLoginRegiterList() {
        vector <stLoginRegisterRecord> vLoginRegisterRecord;

        fstream MyFile;
        MyFile.open("LoginRegister.txt", ios::in);
    
        if (MyFile.is_open())
        {
            string line;
            stLoginRegisterRecord LoginRegisterRecord;
            while (getline(MyFile, line))
            {
                LoginRegisterRecord = _ConvertLoginRegisterLineToRecord(line);
                vLoginRegisterRecord.push_back(LoginRegisterRecord);
            }
            MyFile.close();
        }
        
        return vLoginRegisterRecord;
    }

};