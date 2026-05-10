#include "Bill.h"
char* Bill::copy(const char* name)
{
	int size = 0;
	for (int i = 0; name[i] != '\0'; i++)
	{
		size++;
	}
	char* returnName = new char[size + 1];
	for (int i = 0; name[i] != '\0'; i++)
	{	
		returnName[i] = name[i];
	}
	returnName[size] = '\0';
	return returnName;
}
Bill::Bill()
{
	id = 0;
	patientId = 0;
	appointmentId = 0;
	amount = 0;
	status = copy("Unknown");
	date = copy("Unknown");

}
Bill::Bill(int id, int patientId, int appointmentId, float amount, const char* date, const char* Status)
{
	this->id = id;
	this->patientId = patientId;
	this->appointmentId = appointmentId;
	this->amount = amount;
	this->date = copy(date);
	this->status = copy(Status);
}
Bill::Bill(const Bill& rhs)
{
	id = rhs.id;
	patientId = rhs.patientId;
	appointmentId = rhs.appointmentId;
	amount = rhs.amount;
	date = copy(rhs.date);
	status = copy(rhs.status);
}
Bill& Bill::operator=(const Bill& rhs)
{
	if (this != &rhs)
	{
		id = rhs.id;
		patientId = rhs.patientId;
		appointmentId = rhs.appointmentId;
		amount = rhs.amount;
		if (date)
		{
			delete[]date;
		}
		date = copy(rhs.date);
		if (status)
		{
			delete[]status;
		}
		status = copy(rhs.status);
	}
	return *this;

}
int Bill::getId() const
{
	return id;
}
int Bill::getPatientId() const
{
	return patientId;
}
int Bill::getAppointmentId() const
{
	return appointmentId;
}
float Bill::getAmount() const
{
	return amount;
}
char* Bill::getStatus() const
{
	return status;
}
char* Bill::getDate() const
{
	return date;
}
void Bill::setStatus(const char* newStatus) 
{
	if (status)
	{
		delete[]status;
	}
	status = copy(newStatus);
}
ostream& operator<<(ostream& out, const Bill& rhs)
{
	out << "Bill Description" << endl;
	out << "Bill ID: " << rhs.getId() << " | " << "Appointment ID: " << rhs.getAppointmentId() << " | " << "Amount PKR: " << rhs.getAmount() << " | " << "Status: " << rhs.getStatus() << " | " << "Date: " << rhs.getDate() << endl;
	return out;
}
void Bill::printDetails()
{
	cout << *this;
}
Bill::~Bill()
{
	if (date)
	{
		delete[]date;
	}
	if (status)
	{
		delete[]status;
	}
}

