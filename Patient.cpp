#include "Patient.h"
Patient::Patient() : Person()
{
	this->age = 0;
	this->balance = 0;
	this->gender = copy("Unknown");
}
Patient::Patient(const Patient& rhs) : Person(rhs)
{
	this->age = rhs.age;
	this->balance = rhs.balance;
	this->gender = copy(rhs.gender);
}
bool Patient::operator==(const Patient& rhs)
{
	if (id == rhs.id)
	{
		return true;
	}
	else
	{
		return false;
	}
}
void Patient::setAge(int age)
{
	this->age = age;
}
void Patient::setGender(const char* gender)
{
	if (this->gender)
	{
		delete[]this->gender;
	}
	this->gender = copy(gender);
}
void Patient::setBalance(float balance)
{
	this->balance = balance;
}
int Patient::getAge() const
{
	return age;
}
float Patient::getBalance() const
{
	return balance;
}
char* Patient::getGender() const
{
	return gender;
}
ostream& operator<<(ostream& out, const Patient& rhs)
{
	out << endl;
	out << "Patient ID: " << rhs.getId() << endl;
	out << "Patient Name: " << rhs.getName() << endl;
	out << "Patient Gender: " << rhs.getGender() << endl;
	out << "Patient Contact: " << rhs.getContact() << endl;
	out << "Patient Balance: " << rhs.getBalance() << endl;
	return out;
}
Patient& Patient::operator+=(float amount)
{
	this->balance = this->balance + amount;
	return *this;
}
Patient& Patient::operator-=(float amount)
{
	this->balance -= amount;
	return *this;
}
Patient& Patient::operator=(const Patient& rhs)
{
	if (this != &rhs)
	{
		Person::operator=(rhs);
		age = rhs.age;
		balance = rhs.balance;
		if (gender)
		{
			delete[]gender;
		}
		gender = copy(rhs.gender);
	}
	return *this;
}
void Patient::printDetails()
{
	cout << *this;
}
void Patient::displayMenu()
{
	cout << endl;
	cout << "Welcome, " << getName() << endl;
	cout << "Balance: PKR " << getBalance() << endl;
	cout << "==================================" << endl;
	cout << "1. Book Appointment" << endl;
	cout << "2. Cancel Appointment" << endl;
	cout << "3. View My Appointments" << endl;
	cout << "4. View My Medical Records" << endl;
	cout << "5. View My Bills" << endl;
	cout << "6. Pay Bill" << endl;
	cout << "7.Top Up Balance" << endl;
	cout << "8. Logout" << endl;
}
Patient::~Patient()
{
	if (gender)
	{
		delete[]gender;
	}
}
