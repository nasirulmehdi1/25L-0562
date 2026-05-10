#pragma once
#include <iostream>
using namespace std;
class Validator
{
public:
	static int FindLength(const char* string);
	static bool Compare(const char* string1, const char* string2);
	static bool ValidContact(const char* contact);
	static bool ValidPassword(const char* password);
	static bool ValidDate(const char* date);
	static bool ValidTimeSlot(const char* timeslot);
	static bool ValidFee(float fee);
	static bool ValidID(int ID);
	static bool ValidMenuChoice(int ID, int min, int max);
	static bool CompareCaseInsensitive(const char* string1, const char* string2);

};
