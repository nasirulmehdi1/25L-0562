#define _CRT_SECURE_NO_WARNINGS
#include "Control.h"
#include "FileHandler.h"
#include "Validator.h"
#include <iostream>
#include <fstream>
#include <ctime>
using namespace std;
SystemController::SystemController()
{
    state = 0;
    currentUserID = -1;
    viewingPatientID = -1;
    topUpAttempts = 0;

    errorMessage = new char[200];
    errorMessage[0] = '\0';
    successMessage = new char[200];
    successMessage[0] = '\0';
    searchSpec = new char[100];
    searchSpec[0] = '\0';
    trackedIDs = new int[100];
    trackedFails = new int[100];
    trackerCount = 0;

    loadData();

    window.create(sf::VideoMode(900, 700), "MediCore HMS Pro", sf::Style::Titlebar | sf::Style::Close);
    window.setFramerateLimit(60);

    if (!font.loadFromFile("arial.ttf"))
    {
        cout << "CRITICAL: arial.ttf missing!" << endl;
    }

    setupUI();
}

SystemController::~SystemController()
{
    delete[] trackedIDs;
    delete[] trackedFails;
    delete[] errorMessage;
    delete[] successMessage;
    delete[] searchSpec;
}

int SystemController::parseDateToNum(const char* date)
{
    if (!date || Validator::FindLength(date) != 10)
    {
        return 0;
    }

    int d = (date[0] - '0') * 10 + (date[1] - '0');
    int m = (date[3] - '0') * 10 + (date[4] - '0');
    int y = (date[6] - '0') * 1000 + (date[7] - '0') * 100 + (date[8] - '0') * 10 + (date[9] - '0');

    return y * 10000 + m * 100 + d;
}

int SystemController::parseTimeToNum(const char* time)
{
    if (!time || Validator::FindLength(time) != 5)
    {
        return 0;
    }

    return (time[0] - '0') * 10 + (time[1] - '0');
}

void SystemController::loadData()
{
    try
    {
        FileHandler::loadPatients(patients);
    }
    catch (...) {}

    try
    {
        FileHandler::loadDoctors(doctors);
    }
    catch (...) {}

    try
    {
        FileHandler::loadAdmin(admins);
    }
    catch (...) {}

    try
    {
        FileHandler::loadAppointments(appointments);
    }
    catch (...) {}

    try
    {
        FileHandler::loadBills(bills);
    }
    catch (...) {}

    try
    {
        FileHandler::loadPrescriptions(prescriptions);
    }
    catch (...) {}
}

void SystemController::setupUI()
{
    // Login & Registration
    loginIDBox.create(350, 200, 200, 35, font, false);
    loginPassBox.create(350, 260, 200, 35, font, true);
    btnPatientLogin.create(150, 350, 140, 45, "Patient Login", font, sf::Color(0, 120, 200));
    btnDoctorLogin.create(320, 350, 140, 45, "Doctor Login", font, sf::Color(0, 160, 100));
    btnAdminLogin.create(490, 350, 140, 45, "Admin Login", font, sf::Color(200, 100, 0));
    btnRegister.create(660, 350, 140, 45, "Register", font, sf::Color(100, 0, 150));

    btnLogout.create(750, 20, 120, 40, "Logout", font, sf::Color(180, 0, 0));
    btnBack.create(50, 620, 120, 40, "<- Back", font, sf::Color(100, 100, 100));

    // Dashboards
    sf::Color pColor(60, 60, 80);
    sf::Color dColor(40, 80, 60);
    sf::Color aColor(80, 50, 30);

    btnP_Book.create(100, 150, 300, 45, "1. Book Appointment", font, pColor);
    btnP_Cancel.create(100, 210, 300, 45, "2. Cancel Appointment", font, pColor);
    btnP_ViewAppts.create(100, 270, 300, 45, "3. View Appointments", font, pColor);
    btnP_Records.create(100, 330, 300, 45, "4. View Records", font, pColor);
    btnP_Bills.create(450, 150, 300, 45, "5. View Bills", font, pColor);
    btnP_Pay.create(450, 210, 300, 45, "6. Pay Bill", font, pColor);
    btnP_TopUp.create(450, 270, 300, 45, "7. Top Up Balance", font, sf::Color(0, 150, 100));

    btnD_ViewToday.create(250, 150, 400, 45, "1. View Today's Appointments", font, dColor);
    btnD_MarkComp.create(250, 210, 400, 45, "2. Mark Complete", font, dColor);
    btnD_MarkNoShow.create(250, 270, 400, 45, "3. Mark No-Show", font, dColor);
    btnD_WritePresc.create(250, 330, 400, 45, "4. Write Prescription", font, dColor);
    btnD_ViewHist.create(250, 390, 400, 45, "5. View Patient History", font, dColor);

    btnA_AddDoc.create(100, 150, 300, 45, "1. Add Doctor", font, aColor);
    btnA_RemDoc.create(100, 210, 300, 45, "2. Remove Doctor", font, aColor);
    btnA_ViewPat.create(100, 270, 300, 45, "3. View Patients", font, aColor);
    btnA_ViewDoc.create(100, 330, 300, 45, "4. View Doctors", font, aColor);
    btnA_ViewAppt.create(100, 390, 300, 45, "5. View Appointments", font, aColor);
    btnA_ViewBills.create(450, 150, 300, 45, "6. View Unpaid Bills", font, aColor);
    btnA_Discharge.create(450, 210, 300, 45, "7. Discharge Patient", font, aColor);
    btnA_ViewLog.create(450, 270, 300, 45, "8. View Security Log", font, aColor);
    btnA_Report.create(450, 330, 300, 45, "9. Daily Report", font, aColor);

    for (int i = 0; i < 5; i++)
    {
        formInputs[i].create(550, 150 + (i * 70), 250, 35, font, false);
    }

    btnConfirm.create(550, 520, 120, 40, "Confirm", font, sf::Color(0, 150, 0));
    btnCancelPopup.create(690, 520, 120, 40, "Cancel", font, sf::Color(150, 0, 0));
}

void SystemController::clearForms()
{
    for (int i = 0; i < 5; i++)
    {
        formInputs[i].clear();
    }
    errorMessage[0] = '\0';
    successMessage[0] = '\0';
    searchSpec[0] = '\0';
}

void SystemController::setErrorMessage(const char* msg)
{
    int i = 0;
    while (msg[i] != '\0' && i < 199)
    {
        errorMessage[i] = msg[i];
        i++;
    }
    errorMessage[i] = '\0';
    successMessage[0] = '\0';
}

void SystemController::setSuccessMessage(const char* msg)
{
    int i = 0;
    while (msg[i] != '\0' && i < 199)
    {
        successMessage[i] = msg[i];
        i++;
    }
    successMessage[i] = '\0';
    errorMessage[0] = '\0';
}

