#pragma once
#include <string>
#include <vector>
#include "clsString.h"
#include <fstream>

class clsCurrency {

private:

	enum enMode {EmptyMode = 0 , UpdateMode = 1 };
	enMode _Mode;

	string _Country;
	string _CurrencyCode;
	string _CurrencyName;
	float _Rate;

	static clsCurrency _ConvertLineToCurrencyObject(string& Line, string Seperator = "#//#")
	{
		vector<string> vCurrencyInfo = clsString::Split(Line, Seperator);
		return clsCurrency(enMode::UpdateMode, vCurrencyInfo[0], vCurrencyInfo[1], vCurrencyInfo[2],
			stof(vCurrencyInfo[3]));

	}

	static string _ConvertCurrencyObjectToLine(clsCurrency Currency, string Seperator = "#//#")
	{
		string CurrencyRecord = "";
		CurrencyRecord += Currency.Country + Seperator;
		CurrencyRecord += Currency.CurrencyCode + Seperator;
		CurrencyRecord += Currency.CurrencyName + Seperator;
		CurrencyRecord += to_string(Currency.Rate);
		return CurrencyRecord;
	}

	static vector <clsCurrency> _LoadCurrenciesFormFile()
	{
		vector <clsCurrency> vCurrencies;

		fstream MyFile;
		MyFile.open("File_Database/Currencies.txt", ios::in);//read Only

		if (MyFile.is_open()) {
			string Line;
			while (getline(MyFile, Line))
			{
				clsCurrency Currency = _ConvertLineToCurrencyObject(Line);

				vCurrencies.push_back(Currency);
			}
			MyFile.close();
		}
		return vCurrencies;

	}

	static clsCurrency _GetEmptyCurrencyObject() {
		return clsCurrency(enMode::EmptyMode, "", "", "", 0);
	}

	static void _SaveCurrencyDataToFile(vector <clsCurrency> vCurrencies)
	{

		fstream MyFile;
		MyFile.open("File_Database/Currencies.txt", ios::out);//overwrite

		string DataLine;

		if (MyFile.is_open())
		{

			for (clsCurrency C : vCurrencies)
			{
				DataLine = _ConvertCurrencyObjectToLine(C);
				MyFile << DataLine << endl;



			}

			MyFile.close();

		}

	}

	void _Update() {
		vector <clsCurrency> _vCurrencies;

		_vCurrencies = _LoadCurrenciesFormFile();

		for (clsCurrency& C : _vCurrencies)
		{
			if (C.getCurrencyCode() == CurrencyCode)
			{
				C = *this;
				break;
			}
		}
		_SaveCurrencyDataToFile(_vCurrencies);

	};

public:

	clsCurrency(enMode Mode, string Country, string CurrencyCode, string CurrencyName, float Rate) {

		this->_Mode = Mode;
		this->_Country = Country;
		this->_CurrencyCode = CurrencyCode;
		this->_CurrencyName = CurrencyName;
		this->_Rate = Rate;

	}

	bool IsEmpty() { return _Mode == enMode::EmptyMode; }

	//Property
	//Read Only : 
	string getCurrencyCountry() { return this->_Country;  }
	string getCurrencyCode() { return this->_CurrencyCode;  }
	string getCurrencyName() { return this->_CurrencyName;  }
	float  getRate() { return this-> _Rate;  }

	//Property Set :
	void UpdateRate(float NewRate) { 
		
		this->_Rate = NewRate;
		_Update();
	}

	__declspec(property(get = getCurrencyCountry))string Country;
	__declspec(property(get = getCurrencyCode))string CurrencyCode;
	__declspec(property(get = getCurrencyName))string CurrencyName;
	__declspec(property(get = getRate , put = setReat))float Rate;


	static clsCurrency FindByCountryName(string CountryName)
	{
		//vector <clsCurrency> vCurrencies;

		CountryName = clsString::UpperAllString(CountryName);

		fstream MyFile;
		MyFile.open("File_Database/Currencies.txt", ios::in);//read Only

		if (MyFile.is_open()) {
			string Line;
			while (getline(MyFile, Line))
			{
				clsCurrency Currency = _ConvertLineToCurrencyObject(Line);
				if (clsString::UpperAllString(Currency.Country) == CountryName) {
					MyFile.close();
					return Currency;
				}
				//vCurrencies.push_back(Currency);
			}
			MyFile.close();
		}
		return _GetEmptyCurrencyObject();
	}

	static clsCurrency FindByCountryCode(string CurrencyCode)
	{

		CurrencyCode = clsString::UpperAllString(CurrencyCode);

		//vector <clsCurrency> vCurrencies;

		fstream MyFile;
		MyFile.open("File_Database/Currencies.txt", ios::in);//read Only

		if (MyFile.is_open()) {
			string Line;
			while (getline(MyFile, Line))
			{
				clsCurrency Currency = _ConvertLineToCurrencyObject(Line);
				if (Currency.CurrencyCode == CurrencyCode) {
					MyFile.close();
					return Currency;
				}
				//vCurrencies.push_back(Currency);
			}
			MyFile.close();
		}
		return _GetEmptyCurrencyObject();
	}

	static bool IsCountryExistByCode(string CurrencyCode) {
		clsCurrency Currency = FindByCountryCode(CurrencyCode);
		return (!Currency.IsEmpty());
	}

	static bool IsCountryExistByName(string CountryName) {
		clsCurrency Currency = FindByCountryName(CountryName);
		return (!Currency.IsEmpty());
	}

	static vector <clsCurrency> GetCurrenciesList() {
		return _LoadCurrenciesFormFile();
	}

	float ConvertToUSD(float Amount)
	{
		return (float)(Amount / Rate);
	}


	float ConvertToOtherCurrency(float Amount, clsCurrency CountryTo)
	{
		return (float)(ConvertToUSD(Amount) * CountryTo.Rate);
	}


};