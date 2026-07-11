#pragma once
#include <iostream>
#include "clsBankUsers.h"
#include "clsDate.h"
#include "Global.h"

using namespace std;

class clsScreen
{
protected:

    static void _DrawScreenHeader(string Title, string SubTitle = "")
    {

        //clsDate today = clsDate::GetSystemDate(); // To Get system Date

        cout << "---------------------------------------";
        cout << "\n  " << Title;
        if (SubTitle != "")
        {
            cout << " " << SubTitle;
        }
        cout << "\n---------------------------------------\n";
        cout << "User : " << CurrentUser.UserName << "\t\t";
        cout << "Date : " << clsDate::DateToString(clsDate()) << "\n\n";

    }

    static bool CheckAccessRights(clsBankUsers::enPermissions Permission)
    {
        if (!CurrentUser.CheckAccessPermission(Permission)) {
            cout << "---------------------------------------";
            cout << "\nAccess Denied! Contact Your Admin";
            cout << "\n---------------------------------------\n";
            return false;
        }
        else {
            return true;
        }

    }

};