int SystemController::getFails(int id)
{
    for (int i = 0; i < trackerCount; i++)
    {
        if (trackedIDs[i] == id)
        {
            return trackedFails[i];
        }
    }
    return 0;
}

void SystemController::recordFail(int id)
{
    for (int i = 0; i < trackerCount; i++)
    {
        if (trackedIDs[i] == id)
        {
            trackedFails[i]++;
            if (trackedFails[i] >= 3)
            {
                setErrorMessage("ACCOUNT LOCKED. Contact Admin");
            }
            else
            {
                char* msg = new char[100];
                sprintf(msg, "Invalid Password! Attempts left: %d", 3 - trackedFails[i]);
                setErrorMessage(msg);
                delete[] msg;
            }
            return;
        }
    }

    if (trackerCount < 100)
    {
        trackedIDs[trackerCount] = id;
        trackedFails[trackerCount] = 1;
        trackerCount++;
        setErrorMessage("Invalid Pass! Attempts left: 2");
    }
}

void SystemController::resetFail(int id)
{
    for (int i = 0; i < trackerCount; i++)
    {
        if (trackedIDs[i] == id)
        {
            trackedFails[i] = 0;
            return;
        }
    }
}

void SystemController::handleTextInput(sf::Uint32 unicode)
{
    if (state == 0)
    {
        loginIDBox.handleInput(unicode);
        loginPassBox.handleInput(unicode);
    }
    else if (state == 4 || state == 14 || (state >= 11 && state <= 15) ||
        state == 19 || state == 26 || state == 27 || (state >= 21 && state <= 24))
    {
        for (int i = 0; i < 5; i++)
        {
            formInputs[i].handleInput(unicode);
        }
    }
}

