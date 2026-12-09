#pragma once
#include <iostream>
#include <string>
#include <iomanip>
#include <limits>
#include "clsScreen.h"
#include "clsBloodBag.h"
#include "clsDisplayBloodStockScreen.h"

using namespace std;

class clsAdminManageStockScreen : protected clsScreen
{
private:
    static string _ReadString()
    {
        string S;
        getline(cin >> ws, S);
        return S;
    }

    static int _ReadInt()
    {
        int Num;
        while (!(cin >> Num) || Num < 0)
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "\t\t\tInvalid Number, Enter again: ";
        }
        return Num;
    }

    static void _InsertBloodBag()
    {
        cout << "\n\t\t\tEnter New Bag ID: ";
        string ID = _ReadString();
        while (clsBloodBag::IsBagExist(ID))
        {
            cout << "\t\t\t[!] Bag ID exists, enter another: ";
            ID = _ReadString();
        }

        clsBloodBag Bag = clsBloodBag::GetAddNewBagObject(ID);
        cout << "\t\t\tEnter Blood Type (e.g. O+): ";
        Bag.BloodType = _ReadString();
        cout << "\t\t\tEnter Quantity: ";
        Bag.Quantity = _ReadInt();
        cout << "\t\t\tEnter Received Date (DD/MM/YYYY): ";
        Bag.ReceivedDate = _ReadString();
        cout << "\t\t\tEnter Expiry Date (DD/MM/YYYY): ";
        Bag.ExpiryDate = _ReadString();

        if (Bag.Save() == clsBloodBag::enSaveResult::svSucceeded)
            cout << "\n\t\t\t[+] Blood Batch Added Successfully!\n";
    }

    static void _UpdateBloodBag()
    {
        cout << "\n\t\t\tEnter Bag ID to Update: ";
        string ID = _ReadString();
        clsBloodBag Bag = clsBloodBag::Find(ID);

        if (Bag.IsEmpty())
        {
            cout << "\n\t\t\t[-] Bag ID not found!\n";
            return;
        }

        cout << "\t\t\tEnter New Blood Type: ";
        Bag.BloodType = _ReadString();
        cout << "\t\t\tEnter New Quantity: ";
        Bag.Quantity = _ReadInt();
        cout << "\t\t\tEnter New Received Date (DD/MM/YYYY): ";
        Bag.ReceivedDate = _ReadString();
        cout << "\t\t\tEnter New Expiry Date (DD/MM/YYYY): ";
        Bag.ExpiryDate = _ReadString();

        if (Bag.Save() == clsBloodBag::enSaveResult::svSucceeded)
            cout << "\n\t\t\t[+] Blood Batch Updated Successfully!\n";
    }

    static void _DeleteBloodBag()
    {
        cout << "\n\t\t\tEnter Bag ID to Delete: ";
        string ID = _ReadString();
        clsBloodBag Bag = clsBloodBag::Find(ID);

        if (Bag.IsEmpty())
        {
            cout << "\n\t\t\t[-] Bag ID not found!\n";
            return;
        }

        if (Bag.Delete())
            cout << "\n\t\t\t[+] Blood Batch Deleted Successfully!\n";
    }

public:
    static void ShowManageStockScreen()
    {
        short Choice = 0;
        do
        {
            system("cls");
            _DrawScreenHeader("ADMIN - MANAGE BLOOD STOCK");
            cout << "\t\t\t[1] Display All Blood Stock.\n";
            cout << "\t\t\t[2] Insert New Blood Batch.\n";
            cout << "\t\t\t[3] Update Blood Batch.\n";
            cout << "\t\t\t[4] Delete Blood Batch.\n";
            cout << "\t\t\t[5] Back to Admin Menu.\n";
            cout << "\t\t\t==================================================\n";
            cout << "\t\t\tChoose [1-5]: ";
            cin >> Choice;

            switch (Choice)
            {
            case 1:
                clsDisplayBloodStockScreen::ShowDisplayBloodStockScreen();
                system("pause>0");
                break;
            case 2:
                _InsertBloodBag();
                system("pause>0");
                break;
            case 3:
                _UpdateBloodBag();
                system("pause>0");
                break;
            case 4:
                _DeleteBloodBag();
                system("pause>0");
                break;
            }
        } while (Choice != 5);
    }
};