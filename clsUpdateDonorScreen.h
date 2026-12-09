#pragma once
#include <iostream>
#include <string>
#include <limits>
#include "clsScreen.h"
#include "clsDonor.h"
#include "Global.h"

using namespace std;

class clsUpdateDonorScreen : protected clsScreen
{
private:
    static string _ReadString()
    {
        string S1 = "";
        getline(cin >> ws, S1);
        return S1;
    }

    static int _ReadIntNumber(string ErrorMessage = "\n\t\t\tInvalid Number, Enter again: ")
    {
        int Number;
        while (!(cin >> Number))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << ErrorMessage;
        }
        return Number;
    }

    static void _ReadDonorInfo(clsDonor& Donor)
    {
        string Answer = "";

        cout << "\n\t\t\tEnter Full Name              : ";
        Donor.Name = _ReadString();

        cout << "\t\t\tEnter Email                  : ";
        Donor.Mail = _ReadString();

        cout << "\t\t\tEnter Password               : ";
        Donor.Password = _ReadString();

        cout << "\t\t\tEnter Age                    : ";
        Donor.Age = _ReadIntNumber("\n\t\t\tInvalid Age, Enter again     : ");

        cout << "\t\t\tEnter Gender (Male/Female)   : ";
        Donor.Gender = _ReadString();

        cout << "\t\t\tEnter Blood Type (e.g. O+)   : ";
        Donor.BloodType = _ReadString();

        cout << "\t\t\tDo you suffer from any chronic disease\n";
        cout << "\t\t\t(blood pressure, thyroid, diabetes, cancer, heart, hepatitis)? (Y/N): ";
        Answer = _ReadString();
        Donor.HasChronicDiseases = (Answer == "Y" || Answer == "y");

        cout << "\t\t\tOther diseases or medicines (or type 'None'): ";
        Donor.OtherDiseasesOrMedicines = _ReadString();

        cout << "\t\t\tDate of latest donation (DD/MM/YYYY or 'Never'): ";
        Donor.LatestDonationDate = _ReadString();
    }

public:
    static void ShowUpdateDonorScreen()
    {
        system("cls");
        _DrawScreenHeader("UPDATE DONOR DATA SCREEN");

        if (CurrentDonor.IsEmpty())
        {
            cout << "\n\t\t\t[-] Error: No donor is currently logged in!\n";
            return;
        }

        cout << "\n\t\t\tCurrent Donor Info:";
        CurrentDonor.Print();

        char Confirm = 'n';
        cout << "\n\t\t\tAre you sure you want to update your data? (y/n)? ";
        cin >> Confirm;

        if (Confirm == 'y' || Confirm == 'Y')
        {
            cout << "\n\t\t\t--------------------------------------------------";
            cout << "\n\t\t\t               Update Donor Info:";
            cout << "\n\t\t\t--------------------------------------------------\n";

            _ReadDonorInfo(CurrentDonor);

            clsDonor::enSaveResult SaveResult = CurrentDonor.Save();

            switch (SaveResult)
            {
            case clsDonor::enSaveResult::svSucceeded:
            {
                cout << "\n\t\t\t[+] Account Updated Successfully!\n";
                CurrentDonor.Print();
                break;
            }
            case clsDonor::enSaveResult::svFailEmptyObject:
            {
                cout << "\n\t\t\t[-] Error: Account was not saved because it's Empty!\n";
                break;
            }
            default:
                break;
            }
        }
        else
        {
            cout << "\n\t\t\t[!] Update Cancelled.\n";
        }
    }
};