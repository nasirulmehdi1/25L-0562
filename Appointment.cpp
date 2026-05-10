#include "Appointment.h"
char* Appointment::copy(const char* name)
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
Appointment::Appointment()
{
	id = 0;
	patientId = 0;
	doctorId = 0;
	Date = nullptr;
	timeSlot = nullptr;
	Status = nullptr;

}
Appointment::Appointment(int id, int patientId,  int doctorId, const char* date, const char* timeslot, const char* status)
{
	this->id = id;
	this->patientId = patientId;
	this->doctorId = doctorId;
	this->Date = copy(date);
	this->timeSlot = copy(timeslot);
	this->Status = copy(status);

}
int Appointment::getId() const
{
	return id;
}
int Appointment::getDoctorId() const
{
	return doctorId;
}
int Appointment::getPatientId() const
{
	return patientId;
}

bool Appointment::isEqual(const char* lhs,const char* rhs) const
{
	int j = 0;
	for (int i = 0; lhs[i]!='\0'&&rhs[i]!='\0'; i++) //checks if both dont reach null terminator (length)
	{
		if (lhs[i] != rhs[i])
		{
			return false;
		}
		j++;
	}
	if (lhs[j] == rhs[j]) // both must reach null terminator if they are equal
	{
		return true;
	}
	else
	{
		return false;
	}
}
bool Appointment::operator==(const Appointment& rhs) const
{
	if (this->doctorId != rhs.doctorId)
	{
		return false;
	}
	if (!isEqual(this->Date, rhs.Date))
	{
		return false;
	}
	if (isEqual(this->Status, "cancelled")||isEqual(rhs.Status,"cancelled"))
	{
		return false;
	}
	if (!isEqual(this->timeSlot, rhs.timeSlot))
	{
		return false;
	}
	return true;
}
ostream& operator<<(ostream& out, const Appointment& rhs)
{
	out << "Appointment ID: " << rhs.id << " | " << "Patient ID: " << rhs.patientId << " | " << "Doctor ID: " << rhs.doctorId << " | " << "Date: " << rhs.Date << " | " << "Time Slot: " << rhs.timeSlot << " | " << "Status: " << rhs.Status << endl;
	return out;
}
Appointment::Appointment(const Appointment& rhs)
{
	this->id = rhs.getId();
	this->patientId = rhs.getPatientId();
	this->doctorId = rhs.getDoctorId();
	this->Date = copy(rhs.Date);
	this->timeSlot = copy(rhs.timeSlot);
	this->Status = copy(rhs.Status);


}
char* Appointment::getDate() const
{
	return Date;
}
char* Appointment::getTimeSlot() const
{
	return timeSlot;
}
char* Appointment::getStatus()const
{
	return Status;
}
Appointment& Appointment::operator=(const Appointment& rhs)
{
	if (this != &rhs)
	{


		this->id = rhs.id;
		this->patientId = rhs.patientId;
		this->doctorId = rhs.doctorId;
		if (Date)
		{
			delete[]Date;
		}
		Date = copy(rhs.Date);
		if (timeSlot)
		{
			delete[]timeSlot;
		}
		timeSlot = copy(rhs.timeSlot);
		if (Status)
		{
			delete[]Status;
		}
		Status = copy(rhs.Status);
	}
	return *this;
}
void Appointment::setStatus(const char* newStatus)
{
	if (Status)
	{
		delete[]Status;
	}
	Status = copy(newStatus);
	
}
Appointment::~Appointment()
{
	
	if (Date)
	{
		delete[]Date;
	}
	if (timeSlot)
	{
		delete[]timeSlot;
	}
	if (Status)
	{
		delete[]Status;
	}
}