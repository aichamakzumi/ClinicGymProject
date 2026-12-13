#pragma once
#include <iostream>
#include "Client.h"

using namespace std;

class Gym
{
private:
	string name;
	Client** clients;
	int count;
	int capacity;

	int FindClient(string clientName) const;

public:
	Gym(string name);
	~Gym();

	void AddClient(string clientName, int visits);
	void AddVisit(string clientName, Date date, string activity);
	void CancelLastVisit(string clientName);
	void ShowLastVisits(string clientName, int count) const;
	void ShowVisitsInPeriod(const Date& from, const Date& to) const;
	void ShowClients() const;
};
