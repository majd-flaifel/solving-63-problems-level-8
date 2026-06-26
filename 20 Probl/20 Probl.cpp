

#include <iostream>
using namespace std;
struct stDate {
	short Day = 0;
	short Month = 0;
	short Year = 0;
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
stDate IncreaseDateByXDay(stDate Date, short XDays) {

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
stDate IncreaseDateByXWeek(stDate Date, short XWeeks) {

	for (int i = 1; i <= XWeeks * 7; i++) {
		Date = IncreaseDateByOneDay(Date);
	}
	return Date;
}
stDate IncreaseDateByOneMonth(stDate Date) {
	
	if (Date.Month == 12) {
		Date.Month = 1;
		Date.Year++;
	}
	else {
		Date.Month++;
	}
	
	int DaysInCurrentMonth = DaysInMonth(Date.Month, Date.Year);
	if (Date.Day > DaysInCurrentMonth) {
		Date.Day = DaysInCurrentMonth;
	}


	return Date;
}
stDate IncreaseDateByXMonth(stDate Date, short XMonth) {


	for (int i = 1; i <= XMonth; i++) {
		Date = IncreaseDateByOneMonth(Date);

		

	}
	return Date;
}
stDate IncreaseDateByOneYear(stDate Date) {


	Date.Year++;
	return Date;
}
stDate IncreaseDateByXYear(stDate Date, short XYear) {


	for (int i = 1; i <= XYear; i++) {
		Date = IncreaseDateByOneYear(Date);
	}

	return Date;
}
stDate IncreaseDateByXYearFaster(stDate Date, short XYear) {

	Date.Year += XYear;
	return Date; 
}
stDate IncreaseDateByOneDecade(stDate Date) {


	for (int i = 1; i <= 10; i++) {
		Date = IncreaseDateByOneYear(Date);
	}

	return Date;
}
stDate IncreaseDateByXDecade(stDate Date, short XDecade) {

	for (int i = 1; i <= XDecade; i++) {
		Date = IncreaseDateByOneDecade(Date);
	}
	return Date;
}
stDate IncreaseDateByXDecadeFaster(stDate Date, short XDecade) {

	Date.Year += XDecade*10;
	return Date;
}
stDate IncreaseDateByOneCentury(stDate Date) {

	Date.Year += 100;
	return Date;
}
stDate IncreaseDateByOneMillennium(stDate Date) {

	Date.Year += 1000;
	return Date;

}


int main()
{
	stDate Date = ReadFullDate();

	Date = IncreaseDateByOneDay(Date);
	cout << "\n\n adding one day is: " << Date.Day << "/" << Date.Month << "/" << Date.Year << "\n";

	Date = IncreaseDateByXDay(Date, 10);
	cout << "\n adding " << 10 << "days is:" << Date.Day << "/" << Date.Month << "/" << Date.Year << "\n";

	Date = IncreaseDateByOneWeek(Date);
	cout << "\n adding one week is:" << Date.Day << "/" << Date.Month << "/" << Date.Year << "\n";

	Date = IncreaseDateByXWeek(Date, 10);
	cout << "\n adding " << 10 << "weeks is:" << Date.Day << "/" << Date.Month << "/" << Date.Year << "\n";

	Date = IncreaseDateByOneMonth(Date);
	cout << "\n adding one month is:" << Date.Day << "/" << Date.Month << "/" << Date.Year << "\n";

	Date = IncreaseDateByXMonth(Date, 5);
	cout << "\n adding " << 5 << "months is:" << Date.Day << "/" << Date.Month << "/" << Date.Year << "\n";

	Date = IncreaseDateByOneYear(Date);
	cout << "\n adding one year is:" << Date.Day << "/" << Date.Month << "/" << Date.Year << "\n";

	Date = IncreaseDateByXYear(Date, 10);
	cout << "\n adding " << 10 << "years is:" << Date.Day << "/" << Date.Month << "/" << Date.Year << "\n";

	Date = IncreaseDateByXYearFaster(Date, 10);
	cout << "\n adding " << 10 << "years (Faster) is:" << Date.Day << "/" << Date.Month << "/" << Date.Year << "\n";

	Date = IncreaseDateByOneDecade(Date);
	cout << "\n adding one decade is:" << Date.Day << "/" << Date.Month << "/" << Date.Year << "\n";

	Date = IncreaseDateByXDecade(Date, 10);
	cout << "\n adding " << 10 << "decades is:" << Date.Day << "/" << Date.Month << "/" << Date.Year << "\n";

	Date = IncreaseDateByXDecadeFaster(Date, 10);
	cout << "\n adding " << 10 << "decades (Faster) is:" << Date.Day << "/" << Date.Month << "/" << Date.Year << "\n";

	Date = IncreaseDateByOneCentury(Date);
	cout << "\n adding one Century is:" << Date.Day << "/" << Date.Month << "/" << Date.Year << "\n";

	Date = IncreaseDateByOneMillennium(Date);
	cout << "\n adding one Millennium is:" << Date.Day << "/" << Date.Month << "/" << Date.Year << "\n";




}
