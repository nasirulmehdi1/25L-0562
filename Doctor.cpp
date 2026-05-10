#include "Doctor.h"
Doctor::Doctor(): Person()
{
	this->specialization = copy("Unknown");
	this->consultationFee = 0;
}
Doctor::Doctor(const Doctor& rhs) : Person(rhs)
{
	this->consultationFee = rhs.consultationFee;
	this->specialization = copy(rhs.specialization);
}
Doctor::~Doctor()
{
	
	if (specialization)
	{
		delete[]specialization;
	}
}
bool Doctor::operator==(const Doctor& rhs)
{
	if (this->id == rhs.id)
	{
		return true;
	}
	else
	{
		return false;
	}
}
ostream& operator<<(ostream& out, const Doctor& rhs)
{
	out << endl;
	out << "Doctor ID: " << rhs.getId() << endl;
	out << "Doctor Name: " << rhs.getName() << endl;
	out << "Doctor Specialization: " << rhs.specialization << endl;
	out << "Contact Number: " << rhs.getContact() << endl;
	out << "Consultation Fee: " << rhs.consultationFee << endl;
	return out;
}
void Doctor::setConsulationFee(float fee)
{
	this->consultationFee = fee;
}
void Doctor::setSpecialization(const char* specialization)
{
	if (this->specialization)
	{
		delete[] this->specialization;
	}
	this->specialization = copy(specialization);
}
float Doctor::getConsulationFee()const
{
	return consultationFee;
}
char* Doctor::getSpecialization() const
{
	return specialization;
}
void Doctor::printDetails()
{
	cout << *this; //<< operator
}
void Doctor::displayMenu()
{
	cout << endl;
	cout << "Welcome, Dr." << getName() << " | Specialization: " << getSpecialization() << endl;
	cout << "================================================================================" << endl;
	cout << "1. View Today's Appointments" << endl;
	cout << "2. Mark Appointment Complete" << endl;
	cout << "3. Mark Appointment No-Show" << endl;
	cout << "4. Write Prescription" << endl;
	cout << "5. View Patient Medical History" << endl;
	cout << "6. Logout" << endl;

}
Doctor& Doctor::operator=(const Doctor& rhs)
{
	if (this != &rhs)
	{
		Person::operator=(rhs);
		if (specialization)
		{
			delete[]specialization;
		}
		specialization = copy(rhs.specialization);
		consultationFee = rhs.consultationFee;
	}
	return *this;
}