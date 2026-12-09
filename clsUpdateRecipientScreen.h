#pragma once
#include <iostream>
#include <string>
#include <limits>
#include "clsScreen.h"
#include "clsRecipient.h"
#include "Global.h"

using namespace std;

class clsUpdateRecipientScreen : protected clsScreen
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

    static void _ReadRecipientInfo(clsRecipient& Recipient)
    {
        cout << "\n\t\t\tEnter Full Name              : ";
        Recipient.Name = _ReadString();

        cout << "\t\t\tEnter Email                  : ";
        Recipient.Mail = _ReadString();

        cout << "\t\t\tEnter Password               : ";
        Recipient.Password = _ReadString();

        cout << "\t\t\tEnter Age                    : ";
        Recipient.Age = _ReadIntNumber("\n\t\t\tInvalid Age, Enter again     : ");

        cout << "\t\t\tEnter Gender (Male/Female)   : ";
        Recipient.Gender = _ReadString();

        cout << "\t\t\tEnter Blood Type (e.g. O+)   : ";
        Recipient.BloodType = _ReadString();

        cout << "\t\t\tEnter Hospital Name          : ";
        Recipient.Hospital = _ReadString();

        cout << "\t\t\tEnter Doctor of the Case     : ";
        Recipient.DoctorOfTheCase = _ReadString();
    }

public:
    static void ShowUpdateRecipientScreen()
    {
        system("cls");
        _DrawScreenHeader("UPDATE RECIPIENT DATA SCREEN");

        if (CurrentRecipient.IsEmpty())
        {
            cout << "\n\t\t\t[-] Error: No recipient is currently logged in!\n";
            return;
        }

        cout << "\n\t\t\tCurrent Recipient Info:";
        CurrentRecipient.Print();

        char Confirm = 'n';
        cout << "\n\t\t\tAre you sure you want to update your data? (y/n)? ";
        cin >> Confirm;

        if (Confirm == 'y' || Confirm == 'Y')
        {
            cout << "\n\t\t\t--------------------------------------------------";
            cout << "\n\t\t\t             Update Recipient Info:";
            cout << "\n\t\t\t--------------------------------------------------\n";

            _ReadRecipientInfo(CurrentRecipient);

            clsRecipient::enSaveResult SaveResult = CurrentRecipient.Save();

            if (SaveResult == clsRecipient::enSaveResult::svSucceeded)
            {
                cout << "\n\t\t\t[+] Account Updated Successfully!\n";
                CurrentRecipient.Print();
            }
            else
            {
                cout << "\n\t\t\t[-] Error: Account was not saved!\n";
            }
        }
        else
        {
            cout << "\n\t\t\t[!] Update Cancelled.\n";
        }
    }
};