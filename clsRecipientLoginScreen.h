#pragma once
#include <iostream>
#include <string>
#include "clsScreen.h"
#include "clsRecipient.h"
#include "Global.h"
#include "clsRecipientMainScreen.h"

using namespace std;

class clsRecipientLoginScreen : protected clsScreen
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

            cout << "\n\t\t\tEnter Recipient ID : ";
            getline(cin >> ws, ID);

            cout << "\t\t\tEnter Password     : ";
            getline(cin >> ws, Password);

            CurrentRecipient = clsRecipient::Find(ID, Password);
            LoginFailed = CurrentRecipient.IsEmpty();

        } while (LoginFailed);

        clsRecipientMainScreen::ShowRecipientMainMenu();
        return true;
    }

public:
    static bool ShowRecipientLoginScreen()
    {
        system("cls");
        _DrawScreenHeader("RECIPIENT LOGIN SCREEN");
        return _Login();
    }
};