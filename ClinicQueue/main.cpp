#include <iostream>
#include "Clinic.h"

using namespace std;

int main()
{
	const int patientsCount = 7;
	string names[patientsCount] = { "Anna", "John", "Maria", "Peter", "Olga", "David", "Kate" };
	int arrivalTimes[patientsCount] = { 540, 540, 545, 545, 550, 560, 600 };

	int consultationTime = 15;
	int step = 5;

	Clinic clinic(consultationTime);

	cout << "=== Clinic queue simulation ===" << endl;
	cout << "Doctor accepts one patient at a time, appointment lasts " << consultationTime << " min" << endl;
	cout << "Clinic opens at ";
	PrintTime(arrivalTimes[0]);
	cout << endl << endl;

	int index = 0;
	int time = arrivalTimes[0];

	while (index < patientsCount || !clinic.IsQueueEmpty() || clinic.IsDoctorBusy())
	{
		bool changed = false;

		while (index < patientsCount && arrivalTimes[index] == time)
		{
			clinic.AddPatient(names[index], time);
			index++;
			changed = true;
		}

		bool wasBusy = clinic.IsDoctorBusy();
		int sizeBefore = clinic.GetQueueSize();
		clinic.Update(time);
		if (wasBusy != clinic.IsDoctorBusy() || sizeBefore != clinic.GetQueueSize())
		{
			changed = true;
		}

		if (changed)
		{
			clinic.PrintQueue();
			cout << endl;
		}

		time += step;
	}

	cout << "All patients have been accepted. Clinic closes at ";
	PrintTime(time - step);
	cout << endl;

	system("pause");
	return 0;
}
