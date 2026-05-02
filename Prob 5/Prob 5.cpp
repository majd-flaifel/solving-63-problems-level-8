
#include <iostream>
using namespace std;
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

bool IsLeapYear(int Year) {

	return ((Year % 400 == 0) || (Year % 100 != 0 && Year % 4 == 0));
}
int NumberOfDaysInMonth(int Year,int Month) {

	if (Month < 1 || Month>12) {
		return 0;
	}

	if ( Month == 2) {
		return IsLeapYear(Year) ? 29 : 28;
	}
	
	  int arr[] = { 31,0,31,30,31,30,31,31,30,31,30,31};
		return arr[Month - 1];

		//Onother way to know days in minth is to make for loop:

		int arr[7] = { 1,3,5,7,8,10,12 };
		for (int i = 1; i <= 7; i++) {
			if (Month == arr[i - 1]) {
				return 31;
			}
		}
		return 30;
	}

int NumberOfHoursInMonth(int Year, int Month) {
	return NumberOfDaysInMonth(Year, Month) * 24;
}
int NumberOfMinutesInMonth(int Year, int Month) {
	return NumberOfHoursInMonth(Year, Month) * 60;
}
int NumberOfSecondsInMonths(int Year, int Month) {
	return NumberOfMinutesInMonth(Year, Month) * 60;
}
int main()
{
	int Year = ReadYear();
	int Month = ReadMonth();

	cout << "Number of Days    in Month [" << Month << "] is " << NumberOfDaysInMonth(Year, Month) << endl;
	cout << "Number of Hours   in Month [" << Month << "] is " << NumberOfHoursInMonth(Year, Month) << endl;
	cout << "Number of Minutes in Month [" << Month << "] is " << NumberOfMinutesInMonth(Year, Month) << endl;
	cout << "Number of Seconds in Month [" << Month << "] is " << NumberOfSecondsInMonths(Year, Month) << endl;

}

