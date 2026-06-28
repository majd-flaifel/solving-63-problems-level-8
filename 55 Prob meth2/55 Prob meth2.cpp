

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
short ReadVacationDays() {

	short VacationDays = 0;
	cout << "\n\nplease enter vacation days? ";
	cin >> VacationDays;
	return VacationDays;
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
bool IsWeekEnd(stDate Date) {

	short DayIndex = DayOfWeekOrder(Date);
	return DayIndex == 6 || DayIndex == 5;
}
bool IsBusinessDay(stDate Date) {

	return !IsWeekEnd(Date);
}
stDate ReturnDate(short VacationDays, stDate DateFrom) {

	stDate DateTo = DateFrom;
	short DayCounter = 0;

	while (IsWeekEnd(DateTo)) {

		DateTo= IncreaseDateByOneDay(DateTo);
	}

	for (short i = 1; i <= VacationDays + DayCounter; i++) {

		if (IsWeekEnd(DateTo))
			DayCounter++;
		DateTo = IncreaseDateByOneDay(DateTo);

	}
	while (IsWeekEnd(DateTo)) {
		DateTo = IncreaseDateByOneDay(DateTo);

	}
	return DateTo;
}

int main()
{
	cout << "vacation starts:\n";
	stDate DateFrom = ReadFullDate();
	short VacationDays = ReadVacationDays();

	stDate DateTo = ReturnDate(VacationDays, DateFrom);
	cout << "\n\n\nReturn Date: " << DayShortName(DayOfWeekOrder(DateTo))
		<< " , " << DateTo.Day << "/" << DateTo.Month << "/" << DateTo.Year << endl;


}

