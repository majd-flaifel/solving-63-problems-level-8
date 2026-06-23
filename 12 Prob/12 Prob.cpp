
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
int ReadDaysToAdd() {
	int Num = 0;
	cout << "How many days to add? ";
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

stDate GetFullDateAfterAddingNumber(int Day, int Month, int Year, int DaysToAdd) {

	stDate Date;
	int RemainingDays = DaysToAdd;
	Date.Month = Month;
	int MonthDays = NumberOfDaysInMonth(Year, Date.Month);
	Date.Year = Year;
	Date.Day = Day+RemainingDays;

	while ((RemainingDays+Day) > MonthDays) {
	
		if (Date.Month <= 12) {
			RemainingDays -= MonthDays;
			++Date.Month;
			 Date.Day = 1;
		}
		else {
			Date.Month = 1;
			Date.Day = 1;
			++Date.Year;
		}
		MonthDays = NumberOfDaysInMonth(Date.Year, Date.Month);

	}
	Date.Day = RemainingDays+Day;
	return Date;
}
int main()
{
	int Day = ReadDay();
	int Month = ReadMonth();
	int Year = ReadYear();
	int DaysToAdd = ReadDaysToAdd();

	stDate Date = GetFullDateAfterAddingNumber(Day, Month, Year, DaysToAdd);

	cout << "\n\n Date is: " << Date.Day << "/" << Date.Month << "/" << Date.Year << "\n\n";

}

