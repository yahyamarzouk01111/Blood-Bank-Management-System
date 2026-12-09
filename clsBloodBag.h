#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <fstream>
#include <iomanip>
#include "clsString.h"
#include "clsDate.h"

using namespace std;

class clsBloodBag
{
private:
    enum enMode { eEmptyMode = 0, eUpdateMode = 1, eAddNewMode = 2 };

    enMode _Mode;
    string _BagID;
    string _BloodType;
    int _Quantity;
    string _ReceivedDate;
    string _ExpiryDate;
    bool _MarkForDelete = false;

    static clsBloodBag _ConvertLineToRecord(string Line, string Seperator = "#//#")
    {
        vector<string> vBag = clsString::SplitString(Line, Seperator);

        return clsBloodBag(
            enMode::eUpdateMode,
            vBag[0],
            vBag[1],
            stoi(vBag[2]),
            vBag[3],    
            vBag[4]   
        );
    }

    static string _ConvertRecordToLine(clsBloodBag Bag, string Seperator = "#//#")
    {
        string s = "";
        s += Bag.BagID() + Seperator;
        s += Bag.BloodType + Seperator;
        s += to_string(Bag.Quantity) + Seperator;
        s += Bag.ReceivedDate + Seperator;
        s += Bag.ExpiryDate;
        return s;
    }

    static bool _MarkForDeleteByID(string BagID, vector<clsBloodBag>& vBags)
    {
        for (clsBloodBag& B : vBags)
        {
            if (B.BagID() == BagID)
            {
                B._MarkForDelete = true;
                return true;
            }
        }
        return false;
    }

    static vector<clsBloodBag> _LoadDataFromFile(string FileName = "BloodStock.txt")
    {
        vector<clsBloodBag> vBags;
        fstream MyFile;
        MyFile.open(FileName, ios::in);

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                if (Line != "")
                {
                    vBags.push_back(_ConvertLineToRecord(Line));
                }
            }
            MyFile.close();
        }
        return vBags;
    }

    static void _SaveDataToFile(vector<clsBloodBag> vBags, string FileName = "BloodStock.txt")
    {
        fstream MyFile;
        MyFile.open(FileName, ios::out);

        if (MyFile.is_open())
        {
            for (clsBloodBag& B : vBags)
            {
                if (!B._MarkForDelete && B.Quantity > 0)
                {
                    MyFile << _ConvertRecordToLine(B) << endl;
                }
            }
            MyFile.close();
        }
    }

    void _Update()
    {
        vector<clsBloodBag> vBags = _LoadDataFromFile();
        for (clsBloodBag& B : vBags)
        {
            if (B.BagID() == BagID())
            {
                B = *this;
                break;
            }
        }
        _SaveDataToFile(vBags);
    }

    void _AddNew()
    {
        fstream MyFile;
        MyFile.open("BloodStock.txt", ios::out | ios::app);
        if (MyFile.is_open())
        {
            MyFile << _ConvertRecordToLine(*this) << endl;
            MyFile.close();
        }
    }

    static clsBloodBag _GetEmptyObject()
    {
        return clsBloodBag(enMode::eEmptyMode, "", "", 0, "", "");
    }

