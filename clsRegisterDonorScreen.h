#pragma once
#include <iostream>
#include <string>
#include "clsScreen.h"
#include "clsDonor.h"

using namespace std;

static int ReadIntNumber(string ErrorMessage = "Invalid Number, Enter again\n")
{
    int Number;
    while (!(cin >> Number)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << ErrorMessage;
    }
    return Number;
}

static string ReadString()
{
    string  S1 = "";
    getline(cin >> ws, S1);
    return S1;
}

class clsRegisterDonorScreen : protected clsScreen
{
private:
    static void _ReadDonorInfo(clsDonor& Donor)
    {
        string Answer = "";

        cout << "\n\t\t\tEnter Full Name              : ";
        Donor.Name = ReadString();

        cout << "\t\t\tEnter Email                  : ";
        Donor.Mail = ReadString();

        cout << "\t\t\tEnter Password               : ";
        Donor.Password = ReadString();

        cout << "\t\t\tEnter Age                    : ";
        Donor.Age = ReadIntNumber("\n\t\t\tInvalid Age, Enter again     : ");

        cout << "\t\t\tEnter Gender (Male/Female)   : ";
        Donor.Gender = ReadString();

        cout << "\t\t\tEnter Blood Type (e.g. O+)   : ";
        Donor.BloodType = ReadString();

        cout << "\t\t\tDo you suffer from any chronic disease\n";
        cout << "\t\t\t(blood pressure, thyroid, diabetes, cancer, heart, hepatitis)? (Y/N): ";
        Answer = ReadString();
        Donor.HasChronicDiseases = (Answer == "Y" || Answer == "y");

        cout << "\t\t\tOther diseases or medicines (or type 'None'): ";
        Donor.OtherDiseasesOrMedicines = ReadString();

        cout << "\t\t\tDate of latest donation (DD/MM/YYYY or 'Never'): ";
        Donor.LatestDonationDate = ReadString();
    }

public:
    static void ShowRegisterDonorScreen()
    {
        system("cls");
        _DrawScreenHeader("REGISTER NEW DONOR SCREEN");

        string ID = "";
        cout << "\t\t\tPlease Enter Donor ID: ";
        cin >> ID;

        while (clsDonor::IsDonorExist(ID))
        {
            cout << "\n\t\t\t[!] This ID is already used, choose another one: ";
            cin >> ID;
        }

        clsDonor NewDonor = clsDonor::GetAddNewDonorObject(ID);
        _ReadDonorInfo(NewDonor);

        clsDonor::enSaveResult SaveResult = NewDonor.Save();

        switch (SaveResult)
        {
        case clsDonor::enSaveResult::svSucceeded:
        {
            cout << "\n\t\t\t[+] Account Registered Successfully!\n";
            NewDonor.Print();
            break;
        }
        case clsDonor::enSaveResult::svFailEmptyObject:
        {
            cout << "\n\t\t\t[-] Error: Account was not saved because it's Empty!\n";
            break;
        }
        case clsDonor::enSaveResult::svFaildIDExists:
        {
            cout << "\n\t\t\t[-] Error: Account was not saved because ID is used!\n";
            break;
        }
        }
    }
};