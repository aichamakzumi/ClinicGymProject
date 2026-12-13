#include "Gym.h"

Gym::Gym(string name)
{
	this->name = name;
	this->count = 0;
	this->capacity = 2;
	this->clients = new Client*[this->capacity];
}

Gym::~Gym()
{
	for (int i = 0; i < this->count; i++)
	{
		delete this->clients[i];
	}
	delete[] this->clients;
}

int Gym::FindClient(string clientName) const
{
	for (int i = 0; i < this->count; i++)
	{
		if (this->clients[i]->GetName() == clientName)
		{
			return i;
		}
	}
	return -1;
}

void Gym::AddClient(string clientName, int visits)
{
	if (this->FindClient(clientName) != -1)
	{
		cout << "Client " << clientName << " already exists!" << endl;
		return;
	}
	if (visits <= 0)
	{
		cout << "Membership must have at least one visit!" << endl;
		return;
	}

	if (this->count == this->capacity)
	{
		this->capacity *= 2;
		Client** newClients = new Client*[this->capacity];
		for (int i = 0; i < this->count; i++)
		{
			newClients[i] = this->clients[i];
		}
		delete[] this->clients;
		this->clients = newClients;
	}

	this->clients[this->count] = new Client(clientName, visits);
	this->count++;
	cout << "Client " << clientName << " added with membership for " << visits << " visits" << endl;
}

void Gym::AddVisit(string clientName, Date date, string activity)
{
	int index = this->FindClient(clientName);
	if (index == -1)
	{
		cout << "Client " << clientName << " not found!" << endl;
		return;
	}
	if (!date.IsValid())
	{
		cout << "Invalid date!" << endl;
		return;
	}

	if (this->clients[index]->AddVisit(Visit(date, activity)))
	{
		cout << "Visit added for " << clientName << ". Visits left: " << this->clients[index]->GetVisitsLeft() << endl;
	}
}

void Gym::CancelLastVisit(string clientName)
{
	int index = this->FindClient(clientName);
	if (index == -1)
	{
		cout << "Client " << clientName << " not found!" << endl;
		return;
	}

	if (this->clients[index]->CancelLastVisit())
	{
		cout << "Visits left for " << clientName << ": " << this->clients[index]->GetVisitsLeft() << endl;
	}
}

void Gym::ShowLastVisits(string clientName, int count) const
{
	int index = this->FindClient(clientName);
	if (index == -1)
	{
		cout << "Client " << clientName << " not found!" << endl;
		return;
	}

	cout << "Last " << count << " visits of " << clientName << ":" << endl;
	this->clients[index]->ShowLastVisits(count);
}

void Gym::ShowVisitsInPeriod(const Date& from, const Date& to) const
{
	if (!from.IsValid() || !to.IsValid())
	{
		cout << "Invalid date!" << endl;
		return;
	}
	if (from > to)
	{
		cout << "Start date can't be later than end date!" << endl;
		return;
	}

	cout << "Visits from ";
	from.Print();
	cout << " to ";
	to.Print();
	cout << ":" << endl;

	int total = 0;
	for (int i = 0; i < this->count; i++)
	{
		total += this->clients[i]->ShowVisitsInPeriod(from, to);
	}

	if (total == 0)
	{
		cout << "No visits in this period" << endl;
	}
	else
	{
		cout << "Total visits: " << total << endl;
	}
}

void Gym::ShowClients() const
{
	cout << "=== Clients of " << this->name << " ===" << endl;
	if (this->count == 0)
	{
		cout << "No clients yet" << endl;
		return;
	}

	for (int i = 0; i < this->count; i++)
	{
		cout << i + 1 << ". ";
		this->clients[i]->Print();
	}
}
