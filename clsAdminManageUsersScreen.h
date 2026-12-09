#pragma once
#include <iostream>
#include <string>
#include <iomanip>
#include "clsScreen.h"
#include "clsDonor.h"
#include "clsRecipient.h"
#include "clsRegisterDonorScreen.h"
#include "clsRegisterRecipientScreen.h"

using namespace std;

class clsAdminManageUsersScreen : protected clsScreen
{
private:
    static string _ReadString()
    {
        string S;
        getline(cin >> ws, S);
        return S;
    }

    static void _DisplayAllDonors()
    {
        system("cls");
        vector<clsDonor> vDonors = clsDonor::GetDonorsList();
        _DrawScreenHeader("ALL DONORS LIST", "(" + to_string(vDonors.size()) + ") Donor(s)");

        cout << "\t========================================================================================\n";
        cout << "\t" << left << setw(12) << "ID"
            << "| " << setw(20) << "Name"
            << "| " << setw(6) << "Age"
            << "| " << setw(8) << "Blood"
            << "| " << setw(10) << "Chronic"
            << "| " << setw(15) << "Last Donation" << endl;
        cout << "\t========================================================================================\n";

        for (clsDonor& D : vDonors)
        {
            cout << "\t" << left << setw(12) << D.ID()
                << "| " << setw(20) << D.Name
                << "| " << setw(6) << D.Age
                << "| " << setw(8) << D.BloodType
                << "| " << setw(10) << (D.HasChronicDiseases ? "Yes" : "No")
                << "| " << setw(15) << D.LatestDonationDate << endl;
        }
        cout << "\t========================================================================================\n";
    }

    static void _UpdateDonorByAdmin()
    {
        cout << "\n\t\t\tEnter Donor ID to Update: ";
        string ID = _ReadString();
        clsDonor D = clsDonor::Find(ID);
        if (D.IsEmpty())
        {
            cout << "\t\t\t[-] Donor not found!\n";
            return;
        }
        D.Print();
        cout << "\t\t\tEnter New Name: "; D.Name = _ReadString();
        cout << "\t\t\tEnter New Blood Type: "; D.BloodType = _ReadString();
        cout << "\t\t\tEnter New Latest Donation Date: "; D.LatestDonationDate = _ReadString();
        D.Save();
        cout << "\n\t\t\t[+] Donor Updated Successfully!\n";
    }

    static void _DeleteDonorByAdmin()
    {
        cout << "\n\t\t\tEnter Donor ID to Delete: ";
        string ID = _ReadString();
        clsDonor D = clsDonor::Find(ID);
        if (D.IsEmpty())
        {
            cout << "\t\t\t[-] Donor not found!\n";
            return;
        }
        if (D.Delete())
            cout << "\n\t\t\t[+] Donor Deleted Successfully!\n";
    }

    static void _DisplayAllRecipients()
    {
        system("cls");
        vector<clsRecipient> vRec = clsRecipient::GetRecipientsList();
        _DrawScreenHeader("ALL RECIPIENTS LIST", "(" + to_string(vRec.size()) + ") Recipient(s)");

        cout << "\t========================================================================================\n";
        cout << "\t" << left << setw(12) << "ID"
            << "| " << setw(20) << "Name"
            << "| " << setw(8) << "Blood"
            << "| " << setw(20) << "Hospital"
            << "| " << setw(18) << "Doctor" << endl;
        cout << "\t========================================================================================\n";

        for (clsRecipient& R : vRec)
        {
            cout << "\t" << left << setw(12) << R.ID()
                << "| " << setw(20) << R.Name
                << "| " << setw(8) << R.BloodType
                << "| " << setw(20) << R.Hospital
                << "| " << setw(18) << R.DoctorOfTheCase << endl;
        }
        cout << "\t========================================================================================\n";
    }

    static void _UpdateRecipientByAdmin()
    {
        cout << "\n\t\t\tEnter Recipient ID to Update: ";
        string ID = _ReadString();
        clsRecipient R = clsRecipient::Find(ID);
        if (R.IsEmpty())
        {
            cout << "\t\t\t[-] Recipient not found!\n";
            return;
        }
        R.Print();
        cout << "\t\t\tEnter New Name: "; R.Name = _ReadString();
        cout << "\t\t\tEnter New Blood Type: "; R.BloodType = _ReadString();
        cout << "\t\t\tEnter New Hospital: "; R.Hospital = _ReadString();
        cout << "\t\t\tEnter New Doctor: "; R.DoctorOfTheCase = _ReadString();
        R.Save();
        cout << "\n\t\t\t[+] Recipient Updated Successfully!\n";
    }

    static void _DeleteRecipientByAdmin()
    {
        cout << "\n\t\t\tEnter Recipient ID to Delete: ";
        string ID = _ReadString();
        clsRecipient R = clsRecipient::Find(ID);
        if (R.IsEmpty())
        {
            cout << "\t\t\t[-] Recipient not found!\n";
            return;
        }
        if (R.Delete())
            cout << "\n\t\t\t[+] Recipient Deleted Successfully!\n";
    }

public:
    static void ShowManageDonorsMenu()
    {
        short Choice = 0;
        do
        {
            system("cls");
            _DrawScreenHeader("ADMIN - MANAGE DONORS");
            cout << "\t\t\t[1] Display All Donors.\n";
            cout << "\t\t\t[2] Insert New Donor.\n";
            cout << "\t\t\t[3] Update Donor Data.\n";
            cout << "\t\t\t[4] Delete Donor.\n";
            cout << "\t\t\t[5] Back.\n";
            cout << "\t\t\tChoose [1-5]: ";
            cin >> Choice;

            switch (Choice)
            {
            case 1: _DisplayAllDonors(); system("pause>0"); break;
            case 2: clsRegisterDonorScreen::ShowRegisterDonorScreen(); system("pause>0"); break;
            case 3: _UpdateDonorByAdmin(); system("pause>0"); break;
            case 4: _DeleteDonorByAdmin(); system("pause>0"); break;
            }
        } while (Choice != 5);
    }

    static void ShowManageRecipientsMenu()
    {
        short Choice = 0;
        do
        {
            system("cls");
            _DrawScreenHeader("ADMIN - MANAGE RECIPIENTS");
            cout << "\t\t\t[1] Display All Recipients.\n";
            cout << "\t\t\t[2] Insert New Recipient.\n";
            cout << "\t\t\t[3] Update Recipient Data.\n";
            cout << "\t\t\t[4] Delete Recipient.\n";
            cout << "\t\t\t[5] Back.\n";
            cout << "\t\t\tChoose [1-5]: ";
            cin >> Choice;

            switch (Choice)
            {
            case 1: _DisplayAllRecipients(); system("pause>0"); break;
            case 2: clsRegisterRecipientScreen::ShowRegisterRecipientScreen(); system("pause>0"); break;
            case 3: _UpdateRecipientByAdmin(); system("pause>0"); break;
            case 4: _DeleteRecipientByAdmin(); system("pause>0"); break;
            }
        } while (Choice != 5);
    }
};