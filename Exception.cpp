#include "Exception.h"

HospitalException::HospitalException(const char* error)
{
	int size = 0;
	for (int i = 0; error[i] != '\0' && i<199; i++)
	{
		message[i] = error[i];
		size++;
	}
	message[size] = '\0';
}
HospitalException::~HospitalException()
{

}
const char* FileNotFoundException::what()
{
	return message;
}
const char* InsufficientFundsException::what()
{
	return message;
}
const char* InvalidInputException::what()
{
	return message;
}
const char* SlotUnavailableException::what()
{
	return message;
}