void SystemController::handleMouseClick(int mx, int my)
{
    errorMessage[0] = '\0';
    successMessage[0] = '\0';

    if (state != 0 && btnLogout.isClicked(mx, my))
    {
        state = 0;
        currentUserID = -1;
        return;
    }

    if (btnBack.isClicked(mx, my))
    {
        if (state >= 5 && state <= 10)
        {
            state = 3;
        }
        else if (state >= 16 && state <= 18)
        {
            state = 1;
        }
        else if (state == 20 || state == 25)
        {
            state = 2;
        }
        else if (state == 27)
        {
            state = 14;
        }
        return;
    }

    if (state == 0) // LOGIN
    {
        loginIDBox.checkFocus(mx, my);
        loginPassBox.checkFocus(mx, my);

        if (btnRegister.isClicked(mx, my))
        {
            state = 26;
            clearForms();
            return;
        }

        if (btnPatientLogin.isClicked(mx, my) || btnDoctorLogin.isClicked(mx, my) || btnAdminLogin.isClicked(mx, my))
        {
            if (loginIDBox.getText()[0] == '\0')
            {
                setErrorMessage("Please enter an ID.");
                return;
            }

            int typedId = FileHandler::StringToInteger(loginIDBox.getText());
            const char* typedPw = loginPassBox.getText();

            if (getFails(typedId) >= 3)
            {
                setErrorMessage("ACCOUNT LOCKED. Contact Admin");
                return;
            }

            if (btnPatientLogin.isClicked(mx, my))
            {
                Patient* p = patients.findById(typedId);
                if (p && Validator::Compare(p->getPassword(), typedPw))
                {
                    resetFail(typedId);
                    currentUserID = typedId;
                    state = 1;
                    FileHandler::logSecurityEvent("Patient", typedId, "SUCCESS");
                }
                else
                {
                    recordFail(typedId);
                    FileHandler::logSecurityEvent("Patient", typedId, "FAILED");
                }
            }
            else if (btnDoctorLogin.isClicked(mx, my))
            {
                Doctor* d = doctors.findById(typedId);
                if (d && Validator::Compare(d->getPassword(), typedPw))
                {
                    resetFail(typedId);
                    currentUserID = typedId;
                    state = 2;
                    FileHandler::logSecurityEvent("Doctor", typedId, "SUCCESS");
                }
                else
                {
                    recordFail(typedId);
                    FileHandler::logSecurityEvent("Doctor", typedId, "FAILED");
                }
            }
            else if (btnAdminLogin.isClicked(mx, my))
            {
                Admin* a = admins.findById(typedId);
                if (a && Validator::Compare(a->getPassword(), typedPw))
                {
                    resetFail(typedId);
                    currentUserID = typedId;
                    state = 3;
                    FileHandler::logSecurityEvent("Admin", typedId, "SUCCESS");
                }
                else
                {
                    recordFail(typedId);
                    FileHandler::logSecurityEvent("Admin", typedId, "FAILED");
                }
            }
        }
    }
    else if (state == 1)
    {
        if (btnP_Book.isClicked(mx, my))
        {
            state = 14;
            clearForms();
        }
        else if (btnP_Cancel.isClicked(mx, my))
        {
            state = 15;
            clearForms();
        }
        else if (btnP_ViewAppts.isClicked(mx, my))
        {
            state = 16;
        }
        else if (btnP_Records.isClicked(mx, my))
        {
            state = 17;
        }
        else if (btnP_Bills.isClicked(mx, my))
        {
            state = 18;
        }
        else if (btnP_Pay.isClicked(mx, my))
        {
            state = 19;
            clearForms();
        }
        else if (btnP_TopUp.isClicked(mx, my))
        {
            state = 4;
            clearForms();
        }
    }
    else if (state == 2)
    {
        if (btnD_ViewToday.isClicked(mx, my))
        {
            state = 20;
        }
        else if (btnD_MarkComp.isClicked(mx, my))
        {
            state = 21;
            clearForms();
        }
        else if (btnD_MarkNoShow.isClicked(mx, my))
        {
            state = 22;
            clearForms();
        }
        else if (btnD_WritePresc.isClicked(mx, my))
        {
            state = 23;
            clearForms();
        }
        else if (btnD_ViewHist.isClicked(mx, my))
        {
            state = 24;
            clearForms();
        }
    }
    else if (state == 3)
    {
        if (btnA_AddDoc.isClicked(mx, my))
        {
            state = 11;
            clearForms();
        }
        else if (btnA_RemDoc.isClicked(mx, my))
        {
            state = 12;
            clearForms();
        }
        else if (btnA_ViewPat.isClicked(mx, my))
        {
            state = 5;
        }
        else if (btnA_ViewDoc.isClicked(mx, my))
        {
            state = 6;
        }
        else if (btnA_ViewAppt.isClicked(mx, my))
        {
            state = 7;
        }
        else if (btnA_ViewBills.isClicked(mx, my))
        {
            state = 8;
        }
        else if (btnA_Discharge.isClicked(mx, my))
        {
            state = 13;
            clearForms();
        }
        else if (btnA_ViewLog.isClicked(mx, my))
        {
            state = 9;
        }
        else if (btnA_Report.isClicked(mx, my))
        {
            state = 10;
        }
    }
    else if (state == 4 || state == 14 || state == 26 || state == 27 ||
        (state >= 11 && state <= 15) || state == 19 || (state >= 21 && state <= 24))
    {
        for (int i = 0; i < 5; i++)
        {
            formInputs[i].checkFocus(mx, my);
        }

        if (btnCancelPopup.isClicked(mx, my))
        {
            if (state == 11 || state == 12 || state == 13)
            {
                state = 3;
            }
            else if (state == 14 || state == 15 || state == 19 || state == 4 || state == 27)
            {
                state = 1;
            }
            else if (state == 21 || state == 22 || state == 23 || state == 24)
            {
                state = 2;
            }
            else if (state == 26)
            {
                state = 0;
            }
            clearForms();
            return;
        }

        if (btnConfirm.isClicked(mx, my))
        {
            if (formInputs[0].getText()[0] == '\0')
            {
                setErrorMessage("Fields cannot be empty!");
                return;
            }

            if (state == 26) // Registration Form
            {
                if (formInputs[1].getText()[0] == '\0' || formInputs[2].getText()[0] == '\0')
                {
                    setErrorMessage("Fill all fields.");
                    return;
                }
                if (!Validator::ValidContact(formInputs[3].getText()))
                {
                    setErrorMessage("Invalid Contact");
                    return;
                }
                if (!Validator::ValidPassword(formInputs[4].getText()))
                {
                    setErrorMessage("Invalid Pass (min 6)");
                    return;
                }

                int age = FileHandler::StringToInteger(formInputs[1].getText());
                int maxId = 0;
                for (int i = 0; i < patients.size(); i++)
                {
                    if (patients.get(i).getId() > maxId)
                    {
                        maxId = patients.get(i).getId();
                    }
                }

                Patient newP(formInputs[0].getText(), maxId + 1, formInputs[4].getText(),
                    formInputs[3].getText(), age, formInputs[2].getText(), 0.0f);
                patients.add(newP);
                FileHandler::savePatients(patients);
                setSuccessMessage("Registered! Please login.");
                state = 0;
                clearForms();
            }
            else if (state == 4) // Top Up
            {
                try
                {
                    float amt = FileHandler::StringToFloat(formInputs[0].getText());
                    if (amt <= 0)
                    {
                        throw InvalidInputException();
                    }

                    Patient* p = patients.findById(currentUserID);
                    *p += amt;
                    FileHandler::UpdatePatientByID(patients, *p);
                    state = 1;
                    topUpAttempts = 0;
                }
                catch (HospitalException& e)
                {
                    topUpAttempts++;
                    if (topUpAttempts >= 3)
                    {
                        state = 1;
                        topUpAttempts = 0;
                    }
                    else
                    {
                        char* msg = new char[100];
                        sprintf(msg, "%s Attempts left: %d", e.what(), 3 - topUpAttempts);
                        setErrorMessage(msg);
                        delete[] msg;
                    }
                }
            }
            else if (state == 11) // Add Doctor
            {
                if (formInputs[1].getText()[0] == '\0')
                {
                    setErrorMessage("Fill all fields.");
                    return;
                }
                if (!Validator::ValidContact(formInputs[2].getText()) || !Validator::ValidPassword(formInputs[3].getText()))
                {
                    setErrorMessage("Invalid Contact or Password");
                    return;
                }

                float fee = FileHandler::StringToFloat(formInputs[4].getText());
                if (!Validator::ValidFee(fee))
                {
                    setErrorMessage("Invalid Fee");
                    return;
                }

                int maxId = 0;
                for (int i = 0; i < doctors.size(); i++)
                {
                    if (doctors.get(i).getId() > maxId)
                    {
                        maxId = doctors.get(i).getId();
                    }
                }

                Doctor d(formInputs[0].getText(), maxId + 1, formInputs[3].getText(),
                    formInputs[2].getText(), formInputs[1].getText(), fee);
                doctors.add(d);
                FileHandler::saveDoctors(doctors);
                state = 3;
            }
            else if (state == 12) // Remove Doctor
            {
                int tId = FileHandler::StringToInteger(formInputs[0].getText());
                Doctor* d = doctors.findById(tId);
                if (!d)
                {
                    setErrorMessage("Doc not found.");
                    return;
                }

                for (int i = 0; i < appointments.size(); i++)
                {
                    if (appointments.get(i).getDoctorId() == tId &&
                        Validator::Compare(appointments.get(i).getStatus(), "pending"))
                    {
                        setErrorMessage("Doc has pending appts!");
                        return;
                    }
                }

                FileHandler::RemoveDoctorByID(doctors, tId);
                state = 3;
            }
            else if (state == 13) // Discharge Patient
            {
                int tId = FileHandler::StringToInteger(formInputs[0].getText());
                Patient* p = patients.findById(tId);
                if (!p)
                {
                    setErrorMessage("Patient not found.");
                    return;
                }

                for (int i = 0; i < bills.size(); i++)
                {
                    if (bills.get(i).getPatientId() == tId &&
                        Validator::Compare(bills.get(i).getStatus(), "unpaid"))
                    {
                        setErrorMessage("Cannot discharge: has unpaid bills!");
                        return;
                    }
                }

                for (int i = 0; i < appointments.size(); i++)
                {
                    if (appointments.get(i).getPatientId() == tId &&
                        Validator::Compare(appointments.get(i).getStatus(), "pending"))
                    {
                        setErrorMessage("Cannot discharge: has pending appointments!");
                        return;
                    }
                }

                FileHandler::SaveDischargePatient(*p, appointments, bills, prescriptions);
                FileHandler::RemoveAppointmentsByPatientID(appointments, tId);
                FileHandler::RemoveBillsByPatientID(bills, tId);
                FileHandler::RemovePrescriptionByPatientID(prescriptions, tId);
                FileHandler::RemovePatientByID(patients, tId);
                setSuccessMessage("Patient discharged successfully!");
                state = 3;
            }
            else if (state == 14) // Search Specialization
            {
                const char* txt = formInputs[0].getText();
                int i = 0;
                while (txt[i] != '\0' && i < 99)
                {
                    searchSpec[i] = txt[i];
                    i++;
                }
                searchSpec[i] = '\0';

                bool anyFound = false;
                for (int j = 0; j < doctors.size(); j++)
                {
                    if (Validator::CompareCaseInsensitive(doctors.get(j).getSpecialization(), searchSpec))
                    {
                        anyFound = true;
                        break;
                    }
                }

                if (!anyFound)
                {
                    setErrorMessage("No doctors available for that specialization.");
                    return;
                }

                state = 27;
                for (int j = 0; j < 5; j++)
                {
                    formInputs[j].clear();
                }
                errorMessage[0] = '\0';
                successMessage[0] = '\0';
            }
            else if (state == 27) // Book Appointment Final Logic
            {
                try
                {
                    int dId = FileHandler::StringToInteger(formInputs[0].getText());
                    Doctor* d = doctors.findById(dId);
                    if (!d)
                    {
                        throw InvalidInputException();
                    }

                    if (!Validator::ValidDate(formInputs[1].getText()))
                    {
                        throw InvalidInputException();
                    }

                    if (!Validator::ValidTimeSlot(formInputs[2].getText()))
                    {
                        throw InvalidInputException();
                    }

                    Appointment temp(0, currentUserID, dId, formInputs[1].getText(), formInputs[2].getText(), "pending");
                    for (int i = 0; i < appointments.size(); i++)
                    {
                        Appointment current = appointments.get(i);
                        if (current == temp)
                        {
                            throw SlotUnavailableException();
                        }
                    }

                    Patient* p = patients.findById(currentUserID);
                    if (p->getBalance() < d->getConsulationFee())
                    {
                        throw InsufficientFundsException();
                    }

                    int aId = 0;
                    for (int i = 0; i < appointments.size(); i++)
                    {
                        if (appointments.get(i).getId() > aId)
                        {
                            aId = appointments.get(i).getId();
                        }
                    }

                    int bId = 0;
                    for (int i = 0; i < bills.size(); i++)
                    {
                        if (bills.get(i).getId() > bId)
                        {
                            bId = bills.get(i).getId();
                        }
                    }

                    Appointment a(aId + 1, currentUserID, dId, formInputs[1].getText(), formInputs[2].getText(), "pending");
                    appointments.add(a);
                    FileHandler::saveAppointments(appointments);

                    Bill b(bId + 1, currentUserID, aId + 1, d->getConsulationFee(), formInputs[1].getText(), "paid");
                    bills.add(b);
                    FileHandler::saveBills(bills);

                    *p -= d->getConsulationFee();
                    FileHandler::UpdatePatientByID(patients, *p);

                    char* bmsg = new char[100];
                    sprintf(bmsg, "Appointment booked successfully. Appointment ID: %d", aId + 1);
                    setSuccessMessage(bmsg);
                    delete[] bmsg;
                    state = 1;
                }
                catch (HospitalException& e)
                {
                    setErrorMessage(e.what());
                    return;
                }
            }
            else if (state == 15) // Cancel Appointment
            {
                int aId = FileHandler::StringToInteger(formInputs[0].getText());
                for (int i = 0; i < appointments.size(); i++)
                {
                    if (appointments.get(i).getId() == aId &&
                        appointments.get(i).getPatientId() == currentUserID &&
                        Validator::Compare(appointments.get(i).getStatus(), "pending"))
                    {
                        Appointment appt = appointments.get(i);
                        appt.setStatus("cancelled");
                        FileHandler::UpdateAppointmentById(appointments, appt);

                        for (int j = 0; j < bills.size(); j++)
                        {
                            if (bills.get(j).getAppointmentId() == aId)
                            {
                                Bill b = bills.get(j);
                                b.setStatus("cancelled");
                                FileHandler::UpdateBillByID(bills, b);
                            }
                        }

                        Doctor* d = doctors.findById(appt.getDoctorId());
                        Patient* p = patients.findById(currentUserID);
                        if (d)
                        {
                            *p += d->getConsulationFee();
                            FileHandler::UpdatePatientByID(patients, *p);
                            char* cmsg = new char[120];
                            sprintf(cmsg, "Appointment cancelled. PKR %.2f refunded to your balance.", d->getConsulationFee());
                            setSuccessMessage(cmsg);
                            delete[] cmsg;
                        }
                        state = 1;
                        return;
                    }
                }
                setErrorMessage("Invalid Appt ID.");
            }
            else if (state == 19) // Pay Bill
            {
                int bId = FileHandler::StringToInteger(formInputs[0].getText());
                try
                {
                    bool found = false;
                    for (int i = 0; i < bills.size(); i++)
                    {
                        if (bills.get(i).getId() == bId &&
                            bills.get(i).getPatientId() == currentUserID &&
                            Validator::Compare(bills.get(i).getStatus(), "unpaid"))
                        {
                            found = true;
                            Bill b = bills.get(i);
                            Patient* p = patients.findById(currentUserID);

                            if (p->getBalance() < b.getAmount())
                            {
                                throw InsufficientFundsException();
                            }

                            *p -= b.getAmount();
                            FileHandler::UpdatePatientByID(patients, *p);
                            b.setStatus("paid");
                            FileHandler::UpdateBillByID(bills, b);

                            char* pmsg = new char[100];
                            sprintf(pmsg, "Bill paid successfully. Remaining balance: PKR %.2f", p->getBalance());
                            setSuccessMessage(pmsg);
                            delete[] pmsg;
                            state = 1;
                            return;
                        }
                    }
                    if (!found)
                    {
                        setErrorMessage("Invalid Bill ID.");
                    }
                }
                catch (HospitalException& e)
                {
                    setErrorMessage(e.what());
                    return;
                }
            }
            else if (state == 21 || state == 22) // Doctor Mark Complete / No-Show
            {
                int aId = FileHandler::StringToInteger(formInputs[0].getText());
                time_t t = time(0);
                struct tm* now = localtime(&t);
                char* today = new char[15];
                strftime(today, 15, "%d-%m-%Y", now);

                for (int i = 0; i < appointments.size(); i++)
                {
                    if (appointments.get(i).getId() == aId &&
                        appointments.get(i).getDoctorId() == currentUserID &&
                        Validator::Compare(appointments.get(i).getStatus(), "pending") &&
                        Validator::Compare(appointments.get(i).getDate(), today))
                    {
                        Appointment a = appointments.get(i);
                        if (state == 21)
                        {
                            a.setStatus("completed");
                        }
                        else
                        {
                            a.setStatus("no-show");
                        }
                        FileHandler::UpdateAppointmentById(appointments, a);

                        if (state == 22)
                        {
                            for (int j = 0; j < bills.size(); j++)
                            {
                                if (bills.get(j).getAppointmentId() == aId)
                                {
                                    Bill b = bills.get(j);
                                    b.setStatus("cancelled");
                                    FileHandler::UpdateBillByID(bills, b);
                                }
                            }
                        }

                        setSuccessMessage(state == 21 ? "Marked as completed!" : "Marked as no-show!");
                        state = 2;
                        delete[] today;
                        return;
                    }
                }
                setErrorMessage("Invalid Appt ID or not today's appt.");
                delete[] today;
            }
            else if (state == 23) // Write Prescription
            {
                int aId = FileHandler::StringToInteger(formInputs[0].getText());

                for (int i = 0; i < prescriptions.size(); i++)
                {
                    if (prescriptions.get(i).getAppointment() == aId)
                    {
                        setErrorMessage("Prescription already written for this appointment.");
                        return;
                    }
                }

                int pId = 0;
                for (int i = 0; i < appointments.size(); i++)
                {
                    if (appointments.get(i).getId() == aId &&
                        appointments.get(i).getDoctorId() == currentUserID &&
                        Validator::Compare(appointments.get(i).getStatus(), "completed"))
                    {
                        pId = appointments.get(i).getPatientId();
                    }
                }

                if (pId == 0)
                {
                    setErrorMessage("Appt not completed or invalid.");
                    return;
                }

                time_t t = time(0);
                struct tm* now = localtime(&t);
                char* today = new char[15];
                strftime(today, 15, "%d-%m-%Y", now);

                int pMax = 0;
                for (int i = 0; i < prescriptions.size(); i++)
                {
                    if (prescriptions.get(i).getId() > pMax)
                    {
                        pMax = prescriptions.get(i).getId();
                    }
                }

                Prescription p(pMax + 1, aId, pId, currentUserID, today,
                    formInputs[1].getText(), formInputs[2].getText());
                prescriptions.add(p);
                FileHandler::savePrescription(prescriptions);
                state = 2;
                delete[] today;
            }
            else if (state == 24) // View Patient History Input
            {
                int tId = FileHandler::StringToInteger(formInputs[0].getText());
                bool hasAccess = false;

                for (int i = 0; i < appointments.size(); i++)
                {
                    if (appointments.get(i).getPatientId() == tId &&
                        appointments.get(i).getDoctorId() == currentUserID &&
                        Validator::Compare(appointments.get(i).getStatus(), "completed"))
                    {
                        hasAccess = true;
                        break;
                    }
                }

                if (!hasAccess)
                {
                    setErrorMessage("Access denied. You can only view records of your own patients.");
                    return;
                }

                viewingPatientID = tId;
                state = 25;
                clearForms();
            }
        }
    }
}

