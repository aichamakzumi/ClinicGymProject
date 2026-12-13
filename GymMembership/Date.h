#pragma once
#include <iostream>

using namespace std;

class Date
{
private:
	int day;
	int month;
	int year;

public:
	Date();
	Date(int day, int month, int year);

	int GetDay() const;
	int GetMonth() const;
	int GetYear() const;

	bool IsValid() const;
	int ToNumber() const;

	bool operator<(const Date& other) const;
	bool operator>(const Date& other) const;

	void Print() const;
};
