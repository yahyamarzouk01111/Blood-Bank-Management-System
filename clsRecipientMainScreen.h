#pragma once
#include <iostream>
#include <iomanip>
#include <limits>
#include "clsScreen.h"
#include "Global.h"
#include "clsUpdateRecipientScreen.h"
#include "clsDeleteRecipientScreen.h"
#include "clsSearchBloodScreen.h"
#include "clsDisplayBloodStockScreen.h"
#include "clsRequestBloodScreen.h"

using namespace std;

class clsRecipientMainScreen : protected clsScreen
{
private:
    enum enRecipientMainMenuOptions
    {
        eUpdateData = 1,
        eDeleteAccount = 2,
        eSearchBloodAvailability = 3,
        eDisplayAllBloodData = 4,
        eRequestBlood = 5,
        eLogout = 6
    };

    static short _ReadRecipientMainMenuOption()
    {
        cout << setw(24) << left << "" << "Choose what do you want to do? [1 to 6]? ";
        short Choice = 0;
        while (!(cin >> Choice) || Choice < 1 || Choice > 6)
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << setw(24) << left << "" << "Invalid Choice, Enter a number between [1 to 6]: ";
        }
        return Choice;
    }

    static void _GoBackToRecipientMainMenu()
    {
        cout << "\n\t\t\tPress any key to go back to Recipient Main Menu...";
        system("pause>0");
        ShowRecipientMainMenu();
    }

    static void _ShowUpdateRecipientScreen()
    {
         clsUpdateRecipientScreen::ShowUpdateRecipientScreen();
    }

    static void _ShowDeleteRecipientScreen()
    {
        clsDeleteRecipientScreen::ShowDeleteRecipientScreen();
    }

    static void _ShowSearchBloodScreen()
    {
        clsSearchBloodScreen::ShowSearchBloodScreen();
    }

    static void _ShowDisplayBloodStockScreen()
    {
        clsDisplayBloodStockScreen::ShowDisplayBloodStockScreen();
    }

    static void _ShowRequestBloodScreen()
    {
        clsRequestBloodScreen::ShowRequestBloodScreen();
    }

    static void _Logout()
    {
        CurrentRecipient = clsRecipient::Find("", "");
    }

    static void _PerformRecipientMainMenuOption(enRecipientMainMenuOptions Option)
    {
        switch (Option)
        {
        case enRecipientMainMenuOptions::eUpdateData:
        {
            system("cls");
            _ShowUpdateRecipientScreen();
            _GoBackToRecipientMainMenu();
            break;
        }
        case enRecipientMainMenuOptions::eDeleteAccount:
        {
            system("cls");
            _ShowDeleteRecipientScreen();
            if (CurrentRecipient.IsEmpty())
            {
                return;
            }
            _GoBackToRecipientMainMenu();
            break;
        }
        case enRecipientMainMenuOptions::eSearchBloodAvailability:
        {
            system("cls");
            _ShowSearchBloodScreen();
            _GoBackToRecipientMainMenu();
            break;
        }
        case enRecipientMainMenuOptions::eDisplayAllBloodData:
        {
            system("cls");
            _ShowDisplayBloodStockScreen();
            _GoBackToRecipientMainMenu();
            break;
        }
        case enRecipientMainMenuOptions::eRequestBlood:
        {
            system("cls");
            _ShowRequestBloodScreen();
            _GoBackToRecipientMainMenu();
            break;
        }
        case enRecipientMainMenuOptions::eLogout:
        {
            _Logout();
            break;
        }
        }
    }

public:
    static void ShowRecipientMainMenu()
    {
        system("cls");
        _DrawScreenHeader("RECIPIENT MAIN MENU");

        cout << setw(24) << left << "" << "==================================================\n";
        cout << setw(24) << left << "" << "\t\tRecipient Main Menu\n";
        cout << setw(24) << left << "" << "==================================================\n";
        cout << setw(24) << left << "" << "\t[1] Update My Data.\n";
        cout << setw(24) << left << "" << "\t[2] Delete My Account.\n";
        cout << setw(24) << left << "" << "\t[3] Search Blood Type Availability.\n";
        cout << setw(24) << left << "" << "\t[4] Display All Blood Stock Data.\n";
        cout << setw(24) << left << "" << "\t[5] Request Blood.\n";
        cout << setw(24) << left << "" << "\t[6] Logout.\n";
        cout << setw(24) << left << "" << "==================================================\n";

        _PerformRecipientMainMenuOption((enRecipientMainMenuOptions)_ReadRecipientMainMenuOption());
    }
};