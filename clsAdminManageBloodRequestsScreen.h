#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <fstream>
#include "clsScreen.h"
#include "clsBloodBag.h"
#include "clsString.h"

using namespace std;

class clsAdminManageBloodRequestsScreen : protected clsScreen
{
private:
    struct stBloodRequest
    {
        string RecipientID;
        string RecipientName;
        string BloodType;
        int Quantity;
        string Hospital;
        string RequestDate;
        string Status;
    };

    static queue<stBloodRequest> _LoadBloodRequestsQueue()
    {
        queue<stBloodRequest> qRequests;
        fstream MyFile("BloodRequests.txt", ios::in);

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                if (Line != "")
                {
                    vector<string> vData = clsString::SplitString(Line, "#//#");
                    if (vData.size() >= 7 && vData[6] == "Pending")
                    {
                        stBloodRequest Req;
                        Req.RecipientID = vData[0];
                        Req.RecipientName = vData[1];
                        Req.BloodType = vData[2];
                        Req.Quantity = stoi(vData[3]);
                        Req.Hospital = vData[4];
                        Req.RequestDate = vData[5];
                        Req.Status = vData[6];
                        qRequests.push(Req);
                    }
                }
            }
            MyFile.close();
        }
        return qRequests;
    }

    static void _SaveRemainingQueueToFile(queue<stBloodRequest> qRequests)
    {
        fstream MyFile("BloodRequests.txt", ios::out);
        if (MyFile.is_open())
        {
            while (!qRequests.empty())
            {
                stBloodRequest Req = qRequests.front();
                qRequests.pop();
                MyFile << Req.RecipientID << "#//#"
                    << Req.RecipientName << "#//#"
                    << Req.BloodType << "#//#"
                    << Req.Quantity << "#//#"
                    << Req.Hospital << "#//#"
                    << Req.RequestDate << "#//#"
                    << Req.Status << endl;
            }
            MyFile.close();
        }
    }

public:
    static void ShowManageBloodRequestsScreen()
    {
        system("cls");
        _DrawScreenHeader("MANAGE RECIPIENT BLOOD REQUESTS");

        queue<stBloodRequest> qRequests = _LoadBloodRequestsQueue();

        if (qRequests.empty())
        {
            cout << "\n\t\t\t[i] No pending blood requests in the queue.\n";
            return;
        }

        while (!qRequests.empty())
        {
            stBloodRequest Req = qRequests.front();
            int Available = clsBloodBag::GetTotalQuantityForBloodType(Req.BloodType);

            cout << "\n\t\t\t==================================================";
            cout << "\n\t\t\tRecipient   : " << Req.RecipientName << " (ID: " << Req.RecipientID << ")";
            cout << "\n\t\t\tBlood Type  : [ " << Req.BloodType << " ] | Requested Qty: " << Req.Quantity;
            cout << "\n\t\t\tHospital    : " << Req.Hospital;
            cout << "\n\t\t\tDate        : " << Req.RequestDate;
            cout << "\n\t\t\tIn Stock    : " << Available << " Bag(s)";
            cout << "\n\t\t\t==================================================\n";

            char Action = 's';
            cout << "\t\t\t[A] Approve & Dispatch | [R] Reject | [S] Stop: ";
            cin >> Action;

            if (Action == 'A' || Action == 'a')
            {
                if (clsBloodBag::ConsumeBloodQuantity(Req.BloodType, Req.Quantity))
                {
                    qRequests.pop();
                    cout << "\t\t\t[+] Approved! " << Req.Quantity << " bag(s) deducted from stock.\n";
                }
                else
                {
                    cout << "\t\t\t[-] Insufficient stock to fulfill this request!\n";
                    break;
                }
            }
            else if (Action == 'R' || Action == 'r')
            {
                qRequests.pop();
                cout << "\t\t\t[-] Request Rejected.\n";
            }
            else
            {
                break;
            }
        }

        _SaveRemainingQueueToFile(qRequests);
    }
};