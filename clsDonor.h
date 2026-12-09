#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <iomanip>
#include "clsString.h"

using namespace std;

class clsDonor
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
    bool _HasChronicDiseases;
    string _OtherDiseasesOrMedicines;
    string _LatestDonationDate;
    bool _MarkForDelete = false;

    static clsDonor _ConvertDonorLineToRecord(string Line, string Seperator = "#//#")
    {
        vector<string> vDonor = clsString::SplitString(Line, Seperator);

        return clsDonor(
            enMode::eUpdateMode,
            vDonor[0],                  // ID
            vDonor[1],                  // Name
            vDonor[2],                  // Mail
            vDonor[3],                  // Password
            stoi(vDonor[4]),            // Age
            vDonor[5],                  // Gender
            vDonor[6],                  // BloodType
            (vDonor[7] == "1"),         // HasChronicDiseases
            vDonor[8],                  // OtherDiseasesOrMedicines
            vDonor[9]                   // LatestDonationDate
        );
    }

    static string _ConvertDonorRecordToLine(clsDonor Donor, string Seperator = "#//#")
    {
        string s = "";

        s += Donor.ID() + Seperator;
        s += Donor.Name + Seperator;
        s += Donor.Mail + Seperator;
        s += Donor.Password + Seperator;
        s += to_string(Donor.Age) + Seperator;
        s += Donor.Gender + Seperator;
        s += Donor.BloodType + Seperator;
        s += (Donor.HasChronicDiseases ? "1" : "0") + Seperator;
        s += Donor.OtherDiseasesOrMedicines + Seperator;
        s += Donor.LatestDonationDate;

        return s;
    }

    static bool _MarkDonorForDelete(string ID, vector<clsDonor>& vDonors)
    {
        for (clsDonor& D : vDonors)
        {
            if (D.ID() == ID)
            {
                D._MarkForDelete = true;
                return true;
            }
        }
        return false;
    }

    static vector<clsDonor> _LoadDonorDataFromFile(string FileName = "Donors.txt")
    {
        vector<clsDonor> vDonors;
        fstream myfile;
        myfile.open(FileName, ios::in);

        if (myfile.is_open())
        {
            string Line;
            while (getline(myfile, Line))
            {
                clsDonor Donor = _ConvertDonorLineToRecord(Line);
                vDonors.push_back(Donor);
            }
            myfile.close();
        }
        return vDonors;
    }

    static void _SaveDonorDataToFile(vector<clsDonor> vDonors, string FileName = "Donors.txt")
    {
        fstream myfile;
        string Line = "";
        myfile.open(FileName, ios::out);

        if (myfile.is_open())
        {
            for (clsDonor& D : vDonors)
            {
                if (!D._MarkForDelete)
                {
                    Line = _ConvertDonorRecordToLine(D);
                    myfile << Line << endl;
                }
            }
            myfile.close();
        }
    }

    void _Update()
    {
        vector<clsDonor> vDonors = _LoadDonorDataFromFile();

        for (clsDonor& D : vDonors)
        {
            if (D.ID() == ID())
            {
                D = *this;
                break;
            }
        }
        _SaveDonorDataToFile(vDonors);
    }

    void _AddNew()
    {
        _AddDataLineToFile(_ConvertDonorRecordToLine(*this));
    }

    static void _AddDataLineToFile(string DataLine)
    {
        fstream MyFile;
        MyFile.open("Donors.txt", ios::out | ios::app);

        if (MyFile.is_open())
        {
            MyFile << DataLine << endl;
            MyFile.close();
        }
    }

    static clsDonor _GetEmptyDonorObject()
    {
        return clsDonor(enMode::eEmptyMode, "", "", "", "", 0, "", "", false, "", "");
    }

