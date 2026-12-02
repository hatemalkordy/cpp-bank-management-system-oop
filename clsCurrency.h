#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <fstream>

#include "clsString.h"
#include "clsUtil.h"

using namespace std;

class clsCurrency
{
private:

    enum enMode {EmptyMode = 0, UpdateMode = 1};
    enMode _Mode;

    string _Country;
    string _CurrencyCode;
    string _CurrencyName;
    float _Rate;

    static clsCurrency _GetEmptyCurrencyObject() {
        return clsCurrency(enMode::EmptyMode, "", "", "", 0);
    }

    static clsCurrency _ConvertLineToCurrencyObject(string Line, string seperator = "#//#") {
        vector <string> vCurrencyData = clsString::Split(Line, seperator);
    
        return clsCurrency(enMode::UpdateMode, vCurrencyData[0], vCurrencyData[1],
            vCurrencyData[2], stod(vCurrencyData[3]));
    }

    static string _ConvertCurrencyObjectToLine(clsCurrency Currency, string seperator = "#//#") {
        string CurrencyObject = "";

        CurrencyObject += Currency.GetCountry() + seperator;
        CurrencyObject += Currency.GetCurrencyCode() + seperator;
        CurrencyObject += Currency.GetCurrencyName() + seperator;
        CurrencyObject += to_string(Currency.GetRate());
    
        return CurrencyObject;
    }

    static vector <clsCurrency> _LoadCurrencyDataFromFile() {
        vector <clsCurrency> _vCurrencys;

        fstream MyFile;
        MyFile.open("Currencies.txt", ios::in);
    
        if (MyFile.is_open())
        {
            string line;
            while (getline(MyFile, line))
            {
                if (line != "")
                {
                    clsCurrency Currency = _ConvertLineToCurrencyObject(line);
                    _vCurrencys.push_back(Currency);
                }
            }
            MyFile.close();
        }
        
        return _vCurrencys;
    }

    static void _SaveCurrencyDataToFile(vector <clsCurrency> _vCurrencys) {
        fstream MyFile;
        MyFile.open("Currencies.txt", ios::out);
    
        string DataLine;
        if (MyFile.is_open())
        {
            for (clsCurrency C : _vCurrencys)
            {
                DataLine = _ConvertCurrencyObjectToLine(C);
                MyFile << DataLine << endl;
            }
            MyFile.close();
        }
    }

    void _Update() {
        vector <clsCurrency> _vCurrencys = _LoadCurrencyDataFromFile();

        for (clsCurrency &C : _vCurrencys)
        {
            if (C.GetCurrencyCode() == GetCurrencyCode())
            {
                C = *this;
                break;
            }
        }

        _SaveCurrencyDataToFile(_vCurrencys);
    }


public:

    clsCurrency(enMode Mode, string Country, string CurrencyCode, string CurrencyName, float Rate) {
        _Mode = Mode;
        _Country = Country;
        _CurrencyCode = CurrencyCode;
        _CurrencyName = CurrencyName;
        _Rate = Rate;
    }

    bool IsEmpty() {
        return (_Mode == enMode::EmptyMode);
    }

    string GetCountry() {
        return _Country;
    }

    string GetCurrencyCode() {
        return _CurrencyCode;
    }

    string GetCurrencyName() {
        return _CurrencyName;
    }

    void UpdateRate(float NewRate) {
        _Rate = NewRate;
        _Update();
    }
    float GetRate() {
        return _Rate;
    }

    static clsCurrency FindByCode(string CurrencyCode) {
        CurrencyCode = clsString::UpperAllString(CurrencyCode);

        fstream MyFile;
        MyFile.open("Currencies.txt", ios::in);
    
        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                if (Line == "")
                    continue;
    
                clsCurrency Currency = _ConvertLineToCurrencyObject(Line);
                if (Currency.GetCurrencyCode() == CurrencyCode)
                {
                    MyFile.close();
                    return Currency;
                }
            }
            MyFile.close();
        }
        return _GetEmptyCurrencyObject();
    }

    static clsCurrency FindByCountry(string Country) {
        Country = clsString::UpperAllString(Country);

        fstream MyFile;
        MyFile.open("Currencies.txt", ios::in);
    
        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                if (Line == "")
                    continue;
    
                clsCurrency Currency = _ConvertLineToCurrencyObject(Line);
                if (clsString::UpperAllString(Currency.GetCountry()) == Country)
                {
                    MyFile.close();
                    return Currency;
                }
            }
            MyFile.close();
        }
        return _GetEmptyCurrencyObject();
    }

    static bool IsCurrencyExist(string CurrencyCode) {
        clsCurrency C1 = FindByCode(CurrencyCode);   
        return (!C1.IsEmpty());  
    }

    static vector <clsCurrency> GetCurrenciesList() {
        return _LoadCurrencyDataFromFile(); 
    }

    float ConvertToUSD(float Amount) {
        return (float)(Amount / GetRate());
    }

    float ConvertToOtherCurrency(float Amount, clsCurrency Currency2) {
        float AmountInUSD = ConvertToUSD(Amount);

        if (Currency2.GetCurrencyCode() == "USD")
        {
            return AmountInUSD;
        }

        return (float)(AmountInUSD * Currency2.GetRate());
    }

};