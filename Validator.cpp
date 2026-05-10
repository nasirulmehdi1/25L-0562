#include "Validator.h"
int Validator::FindLength(const char* string)
{
	int size = 0;
	for (int i = 0; string[i] != '\0'; i++)
	{
		size++;
	}
	return size;
}
bool Validator::Compare(const char* string1, const char* string2)
{
	if (FindLength(string1) != FindLength(string2))
	{
		return false;
	}
	else
	{
		for (int i = 0; string1[i] != '\0'; i++)
		{
			if (string1[i] != string2[i])
			{
				return false;
			}
		}
	}
	return true;
}
bool Validator::ValidID(int ID)
{
	if (ID > 0)
	{
		return true;
	}
	else
	{
		return false;
	}
}
bool Validator::ValidContact(const char* contact)
{
	if (FindLength(contact)!=11)
	{
		return false;
	}
	for (int i = 0; i < 11; i++)
	{
		if (((contact[i] - 48) <= 9) && ((contact[i] - 48) >= 0))
		{
			continue;
		}
		else
		{
			return false;
		}
	}
	return true;
}
bool Validator::ValidPassword(const char* string)
{
	if (FindLength(string) >= 6)
	{
		return true;
	}
	else
	{
		return false;
	}
}
bool Validator::ValidDate(const char* date)
{
	
	if (FindLength(date) != 10)
	{
		return false;
	}
	if (date[2] != '-' || date[5] != '-')
	{
		return false;
	}
	int day = ((date[0] - 48) * 10) + (date[1] - 48);
	if (day <= 0 || day>31)
	{
		return false;
	}
	int month = ((date[3] - 48) * 10) + (date[4] - 48);
	if (month <= 0 || month>12)
	{
		return false;
	}



	int year = ((date[6] - 48) * 1000)+((date[7]-48)*100)+((date[8]-48)*10)+((date[9]-48));
	if (year < 2026)
	{
		return false;
	}
	int* daysInMonth = new int[12];
	for (int i = 0; i < 12; i++)
	{
		if (i == 1)
		{
			daysInMonth[i] = 28;
		}
		else if (i == 0 || i == 2 || i == 4 || i == 6 || i == 7 || i == 9 || i == 11)
		{
			daysInMonth[i] = 31;
		}
		else
		{
			daysInMonth[i] = 30;
		}
	}
	if (((year % 4 == 0) && (year % 100 != 0)) || year % 400==0)
	{
		daysInMonth[1] = 29;
	}
	if (day > daysInMonth[month - 1])
	{
		delete[]daysInMonth;
		return false;
	}
	delete[]daysInMonth;
	return true;



}
bool Validator::ValidFee(float fee)
{
	if (fee > 0)
	{
		return true;
	}
	else
	{
		return false;
	}
}
bool Validator::ValidMenuChoice(int choice, int min, int max)
{
	if (choice >= min && choice <= max)
	{
		return true;
	}
	else
	{
		return false;
	}
}
bool Validator::ValidTimeSlot(const char* timeSlot)
{
	if (FindLength(timeSlot) != 5)
	{
		return false;
	}
	if (Compare(timeSlot, "09:00"))
	{
		return true;
	}
	if (Compare(timeSlot, "10:00"))
	{
		return true;
	}
	if (Compare(timeSlot, "11:00"))
	{
		return true;
	}
	if (Compare(timeSlot, "12:00"))
	{
		return true;
	}
	if (Compare(timeSlot, "13:00"))
	{
		return true;
	}
	if (Compare(timeSlot, "14:00"))
	{
		return true;
	}
	if (Compare(timeSlot, "15:00"))
	{
		return true;
	}
	if (Compare(timeSlot, "16:00"))
	{
		return true;
	}
	return false;
}
bool Validator::CompareCaseInsensitive(const char* string1, const char* string2)
{
	if (FindLength(string1) != FindLength(string2))
	{
		return false;
	}
	for (int i = 0; string1[i] != '\0'; i++)
	{
		if (tolower(string1[i]) != tolower(string2[i]))
		{
			return false;
		}
	}
	return true;
}
