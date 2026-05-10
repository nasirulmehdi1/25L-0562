#pragma once
#include <iostream>
#include "Person.h"
using namespace std;
class Patient: public Person
{
private:
	int age;
	char* gender;
	float balance;
public:
	Patient();
	Patient(const char* name, int id, const char* password, const char* contact, int age, const char* gender, float balance) : Person(name, id, password, contact)
	{
		this->age = age;
		this->gender = copy(gender);
		this->balance = balance;
	}
	Patient(const Patient& p);
	bool operator==(const Patient& rhs);
	friend ostream& operator<<(ostream& out, const Patient& rhs);
	Patient& operator+=(float amount);
	Patient& operator-=(float amount);
	Patient& operator=(const Patient& rhs);
	void setAge(int age);
	void setGender(const char* gender);
	void setBalance(float Balance);
	int getAge() const;
	char* getGender() const;
	float getBalance() const;
	void printDetails();
	void displayMenu();
	~Patient();

};