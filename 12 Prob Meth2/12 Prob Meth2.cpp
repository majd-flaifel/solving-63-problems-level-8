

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
int NumberOfDaysFromBeginningOfTheYear(int Month, int Year, int Day) {

	int TotalDays = 0;
	for (int i = 1; i < Month; i++) {

		TotalDays += NumberOfDaysInMonth(Year, i);
	}

	return TotalDays + Day;
}
stDate GetFullDateAfterAddingNumber(int DaysToAdd, stDate Date) {

	int RemainingDays = DaysToAdd + NumberOfDaysFromBeginningOfTheYear(Date.Month, Date.Year, Date.Day);
	int MonthDays = 0;

	Date.Month = 1;
	while (true) {

		MonthDays = NumberOfDaysInMonth(Date.Year, Date.Month);
		if (RemainingDays > MonthDays) {
			RemainingDays -= MonthDays;
			Date.Month++;
			if (Date.Month > 12) {
				Date.Month = 1;
				++Date.Year;
			}
		}
		else{
			Date.Day = RemainingDays;
			break;
		}
	}

	return Date;
}

int main()
{
	stDate Date = ReadFullDate();
	int DaysToAdd = ReadDaysToAdd();

	Date = GetFullDateAfterAddingNumber(DaysToAdd,Date);

	cout << "\n\n Date is: " << Date.Day << "/" << Date.Month << "/" << Date.Year << "\n\n";

}

