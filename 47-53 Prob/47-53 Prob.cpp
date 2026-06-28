
#include <iostream>
#pragma warning (disable:4996)
using namespace std;

struct stDate {
    short Day;
    short Month;
    short Year;
};

int DayOfWeekOrder(int Year, int Month, int Day) {

	int a = (14 - Month) / 12;
	int y = Year - a;
	int m = Month + (12 * a) - 2;

	return (Day + y + (y / 4) - (y / 100) + (y / 400) + ((31 * m) / 12)) % 7;

}
int DayOfWeekOrder(stDate Date) {

	return DayOfWeekOrder(Date.Year, Date.Month, Date.Day);
}
string DayShortName(int d) {

	string DayShortName[] = { "Sun" ,"Mon" ,"Tue" ,"Wed" ,"Thu" ,"Fri" ,"Sat" };
	return DayShortName[d];
}
stDate GetSystemDate() {

	stDate Date;
	time_t t = time(0);
	tm* now = localtime(&t);

	Date.Year = now->tm_year + 1900;
	Date.Month = now->tm_mon + 1;
	Date.Day = now->tm_mday;

	return Date;
}
bool IsEndOfWeek(stDate Date) {

	return DayOfWeekOrder(Date) == 6;
}
bool IsWeekEnd(stDate Date) {

	short DayIndex = DayOfWeekOrder(Date);
	return DayIndex == 6 || DayIndex == 5;
}
bool IsBusinessDay(stDate Date) {

	return !IsWeekEnd(Date);
}

bool IsLeapYear(int Year) {

	return ((Year % 400 == 0) || (Year % 100 != 0 && Year % 4 == 0));

}
short DaysInMonth(short Month, short Year) {

	if (Month < 1 || Month > 12) {
		return 0;
	}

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

int DaysUntilEndOfWeek(stDate Date) {

	
	return 6 - DayOfWeekOrder(Date);
}

bool IsDate1BeforeDate2(stDate Date1, stDate Date2) {

	if (Date1.Year > Date2.Year) {
		return false;

	}
	if (Date1.Year == Date2.Year) {

		if (Date1.Month > Date2.Month) {
			return false;
		}
		if ((Date1.Day >= Date2.Day) && (Date1.Month == Date2.Month)) {
			return false;
		}
	}


	return true;
}
int CalculateDiffInDays(stDate Date1, stDate Date2, bool IncludeEndDay = false) {

	int Days = 0;
	while (IsDate1BeforeDate2(Date1, Date2)) {

		Date1 = IncreaseDateByOneDay(Date1);
		Days++;

	}
	return IncludeEndDay ? ++Days : Days;
}
int DaysUntilEndOfMonth(stDate Date) {

	stDate EndOfMonthDate;
	EndOfMonthDate.Day = DaysInMonth(Date.Month, Date.Year);
	EndOfMonthDate.Month = Date.Month;
	EndOfMonthDate.Year = Date.Year;



	return CalculateDiffInDays(Date, EndOfMonthDate, true);
}
int DaysUntilEndOfYear(stDate Date) {

	stDate EndOfYearDate;
	EndOfYearDate.Day = 31;
	EndOfYearDate.Month = 12;
	EndOfYearDate.Year = Date.Year;


	return CalculateDiffInDays(Date, EndOfYearDate, true);
}

int main()
{
	stDate Date = GetSystemDate();
	string DayName = DayShortName(DayOfWeekOrder(Date));
	cout << "Today is: " << DayName << " , "
		<< Date.Day << "/" << Date.Month << "/" << Date.Year << endl<<endl;

	cout << "Is it end of week?\n";
	if (IsEndOfWeek(Date)) {
		cout << "Yes it is end of week\n\n";
	}
	else {
		cout << "No it is not end of week\n\n";
	}

	cout << "Is it weekend?\n";
	if (IsWeekEnd(Date)) {
		cout << "Yes it is a weekend\n\n";
	}
	else {
		cout << "No it is not a weekend\n\n";
	}

	cout << "Is it Bussiness day?\n";
	if (IsBusinessDay(Date)) {
		cout << "Yes it is a Business Day\n\n";
	}
	else {
		cout << "No it is not a Business Day\n\n";
	}

	cout << "Days until end of week: " << DaysUntilEndOfWeek(Date) << " Day(s).\n";

	cout << "Days until end of month: " << DaysUntilEndOfMonth(Date) << " Day(s).\n";

	cout << "Days until end of year: " << DaysUntilEndOfYear(Date) << " Day(s).\n";

}

