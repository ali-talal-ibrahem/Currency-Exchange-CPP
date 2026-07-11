#pragma once
#include <iostream>
#include "Global.h"
#include "clsInputValidate.h"
#include "clsScreen.h"
#include "clsCurrenciesListScreen.h"
#include "clsFindCurrencyScreen.h"
#include "UpdateCurrencyRateScreen.h"
#include "CalculatorCurrencyScreen.h"


using namespace std;

class clsCurrencyMainScreen :protected clsScreen
{
private:

    enum enCrrencyMainMenueOptions {
        eListCurrency = 1, eFindCurrency = 2, eUpdateRate = 3,
        eCurrencyCalculator = 4, eExit = 5 ,
    };

    static short _ReadCurrencyMainMenueOption()
    {
        cout << "Choose what do you want to do? [1 to 5]? ";
        short Choice = clsInputValidate::ReadShortNumberBetween(1, 5, "Enter Number between 1 to 5 : ");
        return Choice;
    }

    static  void _GoBackToCurrencyMainMenue()
    {
        cout << "\nPress any key to go back to Currency Main Menue...\n";

        system("pause>0");
        ShowCurrencyMainMenue();
    }

    static void _ShowListCurrencyScreen()
    {
        clsCurrenciesListScreen::ShowCurrenciesList();
    }

    static void _ShowFindCurrencyScreen()
    {
        clsFindCurrencyScreen::ShowFindCurrencyScreen();
    }

    static void _ShowUpdateCurrencyRateScreen()
    {
        UpdateCurrencyRateScreen::ShowCurrencyRateScreen();
    }

    static void _ShowCalculatorCurrencyScreen()
    {
        CalculatorCurrencyScreen::ShowCalculatorCurenncyScreen();
    }

    static void _Logout()
    {
        CurrentUser = clsBankUsers::Find("", "");
    }
    
    static void _PerfromCurrencyMainMenueOption(enCrrencyMainMenueOptions MainMenueOption)
    {
        switch (MainMenueOption)
        {
        case enCrrencyMainMenueOptions::eListCurrency:
        {
            system("cls");
            _ShowListCurrencyScreen();
            _GoBackToCurrencyMainMenue();
            break;
        }
        case enCrrencyMainMenueOptions::eFindCurrency:
            system("cls");
            _ShowFindCurrencyScreen();
            _GoBackToCurrencyMainMenue();
            break;

        case enCrrencyMainMenueOptions::eUpdateRate:
            system("cls");
            _ShowUpdateCurrencyRateScreen();
            _GoBackToCurrencyMainMenue();
            break;

        case enCrrencyMainMenueOptions::eCurrencyCalculator:
            system("cls");
            _ShowCalculatorCurrencyScreen();
            _GoBackToCurrencyMainMenue();
            break;

        case enCrrencyMainMenueOptions::eExit:
            system("cls");
            _Logout();
            break;
        }

    }

public:


    static void ShowCurrencyMainMenue()
    {

        system("cls");
        _DrawScreenHeader("Currency Exshange Main Screen");

        cout << "===========================================\n";
        cout << "Currency Exshange Main Menue\n";
        cout << "===========================================\n";
        cout << "[1] List Currencies.\n";
        cout << "[2] Find Currency.\n";
        cout << "[3] Update Rate.\n";
        cout << "[4] Calculator Currency.\n";
        cout << "[5] Logout.\n";
        cout << "===========================================\n";

        _PerfromCurrencyMainMenueOption((enCrrencyMainMenueOptions)_ReadCurrencyMainMenueOption());
    }

};

