#pragma once
#include <iostream>
#include "Patient.h"
#include "PriorityQueue.h"

using namespace std;

class Clinic
{
private:
	PriorityQueue<Patient> patients;
	int nextTicket;
	int consultationTime;
	bool doctorBusy;
	string currentPatient;
	int consultationEnd;

public:
	Clinic(int consultationTime);

	void AddPatient(string name, int time);
	void Update(int time);

	bool IsQueueEmpty() const;
	bool IsDoctorBusy() const;
	int GetQueueSize() const;

	void PrintQueue() const;
};
