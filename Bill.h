#pragma once
#include <iostream>
using namespace std;
class Bill
{
private:
	int id;
	int patientId;
	int appointmentId;
	float amount;
	char* status;
	char* date;
	char* copy(const char* name);
public:
	Bill();
	Bill(int id, int patientId, int appointmentId, float amount, const char* date, const char* status);
	Bill(const Bill& rhs);
	Bill& operator=(const Bill& other);
	int getId() const;
	int getPatientId() const;
	int getAppointmentId() const;
	float getAmount() const;
	char* getStatus() const;
	char* getDate() const;
	void printDetails();
	void setStatus(const char* newStatus);
	friend ostream& operator<<(ostream& out, const Bill& rhs);
	~Bill();

};
