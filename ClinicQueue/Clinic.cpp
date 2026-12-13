#include "Clinic.h"

Clinic::Clinic(int consultationTime)
{
	this->nextTicket = 1;
	this->consultationTime = consultationTime;
	this->doctorBusy = false;
	this->currentPatient = "";
	this->consultationEnd = 0;
}

void Clinic::AddPatient(string name, int time)
{
	Patient patient(name, this->nextTicket, time);
	this->nextTicket++;

	cout << "[";
	PrintTime(time);
	cout << "] New patient: ";
	patient.Print();
	cout << endl;

	if (this->patients.GetCount() >= 3)
	{
		cout << "        There are already " << this->patients.GetCount() << " patients in the queue. "
			<< name << " goes to the end of the queue." << endl;
	}

	this->patients.Push(patient);
}

void Clinic::Update(int time)
{
	if (this->doctorBusy && time >= this->consultationEnd)
	{
		cout << "[";
		PrintTime(time);
		cout << "] Doctor finished the appointment with " << this->currentPatient << endl;
		this->doctorBusy = false;
		this->currentPatient = "";
	}

	if (!this->doctorBusy && !this->patients.IsEmpty())
	{
		Patient next = this->patients.Top();
		this->patients.Pop();

		this->currentPatient = next.GetName();
		this->consultationEnd = time + this->consultationTime;
		this->doctorBusy = true;

		cout << "[";
		PrintTime(time);
		cout << "] Doctor accepts patient ";
		next.Print();
		cout << ", waited " << time - next.GetArrivalTime() << " min" << endl;
	}
}

bool Clinic::IsQueueEmpty() const
{
	return this->patients.IsEmpty();
}

bool Clinic::IsDoctorBusy() const
{
	return this->doctorBusy;
}

int Clinic::GetQueueSize() const
{
	return this->patients.GetCount();
}

void Clinic::PrintQueue() const
{
	cout << "        Doctor: ";
	if (this->doctorBusy)
	{
		cout << "busy with " << this->currentPatient << " until ";
		PrintTime(this->consultationEnd);
		cout << endl;
	}
	else
	{
		cout << "free" << endl;
	}

	cout << "        Queue (" << this->patients.GetCount() << "): ";
	if (this->patients.IsEmpty())
	{
		cout << "empty" << endl;
		return;
	}

	PriorityQueue<Patient> copy = this->patients;
	while (!copy.IsEmpty())
	{
		cout << copy.Top().GetName();
		copy.Pop();
		if (!copy.IsEmpty())
		{
			cout << " -> ";
		}
	}
	cout << endl;
}
