#pragma once
#include <iostream>
#include <string>
#include <fstream>
#include <limits>
#include "clsScreen.h"
#include "clsRecipient.h"
#include "clsBloodBag.h"
#include "clsDate.h"
#include "Global.h"

using namespace std;

class clsRequestBloodScreen : protected clsScreen
{
private:
    static int _ReadPositiveInt(string ErrorMessage = "\n\t\t\tInvalid Quantity, Enter a positive number: ")
    {
        int Number;
        while (!(cin >> Number) || Number <= 0)
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << ErrorMessage;
        }
        return Number;
    }

    static void _SaveBloodRequestToFile(clsRecipient& Recipient, string RequestedBloodType,
        int Quantity, string ConfirmedHospital, string RequestDate)
    {
        fstream MyFile;
        MyFile.open("BloodRequests.txt", ios::out | ios::app);

        if (MyFile.is_open())
        {
            string Line = Recipient.ID() + "#//#" +
                Recipient.Name + "#//#" +
                RequestedBloodType + "#//#" +
                to_string(Quantity) + "#//#" +
                ConfirmedHospital + "#//#" +
                RequestDate + "#//#" +
                "Pending";

            MyFile << Line << endl;
            MyFile.close();
        }
    }

public:
    static void ShowRequestBloodScreen()
    {
        system("cls");
        _DrawScreenHeader("REQUEST BLOOD SCREEN");

        if (CurrentRecipient.IsEmpty())
        {
            cout << "\n\t\t\t[-] Error: No recipient is currently logged in!\n";
            return;
        }

        string RequestedBloodType = "";
        cout << "\t\t\tEnter Required Blood Type (Your type is " << CurrentRecipient.BloodType << "): ";
        getline(cin >> ws, RequestedBloodType);

        int AvailableQty = clsBloodBag::GetTotalQuantityForBloodType(RequestedBloodType);
        cout << "\t\t\t[i] Currently Available in Stock for [ " << RequestedBloodType << " ] : "
            << AvailableQty << " Bag(s)\n";

        if (AvailableQty == 0)
        {
            cout << "\n\t\t\t[-] Sorry, this blood type is currently out of stock. Cannot place request.\n";
            return;
        }

        cout << "\n\t\t\tEnter Required Quantity (Bags) : ";
        int RequestedQty = _ReadPositiveInt();

        if (RequestedQty > AvailableQty)
        {
            cout << "\n\t\t\t[-] Requested quantity (" << RequestedQty
                << ") exceeds available stock (" << AvailableQty << ")!\n";
            return;
        }

        string ConfirmedHospital = CurrentRecipient.Hospital;
        char ChangeHospital = 'n';
        cout << "\n\t\t\tRegistered Hospital : [ " << ConfirmedHospital << " ]";
        cout << "\n\t\t\tIs the patient currently at this hospital? (y/n)? ";
        cin >> ChangeHospital;

        if (ChangeHospital == 'n' || ChangeHospital == 'N')
        {
            cout << "\t\t\tEnter Current Hospital Name (where patient is available): ";
            getline(cin >> ws, ConfirmedHospital);
        }

        char ConfirmRequest = 'n';
        cout << "\n\t\t\tConfirm submitting blood request for " << RequestedQty
            << " bag(s) of [ " << RequestedBloodType << " ] to [ " << ConfirmedHospital << " ]? (y/n)? ";
        cin >> ConfirmRequest;

        if (ConfirmRequest == 'y' || ConfirmRequest == 'Y')
        {
            string TodayDate = clsDate::DateToString(clsDate::GetSystemDate());
            _SaveBloodRequestToFile(CurrentRecipient, RequestedBloodType, RequestedQty, ConfirmedHospital, TodayDate);

            cout << "\n\t\t\t==================================================";
            cout << "\n\t\t\t[+] Blood Request Submitted Successfully!";
            cout << "\n\t\t\t    Blood Type   : " << RequestedBloodType;
            cout << "\n\t\t\t    Quantity     : " << RequestedQty << " Bag(s)";
            cout << "\n\t\t\t    Hospital     : " << ConfirmedHospital;
            cout << "\n\t\t\t    Status       : Pending Admin Approval";
            cout << "\n\t\t\t==================================================\n";
        }
        else
        {
            cout << "\n\t\t\t[!] Blood Request Cancelled.\n";
        }
    }
};