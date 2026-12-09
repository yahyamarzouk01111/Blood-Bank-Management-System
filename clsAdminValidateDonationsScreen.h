#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <fstream>
#include "clsScreen.h"
#include "clsDonor.h"
#include "clsBloodBag.h"
#include "clsDate.h"
#include "clsString.h"

using namespace std;

class clsAdminValidateDonationsScreen : protected clsScreen
{
private:
    struct stDonationRequest
    {
        string DonorID;
        string DonorName;
        string BloodType;
        string RequestDate;
        string Status;
    };

    static queue<stDonationRequest> _LoadPendingRequestsQueue()
    {
        queue<stDonationRequest> qRequests;
        fstream MyFile("DonationRequests.txt", ios::in);

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                if (Line != "")
                {
                    vector<string> vData = clsString::SplitString(Line, "#//#");
                    if (vData.size() >= 5 && vData[4] == "Pending")
                    {
                        stDonationRequest Req;
                        Req.DonorID = vData[0];
                        Req.DonorName = vData[1];
                        Req.BloodType = vData[2];
                        Req.RequestDate = vData[3];
                        Req.Status = vData[4];
                        qRequests.push(Req);
                    }
                }
            }
            MyFile.close();
        }
        return qRequests;
    }

    static void _SaveRemainingQueueToFile(queue<stDonationRequest> qRequests)
    {
        fstream MyFile("DonationRequests.txt", ios::out);
        if (MyFile.is_open())
        {
            while (!qRequests.empty())
            {
                stDonationRequest Req = qRequests.front();
                qRequests.pop();
                MyFile << Req.DonorID << "#//#"
                    << Req.DonorName << "#//#"
                    << Req.BloodType << "#//#"
                    << Req.RequestDate << "#//#"
                    << Req.Status << endl;
            }
            MyFile.close();
        }
    }

    static bool _IsSafeDonor(clsDonor& Donor, string& Report)
    {
        if (Donor.Age < 17 || Donor.Age > 60)
        {
            Report = "FAILED: Age (" + to_string(Donor.Age) + ") is outside [17 - 60].";
            return false;
        }

        if (Donor.LatestDonationDate != "Never" && Donor.LatestDonationDate != "never" && Donor.LatestDonationDate != "")
        {
            clsDate LastDate(Donor.LatestDonationDate);
            clsDate Today = clsDate::GetSystemDate();
            int Days = clsDate::GetDifferenceInDays(LastDate, Today);
            if (Days < 90)
            {
                Report = "FAILED: Only " + to_string(Days) + " days passed since last donation (Need >= 90).";
                return false;
            }
        }

        if (Donor.HasChronicDiseases)
        {
            Report = "FAILED: Donor suffers from a chronic disease from the list.";
            return false;
        }

        if (Donor.OtherDiseasesOrMedicines != "None" && Donor.OtherDiseasesOrMedicines != "none" && Donor.OtherDiseasesOrMedicines != "")
        {
            Report = "FAILED: Donor takes medicines or has other conditions (" + Donor.OtherDiseasesOrMedicines + ").";
            return false;
        }

        Report = "PASSED: Safe Donor (All 4 medical conditions satisfied).";
        return true;
    }

public:
    static void ShowValidateDonationsScreen()
    {
        system("cls");
        _DrawScreenHeader("VALIDATE DONATION REQUESTS (QUEUE)");

        queue<stDonationRequest> qRequests = _LoadPendingRequestsQueue();

        if (qRequests.empty())
        {
            cout << "\n\t\t\t[i] No pending donation requests in the queue.\n";
            return;
        }

        cout << "\t\t\t[i] Pending Requests in Queue: " << qRequests.size() << "\n";

        while (!qRequests.empty())
        {
            stDonationRequest CurrentReq = qRequests.front();
            clsDonor Donor = clsDonor::Find(CurrentReq.DonorID);

            cout << "\n\t\t\t==================================================";
            cout << "\n\t\t\tRequest Date : " << CurrentReq.RequestDate;
            cout << "\n\t\t\tDonor ID     : " << CurrentReq.DonorID << " | Name: " << CurrentReq.DonorName;

            if (Donor.IsEmpty())
            {
                cout << "\n\t\t\t[-] Donor record not found! Removing request from queue.\n";
                qRequests.pop();
                continue;
            }

            Donor.Print();

            string ValidationReport = "";
            bool IsSafe = _IsSafeDonor(Donor, ValidationReport);
            cout << "\t\t\tSystem Validation: " << ValidationReport << "\n";

            char Action = 's';
            cout << "\n\t\t\t[A] Approve & Add Blood Bag | [R] Reject | [S] Skip for later: ";
            cin >> Action;

            if (Action == 'A' || Action == 'a')
            {
                if (!IsSafe)
                {
                    cout << "\t\t\t[!] Warning: Donor failed medical checks. Force approve anyway? (y/n): ";
                    char Force;
                    cin >> Force;
                    if (Force != 'y' && Force != 'Y')
                    {
                        qRequests.pop();
                        cout << "\t\t\t[-] Request Rejected.\n";
                        continue;
                    }
                }

                // 1. إضافة كيس الدم إلى المخزون
                string BagID = "BAG-" + to_string(rand() % 9000 + 1000);
                string ReceivedDate = clsDate::DateToString(clsDate::GetSystemDate());
                string ExpiryDate = "";
                cout << "\t\t\tEnter Expiry Date for new blood bag (DD/MM/YYYY): ";
                getline(cin >> ws, ExpiryDate);

                clsBloodBag NewBag = clsBloodBag::GetAddNewBagObject(BagID);
                NewBag.BloodType = Donor.BloodType;
                NewBag.Quantity = 1;
                NewBag.ReceivedDate = ReceivedDate;
                NewBag.ExpiryDate = ExpiryDate;
                NewBag.Save();

                // 2. تحديث تاريخ آخر تبرع للمتبرع
                Donor.LatestDonationDate = ReceivedDate;
                Donor.Save();

                qRequests.pop();
                cout << "\t\t\t[+] Request Approved! Blood Bag [" << BagID << "] added to stock.\n";
            }
            else if (Action == 'R' || Action == 'r')
            {
                qRequests.pop();
                cout << "\t\t\t[-] Request Rejected and removed from queue.\n";
            }
            else
            {
                cout << "\t\t\t[>] Stopped reviewing remaining requests.\n";
                break;
            }
        }

        _SaveRemainingQueueToFile(qRequests);
    }
};