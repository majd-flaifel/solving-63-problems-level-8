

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

stDate DecreaseDateByOneDay(stDate Date) {

	if (Date.Day == 1) {
		if (Date.Month == 1) {
			
			Date.Day = 31;
			Date.Month = 12;
			Date.Year--;
		}
		else {
			Date.Day = DaysInMonth(Date.Month - 1, Date.Year);
			Date.Month--;
		}
	}
	else {
		Date.Day--;
	}
	return Date;
}
stDate DecreaseDateByXDay(stDate Date,short XDays) {

	for (int i = 1; i <= XDays; i++) {
		Date = DecreaseDateByOneDay(Date);
	}

	return Date;
}
stDate DecreaseDateByOneWeek(stDate Date) {

	for (int i = 1; i <= 7; i++) {
		Date = DecreaseDateByOneDay(Date);
	}

	return Date;
}
stDate DecreaseDateByXWeek(stDate Date,short XWeeks) {

	for (int i = 1; i <= XWeeks; i++) {
		Date = DecreaseDateByOneWeek(Date);
	}

	return Date;
}
stDate DecreaseDateByOneMonth(stDate Date) {

	if (Date.Month == 1) {

		Date.Month = 12;
		Date.Year--;
	}
	else {
		Date.Month--;
	}

	int DaysInCurrentMonth = DaysInMonth(Date.Month, Date.Year);
	if (Date.Day > DaysInCurrentMonth) {
		Date.Day = DaysInCurrentMonth;
	}
	return Date;
}
stDate DecreaseDateByXMonth(stDate Date, short XMonth) {

	for (int i = 1; i <= XMonth; i++) {
		Date = DecreaseDateByOneMonth(Date);
	}

	return Date;
}
stDate DecreaseDateByOneYear(stDate Date) {

	Date.Year--;
	return Date;
}
stDate DecreaseDateByXYear(stDate Date,short XYears) {

	for (int i = 1; i <= XYears; i++) {
		Date = DecreaseDateByOneYear(Date);
	}
	return Date;
}
stDate DecreaseDateByXYearFaster(stDate Date, short XYears) {

	Date.Year -= XYears;
	return Date;
}
stDate DecreaseDateByOneDecade(stDate Date) {

	for (int i = 1; i <=10; i++) {
		Date = DecreaseDateByOneYear(Date);
	}

	return Date;
}
stDate DecreaseDateByXDecade(stDate Date, short XDecades) {

	for (int i = 1; i <= XDecades*10; i++) {
		Date = DecreaseDateByOneYear(Date);
	}
	return Date;
}
stDate DecreaseDateByXDecadeFaster(stDate Date, short XDecades) {

	Date.Year -= XDecades * 10;
	return Date;
}
stDate DecreaseDateByOneCentury(stDate Date) {

	Date.Year -= 100;

	return Date;
}
stDate DecreaseDateByOneMillenium(stDate Date) {

	Date.Year -= 1000;

	return Date;
}



int main()
{
	stDate Date = ReadFullDate();

	Date = DecreaseDateByOneDay(Date);
	cout << "\nsubtracting one day is: " << Date.Day << "/" << Date.Month << "/" << Date.Year << "\n";

	Date = DecreaseDateByXDay(Date,10);
	cout << "subtracting 10 days is: " << Date.Day << "/" << Date.Month << "/" << Date.Year << "\n";

	Date = DecreaseDateByOneWeek(Date);
	cout << "subtracting one week is: " << Date.Day << "/" << Date.Month << "/" << Date.Year << "\n";

	Date = DecreaseDateByXWeek(Date,10);
	cout << "subtracting 10 weeks is: " << Date.Day << "/" << Date.Month << "/" << Date.Year << "\n";

	Date = DecreaseDateByOneMonth(Date);
	cout << "subtracting one month is: " << Date.Day << "/" << Date.Month << "/" << Date.Year << "\n";

	Date = DecreaseDateByXMonth(Date, 5);
	cout << "subtracting 5 months is: " << Date.Day << "/" << Date.Month << "/" << Date.Year << "\n";

	Date = DecreaseDateByOneYear(Date);
	cout << "subtracting one Year is: " << Date.Day << "/" << Date.Month << "/" << Date.Year << "\n";

	Date = DecreaseDateByXYear(Date, 10);
	cout << "subtracting 10 years is: " << Date.Day << "/" << Date.Month << "/" << Date.Year << "\n";

	Date = DecreaseDateByXYearFaster(Date, 10);
	cout << "subtracting 10 years faster is: " << Date.Day << "/" << Date.Month << "/" << Date.Year << "\n";

	Date = DecreaseDateByOneDecade(Date);
	cout << "subtracting one Decade is: " << Date.Day << "/" << Date.Month << "/" << Date.Year << "\n";

	Date = DecreaseDateByXDecade(Date,10);
	cout << "subtracting 10 Decades is: " << Date.Day << "/" << Date.Month << "/" << Date.Year << "\n";

	Date = DecreaseDateByXDecadeFaster(Date, 10);
	cout << "subtracting 10 Decades faster is: " << Date.Day << "/" << Date.Month << "/" << Date.Year << "\n";

	Date = DecreaseDateByOneCentury(Date);
	cout << "subtracting one Century is: " << Date.Day << "/" << Date.Month << "/" << Date.Year << "\n";

	Date = DecreaseDateByOneMillenium(Date);
	cout << "subtracting one Millenium is: " << Date.Day << "/" << Date.Month << "/" << Date.Year << "\n";



}

