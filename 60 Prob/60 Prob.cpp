
#include <iostream>
using namespace std;
struct stDate {
	int Day = 0;
	int Month = 0;
	int Year = 0;
};
struct stPeriods {

	stDate StartDate;
	stDate EndDate;
};
enum enCompareResult { Before = -1, Equal = 0, After = 1 };

int ReadYear() {
	int Num = 0;
	cout << "Please Enter a year to check? ";
	cin >> Num;
	return Num;
}
int ReadMonth() {
	int Num = 0;
	cout << "Please Enter a month to check? ";
	cin >> Num;
	return Num;
}
int ReadDay() {
	int Num = 0;
	cout << "Please Enter a Day to check? ";
	cin >> Num;
	return Num;
}
stDate ReadFullDate() {

	stDate Date;
	Date.Day = ReadDay();
	Date.Month = ReadMonth();
	Date.Year = ReadYear();
	return Date;
}
stPeriods ReadPeriod() {

	stPeriods Periods;
	cout << "Enter start date:\n\n";
	Periods.StartDate = ReadFullDate();
	cout << "\n\nEnter end date:\n\n";
	Periods.EndDate = ReadFullDate();
	return Periods;
}

bool IsDate1BeforeDate2(stDate Date1, stDate Date2)
{
	return (Date1.Year < Date2.Year) ? true : ((Date1.Year ==
		Date2.Year) ? (Date1.Month < Date2.Month ? true : (Date1.Month ==
			Date2.Month ? Date1.Day < Date2.Day : false)) : false);
}
bool IsDate1EqualDate2(stDate Date1, stDate Date2)
{
	return (Date1.Year == Date2.Year) ? ((Date1.Month ==
		Date2.Month) ? ((Date1.Day == Date2.Day) ? true : false) : false)
		: false;
}
bool IsDate1AfterDate2(stDate Date1, stDate Date2) {

	return (!IsDate1BeforeDate2(Date1, Date2)) && (!IsDate1EqualDate2(Date1, Date2));
}
enCompareResult CompareDates(stDate Date1, stDate Date2) {

	if (IsDate1BeforeDate2(Date1, Date2)) {
		return enCompareResult::Before;
	}
	else if (IsDate1EqualDate2(Date1, Date2)) {
		return enCompareResult::Equal;
	}

	return enCompareResult::After;

}

bool IsDateWithinPeriod(stPeriods Period, stDate Date) {

	//LONG METHOD:

	/*if ((CompareDates(Date, Period.StartDate) == After || CompareDates(Date, Period.StartDate) == Equal) &&
		(CompareDates(Date, Period.EndDate) == Before) || CompareDates(Date, Period.EndDate) == Equal) {
		return true;
	}
	return false;*/

	//SMARTER METHOD:

	if (!(CompareDates(Date, Period.StartDate) == Before || CompareDates(Date, Period.EndDate) == After)) {

		return true;
	}
	return false;
}
int main()
{
	cout << "Enter Period\n";
	stPeriods Period = ReadPeriod();

	cout << "\n\nEnter Date to check:\n\n";
	stDate Date = ReadFullDate();

	if (IsDateWithinPeriod(Period, Date)) {
		cout << "\n\nYes, Date is within period\n\n\n";
	}
	else {
		cout << "\n\nNo, Date is NOT within period\n\n\n";

	}
}


