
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

int main()
{
	cout << "Enter period1:\n";
	stPeriods Period = ReadPeriod();

	cout << "\n\nPeriod Lengh is: " << GetPeriodLength(Period);
	cout << "\nPeriod Lengh (Including End Date) is: " << GetPeriodLength(Period,true) <<endl<<endl;

}

