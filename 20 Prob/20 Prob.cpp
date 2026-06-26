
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
stDate IncreaseDateByXDay(stDate Date,short XDays) {

	for (int i = 1; i <= XDays; i++) {
		Date = IncreaseDateByOneDay(Date);
	}
	return Date;
}
stDate IncreaseDateByOneWeek(stDate Date) {

	for (int i = 1; i <= 7; i++) {
		Date = IncreaseDateByOneDay(Date);
	}
	return Date;
}
stDate IncreaseDateByXWeek(stDate Date,short XWeeks) {

	for (int i = 1; i <= XWeeks*7; i++) {
		Date = IncreaseDateByOneDay(Date);
	}
	return Date;
}
stDate IncreaseDateByOneMonth(stDate Date,short Month,short Year) {

	int Days = DaysInMonth(Month, Year);
	for (int i = 1; i <= Days; i++) {
		Date = IncreaseDateByOneDay(Date);
		
	}
	return Date;
}
stDate IncreaseDateByXMonth(stDate Date, short Month, short Year,short XMonth) {

	
	for (int i = 1; i<=XMonth; i++) {
		Date = IncreaseDateByOneMonth(Date,Month++,Year);
	}
	return Date;
}

int main()
{
	stDate Date = ReadFullDate();

	Date = IncreaseDateByOneDay(Date);
	cout << "\n\n adding one day is: " << Date.Day << "/" << Date.Month << "/" << Date.Year << "\n";

	Date = IncreaseDateByXDay(Date,10);
	cout << "\n adding "<<10<<"days is:"<< Date.Day << "/" << Date.Month << "/" << Date.Year << "\n";

	Date = IncreaseDateByOneWeek(Date);
	cout << "\n adding one week is:" << Date.Day << "/" << Date.Month << "/" << Date.Year << "\n";

	Date = IncreaseDateByXWeek(Date, 10);
	cout << "\n adding " << 10 << "weeks is:" << Date.Day << "/" << Date.Month << "/" << Date.Year << "\n";

	Date = IncreaseDateByOneMonth(Date,Date.Month,Date.Year);
	cout << "\n adding one month is:" << Date.Day << "/" << Date.Month << "/" << Date.Year << "\n";

	Date = IncreaseDateByXMonth(Date, Date.Month, Date.Year,5);
	cout << "\n adding " << 5 << "months is:" << Date.Day << "/" << Date.Month << "/" << Date.Year << "\n";



