#pragma once
#include "Person.h"
#include <iostream>
using namespace std;
class Admin :public Person
{
public:
	Admin();
	Admin(const char* name, int id, const char* password, const char* contact) : Person(name, id, password,contact) {};
	Admin(const Admin& adm);
	void displayMenu();
	void printDetails();

};