#pragma once
#include <iostream>
using namespace std;
class HospitalException
{
protected:                //so that children exceptions can inherit
	char message[200];
public:
	HospitalException(const char*);
	virtual const char* what() = 0; //pure virtual function so children make own exception
	virtual ~HospitalException();
};
class FileNotFoundException : public HospitalException
{

public:
	FileNotFoundException() : HospitalException("File Not Found") {};
	const char* what();
};
class InsufficientFundsException : public HospitalException
{
public:
	InsufficientFundsException() : HospitalException("Insufficient Funds") {};
	const char* what();

};
class InvalidInputException : public HospitalException
{
public:
	InvalidInputException() : HospitalException("Invalid Input") {};
	const char* what();
};
class SlotUnavailableException : public HospitalException
{
public:
	SlotUnavailableException() : HospitalException("Slot Not Avaialble") {};
	const char* what();
};