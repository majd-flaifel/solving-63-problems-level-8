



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

	if (!(CompareDates(Date, Period.StartDate) == Before || CompareDates(Date, Period.EndDate) == After)) {

		return true;
	}
	return false;
}

bool IsLeapYear(int Year) {

	return ((Year % 400 == 0) || (Year % 100 != 0 && Year % 4 == 0));

}
short DaysInMonth(short Month, short Year) {
	short arr[] = { 31,28,31,30,31,30,31,31,30,31,30,31 };

	return(Month == 2) ? (IsLeapYear(Year) ? 29 : 28) : arr[Month - 1];
}
bool IsLastDayInMonth(stDate Date) {


	return (Date.Day == DaysInMonth(Date.Month, Date.Year));
}
bool IsLastMonthInYear(short Month) {
	return Month == 12;
}
stDate IncreaseDateByOneDay(stDate Date) {

	if (IsLastDayInMonth(Date)) {
		if (IsLastMonthInYear(Date.Month)) {

			Date.Day = 1;
			Date.Month = 1;
			Date.Year++;
		}
		else {
			Date.Day = 1;
			Date.Month++;
		}
	}
	else {
		Date.Day++;
	}


	return Date;
}

int CalculateDiffInDays(stDate Date1, stDate Date2, bool IncludeEndDay = false) {

	int Days = 0;
	while (IsDate1BeforeDate2(Date1, Date2)) {

		Date1 = IncreaseDateByOneDay(Date1);
		Days++;

	}
	return IncludeEndDay ? ++Days : Days;
}
int GetPeriodLength(stPeriods Period, bool IncludeEndDay = false) {


	return CalculateDiffInDays(Period.StartDate, Period.EndDate, IncludeEndDay);
}
bool IsPeriodOverlap(stPeriods Period1, stPeriods Period2) {

	if (CompareDates(Period2.StartDate, Period1.EndDate) == ::After || CompareDates(Period1.StartDate, Period2.EndDate) == ::After) {
		return false;
	}
	return true;
}
short CountOverlapDays(stPeriods Period1, stPeriods Period2) {

	int Period1Length = GetPeriodLength(Period1,true);
	int Period2Length = GetPeriodLength(Period2,true);

	int OverlapDaysCounter = 0;

	if (!IsPeriodOverlap(Period1, Period2))
		return 0;

	if (Period1Length < Period2Length) {

		while (IsDate1BeforeDate2(Period1.StartDate, Period1.EndDate)) {

			if (IsDateWithinPeriod(Period2, Period1.StartDate)) {
				OverlapDaysCounter++;
			}
			Period1.StartDate = IncreaseDateByOneDay(Period1.StartDate);

		}
	}
	else {
		while (IsDate1BeforeDate2(Period2.StartDate, Period2.EndDate)) {
			if (IsDateWithinPeriod(Period1, Period2.StartDate)) {
				OverlapDaysCounter++;
			}
			Period2.StartDate = IncreaseDateByOneDay(Period2.StartDate);
		}
	}
	return OverlapDaysCounter;
}

int main()
{
	cout << "Enter Period1\n";
	stPeriods Period1 = ReadPeriod();

	cout << "Enter Period2\n";
	stPeriods Period2 = ReadPeriod();


	cout << "\n\n\nOverlap Days Count is: " << CountOverlapDays(Period1, Period2) << endl << endl << endl;
	cout << "\n\n\nThis is my 3rd method\n\n\n";
}



