#pragma once
#include <iostream>
using namespace std;
template <class T>
class Storage
{
private:
	
	T data[100];
	int count=0;
public:
	bool add(const T& obj)
	{
		if (count < 100)
		{
			data[count] = obj;
			count++;
		
			return true;
		}
		else
		{
			cout << "Maximum limit for adding has been reached" << endl;
			return false;
		}
	}
	T* findById(int id)
	{
		for (int i = 0; i < count; i++)
		{
			if (data[i].getId() == id)
			{
				
				return &data[i];
			}
		}
		
		return nullptr;
		
	}
	bool removeById(int id)
	{
		for (int i = 0; i < count; i++)
		{
			if (data[i].getId() == id)
			{
				
				data[i] = data[count - 1];
				count--;
				return true;
			}
		}
		
		return false;
	}
	void getAll()
	{
		for (int i = 0; i < count; i++)
		{
			data[i].printDetails();
		}
	}
	int size()
	{
		return count;
	}
	T& get(int index)
	{
		return data[index];
	}


};