public:
    clsBloodBag(enMode Mode, string BagID, string BloodType, int Quantity, string ReceivedDate, string ExpiryDate)
    {
        _Mode = Mode;
        _BagID = BagID;
        _BloodType = BloodType;
        _Quantity = Quantity;
        _ReceivedDate = ReceivedDate;
        _ExpiryDate = ExpiryDate;
    }

    bool IsEmpty() { return (_Mode == enMode::eEmptyMode); }
    string BagID() { return _BagID; }

    void SetBloodType(string BloodType) { _BloodType = BloodType; }
    string GetBloodType() { return _BloodType; }
    __declspec(property(get = GetBloodType, put = SetBloodType)) string BloodType;

    void SetQuantity(int Quantity) { _Quantity = Quantity; }
    int GetQuantity() { return _Quantity; }
    __declspec(property(get = GetQuantity, put = SetQuantity)) int Quantity;

    void SetReceivedDate(string ReceivedDate) { _ReceivedDate = ReceivedDate; }
    string GetReceivedDate() { return _ReceivedDate; }
    __declspec(property(get = GetReceivedDate, put = SetReceivedDate)) string ReceivedDate;

    void SetExpiryDate(string ExpiryDate) { _ExpiryDate = ExpiryDate; }
    string GetExpiryDate() { return _ExpiryDate; }
    __declspec(property(get = GetExpiryDate, put = SetExpiryDate)) string ExpiryDate;

    static clsBloodBag Find(string BagID)
    {
        vector<clsBloodBag> vBags = _LoadDataFromFile();
        for (clsBloodBag& B : vBags)
        {
            if (B.BagID() == BagID)
                return B;
        }
        return _GetEmptyObject();
    }

    static bool IsBagExist(string BagID)
    {
        return (!Find(BagID).IsEmpty());
    }

    static clsBloodBag GetAddNewBagObject(string BagID)
    {
        return clsBloodBag(enMode::eAddNewMode, BagID, "", 0, "", "");
    }

    enum enSaveResult { svFailEmptyObject = 0, svSucceeded = 1, svFaildIDExists = 2 };

    enSaveResult Save()
    {
        switch (_Mode)
        {
        case enMode::eEmptyMode:
            return enSaveResult::svFailEmptyObject;

        case enMode::eUpdateMode:
            _Update();
            return enSaveResult::svSucceeded;

        case enMode::eAddNewMode:
            if (IsBagExist(_BagID))
                return enSaveResult::svFaildIDExists;

            _AddNew();
            _Mode = enMode::eUpdateMode;
            return enSaveResult::svSucceeded;
        }
        return enSaveResult::svFailEmptyObject;
    }

    bool Delete()
    {
        vector<clsBloodBag> vBags = _LoadDataFromFile();
        _MarkForDeleteByID(_BagID, vBags);
        _SaveDataToFile(vBags);
        *this = _GetEmptyObject();
        return true;
    }

    static vector<clsBloodBag> GetBloodStockList()
    {
        return _LoadDataFromFile();
    }

    // هيكل بيانات map لحساب إجمالي الكمية المتاحة لكل فصيلة دم
    static map<string, int> GetAvailableQuantitiesByType()
    {
        map<string, int> StockSummary;
        vector<clsBloodBag> vBags = _LoadDataFromFile();

        for (clsBloodBag& B : vBags)
        {
            StockSummary[B.BloodType] += B.Quantity;
        }
        return StockSummary;
    }

    static int GetTotalQuantityForBloodType(string BloodType)
    {
        map<string, int> StockSummary = GetAvailableQuantitiesByType();
        return StockSummary[BloodType];
    }

    static bool ConsumeBloodQuantity(string BloodType, int NeededQuantity)
    {
        if (GetTotalQuantityForBloodType(BloodType) < NeededQuantity)
            return false;

        vector<clsBloodBag> vBags = _LoadDataFromFile();
        int RemainingToDeduct = NeededQuantity;

        for (clsBloodBag& B : vBags)
        {
            if (B.BloodType == BloodType && RemainingToDeduct > 0)
            {
                if (B.Quantity <= RemainingToDeduct)
                {
                    RemainingToDeduct -= B.Quantity;
                    B.Quantity = 0;
                    B._MarkForDelete = true;
                }
                else
                {
                    B.Quantity -= RemainingToDeduct;
                    RemainingToDeduct = 0;
                }
            }
        }
        _SaveDataToFile(vBags);
        return true;
    }

    static vector<string> GetCompatibleDonorTypes(string RecipientBloodType)
    {
        static map<string, vector<string>> CompatibilityMap = {
            { "O-",  { "O-" } },
            { "O+",  { "O+", "O-" } },
            { "A-",  { "A-", "O-" } },
            { "A+",  { "A+", "A-", "O+", "O-" } },
            { "B-",  { "B-", "O-" } },
            { "B+",  { "B+", "B-", "O+", "O-" } },
            { "AB-", { "AB-", "A-", "B-", "O-" } },
            { "AB+", { "AB+", "AB-", "A+", "A-", "B+", "B-", "O+", "O-" } }
        };

        if (CompatibilityMap.find(RecipientBloodType) != CompatibilityMap.end())
        {
            return CompatibilityMap[RecipientBloodType];
        }
        return { RecipientBloodType };
    }
};