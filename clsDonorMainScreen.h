#pragma once
#include <iostream>
#include <iomanip>
#include <limits>
#include "clsScreen.h"
#include "Global.h"
#include "clsDonationRequestScreen.h"
#include "clsUpdateDonorScreen.h"
#include "clsDeleteDonorScreen.h"

using namespace std;

class clsDonorMainScreen : protected clsScreen
{
private:
    enum enDonorMainMenuOptions
    {
        eDonationRequest = 1,
        eUpdateData = 2,
        eDeleteAccount = 3,
        eLogout = 4
    };

    static short _ReadDonorMainMenuOption()
    {
        cout << setw(24) << left << "" << "Choose what do you want to do? [1 to 4]? ";
        short Choice = 0;
        while (!(cin >> Choice) || Choice < 1 || Choice > 4)
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << setw(24) << left << "" << "Invalid Choice, Enter a number between [1 to 4]: ";
        }
        return Choice;
    }

    static void _GoBackToDonorMainMenu()
    {
        cout << "\n\t\t\tPress any key to go back to Donor Main Menu...";
        system("pause>0");
        ShowDonorMainMenu();
    }

    static void _ShowDonationRequestScreen()
    {
        clsDonationRequestScreen::ShowDonationRequestScreen();
    }

    static void _ShowUpdateDonorScreen()
    {
        clsUpdateDonorScreen::ShowUpdateDonorScreen();
    }

    static void _ShowDeleteDonorScreen()
    {
        clsDeleteDonorScreen::ShowDeleteDonorScreen();
    }

    static void _Logout()
    {
        CurrentDonor = clsDonor::Find("", "");
    }

    static void _PerformDonorMainMenuOption(enDonorMainMenuOptions Option)
    {
        switch (Option)
        {
        case enDonorMainMenuOptions::eDonationRequest:
        {
            system("cls");
            _ShowDonationRequestScreen();
            _GoBackToDonorMainMenu();
            break;
        }
        case enDonorMainMenuOptions::eUpdateData:
        {
            system("cls");
            _ShowUpdateDonorScreen();
            _GoBackToDonorMainMenu();
            break;
        }
        case enDonorMainMenuOptions::eDeleteAccount:
        {
            system("cls");
            _ShowDeleteDonorScreen();

            if (CurrentDonor.IsEmpty())
            {
                return;
            }
            _GoBackToDonorMainMenu();
            break;
        }
        case enDonorMainMenuOptions::eLogout:
        {
            _Logout();
            break;
        }
        }
    }

public:
    static void ShowDonorMainMenu()
    {
        system("cls");
        _DrawScreenHeader("DONOR MAIN MENU");

        cout << setw(24) << left << "" << "==================================================\n";
        cout << setw(24) << left << "" << "\t\t  Donor Main Menu\n";
        cout << setw(24) << left << "" << "==================================================\n";
        cout << setw(24) << left << "" << "\t[1] Donation Request.\n";
        cout << setw(24) << left << "" << "\t[2] Update My Data.\n";
        cout << setw(24) << left << "" << "\t[3] Delete My Account.\n";
        cout << setw(24) << left << "" << "\t[4] Logout.\n";
        cout << setw(24) << left << "" << "==================================================\n";

        _PerformDonorMainMenuOption((enDonorMainMenuOptions)_ReadDonorMainMenuOption());
    }
};