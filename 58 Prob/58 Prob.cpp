
#include <iostream>
#include <vector>
using namespace std;

struct stDate {
	int Day = 0;
	int Month = 0;
	int Year = 0;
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

bool DoPeriodsOverlap(vector <stDate> vDates) {

	for(stDate StartPeriod2 = vDates[2]; IsDate1BeforeDate2(StartPeriod2, vDates[3])|| IsDate1EqualDate2(StartPeriod2, vDates[3]); StartPeriod2= IncreaseDateByOneDay(StartPeriod2)){

		for (stDate Date = vDates[0]; IsDate1BeforeDate2(Date, vDates[1]) || IsDate1EqualDate2(Date, vDates[1]); Date=IncreaseDateByOneDay(Date)) {

			if (IsDate1EqualDate2(Date, StartPeriod2)) {

				return true;
			}
		}

	}
	return false;
}

int main()
{
	vector <stDate> vDates;

	cout << "Enter period1:\n";

	cout << "Enter start date:\n\n";
	stDate StartDate = ReadFullDate();
	vDates.push_back(StartDate);
    cout << "\n\nEnter end date:\n\n";
	stDate EndDate = ReadFullDate();
	vDates.push_back(EndDate);

	cout << "\n\nEnter period2:\n";

	cout << "Enter start date:\n\n";
    StartDate = ReadFullDate();
	vDates.push_back(StartDate);
	cout << "\n\nEnter end date:\n\n";
    EndDate = ReadFullDate();
	vDates.push_back(EndDate);

	if (DoPeriodsOverlap(vDates)) {
		cout << "\n\n\nYes,Periods overlap\n\n\n";
	}
	else {
		cout << "\n\n\nNo,Periods NOT overlap\n\n\n";

	}

}