// ======================= RENDER ENGINE =======================

void SystemController::drawLoginScreen()
{
    sf::Text t("MediCore Hospital System", font, 35);
    t.setPosition(250, 80);
    window.draw(t);

    sf::Text idLabel("User ID:", font, 20);
    idLabel.setPosition(250, 205);
    window.draw(idLabel);

    sf::Text passLabel("Password:", font, 20);
    passLabel.setPosition(230, 265);
    window.draw(passLabel);

    loginIDBox.draw(window);
    loginPassBox.draw(window);
    btnPatientLogin.draw(window);
    btnDoctorLogin.draw(window);
    btnAdminLogin.draw(window);
    btnRegister.draw(window);

    if (errorMessage[0] != '\0')
    {
        sf::Text err(errorMessage, font, 18);
        err.setFillColor(sf::Color::Red);
        err.setPosition(320, 420);
        window.draw(err);
    }

    if (successMessage[0] != '\0')
    {
        sf::Text succ(successMessage, font, 18);
        succ.setFillColor(sf::Color::Green);
        succ.setPosition(320, 420);
        window.draw(succ);
    }
}

void SystemController::drawPatientDashboard()
{
    Patient* p = patients.findById(currentUserID);
    if (!p)
    {
        return;
    }

    char* ht = new char[150];
    sprintf(ht, "Welcome, %s", p->getName());
    sf::Text t(ht, font, 30);
    t.setPosition(50, 40);
    window.draw(t);
    delete[] ht;

    char* bt = new char[150];
    sprintf(bt, "Balance: PKR %.2f", p->getBalance());
    sf::Text b(bt, font, 22);
    b.setPosition(50, 80);
    b.setFillColor(sf::Color::Green);
    window.draw(b);
    delete[] bt;

    btnP_Book.draw(window);
    btnP_Cancel.draw(window);
    btnP_ViewAppts.draw(window);
    btnP_Records.draw(window);
    btnP_Bills.draw(window);
    btnP_Pay.draw(window);
    btnP_TopUp.draw(window);
    btnLogout.draw(window);
}

