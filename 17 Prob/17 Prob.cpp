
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
int DaysOfYear(bool IsLeapYear) {

	int Day;
	if (IsLeapYear) {
		Day = 366;
		return Day;
	}
	else {
		Day = 365;
		return Day;
	}
}

int SmallerNumber(int Num1, int Num2) {

	if (Num1 < Num2) {
		return Num1;
	}
	else return Num2;

}
int BiggerNumber(int Num1, int Num2) {

	if (Num1 > Num2) {
		return Num1;
	}
	else return Num2;
}

int CalculateDiffInDays(stDate Date1, stDate Date2)  {
	
	int BiggerYear = BiggerNumber(Date1.Year, Date2.Year);
	int SmallerYear = SmallerNumber(Date1.Year, Date2.Year);

	int BiggerMonth = BiggerNumber(Date1.Month, Date2.Month);
	int SmallerMonth = SmallerNumber(Date1.Month, Date2.Month);

	int DaysInTowYears = 0;
	int DaysInTowMonths = 0;

	for (int i = SmallerYear ; i < BiggerYear; i++) {
		DaysInTowYears += DaysOfYear(IsLeapYear(i));
	}

	for (int i = SmallerMonth + 1; i <= BiggerMonth; i++) {
		DaysInTowMonths += DaysInMonth(i,BiggerYear);
	}

	int Diff = abs(Date2.Day - Date1.Day) + DaysInTowMonths + DaysInTowYears;
	return Diff;

}

int main()
{
	stDate Date1 = ReadFullDate();
	cout << "\n\n";
	stDate Date2 = ReadFullDate();

	cout << "\n\nDiff is: " << CalculateDiffInDays(Date1, Date2);

	while (Date1.Day != Date2.Day || Date1.Month != Date2.Month) {

	}
}

