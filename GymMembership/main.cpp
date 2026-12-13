#include <iostream>
#include "Gym.h"

using namespace std;

void ClearInput()
{
	cin.clear();
	cin.ignore(1000, '\n');
}

Date ReadDate(string message)
{
	int day, month, year;
	cout << message;
	cin >> day >> month >> year;
	if (cin.fail())
	{
		ClearInput();
		return Date(0, 0, 0);
	}
	return Date(day, month, year);
}

int main()
{
	Gym gym("Power Gym");

	gym.AddClient("Anna", 12);
	gym.AddClient("John", 8);
	gym.AddClient("Maria", 20);

	gym.AddVisit("Anna", Date(1, 12, 2026), "Gym");
	gym.AddVisit("Anna", Date(3, 12, 2026), "Yoga");
	gym.AddVisit("Anna", Date(5, 12, 2026), "Pool");
	gym.AddVisit("Anna", Date(8, 12, 2026), "Gym");
	gym.AddVisit("John", Date(2, 12, 2026), "Boxing");
	gym.AddVisit("John", Date(6, 12, 2026), "Gym");
	gym.AddVisit("Maria", Date(28, 11, 2026), "Pool");
	gym.AddVisit("Maria", Date(4, 12, 2026), "Yoga");
	gym.AddVisit("Maria", Date(9, 12, 2026), "Gym");
	cout << endl;

	int choice = -1;
	while (choice != 0)
	{
		cout << "\n=== Gym membership menu ===" << endl;
		cout << "1. Show all clients" << endl;
		cout << "2. Add new client" << endl;
		cout << "3. Add new visit" << endl;
		cout << "4. Cancel last visit" << endl;
		cout << "5. Show last visits of client" << endl;
		cout << "6. Show visits of all clients for period" << endl;
		cout << "0. Exit" << endl;
		cout << "Your choice: ";
		cin >> choice;

		if (cin.fail())
		{
			ClearInput();
			cout << "Wrong input!" << endl;
			choice = -1;
			continue;
		}

		cout << endl;

		string name;
		switch (choice)
		{
		case 1:
		{
			gym.ShowClients();
			break;
		}
		case 2:
		{
			int visits;
			cout << "Enter client name: ";
			cin >> name;
			cout << "Enter number of visits in membership: ";
			cin >> visits;
			if (cin.fail())
			{
				ClearInput();
				cout << "Wrong input!" << endl;
				break;
			}
			gym.AddClient(name, visits);
			break;
		}
		case 3:
		{
			string activity;
			cout << "Enter client name: ";
			cin >> name;
			Date date = ReadDate("Enter date (day month year): ");
			cout << "Enter activity (Gym, Pool, Yoga, Boxing...): ";
			cin >> activity;
			gym.AddVisit(name, date, activity);
			break;
		}
		case 4:
		{
			cout << "Enter client name: ";
			cin >> name;
			gym.CancelLastVisit(name);
			break;
		}
		case 5:
		{
			int count;
			cout << "Enter client name: ";
			cin >> name;
			cout << "How many last visits to show: ";
			cin >> count;
			if (cin.fail() || count <= 0)
			{
				ClearInput();
				cout << "Wrong input!" << endl;
				break;
			}
			gym.ShowLastVisits(name, count);
			break;
		}
		case 6:
		{
			Date from = ReadDate("Enter start date (day month year): ");
			Date to = ReadDate("Enter end date (day month year): ");
			gym.ShowVisitsInPeriod(from, to);
			break;
		}
		case 0:
		{
			cout << "Goodbye!" << endl;
			break;
		}
		default:
		{
			cout << "Wrong choice!" << endl;
			break;
		}
		}
	}

	system("pause");
	return 0;
}
