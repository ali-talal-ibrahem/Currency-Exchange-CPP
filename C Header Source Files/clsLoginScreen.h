#pragma once
#include "clsCurrencyMainScreen.h"
#include "clsBankUsers.h"
#include "clsScreen.h"
#include "Global.h"
#include "clsInputValidate.h"


class clsLoginScreen : protected clsScreen
{

	static bool _Login()
	{
		string UserName, Password;

		short Error = 3;
		while (true) {

			cout << "Please Enter a User Name:";
			UserName = clsInputValidate::ReadString();

			if (clsBankUsers::IsUserExist(UserName)) break;

			Error--;
			cout << "\nUser Name is InCorrect!\n";
			cout << "You have " << Error << " Trials to Login\n\n\a";

			if (Error == 0) {
				system("cls");
				system("COLOR 4F");
				cout << "\n\n\n\nYour are Locked after 3 Faild Trails!\n\n\n\n\n\a";
				return false;
			}

		}

		CurrentUser = clsBankUsers::Find(UserName);

		Error = 3;
		while (true) {

			cout << "PLease Enter Password : ";
			Password = clsInputValidate::ReadString();

			if (Password == CurrentUser.Password) break;

			Error--;
			cout << "\nPassword is InCorrect!\n";
			cout << "You have " << Error << " Trials to Login\n\n\a";

			if (Error == 0) {
				system("cls");
				system("COLOR 4F");
				cout << "\n\n\n\nYour are Locked after 3 Faild Trails!\n\n\n\n\n\a";
				return false;
			}

		}

		
		clsCurrencyMainScreen::ShowCurrencyMainMenue();

	}

public:

	static bool ShowLoginScreen()
	{
		system("cls");
		_DrawScreenHeader("Login Screen");
		return _Login();
	}


};
