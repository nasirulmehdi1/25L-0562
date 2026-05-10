#pragma once
#include <iostream>
using namespace std;
class Appointment
{
private:
	int id;
	int patientId;
	int doctorId;
	char* Date;
	char* timeSlot;
	char* Status;
	bool isEqual(const char*,const char*) const;
	char* copy(const char* name);
public:
	Appointment();
	Appointment(int id, int patientId, int doctorId, const char* date, const char* timeslot, const char* status);
	Appointment(const Appointment& rhs);
	int getId() const;
	int getPatientId() const;
	int getDoctorId()const;
	char* getDate() const;
	char* getTimeSlot() const;
	char* getStatus()const;
	void setStatus(const char* newStatus);
	bool operator==(const Appointment& other) const;
	friend ostream& operator<<(ostream& out, const Appointment&);
	Appointment& operator=(const Appointment&);
	~Appointment();
};
