#include <iostream>
#include <cstdlib>
#include <ctime>
#include "clsRegisterDonorScreen.h"
#include "clsDonorLoginScreen.h"
#include "clsRegisterRecipientScreen.h"
#include "clsRecipientLoginScreen.h"
#include "clsAdminMainScreen.h"

using namespace std;

int main()
{
    srand((unsigned)time(NULL));
    short Choice = 0;

    do
    {
        system("cls");
        cout << "\n\t\t\t==================================================";
        cout << "\n\t\t\t         BLOOD BANK MANAGEMENT SYSTEM             ";
        cout << "\n\t\t\t==================================================\n";
        cout << "\t\t\t[1] Donor Login.\n";
        cout << "\t\t\t[2] Register as New Donor.\n";
        cout << "\t\t\t[3] Recipient Login.\n";
        cout << "\t\t\t[4] Register as New Recipient.\n";
        cout << "\t\t\t[5] Admin Login.\n";
        cout << "\t\t\t[6] Exit System.\n";
        cout << "\t\t\t==================================================\n";
        cout << "\t\t\tChoose an option [1-6]: ";
        cin >> Choice;

        switch (Choice)
        {
        case 1:
            clsDonorLoginScreen::ShowDonorLoginScreen();
            system("pause>0");
            break;
        case 2:
            clsRegisterDonorScreen::ShowRegisterDonorScreen();
            system("pause>0");
            break;
        case 3:
            clsRecipientLoginScreen::ShowRecipientLoginScreen();
            system("pause>0");
            break;
        case 4:
            clsRegisterRecipientScreen::ShowRegisterRecipientScreen();
            system("pause>0");
            break;
        case 5:
            clsAdminMainScreen::ShowAdminLoginAndMenu();
            break;
        }
    } while (Choice != 6);

    return 0;
}