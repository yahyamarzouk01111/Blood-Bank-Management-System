#pragma once
#include <iostream>
#include <string>
#include <fstream>
#include "clsScreen.h"
#include "clsDonor.h"
#include "clsDate.h"
#include "Global.h"

using namespace std;

class clsDonationRequestScreen : protected clsScreen
{
private:
    static bool _HasPassedThreeMonths(string LatestDonationDate)
    {
        if (LatestDonationDate == "Never" || LatestDonationDate == "never" || LatestDonationDate == "")
        {
            return true;
        }

        clsDate LastDate(LatestDonationDate);
        clsDate TodayDate = clsDate::GetSystemDate();

        int DaysDifference = clsDate::GetDifferenceInDays(LastDate, TodayDate);

        return (DaysDifference >= 90);
    }

    static bool _IsSafeDonor(clsDonor& Donor, string& RejectReason)
    {
        if (Donor.Age < 17 || Donor.Age > 60)
        {
            RejectReason = "Age must be between 17 and 60 years old.";
            return false;
        }

        if (!_HasPassedThreeMonths(Donor.LatestDonationDate))
        {
            RejectReason = "Last donation date must be at least 3 months (90 days) before your request.";
            return false;
        }

        if (Donor.HasChronicDiseases)
        {
            RejectReason = "Donor suffers from a chronic disease from the restricted list.";
            return false;
        }

        if (Donor.OtherDiseasesOrMedicines != "None" &&
            Donor.OtherDiseasesOrMedicines != "none" &&
            Donor.OtherDiseasesOrMedicines != "")
        {
            RejectReason = "Donor has other medical conditions or takes medicine (" + Donor.OtherDiseasesOrMedicines + ").";
            return false;
        }

        return true;
    }

    static void _SaveDonationRequestToFile(clsDonor& Donor, string RequestDate)
    {
        fstream MyFile;
        MyFile.open("DonationRequests.txt", ios::out | ios::app);

        if (MyFile.is_open())
        {
            string Line = Donor.ID() + "#//#" +
                Donor.Name + "#//#" +
                Donor.BloodType + "#//#" +
                RequestDate + "#//#" +
                "Pending";

            MyFile << Line << endl;
            MyFile.close();
        }
    }

public:
    static void ShowDonationRequestScreen()
    {
        system("cls");
        _DrawScreenHeader("DONATION REQUEST SCREEN");

        if (CurrentDonor.IsEmpty())
        {
            cout << "\n\t\t\t[-] Error: No donor is currently logged in!\n";
            return;
        }

        cout << "\n\t\t\tDonor Medical Profile:";
        CurrentDonor.Print();

        string RejectReason = "";
        if (!_IsSafeDonor(CurrentDonor, RejectReason))
        {
            cout << "\n\t\t\t==================================================";
            cout << "\n\t\t\t[X] REQUEST REJECTED: NOT A SAFE DONOR!";
            cout << "\n\t\t\tReason: " << RejectReason;
            cout << "\n\t\t\t==================================================\n";
            return;
        }

        char Confirm = 'n';
        cout << "\n\t\t\t[+] Preliminary Check Passed: You meet all safe donor criteria!";
        cout << "\n\t\t\tDo you want to submit this donation request for Admin approval? (y/n)? ";
        cin >> Confirm;

        if (Confirm == 'y' || Confirm == 'Y')
        {
            string TodayDate = clsDate::DateToString(clsDate::GetSystemDate());

            _SaveDonationRequestToFile(CurrentDonor, TodayDate);

            cout << "\n\t\t\t==================================================";
            cout << "\n\t\t\t[+] Donation Request Submitted Successfully!";
            cout << "\n\t\t\t    Blood Type   : " << CurrentDonor.BloodType;
            cout << "\n\t\t\t    Request Date : " << TodayDate;
            cout << "\n\t\t\t    Status       : Pending Admin Validation";
            cout << "\n\t\t\t==================================================\n";
        }
        else
        {
            cout << "\n\t\t\t[!] Donation Request Cancelled.\n";
        }
    }
};