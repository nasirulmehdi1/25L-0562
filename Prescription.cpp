#include "Prescription.h"
void Prescription::copyStatic(char arr[],const char* rhs,int maxlen)
{
	int i = 0;
	while (rhs[i] != '\0'&&i<maxlen)
	{
		arr[i] = rhs[i];
		i++;
	}
	arr[i] = '\0';
}
char* Prescription::copy(const char* name)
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
void Prescription::copyArray(char arr[], char rhs[])
{
	int i = 0;
	while (rhs[i] != '\0')
	{
		arr[i] = rhs[i];
		i++;
	}
	arr[i] = '\0';
}
Prescription::Prescription()
{
	id = 0;
	appointmentId = 0;
	patientId = 0;
	doctorId = 0;
	date = copy("Unknown");
	copyStatic(medicine, "Unknown",499);
	copyStatic(notes, "Unknown",299);
}
Prescription::Prescription(int id, int appointmentId, int patientId, int doctorId, const char* date, const char* medicine, const char* notes)
{
	this->id = id;
	this->appointmentId = appointmentId;
	this->patientId = patientId;
	this->doctorId = doctorId;
	this->date = copy(date);
	copyStatic(this->medicine, medicine,499);
	copyStatic(this->notes, notes,299);
	


}

Prescription::Prescription(const Prescription& rhs)
{
	id = rhs.id;
	appointmentId = rhs.appointmentId;
	patientId = rhs.patientId;
	doctorId = rhs.doctorId;
	date = copy(rhs.date);
	copyStatic(this->medicine, rhs.medicine,499);
	copyStatic(this->notes, rhs.notes, 299);
	
}
Prescription::~Prescription()
{
	if (date)
	{
		delete[]date;
	}
	
}
Prescription& Prescription::operator=(const Prescription& rhs)
{
	if (&rhs != this)
	{
		id = rhs.id;
		appointmentId = rhs.appointmentId;
		doctorId = rhs.doctorId;
		patientId = rhs.patientId;
		if (date)
		{
			delete[]date;
		}
		date = copy(rhs.date);
		copyStatic(this->medicine, rhs.medicine,499);
		copyStatic(this->notes, rhs.notes,299);
		
	}
	return *this;
}
int Prescription::getId() const
{
	return id;
}
int Prescription::getAppointment() const
{
	return appointmentId;
}
int Prescription::getPatientId() const
{
	return patientId;
}
int Prescription::getDoctorId() const
{
	return doctorId;
}
char* Prescription::getDate() const
{
	return date;
}
const char* Prescription::getMedicines() const
{
	return medicine;
}
const char* Prescription::getNotes() const
{
	return notes;
}
ostream& operator<<(ostream& out, const Prescription& rhs)
{
	out << "Prescription Details" << endl;
	out << "Prescription ID: " << rhs.getId() << " | " << "Appointment ID: " << rhs.getAppointment() << " | " << "Date: " << rhs.getDate() << endl;
	out << "Medicine: " << rhs.getMedicines() << endl;
	out << "Notes: " << rhs.getNotes() << endl;
	return out;
}
void Prescription::printDetails()
{
	cout << *this;
}