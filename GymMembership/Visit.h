#pragma once
#include <iostream>
#include "Date.h"

using namespace std;

class Visit
{
private:
	Date date;
	string activity;

public:
	Visit(Date date, string activity);

	Date GetDate() const;
	string GetActivity() const;

	void Print() const;
};
