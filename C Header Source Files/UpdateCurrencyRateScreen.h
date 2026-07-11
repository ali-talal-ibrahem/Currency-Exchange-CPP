#pragma once
#include "clsCurrency.h"
#include "clsScreen.h"
#include "clsInputValidate.h"

class UpdateCurrencyRateScreen : protected clsScreen {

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

	static void _UpdateRate() {

		cout << "\nPlease Enter Country Code you want to Update Currency Rate : ";
		string CountryCode = clsInputValidate::ReadString();

		while (!clsCurrency::IsCountryExistByCode(CountryCode)) {
			cout << "\Country Code Not Found In System!\n";
			cout << "Please Enter Anuthor Code Name : ";
			CountryCode = clsInputValidate::ReadString();
		}

		clsCurrency Currency = clsCurrency::FindByCountryCode(CountryCode);
		_ShowResult(Currency);
		

		char Answer = 'y';
		cout << "\nAre you sure you need update rate ? y/n : ";
		cin >> Answer;

		while (Answer != 'y' && Answer != 'Y' && Answer != 'n' && Answer != 'N') {
			cout << "Please Enter a Correct Answer y or n : ";
			cin >> Answer;
		}

		if (Answer == 'y' || Answer == 'Y') {
			
			cout << "\nPlease Enter New Rate : ";
			float NewRate = clsInputValidate::ReadFloatNumber();

			Currency.UpdateRate(NewRate);

			if (Currency.Rate == NewRate) {
				cout << "\nUpdate Successfuly !\n\n";
				_PrintCurrencyInfo(Currency);
			}
			else {

				cout << "\nFaild Update :-( \n";
			}


		}



		
	}

public :

	static void ShowCurrencyRateScreen(){
	
		_DrawScreenHeader("Currency Rate Screen");
		_UpdateRate();
	}

};