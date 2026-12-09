#pragma once
#include <iostream>
#include <iomanip>
#include <vector>
#include "clsScreen.h"
#include "clsBloodBag.h"

using namespace std;

class clsDisplayBloodStockScreen : protected clsScreen
{
private:
    static void _PrintBloodBagRecordLine(clsBloodBag Bag)
    {
        cout << "\t\t" << left << setw(12) << Bag.BagID()
            << "| " << left << setw(14) << Bag.BloodType
            << "| " << left << setw(12) << Bag.Quantity
            << "| " << left << setw(18) << Bag.ReceivedDate
            << "| " << left << setw(18) << Bag.ExpiryDate << endl;
    }

public:
    static void ShowDisplayBloodStockScreen()
    {
        system("cls");
        vector<clsBloodBag> vBags = clsBloodBag::GetBloodStockList();

        string SubTitle = "(" + to_string(vBags.size()) + ") Batch(es) Available";
        _DrawScreenHeader("ALL BLOOD STOCK DATA", SubTitle);

        cout << "\t\t===============================================================================\n";
        cout << "\t\t" << left << setw(12) << "Bag ID"
            << "| " << left << setw(14) << "Blood Type"
            << "| " << left << setw(12) << "Quantity"
            << "| " << left << setw(18) << "Received Date"
            << "| " << left << setw(18) << "Expiry Date" << endl;
        cout << "\t\t===============================================================================\n";

        if (vBags.empty())
        {
            cout << "\n\t\t\t\tNo Blood Bags Available In Stock!\n";
        }
        else
        {
            for (clsBloodBag& B : vBags)
            {
                _PrintBloodBagRecordLine(B);
            }
        }
        cout << "\t\t===============================================================================\n";
    }
};