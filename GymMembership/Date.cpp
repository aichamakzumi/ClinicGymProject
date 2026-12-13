#include "Date.h"

Date::Date()
{
	this->day = 1;
	this->month = 1;
	this->year = 2026;
}

Date::Date(int day, int month, int year)
{
	this->day = day;
	this->month = month;
	this->year = year;
}

int Date::GetDay() const
{
	return this->day;
}

int Date::GetMonth() const
{
	return this->month;
}

int Date::GetYear() const
{
	return this->year;
}

bool Date::IsValid() const
{
	if (this->year < 2000 || this->year > 2100)
	{
		return false;
	}
	if (this->month < 1 || this->month > 12)
	{
		return false;
	}

	int daysInMonth[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
	if (this->year % 4 == 0 && (this->year % 100 != 0 || this->year % 400 == 0))
	{
		daysInMonth[1] = 29;
	}

	return this->day >= 1 && this->day <= daysInMonth[this->month - 1];
}

int Date::ToNumber() const
{
	return this->year * 10000 + this->month * 100 + this->day;
}

bool Date::operator<(const Date& other) const
{
	return this->ToNumber() < other.ToNumber();
}

bool Date::operator>(const Date& other) const
{
	return this->ToNumber() > other.ToNumber();
}

void Date::Print() const
{
	if (this->day < 10)
	{
		cout << "0";
	}
	cout << this->day << ".";
	if (this->month < 10)
	{
		cout << "0";
	}
	cout << this->month << "." << this->year;
}
