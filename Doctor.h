#pragma once
#include "Person.h"
#include <iostream>
using namespace std;
class Doctor : public Person
{
	
private:
	char* specialization;
	float consultationFee;
public:
	Doctor();
	Doctor(const char* name,int id,const char* password,const char* contact, const char* specialization, float consulationFee) : Person(name, id, password,contact)
	{
		this->specialization = copy(specialization);
		this->consultationFee = consulationFee;
	}
	Doctor(const Doctor& doc);
	bool operator==(const Doctor&);
	friend ostream& operator<<(ostream& out, const Doctor&);
	Doctor& operator=(const Doctor& rhs);
	void setSpecialization(const char* specialization);
	void setConsulationFee(float fee);
	float getConsulationFee() const;
	char* getSpecialization() const;
	void displayMenu();
	void printDetails();
	~Doctor();
};