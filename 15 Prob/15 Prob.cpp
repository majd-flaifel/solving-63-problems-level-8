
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

	return(Month==2)?(IsLeapYear(Year)?29:28):arr[Month-1];
}
bool IsLastDayInMonth(stDate Date) {

	
	return (Date.Day == DaysInMonth(Date.Month,Date.Year));
}
bool IsLastMonthInYear(short Month) {
	return Month == 12;
}
int main()
{
	stDate Date = ReadFullDate();

	if (IsLastDayInMonth(Date)) {
		cout << "\n\nYes,Day is last day in month\n\n";
	}
	else {
		cout << "\n\nNo,Day is NOT last day in month\n\n";
	}
	if (IsLastMonthInYear(Date.Month)) {
		cout << "\n\nYes,Month is last month in year\n\n";
	}
	else {
		cout << "\n\nNo,Month is NOT last month in year\n\n";

	}
}

