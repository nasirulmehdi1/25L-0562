#include "FileHandler.h"
int FileHandler::StringToInteger(const char* string)
{
	
	int number=0;
	for (int i = 0; string[i]!='\0'; i++)
	{
		number = (number * 10) + (string[i] - 48);
	}
	return number;

}
float FileHandler::StringToFloat(const char* string)
{
	float number = 0;
	bool checker = false;
	int divisor = 1;
	float decimal=0;
	for (int i = 0; string[i] != '\0'; i++)
	{
		if (string[i] == '.')
		{
			checker = true;
			continue;
		}
		if (checker == false)
		{
			number = (number * 10) + (string[i] - 48);
		}
		else
		{
			float temp = float(string[i] - 48);
			for (int j = 0; j < divisor; j++)
			{
				temp = temp / 10;
			}
			decimal = decimal + temp;
			divisor++;
		}
		
	}
	number = number + decimal;
	return number;

}
void FileHandler::savePatients(Storage<Patient>& patients)
{
	ofstream file("patients.txt");
	if (file)
	{
		for (int i = 0 ; i < patients.size(); i++)
		{
			Patient p = patients.get(i);
			file << p.getId() << "," << p.getName() << "," << p.getAge() << "," << p.getGender() << "," << p.getContact() << "," << p.getPassword() << "," << p.getBalance() << endl;
		}
		file.close();
	}

}
void FileHandler::saveDoctors(Storage<Doctor>& doctors)
{
	ofstream file("doctors.txt");

	if (file)
	{
		for (int i = 0; i < doctors.size(); i++)
		{
			Doctor d = doctors.get(i);
			file << d.getId() << "," << d.getName() << "," << d.getSpecialization() << "," << d.getContact() << "," << d.getPassword() << "," << d.getConsulationFee() << endl;

		}
		file.close();
	}
}
void FileHandler::saveAppointments(Storage<Appointment>& appointments)
{
	ofstream file("appointments.txt");
	if (file)
	{
		for (int i = 0; i < appointments.size(); i++)
		{
			Appointment a = appointments.get(i);
			file << a.getId() << "," << a.getPatientId() << "," << a.getDoctorId() << "," << a.getDate() << "," << a.getTimeSlot() << "," << a.getStatus() << endl;
		}
		file.close();
	}
}
void FileHandler::saveBills(Storage<Bill>& bills)
{
	ofstream file("bills.txt");
	if (file)
	{
		for (int i = 0; i < bills.size(); i++)
		{
			Bill b = bills.get(i);
			file << b.getId() << "," << b.getPatientId() << "," << b.getAppointmentId() << "," << b.getAmount() << "," << b.getStatus() << "," << b.getDate() << endl;
		}
		file.close();
	}
}
void FileHandler::savePrescription(Storage<Prescription>& prescriptions)
{
	ofstream file("prescriptions.txt");
	if (file)
	{
		for (int i = 0; i < prescriptions.size(); i++)
		{
			Prescription p = prescriptions.get(i);
			file << p.getId() << "," << p.getAppointment() << "," << p.getPatientId() << "," << p.getDoctorId() << "," << p.getDate() << "," << p.getMedicines() << "," << p.getNotes() << endl;
		}	
		file.close();
	}
	
}
void FileHandler::loadPatients(Storage<Patient>& patients)
{
	ifstream file("patients.txt");
	if (!file)
	{
		throw FileNotFoundException();
	}

	if (file)
	{
		char* getline = new char[500];
		while (file.getline(getline, 500))
		{
			char** fields = new char* [7]; //there are seven fields
			for (int i = 0; i < 7; i++)
			{
				fields[i] = new char[100];
			}
			int fieldCount = 0;
			int fieldind = 0; //index
			for (int i = 0; getline[i] != '\0'; i++)
			{
				if (getline[i] == '\r' || getline[i] == '\n')
				{
					continue;
				}
				if (getline[i] == ',')
				{
					fields[fieldCount][fieldind] = '\0';
					fieldCount++; //move to next field
					fieldind = 0; //reset indexcount
				}
				else
				{
					fields[fieldCount][fieldind] = getline[i];
					fieldind++;
				}

			}
			fields[fieldCount][fieldind] = '\0';
			for (int i = 0; i < 7; i++)
			{
				trimField(fields[i]);
			}
			int id = StringToInteger(fields[0]);
			char* name = fields[1];
			int age = StringToInteger(fields[2]);
			char* gender = fields[3];
			char* contact = fields[4];
			char* password = fields[5];
			float balance = StringToFloat(fields[6]);

			Patient p(name, id, password, contact, age, gender, balance);
			patients.add(p);
			for (int i = 0; i < 7; i++)
			{
				delete[]fields[i];
			}
			delete[]fields;
		}
		delete[]getline;
		file.close();
	}
}
void FileHandler::loadDoctors(Storage<Doctor>& doctors)
{
	ifstream file("doctors.txt");
	if (!file)
	{
		throw FileNotFoundException();
	}
	if (file)
	{
		char* getline = new char[500];
		while (file.getline(getline, 500))
		{
			char** fields = new char* [6];
			for (int i = 0; i < 6; i++)
			{
				fields[i] = new char[100];
			}
			int fieldCount = 0;
			int index = 0;
			for (int i = 0; getline[i] != '\0'; i++)
			{
				if (getline[i] == '\r' || getline[i] == '\n')
				{
					continue;
				}
				if (getline[i] != ',')
				{
					fields[fieldCount][index] = getline[i];
					index++;
				}
				else
				{
					fields[fieldCount][index] = '\0';
					fieldCount++;
					index = 0;
				}
			}
			fields[fieldCount][index] = '\0';
			for (int i = 0; i < 6; i++)
			{
				trimField(fields[i]);
			}
			int id = StringToInteger(fields[0]);
			char* name = fields[1];
			char* specialization = fields[2];
			int specLen = 0;
			while (specialization[specLen] != '\0') specLen++;
			while (specLen > 0 && (specialization[specLen - 1] == ' ' || specialization[specLen - 1] == '\r' || specialization[specLen - 1] == '\n')) {
				specialization[specLen - 1] = '\0';
				specLen--;
			}
			char* contact = fields[3];
			char* password = fields[4];
			float consulationfee = StringToFloat(fields[5]);

			Doctor d(name, id, password, contact, specialization, consulationfee);
			doctors.add(d);
			for (int i = 0; i < 6; i++)
			{
				delete[]fields[i];
			}
			delete[]fields;
		}
		delete[]getline;
		file.close();
	}
}
void FileHandler::loadAppointments(Storage<Appointment>& appointments)
{
	ifstream file("appointments.txt");
	if (!file)
	{
		throw FileNotFoundException();
	}
	else
	{
		char* getline = new char[500];
		while (file.getline(getline, 500))
		{
			char** fields = new char* [6];
			for (int i = 0; i < 6; i++)
			{
				fields[i] = new char[100];
			}
			int fieldCount = 0;
			int index = 0;
			for (int i = 0; getline[i] != '\0'; i++)
			{
				if (getline[i] == '\r' || getline[i] == '\n')
				{
					continue;
				}
				if (getline[i] != ',')
				{
					fields[fieldCount][index] = getline[i];
					index++;
				}
				else
				{
					fields[fieldCount][index] = '\0';
					fieldCount++;
					index = 0;
				}
			}
			fields[fieldCount][index] = '\0';
			for (int i = 0; i < 6; i++)
			{
				trimField(fields[i]);
			}
			int id = StringToInteger(fields[0]);
			int pId = StringToInteger(fields[1]);
			int dId = StringToInteger(fields[2]);
			char* date = fields[3];
			char* timeSlot = fields[4];
			char* Status = fields[5];
			Appointment A(id, pId, dId, date, timeSlot, Status);
			appointments.add(A);
			for (int i = 0; i < 6; i++)
			{
				delete[]fields[i];

			}
			delete[]fields;
		}
		delete[]getline;
		
	}
}
void FileHandler::loadBills(Storage<Bill>& bills)
{
	ifstream file("bills.txt");
	if (!file)
	{
		throw FileNotFoundException();
	}
	else
	{
		char* getline = new char[500];
		while (file.getline(getline, 500))
		{
			char** fields = new char* [6];
			for (int i = 0; i < 6; i++)
			{
				fields[i] = new char[100];
			}
			int fieldCount = 0;
			int index = 0;
			for (int i = 0; getline[i] != '\0'; i++)
			{
				if (getline[i] == '\r' || getline[i] == '\n')
				{
					continue;
				}
				if (getline[i] != ',')
				{
					fields[fieldCount][index] = getline[i];
					index++;
				}
				else
				{
					fields[fieldCount][index] = '\0';
					fieldCount++;
					index = 0;
				}
			}
			fields[fieldCount][index] = '\0';
			for (int i = 0; i < 6; i++)
			{
				trimField(fields[i]);
			}
			int id = StringToInteger(fields[0]);
			int pId = StringToInteger(fields[1]);
			int aId = StringToInteger(fields[2]);
			float amount = StringToFloat(fields[3]);
			char* status = fields[4];
			char* date = fields[5];

			Bill B(id, pId, aId, amount, date, status);
			bills.add(B);
			for (int i = 0; i < 6; i++)
			{
				delete[]fields[i];
			}
			delete[]fields;



		}
		delete[]getline;
	}
}
void FileHandler::loadPrescriptions(Storage<Prescription>& prescriptions)
{
	ifstream file("prescriptions.txt");
	if (!file)
	{
		throw FileNotFoundException();
	}

	if (file)
	{
		char* getline = new char[500];
		while (file.getline(getline, 500))
		{
			char** fields = new char* [7]; //there are seven fields
			for (int i = 0; i < 7; i++)
			{
				fields[i] = new char[600];
			}
			int fieldCount = 0;
			int fieldind = 0; //index
			for (int i = 0; getline[i] != '\0'; i++)
			{
				if (getline[i] == '\r' || getline[i] == '\n')
				{
					continue;
				}
				if (getline[i] == ',')
				{
					fields[fieldCount][fieldind] = '\0';
					fieldCount++; //move to next field
					fieldind = 0; //reset indexcount
				}
				else
				{
					fields[fieldCount][fieldind] = getline[i];
					fieldind++;
				}

			}
			fields[fieldCount][fieldind] = '\0';
			for (int i = 0; i < 7; i++)
			{
				trimField(fields[i]);
			}
			int id = StringToInteger(fields[0]);
			int aId = StringToInteger(fields[1]);
			int pID = StringToInteger(fields[2]);
			int dId = StringToInteger(fields[3]);
			char* date = fields[4];
			char* medicine = fields[5];
			char* notes = fields[6];

			Prescription p(id, aId, pID, dId, date, medicine, notes);
			prescriptions.add(p);
			for (int i = 0; i < 7; i++)
			{
				delete[]fields[i];
			}
			delete[]fields;
		}
		delete[]getline;
		file.close();
	}
}
void FileHandler::loadAdmin(Storage<Admin>& admin)
{
	ifstream file("admin.txt");
	if (!file)
	{
		throw FileNotFoundException();
	}
	else
	{
		char* getline = new char[500];
		while (file.getline(getline, 500))
		{
			char** fields = new char*[3];
			for (int i = 0; i < 3; i++)
			{
				fields[i] = new char[100];
			}
			int fieldCount = 0;
			int index = 0;
			for (int i = 0; getline[i] != '\0'; i++)
			{
				if (getline[i] == '\r' || getline[i] == '\n')
				{
					continue;
				}
				if (getline[i] != ',')
				{
					fields[fieldCount][index] = getline[i];
					index++;
				}
				else
				{
					fields[fieldCount][index] = '\0';
					fieldCount++;
					index = 0;
				}
			}
			fields[fieldCount][index] = '\0';
			for (int i = 0; i < 3; i++)
			{
				trimField(fields[i]);
			}
			int id = StringToInteger(fields[0]);
			char* name = fields[1];
			char* password = fields[2];
			Admin a(name, id, password, "00000000000");
			admin.add(a);
			for (int i = 0; i < 3; i++)
			{
				delete[]fields[i];
			}
			delete[]fields;
		}
		delete[]getline;
		file.close();
	}
}
void FileHandler::logSecurityEvent(const char* role, int id, const char* result)
{
	time_t rawtime;
	struct tm* timeinfo;
	char tempTime[100];
	time(&rawtime);
	timeinfo = localtime(&rawtime);
	strftime(tempTime, sizeof(tempTime), "%d-%m-%Y %H:%M:%S", timeinfo);

	ofstream log("security_log.txt",ios::app);
	if (log)
	{
		log << tempTime << "," << role << "," << id << "," << result << endl;
		log.close();
	}



}
void FileHandler::SaveDischargePatient(const Patient& p, Storage<Appointment>& appointments, Storage<Bill>& bills, Storage<Prescription>& prescriptions)
{
	ofstream file("discharged.txt", ios::app);
	if (file)
	{
		file << p.getId() << "," << p.getName() << "," << p.getAge() << "," << p.getGender() << "," << p.getContact() << "," << p.getPassword() << "," << p.getBalance() << endl;
		for (int i = 0; i < appointments.size(); i++) 
		{
			if (appointments.get(i).getPatientId() == p.getId())
			{
				file << appointments.get(i).getId() << "," << appointments.get(i).getPatientId() << "," << appointments.get(i).getDoctorId() << "," << appointments.get(i).getDate() << "," << appointments.get(i).getTimeSlot() << "," << appointments.get(i).getStatus() << endl;
			}
		}
		for (int i = 0; i < bills.size(); i++) {
			
			if (bills.get(i).getPatientId() == p.getId()) 
			{
				file << bills.get(i).getId() << "," << bills.get(i).getPatientId() << ","<< bills.get(i).getAppointmentId() << "," << bills.get(i).getAmount() << ","<< bills.get(i).getStatus() << "," << bills.get(i).getDate() << endl;
			}
		}
		for (int i = 0; i < prescriptions.size(); i++) {
			
			if (prescriptions.get(i).getPatientId() == p.getId()) {
				file << prescriptions.get(i).getId() << "," << prescriptions.get(i).getAppointment() << ","<< prescriptions.get(i).getPatientId() << "," << prescriptions.get(i).getDoctorId() << ","<< prescriptions.get(i).getDate() << "," << prescriptions.get(i).getMedicines() << ","<< prescriptions.get(i).getNotes() << endl;
			}
		}
		file.close();

	}

}
void FileHandler::UpdatePatientByID(Storage<Patient>& patients, Patient& p)
{
	for (int i = 0; i < patients.size(); i++)
	{
		if (patients.get(i).getId() == p.getId())
		{
			patients.get(i) = p;
			savePatients(patients);
			cout << "Updated Successfuly" <<endl;
			return;
		}
	}
	cout << "Patient Not Found!" << endl;
}
void FileHandler::UpdateAppointmentById(Storage<Appointment>& appointments, Appointment& a)
{
	for (int i = 0; i < appointments.size(); i++)
	{
		if (appointments.get(i).getId() == a.getId())
		{
			appointments.get(i) = a;
			saveAppointments(appointments);
			cout << "Updated Successfuly!" << endl;
			return;
		}

	}
	cout << "Appointment Not Found!" << endl;
}
void FileHandler::UpdateBillByID(Storage<Bill>& bills, Bill& b)
{
	for (int i = 0; i < bills.size(); i++)
	{
		if (bills.get(i).getId() == b.getId())
		{
			bills.get(i) = b;
			saveBills(bills);
			cout << "Updated Successfuly" << endl;
			return;
		}
	}
	cout << "Bill Not Found!" << endl;
}
void FileHandler::RemovePatientByID(Storage<Patient>& patients, int ID)
{
	if (patients.removeById(ID))
	{
		savePatients(patients);
	}
}
void FileHandler::RemoveDoctorByID(Storage<Doctor>& doctors, int ID)
{
	if (doctors.removeById(ID))
	{
		saveDoctors(doctors);
	}
}
void FileHandler::RemoveAppointmentsByPatientID(Storage<Appointment>& appointments, int patientID)
{
	for (int i = 0; i < appointments.size(); i++)
	{
		if (appointments.get(i).getPatientId() == patientID)
		{
			appointments.removeById(appointments.get(i).getId());
			i--; //to check after shifting left
		}
	}
	saveAppointments(appointments);
}
void FileHandler::RemoveBillsByPatientID(Storage<Bill>& bills, int patientID)
{
	for (int i = 0; i < bills.size(); i++)
	{
		if (bills.get(i).getPatientId() == patientID)
		{

			bills.removeById(bills.get(i).getId());
			i--;
		}
	}
	saveBills(bills);
}
void FileHandler::RemovePrescriptionByPatientID(Storage<Prescription>& prescriptions, int PatientID)
{
	for (int i = 0; i < prescriptions.size(); i++)
	{
		if (prescriptions.get(i).getPatientId() == PatientID)
		{

			prescriptions.removeById(prescriptions.get(i).getId());
			i--;
		}
	}
	savePrescription(prescriptions);
}
void FileHandler::trimField(char* field)
{
	int len = 0;
	while (field[len] != '\0')
	{
		len++;
	}
	while (len > 0 && (field[len - 1] == '\r' || field[len - 1] == '\n' || field[len - 1] == ' '))
	{
		field[len - 1] = '\0';
		len--;
	}
}
