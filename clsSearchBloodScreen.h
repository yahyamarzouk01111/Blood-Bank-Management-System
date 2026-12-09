#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include "clsScreen.h"
#include "clsBloodBag.h"

using namespace std;

class clsSearchBloodScreen : protected clsScreen
{
public:
    static void ShowSearchBloodScreen()
    {
        system("cls");
        _DrawScreenHeader("SEARCH BLOOD AVAILABILITY SCREEN");

        string BloodType = "";
        cout << "\t\t\tEnter Blood Type to search (e.g. A+, O-, AB+): ";
        getline(cin >> ws, BloodType);

        int TotalAvailable = clsBloodBag::GetTotalQuantityForBloodType(BloodType);

        cout << "\n\t\t\t==================================================";
        if (TotalAvailable > 0)
        {
            cout << "\n\t\t\t[+] Exact Blood Type [ " << BloodType << " ] is AVAILABLE!";
            cout << "\n\t\t\t    Total Available Bags : " << TotalAvailable << " Bag(s)";
            cout << "\n\t\t\t==================================================\n";

            vector<clsBloodBag> vBags = clsBloodBag::GetBloodStockList();
            cout << "\n\t\t\tBatch Details for [ " << BloodType << " ]:\n";
            cout << "\t\t\t--------------------------------------------------------------\n";
            cout << "\t\t\t" << left << setw(12) << "Bag ID"
                << setw(14) << "Quantity"
                << setw(18) << "Received Date"
                << setw(18) << "Expiry Date" << endl;
            cout << "\t\t\t--------------------------------------------------------------\n";

            for (clsBloodBag& B : vBags)
            {
                if (B.BloodType == BloodType)
                {
                    cout << "\t\t\t" << left << setw(12) << B.BagID()
                        << setw(14) << B.Quantity
                        << setw(18) << B.ReceivedDate
                        << setw(18) << B.ExpiryDate << endl;
                }
            }
            cout << "\t\t\t--------------------------------------------------------------\n";
        }
        else
        {
            cout << "\n\t\t\t[-] Exact Blood Type [ " << BloodType << " ] is currently OUT OF STOCK.";
            cout << "\n\t\t\t==================================================\n";
        }

        // عرض الفصائل البديلة المتوافقة طبياً (Compatibility Check)
        vector<string> vCompatible = clsBloodBag::GetCompatibleDonorTypes(BloodType);
        cout << "\n\t\t\t==================================================";
        cout << "\n\t\t\t   COMPATIBLE ALTERNATIVE BLOOD TYPES IN STOCK    ";
        cout << "\n\t\t\t==================================================\n";

        bool FoundAnyAlternative = false;
        for (string& CompType : vCompatible)
        {
            if (CompType == BloodType) continue; // تخطي الفصيلة الأساسية لأننا فحصناها بالأعلى

            int CompQty = clsBloodBag::GetTotalQuantityForBloodType(CompType);
            if (CompQty > 0)
            {
                cout << "\t\t\t[+] Compatible Type [ " << left << setw(3) << CompType
                    << " ] -> Available: " << CompQty << " Bag(s)\n";
                FoundAnyAlternative = true;
            }
        }

        if (!FoundAnyAlternative)
        {
            cout << "\t\t\t[!] No compatible alternative blood types available in stock.\n";
        }
        cout << "\t\t\t==================================================\n";
    }
};