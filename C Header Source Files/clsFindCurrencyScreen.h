#pragma once
#include "clsCurrency.h"
#include "clsScreen.h"
#include "clsInputValidate.h"

class clsFindCurrencyScreen :protected clsScreen
{

	static void _PrintCurrencyInfo(clsCurrency Currency) {

		cout << "Currency Card : \n";
		cout << "---------------\n";
		cout << "Country Name      : " << Currency.Country << endl;
		cout << "Currency Code     : " << Currency.CurrencyCode << endl;
		cout << "Currency Name     : " << Currency.CurrencyName << endl;
		cout << "Rate / (1$)       : " << Currency.Rate << endl;
		cout << "---------------\n";

	}

	static void _ShowResult(clsCurrency Currency)
	{
		if (!Currency.IsEmpty()) {
			cout << endl;
			cout << "\nCurrency Found :-)\n\n";
			_PrintCurrencyInfo(Currency);
		}
		else {
			cout << "\nCountry Name Found In System!\n";
		}
	
	}

	static void _FindCurrency() {

		enum eFindby {eCountryName = 1 , eCountryCode = 2};
		
		cout << "\nYou Need Find Currency By [1] Country Name , [2] Country Code : ";
		eFindby Choise = eFindby(clsInputValidate::ReadShortNumberBetween(1,2));

		switch (Choise) {
		
		case eFindby::eCountryName: {
			
			cout << "\nPlease Enter Country Name you want find : ";
			string CountryName = clsInputValidate::ReadString();

			while (!clsCurrency::IsCountryExistByName(CountryName)) {
				cout << "\Country Not Found In System!\n";
				cout << "Please Enter Anuthor Country Name : ";
				CountryName = clsInputValidate::ReadString();
			}

			clsCurrency Currency = clsCurrency::FindByCountryName(CountryName);

			_ShowResult(Currency);

			break;
		}

		case eFindby::eCountryCode: {

			cout << "\nPlease Enter Country Code you want find : ";
			string CountryCode = clsInputValidate::ReadString();

			while (!clsCurrency::IsCountryExistByCode(CountryCode)) {
				cout << "\Country Code Not Found In System!\n";
				cout << "Please Enter Anuthor Code Name : ";
				CountryCode = clsInputValidate::ReadString();
			}

			clsCurrency Currency = clsCurrency::FindByCountryCode(CountryCode);

			_ShowResult(Currency);


			break;

		}
		
		}

	}


public:

	static void ShowFindCurrencyScreen() {
		_DrawScreenHeader("Find Currency Screen");
		_FindCurrency();
	}

};

