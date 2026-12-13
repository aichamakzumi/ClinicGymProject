#include "Patient.h"

void PrintTime(int minutes)
{
	int hours = minutes / 60;
	int mins = minutes % 60;

	if (hours < 10)
	{
		cout << "0";
	}
	cout << hours << ":";
	if (mins < 10)
	{
		cout << "0";
	}
	cout << mins;
}

Patient::Patient(string name, int ticketNumber, int arrivalTime)
{
	this->name = name;
	this->ticketNumber = ticketNumber;
	this->arrivalTime = arrivalTime;
}

string Patient::GetName() const
{
	return this->name;
}

int Patient::GetTicketNumber() const
{
	return this->ticketNumber;
}

int Patient::GetArrivalTime() const
{
	return this->arrivalTime;
}

bool Patient::operator<(const Patient& other) const
{
	return this->ticketNumber > other.ticketNumber;
}

void Patient::Print() const
{
	cout << "#" << this->ticketNumber << " " << this->name << " (arrived at ";
	PrintTime(this->arrivalTime);
	cout << ")";
}
