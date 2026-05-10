#pragma once
#include <SFML/Graphics.hpp>
#include "Storage.h"
#include "Patient.h"
#include "Doctor.h"
#include "Admin.h"
#include "Appointment.h"
#include "Bill.h"
#include "Prescription.h"
#include "UI.h"
class SystemController
{
private:

    int topUpAttempts;


    sf::RenderWindow window;
    sf::Font font;

    
    int state;
    int currentUserID;
    int viewingPatientID;

    
    char* errorMessage;
    char* successMessage;
    char* searchSpec;

    
    int* trackedIDs;
    int* trackedFails;
    int trackerCount;

    
    Storage<Patient> patients;
    Storage<Doctor> doctors;
    Storage<Admin> admins;
    Storage<Appointment> appointments;
    Storage<Bill> bills;
    Storage<Prescription> prescriptions;

    TextBox loginIDBox, loginPassBox;
    Button btnPatientLogin, btnDoctorLogin, btnAdminLogin, btnRegister, btnLogout, btnBack;

    Button btnP_Book, btnP_Cancel, btnP_ViewAppts, btnP_Records, btnP_Bills, btnP_Pay, btnP_TopUp;
    Button btnD_ViewToday, btnD_MarkComp, btnD_MarkNoShow, btnD_WritePresc, btnD_ViewHist;
    Button btnA_AddDoc, btnA_RemDoc, btnA_ViewPat, btnA_ViewDoc, btnA_ViewAppt, btnA_ViewBills, btnA_Discharge, btnA_ViewLog, btnA_Report;

    
    TextBox formInputs[5];
    Button btnConfirm, btnCancelPopup;

    
    void loadData();
    void setupUI();
    void clearForms();
    void setErrorMessage(const char* msg);
    void setSuccessMessage(const char* msg);
    int getFails(int id);
    void recordFail(int id);
    void resetFail(int id);

    int parseDateToNum(const char* date);
    int parseTimeToNum(const char* time);

    void handleMouseClick(int mx, int my);
    void handleTextInput(sf::Uint32 unicode);

    
    void drawLoginScreen();
    void drawPatientDashboard();
    void drawDoctorDashboard();
    void drawAdminDashboard();
    void drawDataList(int listState);
    void drawFormWithContext(int formState);

public:
    SystemController();
    ~SystemController();
    void run();
};