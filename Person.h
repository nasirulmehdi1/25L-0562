	#pragma once
	#include <iostream>
	using namespace std;
	class Person
	{
	protected:          //so children can inherit
		char* name;
		int id;
		char* password;
		char* contact;
		char* copy(const char* name); 
	public:
		Person();
		Person(const char* name, int id, const char* password,const char* contact);
		Person(const Person& person);
		virtual void displayMenu() = 0; //pure virtual function so that children make own menu
		virtual void printDetails() = 0;   //pure virtual so that children print own details like doctor will have fee and pateint has balance
		virtual ~Person(); //polymorphism , children might have other memory allocated that needs to be deleted 
		Person& operator=(const Person& obj); //needed in storage template for remove by ID
		void setId(int);
		void setName(const char*);
		void setPassword(const char*);
		 int getId() const;
		 char* getName() const;
		char* getPassword() const;
		char* getContact() const;
	};