#pragma once
#define NOMINMAX
#include <iostream>
#include <string>
#include <windows.h>
#include "clsDonor.h"
#include "clsRecipient.h"
#include "clsDate.h"
#include "Global.h"

using namespace std;

class clsScreen
{
protected:
    enum enConsoleColor
    {
        eBlue = 9,
        eGreen = 10,
        eCyan = 11,
        eRed = 12,
        eYellow = 14,
        eWhite = 15
    };

    static void _SetConsoleColor(enConsoleColor Color)
    {
        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), Color);
    }

    static void _ResetConsoleColor()
    {
        // يعيد اللون الافتراضي (السماوي الفاتح 11 أو الأبيض 7 حسب تفضيلك)
        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), eCyan);
    }

    // طباعة رسالة نجاح باللون الأخضر الفاتح
    static void _PrintSuccessMessage(string Message)
    {
        _SetConsoleColor(eGreen);
        cout << Message;
        _ResetConsoleColor();
    }

    // طباعة رسالة خطأ أو رفض باللون الأحمر الفاتح
    static void _PrintErrorMessage(string Message)
    {
        _SetConsoleColor(eRed);
        cout << Message;
        _ResetConsoleColor();
    }

    // طباعة رسالة تنبيه أو تحذير باللون الأصفر
    static void _PrintWarningMessage(string Message)
    {
        _SetConsoleColor(eYellow);
        cout << Message;
        _ResetConsoleColor();
    }

    static void _DrawScreenHeader(string Title, string SubTitle = "")
    {
        _SetConsoleColor(eCyan);
        cout << "\n\t\t\t==================================================";
        _SetConsoleColor(eWhite);
        cout << "\n\t\t\t  " << Title;
        if (SubTitle != "")
        {
            _SetConsoleColor(eYellow);
            cout << "\n\t\t\t  " << SubTitle;
        }
        _SetConsoleColor(eCyan);
        cout << "\n\t\t\t==================================================";

        _SetConsoleColor(eWhite);
        cout << "\n\t\t\t  Date : " << clsDate::DateToString(clsDate::GetSystemDate());
        if (!CurrentDonor.IsEmpty())
        {
            _SetConsoleColor(eGreen);
            cout << "   |   Donor : " << CurrentDonor.Name;
        }
        else if (!CurrentRecipient.IsEmpty())
        {
            _SetConsoleColor(eGreen);
            cout << "   |   Recipient : " << CurrentRecipient.Name;
        }
        _SetConsoleColor(eCyan);
        cout << "\n\t\t\t==================================================\n\n";
        _ResetConsoleColor();
    }
};