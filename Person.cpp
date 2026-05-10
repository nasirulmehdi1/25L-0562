#include "Person.h"
Person::Person()
{
	id = 0;
	this->name = copy("Unknown");
	this->password = copy("Unknown");
	contact = copy("00000000000");
}
char* Person::copy(const char* name)
{
	int size = 0;
	for (int i = 0; name[i] != '\0'; i++)
	{
		size++;
	}
	char* returnName = new char[size+1];
	for (int i = 0; name[i] != '\0'; i++)
	{
		returnName[i] = name[i];
	}
	returnName[size] = '\0';
	return returnName;
}
Person::Person(const char* name, int id, const char* password,const char* contact)
{
	this->name = copy(name);
	this->password = copy(password);
	this->contact = copy(contact);
	this->id = id;


}
Person::~Person()
{
	
	if (name)
	{
		delete[]name;
	}
	if (password)
	{
		delete[]password;
	}
	if (contact)
	{
		delete[]contact;
	}

}
 int Person::getId() const
{
	return id;
}
 char* Person::getName() const
{
	return name;
}
 char* Person::getPassword() const
{
	return password;
}
 char* Person::getContact() const
 {
	 return contact;
 }
void Person::setId(int id)
{
	this->id = id;
}
Person::Person(const Person& person)
{
	this->id = person.getId();
	this->name = copy(person.name);
	this->password = copy(person.password);
	this->contact = copy(person.contact);

}
void Person::setName(const char* newName)
{
	if (name)
	{
		delete[]name;
	}
	name = copy(newName);
}
void Person::setPassword(const char* password)
{
	if (this->password)
	{
		delete[]this->password;
	}
	this->password = copy(password);
}
Person& Person::operator=(const Person& obj)
{
	if (this != &obj)
	{
		id = obj.id;
		if (name)
		{
			delete[]name;
		}
		if (password)
		{
			delete[]password;
		}
		if (contact)
		{
			delete[]contact;
		}
		name = copy(obj.name);
		password = copy(obj.password);
		contact = copy(obj.contact);

	}
	return *this;
}