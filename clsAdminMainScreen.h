#pragma once
#include <iostream>
#include <string>
#include <iomanip>
#include "clsScreen.h"
#include "clsAdminValidateDonationsScreen.h"
#include "clsAdminManageBloodRequestsScreen.h"
#include "clsAdminManageStockScreen.h"
#include "clsAdminManageUsersScreen.h"

using namespace std;

class clsAdminMainScreen : protected clsScreen
{
public:
    static void ShowAdminLoginAndMenu()
    {
        system("cls");
        _DrawScreenHeader("ADMIN LOGIN SCREEN");

        string Username, Password;
        cout << "\t\t\tEnter Admin Username (admin) : ";
        getline(cin >> ws, Username);
        cout << "\t\t\tEnter Admin Password (1234)  : ";
        getline(cin >> ws, Password);

        if (Username != "admin" || Password != "1234")
        {
            cout << "\n\t\t\t[-] Invalid Admin Credentials!\n";
            return;
        }

        short Choice = 0;
        do
        {
            system("cls");
            _DrawScreenHeader("ADMIN CONTROL PANEL");

            cout << "\t\t\t==================================================\n";
            cout << "\t\t\t[1] Validate Donor Requests (Queue).\n";
            cout << "\t\t\t[2] Manage Recipient Blood Requests (Queue).\n";
            cout << "\t\t\t[3] Manage Blood Stock (Insert/Update/Delete).\n";
            cout << "\t\t\t[4] Manage Donors (Insert/Update/Delete/Display).\n";
            cout << "\t\t\t[5] Manage Recipients (Insert/Update/Delete/Display).\n";
            cout << "\t\t\t[6] Logout.\n";
            cout << "\t\t\t==================================================\n";
            cout << "\t\t\tChoose what do you want to do [1-6]: ";
            cin >> Choice;

            switch (Choice)
            {
            case 1:
                clsAdminValidateDonationsScreen::ShowValidateDonationsScreen();
                system("pause>0");
                break;
            case 2:
                clsAdminManageBloodRequestsScreen::ShowManageBloodRequestsScreen();
                system("pause>0");
                break;
            case 3:
                clsAdminManageStockScreen::ShowManageStockScreen();
                break;
            case 4:
                clsAdminManageUsersScreen::ShowManageDonorsMenu();
                break;
            case 5:
                clsAdminManageUsersScreen::ShowManageRecipientsMenu();
                break;
            }
        } while (Choice != 6);
    }
};