void SystemController::drawDoctorDashboard()
{
    Doctor* d = doctors.findById(currentUserID);
    if (!d)
    {
        return;
    }

    char* ht = new char[200];
    sprintf(ht, "Welcome, Dr. %s | Spec: %s", d->getName(), d->getSpecialization());
    sf::Text t(ht, font, 26);
    t.setPosition(50, 40);
    window.draw(t);
    delete[] ht;

    btnD_ViewToday.draw(window);
    btnD_MarkComp.draw(window);
    btnD_MarkNoShow.draw(window);
    btnD_WritePresc.draw(window);
    btnD_ViewHist.draw(window);
    btnLogout.draw(window);
}

void SystemController::drawAdminDashboard()
{
    sf::Text t("Admin Panel - MediCore", font, 30);
    t.setPosition(50, 40);
    window.draw(t);

    btnA_AddDoc.draw(window);
    btnA_RemDoc.draw(window);
    btnA_ViewPat.draw(window);
    btnA_ViewDoc.draw(window);
    btnA_ViewAppt.draw(window);
    btnA_ViewBills.draw(window);
    btnA_Discharge.draw(window);
    btnA_ViewLog.draw(window);
    btnA_Report.draw(window);
    btnLogout.draw(window);
}

void SystemController::drawDataList(int s)
{
    sf::Text h("", font, 18);
    h.setPosition(50, 80);
    h.setFillColor(sf::Color::Yellow);

    sf::Text t("", font, 28);
    t.setPosition(50, 30);

    int y = 120;

    if (s == 5)
    {
        t.setString("All Patients");
        h.setString("ID | Name | Age | Gender | Contact | Balance | Unpaid");
        window.draw(t);
        window.draw(h);

        for (int i = 0; i < patients.size() && y < 650; i++, y += 30)
        {
            Patient p = patients.get(i);
            int u = 0;
            for (int b = 0; b < bills.size(); b++)
            {
                if (bills.get(b).getPatientId() == p.getId() &&
                    Validator::Compare(bills.get(b).getStatus(), "unpaid"))
                {
                    u++;
                }
            }

            char* r = new char[250];
            sprintf(r, "%d | %s | %d | %s | %s | %.2f | %d",
                p.getId(), p.getName(), p.getAge(), p.getGender(), p.getContact(), p.getBalance(), u);
            sf::Text row(r, font, 16);
            row.setPosition(50, y);
            window.draw(row);
            delete[] r;
        }
    }
    else if (s == 6)
    {
        t.setString("All Doctors");
        h.setString("ID | Name | Specialization | Contact | Fee");
        window.draw(t);
        window.draw(h);

        for (int i = 0; i < doctors.size() && y < 650; i++, y += 30)
        {
            Doctor d = doctors.get(i);
            char* r = new char[250];
            sprintf(r, "%d | %s | %s | %s | %.2f",
                d.getId(), d.getName(), d.getSpecialization(), d.getContact(), d.getConsulationFee());
            sf::Text row(r, font, 16);
            row.setPosition(50, y);
            window.draw(row);
            delete[] r;
        }
    }
    else if (s == 7 || s == 16 || s == 20)
    {
        t.setString((s == 7) ? "All Appts" : (s == 16) ? "My Appts" : "Today's Appts");

        if (s == 7)
        {
            h.setString("ID | Patient Name | Doctor Name | Date | Slot | Status");
        }
        else
        {
            h.setString("ID | Doctor Name | Spec | Date | Slot | Status");
        }

        window.draw(t);
        window.draw(h);

        if (s == 16)
        {
            bool found = false;
            for (int i = 0; i < appointments.size(); i++)
            {
                if (appointments.get(i).getPatientId() == currentUserID)
                {
                    found = true;
                    break;
                }
            }
            if (!found)
            {
                sf::Text none("No appointments found.", font, 16);
                none.setPosition(50, 120);
                window.draw(none);
                btnBack.draw(window);
                return;
            }
        }

        if (s == 20)
        {
            time_t tt = time(0);
            struct tm* now = localtime(&tt);
            char* today = new char[15];
            strftime(today, 15, "%d-%m-%Y", now);

            bool found = false;
            for (int i = 0; i < appointments.size(); i++)
            {
                if (appointments.get(i).getDoctorId() == currentUserID &&
                    Validator::Compare(appointments.get(i).getDate(), today))
                {
                    found = true;
                    break;
                }
            }
            delete[] today;

            if (!found)
            {
                sf::Text none("No appointments scheduled for today.", font, 16);
                none.setPosition(50, 120);
                window.draw(none);
                btnBack.draw(window);
                return;
            }
        }

        int n = appointments.size();
        int* idx = new int[n];
        for (int i = 0; i < n; i++)
        {
            idx[i] = i;
        }

        time_t tt = time(0);
        struct tm* now = localtime(&tt);
        char* today = new char[15];
        strftime(today, 15, "%d-%m-%Y", now);

        for (int i = 0; i < n - 1; i++)
        {
            for (int j = 0; j < n - i - 1; j++)
            {
                if (s == 7)
                {
                    if (parseDateToNum(appointments.get(idx[j]).getDate()) <
                        parseDateToNum(appointments.get(idx[j + 1]).getDate()))
                    {
                        int temp = idx[j];
                        idx[j] = idx[j + 1];
                        idx[j + 1] = temp;
                    }
                }
                else if (s == 16)
                {
                    if (parseDateToNum(appointments.get(idx[j]).getDate()) >
                        parseDateToNum(appointments.get(idx[j + 1]).getDate()))
                    {
                        int temp = idx[j];
                        idx[j] = idx[j + 1];
                        idx[j + 1] = temp;
                    }
                }
                else if (s == 20)
                {
                    if (parseTimeToNum(appointments.get(idx[j]).getTimeSlot()) >
                        parseTimeToNum(appointments.get(idx[j + 1]).getTimeSlot()))
                    {
                        int temp = idx[j];
                        idx[j] = idx[j + 1];
                        idx[j + 1] = temp;
                    }
                }
            }
        }

        for (int i = 0; i < n && y < 650; i++)
        {
            Appointment a = appointments.get(idx[i]);
            if (s == 16 && a.getPatientId() != currentUserID)
            {
                continue;
            }
            if (s == 20 && (a.getDoctorId() != currentUserID || !Validator::Compare(a.getDate(), today)))
            {
                continue;
            }

            Doctor* d = doctors.findById(a.getDoctorId());
            Patient* p = patients.findById(a.getPatientId());
            const char* dName = d ? d->getName() : "Unknown";
            const char* dSpec = d ? d->getSpecialization() : "Unknown";
            const char* pName = p ? p->getName() : "Unknown";

            char* r = new char[300];
            if (s == 7)
            {
                sprintf(r, "%d | %s | %s | %s | %s | %s",
                    a.getId(), pName, dName, a.getDate(), a.getTimeSlot(), a.getStatus());
            }
            else
            {
                sprintf(r, "%d | %s | %s | %s | %s | %s",
                    a.getId(), dName, dSpec, a.getDate(), a.getTimeSlot(), a.getStatus());
            }

            sf::Text row(r, font, 16);
            row.setPosition(50, y);
            window.draw(row);
            y += 30;
            delete[] r;
        }

        delete[] idx;
        delete[] today;
    }
    else if (s == 8 || s == 18)
    {
        t.setString((s == 8) ? "All Unpaid Bills" : "My Bills");

        if (s == 8)
        {
            h.setString("Bill_ID | Patient Name | Amount | Date");
        }
        else
        {
            h.setString("Bill_ID | Appt_ID | Amount | Status | Date");
        }

        window.draw(t);
        window.draw(h);

        if (s == 18)
        {
            bool found = false;
            for (int i = 0; i < bills.size(); i++)
            {
                if (bills.get(i).getPatientId() == currentUserID)
                {
                    found = true;
                    break;
                }
            }
            if (!found)
            {
                sf::Text none("No bills found.", font, 16);
                none.setPosition(50, 120);
                window.draw(none);
                btnBack.draw(window);
                return;
            }
        }

        time_t curT = time(0);
        float totalOwed = 0;

        for (int i = 0; i < bills.size() && y < 600; i++)
        {
            Bill b = bills.get(i);
            if (s == 18 && b.getPatientId() != currentUserID)
            {
                continue;
            }
            if (s == 8 && !Validator::Compare(b.getStatus(), "unpaid"))
            {
                continue;
            }

            if (Validator::Compare(b.getStatus(), "unpaid"))
            {
                totalOwed += b.getAmount();
            }

            bool isOverdue = false;
            if (s == 8)
            {
                struct tm tInfo = { 0 };
                const char* dStr = b.getDate();
                tInfo.tm_mday = (dStr[0] - '0') * 10 + (dStr[1] - '0');
                tInfo.tm_mon = (dStr[3] - '0') * 10 + (dStr[4] - '0') - 1;
                tInfo.tm_year = (dStr[6] - '0') * 1000 + (dStr[7] - '0') * 100 +
                    (dStr[8] - '0') * 10 + (dStr[9] - '0') - 1900;
                time_t billT = mktime(&tInfo);
                if (difftime(curT, billT) > 604800)
                {
                    isOverdue = true;
                }
            }

            char* r = new char[300];

            if (s == 8)
            {
                Patient* p = patients.findById(b.getPatientId());
                const char* pName = p ? p->getName() : "Unknown";
                if (isOverdue)
                {
                    sprintf(r, "%d | %s | %.2f | %s [OVERDUE]", b.getId(), pName, b.getAmount(), b.getDate());
                }
                else
                {
                    sprintf(r, "%d | %s | %.2f | %s", b.getId(), pName, b.getAmount(), b.getDate());
                }
            }
            else
            {
                sprintf(r, "%d | %d | %.2f | %s | %s",
                    b.getId(), b.getAppointmentId(), b.getAmount(), b.getStatus(), b.getDate());
            }

            sf::Text row(r, font, 16);
            if (isOverdue)
            {
                row.setFillColor(sf::Color::Red);
            }
            row.setPosition(50, y);
            window.draw(row);
            y += 30;
            delete[] r;
        }

        if (s == 18)
        {
            char* tot = new char[100];
            sprintf(tot, "Total Outstanding: PKR %.2f", totalOwed);
            sf::Text totText(tot, font, 18);
            totText.setPosition(50, y + 20);
            totText.setFillColor(sf::Color::Red);
            window.draw(totText);
            delete[] tot;
        }
    }
    else if (s == 17 || s == 25)
    {
        t.setString("Medical Records");
        h.setString("Appt_ID | Doc_ID | Date | Meds | Notes");
        window.draw(t);
        window.draw(h);

        if (s == 17)
        {
            bool found = false;
            for (int i = 0; i < prescriptions.size(); i++)
            {
                if (prescriptions.get(i).getPatientId() == currentUserID)
                {
                    found = true;
                    break;
                }
            }
            if (!found)
            {
                sf::Text none("No medical records found.", font, 16);
                none.setPosition(50, 120);
                window.draw(none);
                btnBack.draw(window);
                return;
            }
        }

        int n = prescriptions.size();
        int* idx = new int[n];
        for (int i = 0; i < n; i++)
        {
            idx[i] = i;
        }

        for (int i = 0; i < n - 1; i++)
        {
            for (int j = 0; j < n - i - 1; j++)
            {
                if (parseDateToNum(prescriptions.get(idx[j]).getDate()) <
                    parseDateToNum(prescriptions.get(idx[j + 1]).getDate()))
                {
                    int temp = idx[j];
                    idx[j] = idx[j + 1];
                    idx[j + 1] = temp;
                }
            }
        }

        for (int i = 0; i < n && y < 650; i++)
        {
            Prescription p = prescriptions.get(idx[i]);
            if (s == 17 && p.getPatientId() != currentUserID)
            {
                continue;
            }
            if (s == 25 && (p.getPatientId() != viewingPatientID || p.getDoctorId() != currentUserID))
            {
                continue;
            }

            char* r = new char[400];
            sprintf(r, "%d | %d | %s | %s | %s",
                p.getAppointment(), p.getDoctorId(), p.getDate(), p.getMedicines(), p.getNotes());
            sf::Text row(r, font, 16);
            row.setPosition(50, y);
            window.draw(row);
            y += 30;
            delete[] r;
        }

        delete[] idx;
    }
    else if (s == 9)
    {
        t.setString("Security Log");
        window.draw(t);

        ifstream file("security_log.txt");
        char* line = new char[300];
        y = 80;

        if (file)
        {
            while (file.getline(line, 300) && y < 600)
            {
                sf::Text row(line, font, 14);
                row.setPosition(50, y);
                window.draw(row);
                y += 20;
            }
            file.close();
        }

        delete[] line;
    }
    else if (s == 10) // Daily Report
    {
        t.setString("Daily Report Summary");
        window.draw(t);

        time_t tt = time(0);
        struct tm* now = localtime(&tt);
        char* today = new char[15];
        strftime(today, 15, "%d-%m-%Y", now);

        int pending = 0, completed = 0, noshow = 0, cancelled = 0;
        float rev = 0;

        for (int i = 0; i < appointments.size(); i++)
        {
            if (Validator::Compare(appointments.get(i).getDate(), today))
            {
                if (Validator::Compare(appointments.get(i).getStatus(), "pending"))
                {
                    pending++;
                }
                else if (Validator::Compare(appointments.get(i).getStatus(), "completed"))
                {
                    completed++;
                }
                else if (Validator::Compare(appointments.get(i).getStatus(), "cancelled"))
                {
                    cancelled++;
                }
                else
                {
                    noshow++;
                }
            }
        }

        for (int i = 0; i < bills.size(); i++)
        {
            if (Validator::Compare(bills.get(i).getDate(), today) &&
                Validator::Compare(bills.get(i).getStatus(), "paid"))
            {
                rev += bills.get(i).getAmount();
            }
        }

        char* l1 = new char[300];
        sprintf(l1, "Today's Appts: %d (Pend: %d, Comp: %d, No-show: %d, Canc: %d)",
            (pending + completed + noshow + cancelled), pending, completed, noshow, cancelled);

        char* l2 = new char[300];
        sprintf(l2, "Revenue Collected Today: PKR %.2f", rev);

        sf::Text r1(l1, font, 18);
        r1.setPosition(50, 100);
        sf::Text r2(l2, font, 18);
        r2.setPosition(50, 140);
        window.draw(r1);
        window.draw(r2);
        delete[] l1;
        delete[] l2;

        sf::Text outH("Outstanding Pat. Bills:", font, 18);
        outH.setPosition(50, 190);
        outH.setFillColor(sf::Color::Yellow);
        window.draw(outH);

        y = 220;
        for (int i = 0; i < patients.size() && y < 350; i++)
        {
            float owed = 0;
            for (int b = 0; b < bills.size(); b++)
            {
                if (bills.get(b).getPatientId() == patients.get(i).getId() &&
                    Validator::Compare(bills.get(b).getStatus(), "unpaid"))
                {
                    owed += bills.get(b).getAmount();
                }
            }

            if (owed > 0)
            {
                char* rp = new char[150];
                sprintf(rp, "%s | PKR %.2f", patients.get(i).getName(), owed);
                sf::Text rt(rp, font, 16);
                rt.setPosition(50, y);
                window.draw(rt);
                y += 20;
                delete[] rp;
            }
        }

        sf::Text docH("Doc Summary (Today):", font, 18);
        docH.setPosition(400, 190);
        docH.setFillColor(sf::Color::Yellow);
        window.draw(docH);

        y = 220;
        for (int i = 0; i < doctors.size() && y < 400; i++)
        {
            int dp = 0, dc = 0, dn = 0;
            for (int a = 0; a < appointments.size(); a++)
            {
                if (appointments.get(a).getDoctorId() == doctors.get(i).getId() &&
                    Validator::Compare(appointments.get(a).getDate(), today))
                {
                    if (Validator::Compare(appointments.get(a).getStatus(), "pending"))
                    {
                        dp++;
                    }
                    else if (Validator::Compare(appointments.get(a).getStatus(), "completed"))
                    {
                        dc++;
                    }
                    else if (Validator::Compare(appointments.get(a).getStatus(), "no-show"))
                    {
                        dn++;
                    }
                }
            }

            char* rd = new char[200];
            sprintf(rd, "%s | Comp: %d | Pend: %d | NoShow: %d", doctors.get(i).getName(), dc, dp, dn);
            sf::Text rt(rd, font, 16);
            rt.setPosition(400, y);
            window.draw(rt);
            y += 20;
            delete[] rd;
        }

        delete[] today;
    }

    btnBack.draw(window);
}

