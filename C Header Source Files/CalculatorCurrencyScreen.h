#pragma once
#include "clsCurrency.h"
#include "clsScreen.h"
#include "clsInputValidate.h"

class CalculatorCurrencyScreen : protected clsScreen {

	static void _PrintCurrencyInfo(clsCurrency Currency) {

	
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
			_PrintCurrencyInfo(Currency);
		}
		else {
			cout << "\nCountry Name Found In System!\n";
		}

	}

	static void _Calculator() {

		cout << "\nPlease Enter Country Code From : ";
		string CountryCodeFrom = clsInputValidate::ReadString();

		while (!clsCurrency::IsCountryExistByCode(CountryCodeFrom)) {
			cout << "\Country Code Not Found In System!\n";
			cout << "\n\aPlease Enter Anuthor Code Name : ";
			CountryCodeFrom = clsInputValidate::ReadString();
		}

		clsCurrency CountryFrom = clsCurrency::FindByCountryCode(CountryCodeFrom);

		cout << "\nPlease Enter Country Code To : ";
		string CountryCodeTo = clsInputValidate::ReadString();

		while (!clsCurrency::IsCountryExistByCode(CountryCodeTo)) {
			cout << "\Country Code Not Found In System!\n";
			cout << "\n\aPlease Enter Anuthor Code Name : ";
			CountryCodeTo = clsInputValidate::ReadString();
		}

		clsCurrency CountryTo = clsCurrency::FindByCountryCode(CountryCodeTo);


		cout << "\nPLease Enter Amount To Exchange : ";
		float Amount = clsInputValidate::ReadFloatNumber();


		if (clsString::UpperAllString(CountryTo.CurrencyCode) == "USD") {
			cout << "\nConvert From : \n";
			_PrintCurrencyInfo(CountryFrom);

			cout << "\n " << Amount << " " << clsString::UpperAllString(CountryFrom.CurrencyCode) <<
				" = " << CountryFrom.ConvertToUSD(Amount) << " USD\n\n";
		}
		else {
			cout << "\nConvert From : \n";
			_PrintCurrencyInfo(CountryFrom);

			cout << "\n " << Amount << " " << clsString::UpperAllString(CountryFrom.CurrencyCode) <<
				" = " << CountryFrom.ConvertToUSD(Amount) << " USD\n\n";

			cout << "Convert From USD To : \n";
			_PrintCurrencyInfo(CountryTo);

			cout << "\n " << Amount << " " << clsString::UpperAllString(CountryFrom.CurrencyCode) <<
				" = " << CountryFrom.ConvertToOtherCurrency(Amount, CountryTo) << " " << CountryTo.CurrencyCode << " \n\n";
		}


	}

public:

	static void ShowCalculatorCurenncyScreen() {

		char Answer = 'y';


		while (Answer != 'y' && Answer != 'Y' && Answer != 'n' && Answer != 'N') {
			cout << "Please Enter a Correct Answer y or n : ";
			cin >> Answer;
		}

		while (Answer) 
		{
		system("cls");

		_DrawScreenHeader("Update Curenncy Screen");

		_Calculator();

		cout << "\nDo you want to perform another calculation ? y/n : ";
		cin >> Answer;

		}
	}

};