#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <fstream>
#include <iomanip>
#include "clsString.h"

using namespace std;

class clsRecipient
{
private:
    enum enMode { eEmptyMode = 0, eUpdateMode = 1, eAddNewMode = 2 };

    enMode _Mode;
    string _ID;
    string _Name;
    string _Mail;
    string _Password;
    short _Age;
    string _Gender;
    string _BloodType;
    string _Hospital;
    string _DoctorOfTheCase;
    bool _MarkForDelete = false;

    static clsRecipient _ConvertRecipientLineToRecord(string Line, string Seperator = "#//#")
    {
        vector<string> vRecipient = clsString::SplitString(Line, Seperator);

        return clsRecipient(
            enMode::eUpdateMode,
            vRecipient[0],
            vRecipient[1],
            vRecipient[2],
            vRecipient[3],
            stoi(vRecipient[4]),
            vRecipient[5],
            vRecipient[6],
            vRecipient[7],   
            vRecipient[8]           
        );
    }

    static string _ConvertRecipientRecordToLine(clsRecipient Recipient, string Seperator = "#//#")
    {
        string s = "";

        s += Recipient.ID() + Seperator;
        s += Recipient.Name + Seperator;
        s += Recipient.Mail + Seperator;
        s += Recipient.Password + Seperator;
        s += to_string(Recipient.Age) + Seperator;
        s += Recipient.Gender + Seperator;
        s += Recipient.BloodType + Seperator;
        s += Recipient.Hospital + Seperator;
        s += Recipient.DoctorOfTheCase;

        return s;
    }

    static bool _MarkRecipientForDelete(string ID, vector<clsRecipient>& vRecipients)
    {
        for (clsRecipient& R : vRecipients)
        {
            if (R.ID() == ID)
            {
                R._MarkForDelete = true;
                return true;
            }
        }
        return false;
    }

    static vector<clsRecipient> _LoadRecipientDataFromFile(string FileName = "Recipients.txt")
    {
        vector<clsRecipient> vRecipients;
        fstream myfile;
        myfile.open(FileName, ios::in);

        if (myfile.is_open())
        {
            string Line;
            while (getline(myfile, Line))
            {
                if (Line != "")
                {
                    clsRecipient Recipient = _ConvertRecipientLineToRecord(Line);
                    vRecipients.push_back(Recipient);
                }
            }
            myfile.close();
        }
        return vRecipients;
    }

    static void _SaveRecipientDataToFile(vector<clsRecipient> vRecipients, string FileName = "Recipients.txt")
    {
        fstream myfile;
        string Line = "";
        myfile.open(FileName, ios::out);

        if (myfile.is_open())
        {
            for (clsRecipient& R : vRecipients)
            {
                if (!R._MarkForDelete)
                {
                    Line = _ConvertRecipientRecordToLine(R);
                    myfile << Line << endl;
                }
            }
            myfile.close();
        }
    }

    void _Update()
    {
        vector<clsRecipient> vRecipients = _LoadRecipientDataFromFile();

        for (clsRecipient& R : vRecipients)
        {
            if (R.ID() == ID())
            {
                R = *this;
                break;
            }
        }
        _SaveRecipientDataToFile(vRecipients);
    }

    void _AddNew()
    {
        _AddDataLineToFile(_ConvertRecipientRecordToLine(*this));
    }

    static void _AddDataLineToFile(string DataLine)
    {
        fstream MyFile;
        MyFile.open("Recipients.txt", ios::out | ios::app);

        if (MyFile.is_open())
        {
            MyFile << DataLine << endl;
            MyFile.close();
        }
    }

    static clsRecipient _GetEmptyRecipientObject()
    {
        return clsRecipient(enMode::eEmptyMode, "", "", "", "", 0, "", "", "", "");
    }

public:
    clsRecipient(enMode Mode, string ID, string Name, string Mail, string Password, short Age,
        string Gender, string BloodType, string Hospital, string DoctorOfTheCase)
    {
        _Mode = Mode;
        _ID = ID;
        _Name = Name;
        _Mail = Mail;
        _Password = Password;
        _Age = Age;
        _Gender = Gender;
        _BloodType = BloodType;
        _Hospital = Hospital;
        _DoctorOfTheCase = DoctorOfTheCase;
    }

    bool IsEmpty()
    {
        return (_Mode == enMode::eEmptyMode);
    }

    string ID() { return _ID; }

    void SetName(string Name) { _Name = Name; }
    string GetName() { return _Name; }
    __declspec(property(get = GetName, put = SetName)) string Name;

    void SetMail(string Mail) { _Mail = Mail; }
    string GetMail() { return _Mail; }
    __declspec(property(get = GetMail, put = SetMail)) string Mail;

    void SetPassword(string Password) { _Password = Password; }
    string GetPassword() { return _Password; }
    __declspec(property(get = GetPassword, put = SetPassword)) string Password;

    void SetAge(short Age) { _Age = Age; }
    short GetAge() { return _Age; }
    __declspec(property(get = GetAge, put = SetAge)) short Age;

