#pragma once
#include<iostream>
#include<string>
using namespace std;
class clsPerson {
	string _FirstName;
	string _LastName;
	string _Email;
	string _PhoneNumber;
public:

	clsPerson(string FirstName, string LastName, string Email, string PhoneNumber) {

		this->_FirstName = FirstName;
		this->_LastName = LastName;
		this->_Email = Email;
		this->_PhoneNumber = PhoneNumber;
	}
	// Property set:
	void setFirstName(string FirstName) { this->_FirstName = FirstName; }
	void setLastName(string LastName) { this->_LastName = LastName; }
	void setEmail(string Email) { this->_Email = Email; }
	void setPhoneNumber(string PhoneNumber) { this->_PhoneNumber = PhoneNumber; }
	// Property get:
	string getFirstName() { return this->_FirstName; }
	string getLastName() { return this->_LastName; }
	string getFullName() { return this->_FirstName + " " + this->_LastName; }
	string getEmail() { return this->_Email; }
	string getPhoneNumber() { return this->_PhoneNumber; }

	__declspec(property(get = getFirstName, put = setFirstName)) string FirstName;
	__declspec(property(get = getLastName, put = setLastName)) string LastName;
	__declspec(property(get = getFullName)) string FullName;
	__declspec(property(get = getEmail, put = setEmail)) string Email;
	__declspec(property(get = getPhoneNumber, put = setPhoneNumber)) string PhoneNumber;

};
