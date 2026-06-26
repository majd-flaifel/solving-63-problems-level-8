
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
stDate IncreaseDateByOneMonth(stDate Date) {

	int Days ;
	for (int i = 1; i <= DaysInMonth(Date.Month, Date.Year); i++) {


		Date = IncreaseDateByOneDay(Date);


		/*if (IsLastDayInMonth(Date)) {
	Days = DaysInMonth((Date.Month)+1, Date.Year);
}*/
	}
	/*if (IsLastMonthInYear(Month)) {
		Month = 1;
	}
	else {
		Month++;
	}*/

	return Date;
}
stDate IncreaseDateByOneYear(stDate Date) {


	for (int i = 1; i <= 12; i++) {
		Date = IncreaseDateByOneMonth(Date);

	}
	return Date;
}

int main()
{
	stDate Date = ReadFullDate();

	Date = IncreaseDateByOneYear(Date);
	cout << "\n adding one year is:" << Date.Day << "/" << Date.Month << "/" << Date.Year << "\n";

}