public:
    clsDonor(enMode Mode, string ID, string Name, string Mail, string Password, short Age,
        string Gender, string BloodType, bool HasChronicDiseases,
        string OtherDiseasesOrMedicines, string LatestDonationDate)
    {
        _Mode = Mode;
        _ID = ID;
        _Name = Name;
        _Mail = Mail;
        _Password = Password;
        _Age = Age;
        _Gender = Gender;
        _BloodType = BloodType;
        _HasChronicDiseases = HasChronicDiseases;
        _OtherDiseasesOrMedicines = OtherDiseasesOrMedicines;
        _LatestDonationDate = LatestDonationDate;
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

    void SetHasChronicDiseases(bool HasChronicDiseases) { _HasChronicDiseases = HasChronicDiseases; }
    bool GetHasChronicDiseases() { return _HasChronicDiseases; }
    __declspec(property(get = GetHasChronicDiseases, put = SetHasChronicDiseases)) bool HasChronicDiseases;

    void SetOtherDiseasesOrMedicines(string OtherDiseasesOrMedicines) { _OtherDiseasesOrMedicines = OtherDiseasesOrMedicines; }
    string GetOtherDiseasesOrMedicines() { return _OtherDiseasesOrMedicines; }
    __declspec(property(get = GetOtherDiseasesOrMedicines, put = SetOtherDiseasesOrMedicines)) string OtherDiseasesOrMedicines;

    void SetLatestDonationDate(string LatestDonationDate) { _LatestDonationDate = LatestDonationDate; }
    string GetLatestDonationDate() { return _LatestDonationDate; }
    __declspec(property(get = GetLatestDonationDate, put = SetLatestDonationDate)) string LatestDonationDate;

    void Print()
    {
        cout << "\n\t\t\t==================================================";
        cout << "\n\t\t\t                   DONOR CARD                     ";
        cout << "\n\t\t\t==================================================";
        cout << "\n\t\t\t" << left << setw(22) << "Donor ID" << ": " << _ID;
        cout << "\n\t\t\t" << left << setw(22) << "Full Name" << ": " << _Name;
        cout << "\n\t\t\t" << left << setw(22) << "Email" << ": " << _Mail;
        cout << "\n\t\t\t" << left << setw(22) << "Password" << ": " << _Password;
        cout << "\n\t\t\t" << left << setw(22) << "Age" << ": " << _Age << " Years";
        cout << "\n\t\t\t" << left << setw(22) << "Gender" << ": " << _Gender;
        cout << "\n\t\t\t" << left << setw(22) << "Blood Type" << ": [ " << _BloodType << " ]";
        cout << "\n\t\t\t" << left << setw(22) << "Chronic Diseases" << ": " << (_HasChronicDiseases ? "Yes" : "No");
        cout << "\n\t\t\t" << left << setw(22) << "Other Meds/Diseases" << ": " << _OtherDiseasesOrMedicines;
        cout << "\n\t\t\t" << left << setw(22) << "Latest Donation" << ": " << _LatestDonationDate;
        cout << "\n\t\t\t==================================================\n";
    }

    static clsDonor Find(string ID)
    {
        fstream myfile;
        myfile.open("Donors.txt", ios::in);

        if (myfile.is_open())
        {
            string Line;
            while (getline(myfile, Line))
            {
                clsDonor Donor = _ConvertDonorLineToRecord(Line);
                if (Donor.ID() == ID)
                {
                    myfile.close();
                    return Donor;
                }
            }
            myfile.close();
        }
        return _GetEmptyDonorObject();
    }

    static clsDonor Find(string ID, string Password)
    {
        fstream myfile;
        myfile.open("Donors.txt", ios::in);

        if (myfile.is_open())
        {
            string Line;
            while (getline(myfile, Line))
            {
                clsDonor Donor = _ConvertDonorLineToRecord(Line);
                if (Donor.ID() == ID && Donor.Password == Password)
                {
                    myfile.close();
                    return Donor;
                }
            }
            myfile.close();
        }
        return _GetEmptyDonorObject();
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
            if (clsDonor::IsDonorExist(ID()))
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
        vector<clsDonor> vDonors = _LoadDonorDataFromFile();
        _MarkDonorForDelete(ID(), vDonors);
        _SaveDonorDataToFile(vDonors);
        *this = _GetEmptyDonorObject();

        return true;
    }

    static bool IsDonorExist(string ID)
    {
        clsDonor Donor = clsDonor::Find(ID);
        return (!Donor.IsEmpty());
    }

    static clsDonor GetAddNewDonorObject(string ID)
    {
        return clsDonor(enMode::eAddNewMode, ID, "", "", "", 0, "", "", false, "", "");
    }

    static vector<clsDonor> GetDonorsList()
    {
        return _LoadDonorDataFromFile();
    }
};