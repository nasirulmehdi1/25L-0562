#pragma once
#define _CRT_SECURE_NO_WARNINGS
#include "Storage.h"
#include "Doctor.h"
#include "Appointment.h"
#include "Patient.h"
#include "Bill.h"
#include "Prescription.h"
#include "Admin.h"
#include "Exception.h"
#include <iostream>
#include <fstream>
#include <ctime>
using namespace std;
class FileHandler
{
public:
	static int StringToInteger(const char*);
    static float StringToFloat(const char*);
	static void savePatients(Storage<Patient>& patients); //static so that it can be called without having to make File handler object
	static void saveDoctors(Storage<Doctor>& doctors);
	static void saveAppointments(Storage<Appointment>& appointments);
	static void saveBills(Storage<Bill>& bills);
	static void savePrescription(Storage<Prescription>& p);
	static void loadPatients(Storage<Patient>& patients);
	static void loadDoctors(Storage<Doctor>& doctors);
	static void loadAppointments(Storage<Appointment>& appointments);
	static void loadBills(Storage<Bill>& bills);
	static void loadPrescriptions(Storage<Prescription>& prescriptions);
	static void loadAdmin(Storage<Admin>& admin);
	static void logSecurityEvent(const char* role, int id, const char* result);
	static void UpdatePatientByID(Storage<Patient>& patients, Patient& p);
	static void UpdateAppointmentById(Storage<Appointment>& appointments, Appointment& a);
	static void UpdateBillByID(Storage<Bill>& bills, Bill& b);
	static void RemovePatientByID(Storage<Patient>& patients, int ID);
	static void RemoveDoctorByID(Storage<Doctor>& doctors, int ID);
	static void RemoveAppointmentsByPatientID(Storage<Appointment>& appointments, int patientID);
	static void RemoveBillsByPatientID(Storage<Bill>& bills, int patientID);
	static void RemovePrescriptionByPatientID(Storage<Prescription>& prescriptions, int patientID);
	static void trimField(char* field);
	static void SaveDischargePatient(const Patient& p,Storage<Appointment>& appointments,Storage<Bill>& bills,Storage<Prescription>& prescriptions);
	
};

