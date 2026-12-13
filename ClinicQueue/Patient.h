#pragma once
#include <iostream>

using namespace std;

void PrintTime(int minutes);

class Patient
{
private:
	string name;
	int ticketNumber;
	int arrivalTime;

public:
	Patient(string name, int ticketNumber, int arrivalTime);

	string GetName() const;
	int GetTicketNumber() const;
	int GetArrivalTime() const;

	bool operator<(const Patient& other) const;

	void Print() const;
};
