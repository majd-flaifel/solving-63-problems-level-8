
#include <iostream>
using namespace std;
int ReadNumber() {
	int Num = 0;
	cout << "Please Enter a year to check? ";
	cin >> Num;
	return Num;
}
bool IsLeapYear(int Year) {

	return ((Year % 400 == 0) || (Year % 100 != 0 && Year % 4 == 0));
}

int NumberOfDaysInYear(int Year) {

	return IsLeapYear(Year) ? 366 : 365;
}
int NumberOfHoursInYear(int Year) {
	return (NumberOfDaysInYear(Year)) * 24;
}
int NumberOfMinutesInYear(int Year) {
	return (NumberOfHoursInYear(Year)) * 60;
}
int NumberOfSecondsInYear(int Year) {
	return(NumberOfMinutesInYear(Year)) * 60;
}
int main()
{
	int Year = ReadNumber();

	cout << "Number of Days    in year [" << Year << "] is " << NumberOfDaysInYear(Year) << endl;
	cout << "Number of Hours   in year [" << Year << "] is " << NumberOfHoursInYear(Year) << endl;
	cout << "Number of Minutes in year [" << Year << "] is " << NumberOfMinutesInYear(Year) << endl;
	cout << "Number of Seconds in year [" << Year << "] is " << NumberOfSecondsInYear(Year) << endl;

}

