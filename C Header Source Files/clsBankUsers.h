#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include "clsPerson.h"
#include "clsString.h"
#include "clsDate.h"
#include "clsUtil.h"


using namespace std;

class clsBankUsers : public clsPerson
{

	struct stLoginRegisterRecord;

	enum enMode {
		EmptyMode = 0,
		UpdateMode = 1,
		AddnewMode = 2,
	};

	enMode _Mode;
	string _UserName;
	string _Password;
	int _Permissions;
	bool _MarkForDelete = false;

	static clsBankUsers _ConvertLineToUserObject(string& Line, string Seperator = "/##/")
	{
		vector<string> vUserInfo = clsString::Split(Line, Seperator);
		return clsBankUsers(enMode::UpdateMode, vUserInfo[0], vUserInfo[1], vUserInfo[2],
			vUserInfo[3], vUserInfo[4], clsUtil::DecryptText(vUserInfo[5]), stoi(vUserInfo[6]));

	}

	static stLoginRegisterRecord _ConvertLineToLoginRegisterRecordObject(string& Line, string Seperator = "/##/")
	{
		vector<string> vRecordInfo = clsString::Split(Line, Seperator);

		stLoginRegisterRecord Record;

		Record.Date = vRecordInfo[0];
		Record.UserName = vRecordInfo[1];
		Record.Password = clsUtil::DecryptText(vRecordInfo[2]);
		Record.Permissions = stoi(vRecordInfo[3]);

		return Record;

	}

	static string _ConvertUserObjectToLine(clsBankUsers User, string Seperator = "/##/")
	{
		string UserRecord = "";
		UserRecord += User.FirstName + Seperator;
		UserRecord += User.LastName + Seperator;
		UserRecord += User.Email + Seperator;
		UserRecord += User.PhoneNumber + Seperator;
		UserRecord += User.UserName + Seperator;
		UserRecord += clsUtil::EncryptText(User.Password) + Seperator;
		UserRecord += to_string(User.Permissions);
		return UserRecord;
	}

	static vector <clsBankUsers> _LoadUsersDateFormFile()
	{
		vector <clsBankUsers> vUsers;

		fstream MyFile;
		MyFile.open("File_Database/Users.txt", ios::in);//read Only

		if (MyFile.is_open()) {
			string Line;
			while (getline(MyFile, Line))
			{
				clsBankUsers User = _ConvertLineToUserObject(Line);

				vUsers.push_back(User);
			}
			MyFile.close();
		}
		return vUsers;

	}

	static vector <stLoginRegisterRecord> _LoadLoginRegisterRecordFormFile()
	{
		vector <stLoginRegisterRecord> vLoginRegisterRecords;

		fstream MyFile;
		MyFile.open("File_Database/UsersLog.txt", ios::in);//read Only

		if (MyFile.is_open()) {
			string Line;
			while (getline(MyFile, Line))
			{
				stLoginRegisterRecord LoginRegisterRecord = _ConvertLineToLoginRegisterRecordObject(Line);

				vLoginRegisterRecords.push_back(LoginRegisterRecord);
			}
			MyFile.close();
		}
		return vLoginRegisterRecords;

	}

	static void _SaveUserDatetoFile(vector <clsBankUsers> vUsers)
	{
		fstream MyFile;
		MyFile.open("File_Database/Users.txt", ios::out);

		string DateLine;

		if (MyFile.is_open()) {
			for (clsBankUsers C : vUsers)
			{
				if (C.MarkForDelete == false) {
					DateLine = _ConvertUserObjectToLine(C);
					MyFile << DateLine << endl;
				}
			}
			MyFile.close();
		}

	}

	void _Update()
	{
		vector <clsBankUsers> _vUsers;
		_vUsers = _LoadUsersDateFormFile();

		for (clsBankUsers& V : _vUsers)
		{
			if (V.UserName == _UserName)
			{
				V = *this;
				break;
			}
		}
		_SaveUserDatetoFile(_vUsers);

	}

	void _AddNew()
	{
		_AddDataLineToFile(_ConvertUserObjectToLine(*this));
	}

	void _AddDataLineToFile(string  stDataLine)
	{
		fstream MyFile;
		MyFile.open("File_Database/Users.txt", ios::out | ios::app);

		if (MyFile.is_open())
		{
			MyFile << stDataLine << endl;
			MyFile.close();
		}

	}

	static clsBankUsers _GetEmptyUserObject() {
		return clsBankUsers(enMode::EmptyMode, "", "", "", "", "", "", 0);
	}

	string _PrepareLogInRecord(string Seperator = "/##/") {

		return clsDate::GetSystemDateTimeString() + Seperator
			+ _UserName + Seperator
			+ clsUtil::EncryptText(_Password) + Seperator
			+ to_string(_Permissions);
	}

public:

	static struct stLoginRegisterRecord {

		string Date;
		string UserName;
		string Password;
		int Permissions;

	};

