#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsDonor.h"
#include "Global.h"

using namespace std;

class clsDeleteDonorScreen : protected clsScreen
{
public:
    static void ShowDeleteDonorScreen()
    {
        system("cls");
        _DrawScreenHeader("DELETE DONOR ACCOUNT SCREEN");

        if (CurrentDonor.IsEmpty())
        {
            cout << "\n\t\t\t[-] Error: No donor is currently logged in!\n";
            return;
        }

        cout << "\n\t\t\tAccount Details:";
        CurrentDonor.Print();

        char Confirm = 'n';
        cout << "\n\t\t\t[!] Warning: This action cannot be undone.";
        cout << "\n\t\t\tAre you sure you want to delete your account? (y/n)? ";
        cin >> Confirm;

        if (Confirm == 'y' || Confirm == 'Y')
        {
            if (CurrentDonor.Delete())
            {
                cout << "\n\t\t\t[+] Account Deleted Successfully!\n";
                cout << "\t\t\tPress any key to exit...";
                system("pause>0");
            }
            else
            {
                cout << "\n\t\t\t[-] Error: Account was not deleted!\n";
            }
        }
        else
        {
            cout << "\n\t\t\t[!] Account Deletion Cancelled.\n";
        }
    }
};