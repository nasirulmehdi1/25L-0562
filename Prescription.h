#pragma once
#include <iostream>
using namespace std;
class Prescription
{
private:
	int id;
	int appointmentId;
	int patientId;
	int doctorId;
	char* date;
	char medicine[500];
	char notes[300];
	char* copy(const char* name);
	void copyStatic(char arr[], const char* name,int maxlen);
	void copyArray(char arr[], char rhs[]);
public:
	Prescription();
	Prescription(int id, int appointmentId, int patientId, int doctorId, const char* date, const char* medicine, const char* notes);
	Prescription(const Prescription& rhs);
	~Prescription();
	Prescription& operator=(const Prescription& rhs);
	void printDetails();
	int getId() const;
	int getPatientId() const;
	int getAppointment() const;
	int getDoctorId() const;
	char* getDate() const;
	const char* getMedicines() const;
	const char* getNotes() const;
	friend ostream& operator<<(ostream& out, const Prescription& rhs);
};