void SystemController::drawFormWithContext(int s)
{
    if (s == 11 || s == 12 || s == 13)
    {
        drawAdminDashboard();
    }
    else if (s == 14 || s == 15 || s == 19 || s == 4 || s == 27)
    {
        drawPatientDashboard();
    }
    else if (s == 21 || s == 22 || s == 23 || s == 24)
    {
        drawDoctorDashboard();
    }

    sf::RectangleShape over(sf::Vector2f(900, 700));
    over.setFillColor(sf::Color(0, 0, 0, 220));
    window.draw(over);

    sf::Text t("", font, 24);
    t.setPosition(600, 50);
    window.draw(t);

    const char* labels[5] = { "", "", "", "", "" };
    int count = 1;

    if (s == 26)
    {
        t.setString("Register Patient");
        labels[0] = "Name:";
        labels[1] = "Age:";
        labels[2] = "Gender:";
        labels[3] = "Contact:";
        labels[4] = "Pass:";
        count = 5;
    }
    else if (s == 14)
    {
        t.setString("Search Spec.");
        labels[0] = "Specialization:";
        count = 1;
    }
    else if (s == 27)
    {
        t.setString("Book Appt");
        labels[0] = "Doc ID:";
        labels[1] = "Date:";
        labels[2] = "Time:";
        count = 3;

        sf::Text sh("Matching Doctors:", font, 18);
        sh.setPosition(50, 80);
        sh.setFillColor(sf::Color::Yellow);
        window.draw(sh);

        int y = 120;
        bool found = false;
        for (int i = 0; i < doctors.size(); i++)
        {
            if (Validator::CompareCaseInsensitive(doctors.get(i).getSpecialization(), searchSpec))
            {
                found = true;
                char* rd = new char[200];
                sprintf(rd, "ID: %d | %s | PKR %.2f",
                    doctors.get(i).getId(), doctors.get(i).getName(), doctors.get(i).getConsulationFee());
                sf::Text rt(rd, font, 16);
                rt.setPosition(50, y);
                window.draw(rt);
                y += 30;
                delete[] rd;
            }
        }

        if (!found)
        {
            sf::Text nt("No doctors available.", font, 16);
            nt.setPosition(50, y);
            window.draw(nt);
        }

        if (Validator::FindLength(formInputs[1].getText()) == 10 && formInputs[0].getText()[0] != '\0')
        {
            sf::Text ah("Slots for given Date:", font, 18);
            ah.setPosition(50, y + 40);
            ah.setFillColor(sf::Color::Yellow);
            window.draw(ah);

            int did = FileHandler::StringToInteger(formInputs[0].getText());
            const char* slots[] = { "09:00","10:00","11:00","12:00","13:00","14:00","15:00","16:00" };
            int sy = y + 70;

            for (int s_idx = 0; s_idx < 8; s_idx++)
            {
                bool taken = false;
                for (int a = 0; a < appointments.size(); a++)
                {
                    if (appointments.get(a).getDoctorId() == did &&
                        Validator::Compare(appointments.get(a).getDate(), formInputs[1].getText()) &&
                        Validator::Compare(appointments.get(a).getTimeSlot(), slots[s_idx]) &&
                        !Validator::Compare(appointments.get(a).getStatus(), "cancelled"))
                    {
                        taken = true;
                    }
                }

                char* st = new char[50];
                sprintf(st, "%s %s", slots[s_idx], taken ? "[TAKEN]" : "[AVAILABLE]");
                sf::Text stt(st, font, 16);
                stt.setPosition(50, sy);
                stt.setFillColor(taken ? sf::Color::Red : sf::Color::Green);
                window.draw(stt);
                sy += 20;
                delete[] st;
            }
        }
    }
    else if (s == 15)
    {
        t.setString("Cancel Appt");
        labels[0] = "Appt ID:";
        count = 1;
        drawDataList(16);
    }
    else if (s == 19)
    {
        t.setString("Pay Bill");
        labels[0] = "Bill ID:";
        count = 1;
        drawDataList(18);
    }
    else if (s == 21 || s == 22)
    {
        t.setString(s == 21 ? "Mark Complete" : "Mark No-Show");
        labels[0] = "Appt ID:";
        count = 1;
        drawDataList(20);
    }
    else if (s == 23)
    {
        t.setString("Write Presc");
        labels[0] = "Appt ID:";
        labels[1] = "Meds:";
        labels[2] = "Notes:";
        count = 3;
        drawDataList(20);
    }
    else if (s == 4)
    {
        t.setString("Top Up");
        labels[0] = "Amount (PKR):";
        count = 1;
    }
    else if (s == 11)
    {
        t.setString("Add Doctor");
        labels[0] = "Name:";
        labels[1] = "Spec:";
        labels[2] = "Contact:";
        labels[3] = "Pass:";
        labels[4] = "Fee:";
        count = 5;
    }
    else if (s == 12)
    {
        t.setString("Remove Doc");
        labels[0] = "Doc ID:";
        count = 1;
        drawDataList(6);
    }
    else if (s == 13)
    {
        t.setString("Discharge");
        labels[0] = "Patient ID:";
        count = 1;
        drawDataList(5);
    }
    else if (s == 24)
    {
        t.setString("Enter Pat ID");
        labels[0] = "Pat ID:";
        count = 1;
    }

    for (int i = 0; i < count; i++)
    {
        sf::Text l(labels[i], font, 18);
        l.setPosition(450, 155 + (i * 70));
        window.draw(l);
        formInputs[i].draw(window);
    }

    btnConfirm.draw(window);
    btnCancelPopup.draw(window);

    if (errorMessage[0] != '\0')
    {
        sf::Text e(errorMessage, font, 16);
        e.setFillColor(sf::Color::Red);
        e.setPosition(600, 600);
        window.draw(e);
    }
}

void SystemController::run()
{
    while (window.isOpen())
    {
        sf::Event ev;
        while (window.pollEvent(ev))
        {
            if (ev.type == sf::Event::Closed)
            {
                window.close();
            }
            if (ev.type == sf::Event::TextEntered)
            {
                handleTextInput(ev.text.unicode);
            }
            if (ev.type == sf::Event::MouseButtonPressed && ev.mouseButton.button == sf::Mouse::Left)
            {
                handleMouseClick(ev.mouseButton.x, ev.mouseButton.y);
            }
        }

        window.clear(sf::Color(30, 30, 35));

        if (state == 0)
        {
            drawLoginScreen();
        }
        else if (state == 1)
        {
            drawPatientDashboard();
        }
        else if (state == 2)
        {
            drawDoctorDashboard();
        }
        else if (state == 3)
        {
            drawAdminDashboard();
        }
        else if (state == 5 || state == 6 || state == 7 || state == 8 || state == 9 || state == 10 || state == 16 || state == 17 || state == 18 || state == 20 || state == 25)
        {
            drawDataList(state);
        }
        else
        {
            drawFormWithContext(state);
        }

        window.display();
    }
}