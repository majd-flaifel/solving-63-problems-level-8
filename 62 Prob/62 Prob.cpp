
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

bool IsValidDate(stDate Date) {

	if (Date.Day < 1 || Date.Day>31) {
		return false;
	}
	if (Date.Month < 1 || Date.Month>12){
		return false;
}
	if (Date.Month == 2) {
		if (IsLeapYear(Date.Year)) {
			if (Date.Month > 29) {
				return false;
			}
		}
		else {
			if (Date.Month > 28) {
				return false;
			}
		}
	}
	if (Date.Day > DaysInMonth(Date.Month, Date.Year)) {
		return false;
	}
	return true;
}

int main()
{
	stDate Date = ReadFullDate();

	if (IsValidDate(Date)) {
		cout << "\n\nYes, Date is a valide date\n\n\n";
	}
	else {
		cout << "\n\nNo, Date is NOT a valide date\n\n\n";

	}
}

