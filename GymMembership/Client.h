#pragma once
#include <iostream>
#include "Visit.h"
#include "Stack.h"

using namespace std;

class Client
{
private:
	string name;
	int visitsLeft;
	Stack<Visit> history;

public:
	Client(string name, int visitsLeft);

	string GetName() const;
	int GetVisitsLeft() const;
	int GetVisitsCount() const;

	bool AddVisit(const Visit& visit);
	bool CancelLastVisit();

	void ShowLastVisits(int count) const;
	int ShowVisitsInPeriod(const Date& from, const Date& to) const;

	void Print() const;
};
