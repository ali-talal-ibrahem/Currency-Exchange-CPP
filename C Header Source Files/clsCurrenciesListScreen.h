#pragma once
#include "clsScreen.h"
#include "clsCurrency.h"
#include <iomanip>

class clsCurrenciesListScreen : protected clsScreen
{
private:

    static void _PrintCurrencyRecordLine(clsCurrency Currency)
    {
        cout << "| " << left << setw(28) << Currency.Country;
        cout << "| " << left << setw(8) << Currency.CurrencyCode;
        cout << "| " << left << setw(50) << Currency.CurrencyName;
        cout << "| " << left << setw(10) << Currency.Rate;
    }

public:
    static void ShowCurrenciesList() {

        vector <clsCurrency> vCurrencies = clsCurrency::GetCurrenciesList();
        
        string Title = "Currency List Screen";
        string SubTitle = "(" + to_string(vCurrencies.size()) + ") Currencies";

        _DrawScreenHeader(Title, SubTitle);

        cout << "\n---------------------------------------------------------------------------------------------------------\n";
        cout << "| " << left << setw(28) << "Country";
        cout << "| " << left << setw(8) << "Code";
        cout << "| " << left << setw(50) << "Currency Name";
        cout << "| " << left << setw(10) << "Rate / (1$)";
        cout << "\n---------------------------------------------------------------------------------------------------------\n";

        if (vCurrencies.size() < 1) {
            cout << "\t\t\t\tNo Currencies In system";
        }
        else {
            for (clsCurrency Currency : vCurrencies) {
                _PrintCurrencyRecordLine(Currency);
                cout << endl;
            }
            cout << "---------------------------------------------------------------------------------------------------------\n";
        }

    }


};

