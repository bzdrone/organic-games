#include "Common.h"

#include "Bank.h"

Bank::Bank(void)
{
	credits = 0;
}

void Bank::Add(int value)
{
	credits += value;
}
