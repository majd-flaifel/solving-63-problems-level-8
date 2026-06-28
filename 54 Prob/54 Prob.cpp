
#include <iostream>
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
bool IsWeekEnd(stDate Date) {

	short DayIndex = DayOfWeekOrder(Date);
	return DayIndex == 6 || DayIndex == 5;
}
bool IsBusinessDay(stDate Date) {

	return !IsWeekEnd(Date);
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

short NumOfAcualVacationDays(stDate DateFrom, stDate DateTo) {

	short NumberOfAcualVacationDays = 0;
	while (IsDate1BeforeDate2(DateFrom, DateTo)) {

		if (IsBusinessDay(DateFrom)) {
			NumberOfAcualVacationDays++;
		}
		DateFrom = IncreaseDateByOneDay(DateFrom);
	}
	return NumberOfAcualVacationDays;
}

int main()
{
	cout << "Vacation starts:\n";
	stDate Date1 = ReadFullDate();
	cout << "\n\nVacation ends:\n";
	stDate Date2 = ReadFullDate();
	cout << "\n\nVacation From: " << DayShortName(DayOfWeekOrder(Date1))
		<< " , " << Date1.Day << "/" << Date1.Month << "/" << Date1.Year << endl;

	cout << "Vacation To: " << DayShortName(DayOfWeekOrder(Date2))
		<< " , " << Date2.Day << "/" << Date2.Month << "/" << Date2.Year;

	cout << "\n\n\nAcual Vacation Days is: " << NumOfAcualVacationDays(Date1, Date2) << endl << endl;


}