    void SetGender(string Gender) { _Gender = Gender; }
    string GetGender() { return _Gender; }
    __declspec(property(get = GetGender, put = SetGender)) string Gender;

    void SetBloodType(string BloodType) { _BloodType = BloodType; }
    string GetBloodType() { return _BloodType; }
    __declspec(property(get = GetBloodType, put = SetBloodType)) string BloodType;

    void SetHospital(string Hospital) { _Hospital = Hospital; }
    string GetHospital() { return _Hospital; }
    __declspec(property(get = GetHospital, put = SetHospital)) string Hospital;

    void SetDoctorOfTheCase(string DoctorOfTheCase) { _DoctorOfTheCase = DoctorOfTheCase; }
    string GetDoctorOfTheCase() { return _DoctorOfTheCase; }
    __declspec(property(get = GetDoctorOfTheCase, put = SetDoctorOfTheCase)) string DoctorOfTheCase;

    void Print()
    {
        cout << "\n\t\t\t==================================================";
        cout << "\n\t\t\t                 RECIPIENT CARD                   ";
        cout << "\n\t\t\t==================================================";
        cout << "\n\t\t\t" << left << setw(22) << "Recipient ID" << ": " << _ID;
        cout << "\n\t\t\t" << left << setw(22) << "Full Name" << ": " << _Name;
        cout << "\n\t\t\t" << left << setw(22) << "Email" << ": " << _Mail;
        cout << "\n\t\t\t" << left << setw(22) << "Password" << ": " << _Password;
        cout << "\n\t\t\t" << left << setw(22) << "Age" << ": " << _Age << " Years";
        cout << "\n\t\t\t" << left << setw(22) << "Gender" << ": " << _Gender;
        cout << "\n\t\t\t" << left << setw(22) << "Blood Type" << ": [ " << _BloodType << " ]";
        cout << "\n\t\t\t" << left << setw(22) << "Hospital" << ": " << _Hospital;
        cout << "\n\t\t\t" << left << setw(22) << "Doctor of Case" << ": " << _DoctorOfTheCase;
        cout << "\n\t\t\t==================================================\n";
    }

    static clsRecipient Find(string ID)
    {
        fstream myfile;
        myfile.open("Recipients.txt", ios::in);

        if (myfile.is_open())
        {
            string Line;
            while (getline(myfile, Line))
            {
                if (Line != "")
                {
                    clsRecipient Recipient = _ConvertRecipientLineToRecord(Line);
                    if (Recipient.ID() == ID)
                    {
                        myfile.close();
                        return Recipient;
                    }
                }
            }
            myfile.close();
        }
        return _GetEmptyRecipientObject();
    }

    static clsRecipient Find(string ID, string Password)
    {
        fstream myfile;
        myfile.open("Recipients.txt", ios::in);

        if (myfile.is_open())
        {
            string Line;
            while (getline(myfile, Line))
            {
                if (Line != "")
                {
                    clsRecipient Recipient = _ConvertRecipientLineToRecord(Line);
                    if (Recipient.ID() == ID && Recipient.Password == Password)
                    {
                        myfile.close();
                        return Recipient;
                    }
                }
            }
            myfile.close();
        }
        return _GetEmptyRecipientObject();
    }

    enum enSaveResult { svFailEmptyObject = 0, svSucceeded = 1, svFaildIDExists = 2 };

    enSaveResult Save()
    {
        switch (_Mode)
        {
        case enMode::eEmptyMode:
            return enSaveResult::svFailEmptyObject;

        case enMode::eUpdateMode:
        {
            _Update();
            return enSaveResult::svSucceeded;
        }

        case enMode::eAddNewMode:
        {
            if (clsRecipient::IsRecipientExist(ID()))
            {
                return enSaveResult::svFaildIDExists;
            }
            else
            {
                _AddNew();
                _Mode = enMode::eUpdateMode;
                return enSaveResult::svSucceeded;
            }
        }
        }
        return enSaveResult::svFailEmptyObject;
    }

    bool Delete()
    {
        vector<clsRecipient> vRecipients = _LoadRecipientDataFromFile();
        _MarkRecipientForDelete(ID(), vRecipients);
        _SaveRecipientDataToFile(vRecipients);
        *this = _GetEmptyRecipientObject();

        return true;
    }

    static bool IsRecipientExist(string ID)
    {
        clsRecipient Recipient = clsRecipient::Find(ID);
        return (!Recipient.IsEmpty());
    }

    static clsRecipient GetAddNewRecipientObject(string ID)
    {
        return clsRecipient(enMode::eAddNewMode, ID, "", "", "", 0, "", "", "", "");
    }

    static vector<clsRecipient> GetRecipientsList()
    {
        return _LoadRecipientDataFromFile();
    }

    static unordered_map<string, clsRecipient> GetRecipientsMap()
    {
        unordered_map<string, clsRecipient> mRecipients;
        vector<clsRecipient> vRecipients = _LoadRecipientDataFromFile();

        for (clsRecipient& R : vRecipients)
        {
            mRecipients.insert({ R.ID(), R });
        }
        return mRecipients;
    }
};