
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

bool IsDate1BeforeDate2(stDate Date1, stDate Date2) {

	if (Date1.Year > Date2.Year) {
		return false;
	}
	if (Date1.Year < Date2.Year) {
		return true;
	}
	else {
		if (Date1.Month > Date2.Month) {
			return false;
		}
		if (Date1.Month < Date2.Month) {
			return true;
		}
		else {
			if (Date1.Day > Date2.Day) {
				return false;
			}
			if (Date1.Day < Date2.Day) {
				return true;
			}
		}
	}
}
int main()
{
	stDate Date1 = ReadFullDate();
	cout << "\n\n";
	stDate Date2 = ReadFullDate();

	if (IsDate1BeforeDate2(Date1, Date2)) {
		cout << "\n\nYes,Date1 is less than Date2\n";
	}
	else {
		cout << "\n\nNo,Date1 is Not less than Date2\n\n";

	}
}

