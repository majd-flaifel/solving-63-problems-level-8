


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


bool IsLeapYear(int Year) {

	return ((Year % 400 == 0) || (Year % 100 != 0 && Year % 4 == 0));
}
int NumberOfDaysInMonth(int Year, int Month) {

	int Arr[] = { 31,28,31,30,31,30,31,31,30,31,30,31 };

	return Month == 2 ? (IsLeapYear(Year) ? 29 : 28) : Arr[Month - 1];
}
int NumberOfDaysFromBeginningOfTheYear(int Month, int Year, int Day) {

	int TotalDays = 0;
	for (int i = 1; i < Month; i++) {

		TotalDays += NumberOfDaysInMonth(Year, i);
	}

	return TotalDays + Day;
}

stDate GetFullDate(int Year, int TotalDays) {

	stDate Date;

	Date.Month = 1;
	int SumDaysOfMonths = 0;
	int OverDays;
	while (true) {


		if (SumDaysOfMonths < TotalDays) {

			SumDaysOfMonths += NumberOfDaysInMonth(Year, Date.Month);
			Date.Month++;

		}
		else {
			Date.Year = Year;
			OverDays = SumDaysOfMonths - TotalDays;
			Date.Day = NumberOfDaysInMonth(Year, Date.Month) - OverDays;
			break;
		}

	}
	return Date;
}
int main()
{
	int Day = ReadDay();
	int Month = ReadMonth();
	int Year = ReadYear();

	cout << "\nNumber of days from the beginning of the year is: "
		<< NumberOfDaysFromBeginningOfTheYear(Month, Year, Day);


	stDate Date = GetFullDate(Year, NumberOfDaysFromBeginningOfTheYear(Month, Year, Day));
	cout << "\n\n Date is: " << Date.Day << "/" << Date.Month << "/" << Date.Year << "\n\n";

	cout << "this is my third sol\n\n\n";
}