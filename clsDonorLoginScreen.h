#pragma once
#include <iostream>
#include <string>
#include "clsScreen.h"
#include "clsDonor.h"
#include "Global.h"
#include "clsDonorMainScreen.h" 

using namespace std;

class clsDonorLoginScreen : protected clsScreen
{
private:
    static bool _Login()
    {
        bool LoginFailed = false;
        short FailedLoginCount = 0;
        string ID, Password;

        do
        {
            if (LoginFailed)
            {
                FailedLoginCount++;
                cout << "\n\t\t\t[-] Invalid ID or Password!";
                cout << "\n\t\t\t[!] You have " << (3 - FailedLoginCount) << " Trial(s) left to login.\n";
            }

            if (FailedLoginCount == 3)
            {
                cout << "\n\t\t\t[X] Your account is locked after 3 failed trials!\n";
                return false;
            }

            cout << "\n\t\t\tEnter Donor ID : ";
            getline(cin >> ws, ID);

            cout << "\t\t\tEnter Password : ";
            getline(cin >> ws, Password);

            CurrentDonor = clsDonor::Find(ID, Password);
            LoginFailed = CurrentDonor.IsEmpty();

        } while (LoginFailed);

        // عند نجاح الدخول، يتم توجيه المتبرع إلى شاشته الرئيسية
        clsDonorMainScreen::ShowDonorMainMenu();
        return true;
    }

public:
    static bool ShowDonorLoginScreen()
    {
        system("cls");
        _DrawScreenHeader("DONOR LOGIN SCREEN");
        return _Login();
    }
};