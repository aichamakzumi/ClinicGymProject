#include "Visit.h"

Visit::Visit(Date date, string activity)
{
	this->date = date;
	this->activity = activity;
}

Date Visit::GetDate() const
{
	return this->date;
}

string Visit::GetActivity() const
{
	return this->activity;
}

void Visit::Print() const
{
	this->date.Print();
	cout << " - " << this->activity;
}