	enum enPermissions {
		eAll = -1, pListClient = 1, pAddNewClient = 2, pDeleteClient = 4, pUpdateClient = 8,
		pFindClient = 16, pTransacions = 32, pManageUsers = 64, pChangepass = 128, pLoginRegister = 256
	};


	clsBankUsers(enMode Mode, string FirstName, string LastName, string Email, string PhoneNumber
		, string UserName, string Password, int Permissions) :
		clsPerson(FirstName, LastName, Email, PhoneNumber)
	{
		this->_Mode = Mode;
		this->_UserName = UserName;
		this->_Password = Password;
		this->_Permissions = Permissions;
	}

	bool IsEmpty() { return _Mode == enMode::EmptyMode; }

	//Property
	//Read Only : 
	string getUserName() { return this->_UserName; }
	//Property set
	void setPassword(string Password) { this->_Password = Password; }
	void setPermissions(int Permissions) { this->_Permissions = Permissions; }
	void setMarkForDelete(bool MarkForDelete) { this->_MarkForDelete = MarkForDelete; }
	//Property get
	string getPassword() { return this->_Password; }
	int getPermissions() { return this->_Permissions; }
	bool getMarkForDelete() { return this->_MarkForDelete; }

	__declspec(property(get = getUserName))string UserName;
	__declspec(property(get = getPassword, put = setPassword))string Password;
	__declspec(property(get = getPermissions, put = setPermissions))int Permissions;
	__declspec(property(get = getMarkForDelete, put = setMarkForDelete))bool MarkForDelete;


	static clsBankUsers Find(string UserName)
	{
		vector <clsBankUsers> vUsers;

		fstream MyFile;
		MyFile.open("File_Database/Users.txt", ios::in);//read Only

		if (MyFile.is_open()) {
			string Line;
			while (getline(MyFile, Line))
			{
				clsBankUsers User = _ConvertLineToUserObject(Line);
				if (User.UserName == UserName) {
					MyFile.close();
					return User;
				}
				vUsers.push_back(User);
			}
			MyFile.close();
		}
		return _GetEmptyUserObject();
	}

	static clsBankUsers Find(string UserName, string Password)
	{
		vector <clsBankUsers> vUsers;

		fstream MyFile;
		MyFile.open("File_Database/Users.txt", ios::in);//read Only

		if (MyFile.is_open()) {
			string Line;
			while (getline(MyFile, Line))
			{
				clsBankUsers User = _ConvertLineToUserObject(Line);
				if (User.UserName == UserName && User.Password == Password) {
					MyFile.close();
					return User;
				}
				vUsers.push_back(User);
			}
			MyFile.close();
		}
		return _GetEmptyUserObject();
	}

	enum enSaveResults { svFaildEmptyObject = 0, svScceeded = 1, svFaildAccountNumberExists = 2 };

	enSaveResults Save()
	{
		switch (_Mode)
		{

		case enMode::EmptyMode:
		{
			return enSaveResults::svFaildEmptyObject;
			break;
		}

		case enMode::UpdateMode:
		{
			_Update();
			return enSaveResults::svScceeded;
			break;
		}
		case enMode::AddnewMode:
		{
			if (clsBankUsers::IsUserExist(_UserName)) {
				return enSaveResults::svFaildAccountNumberExists;
			}
			else {
				_AddNew();
				_Mode = enMode::UpdateMode;
				return enSaveResults::svScceeded;
				break;
			}

		}
		}

	}

	static bool IsUserExist(string UserName) {
		clsBankUsers User = Find(UserName);
		return (!User.IsEmpty());
	}

	bool Delete() {
		vector <clsBankUsers> _vUsers;
		_vUsers = _LoadUsersDateFormFile();

		for (clsBankUsers& C : _vUsers) {
			if (C.UserName == _UserName) {
				C.MarkForDelete = true;
				break;
			}
		}

		_SaveUserDatetoFile(_vUsers);
		*this = _GetEmptyUserObject();
		return true;
	}

	static clsBankUsers GetAddNewUser(string UserName)
	{
		return clsBankUsers(enMode::AddnewMode, "", "", "", "", UserName, "", 0);
	}

	static vector <clsBankUsers> GetUsersList() {
		return _LoadUsersDateFormFile();
	}

	bool CheckAccessPermission(enPermissions Permission)
	{
		if (this->Permissions == enPermissions::eAll) {
			return true;
		}

		if ((Permission & this->Permissions) == Permission) {
			return true;
		}
		else {
			return false;
		}

	}

	void RegisterlogIn()
	{

		string stDateLine = _PrepareLogInRecord();

		fstream MyFile;
		MyFile.open("File_Database/UsersLog.txt", ios::out | ios::app);

		if (MyFile.is_open())
		{
			MyFile << stDateLine << endl;
			MyFile.close();
		}

	}

	static vector <stLoginRegisterRecord> GetLoginRegisterRecordList() {
		return _LoadLoginRegisterRecordFormFile();
	}

};

