#include "Client.h"

Client::Client(string name, int visitsLeft)
{
	this->name = name;
	this->visitsLeft = visitsLeft;
}

string Client::GetName() const
{
	return this->name;
}

int Client::GetVisitsLeft() const
{
	return this->visitsLeft;
}

int Client::GetVisitsCount() const
{
	return this->history.GetCount();
}

bool Client::AddVisit(const Visit& visit)
{
	if (this->visitsLeft <= 0)
	{
		cout << "Membership of " << this->name << " has no visits left!" << endl;
		return false;
	}

	if (!this->history.IsEmpty() && visit.GetDate() < this->history.Top().GetDate())
	{
		cout << "New visit can't be earlier than the last visit (";
		this->history.Top().GetDate().Print();
		cout << ")!" << endl;
		return false;
	}

	this->history.Push(visit);
	this->visitsLeft--;
	return true;
}

bool Client::CancelLastVisit()
{
	if (this->history.IsEmpty())
	{
		cout << this->name << " has no visits to cancel!" << endl;
		return false;
	}

	cout << "Cancelled visit: ";
	this->history.Top().Print();
	cout << endl;

	this->history.Pop();
	this->visitsLeft++;
	return true;
}

void Client::ShowLastVisits(int count) const
{
	if (this->history.IsEmpty())
	{
		cout << this->name << " has no visits yet" << endl;
		return;
	}

	Stack<Visit> copy = this->history;
	int shown = 0;
	while (!copy.IsEmpty() && shown < count)
	{
		cout << "  " << shown + 1 << ". ";
		copy.Top().Print();
		cout << endl;
		copy.Pop();
		shown++;
	}
}

int Client::ShowVisitsInPeriod(const Date& from, const Date& to) const
{
	Stack<Visit> copy = this->history;
	int found = 0;

	while (!copy.IsEmpty())
	{
		Date date = copy.Top().GetDate();
		if (date < from)
		{
			break;
		}

		if (!(date > to))
		{
			if (found == 0)
			{
				cout << this->name << ":" << endl;
			}
			cout << "  ";
			copy.Top().Print();
			cout << endl;
			found++;
		}
		copy.Pop();
	}

	return found;
}

void Client::Print() const
{
	cout << this->name << " | visits left: " << this->visitsLeft << " | total visits: " << this->history.GetCount();
	if (!this->history.IsEmpty())
	{
		cout << " | last visit: ";
		this->history.Top().Print();
	}
	cout << endl;
}
