#pragma once
#include <iostream>
#include <string>
#include <limits>
#include "clsScreen.h"
#include "clsRecipient.h"

using namespace std;

class clsRegisterRecipientScreen : protected clsScreen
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
    static void ShowRegisterRecipientScreen()
    {
        system("cls");
        _DrawScreenHeader("REGISTER NEW RECIPIENT SCREEN");

        string ID = "";
        cout << "\t\t\tPlease Enter Recipient ID: ";
        ID = _ReadString();

        while (clsRecipient::IsRecipientExist(ID))
        {
            cout << "\n\t\t\t[!] This ID is already used, choose another one: ";
            ID = _ReadString();
        }

        clsRecipient NewRecipient = clsRecipient::GetAddNewRecipientObject(ID);
        _ReadRecipientInfo(NewRecipient);

        clsRecipient::enSaveResult SaveResult = NewRecipient.Save();

        switch (SaveResult)
        {
        case clsRecipient::enSaveResult::svSucceeded:
        {
            cout << "\n\t\t\t[+] Recipient Account Registered Successfully!\n";
            NewRecipient.Print();
            break;
        }
        case clsRecipient::enSaveResult::svFailEmptyObject:
        {
            cout << "\n\t\t\t[-] Error: Account was not saved because it's Empty!\n";
            break;
        }
        case clsRecipient::enSaveResult::svFaildIDExists:
        {
            cout << "\n\t\t\t[-] Error: Account was not saved because ID is used!\n";
            break;
        }
        }
    }
};