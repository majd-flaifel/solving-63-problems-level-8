
#include <iostream>
using namespace std;

enum enCompareResult { Before = -1, Equal = 0, After = 1 };
struct stDate {
	int Day = 0;
	int Month = 0;
	int Year = 0;
};
struct stPeriods {

	stDate StartDate;
	stDate EndDate;
};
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

stPeriods ReadPeriods() {

	stPeriods Periods;
	cout << "Enter start date:\n\n";
	Periods.StartDate = ReadFullDate();
	cout << "\n\nEnter end date:\n\n";
	Periods.EndDate = ReadFullDate();
	return Periods;
}
bool IsPeriodOverlap(stPeriods Period1, stPeriods Period2) {

	if (CompareDates(Period2.StartDate, Period1.EndDate)==::After|| CompareDates(Period1.StartDate, Period2.EndDate)==::After) {
		return false;
	}
	return true;
}
int main()
{
	stPeriods Period1;
    cout << "Enter period1:\n";
	Period1 = ReadPeriods();

	stPeriods Period2;
	cout << "\n\nEnter period2:\n";
	Period2 = ReadPeriods();

	if (IsPeriodOverlap(Period1, Period2)) {
		cout << "\n\n\nYes,Periods overlap\n\n\n";
	}
	else {
		cout << "\n\n\nNo,Periods NOT overlap\n\n\n";

	}

	cout << "this is my third method\n\n";

}

