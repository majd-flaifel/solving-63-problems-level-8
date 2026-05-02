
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
int HoursOfYear(int Days) {
	return 24 * Days;

}
int MinutesOfYear(int Days) {
	return 60 * 24 * Days;
}
int SecondsOfYear(int Days) {

	return 60 * 60 * 24 * Days;
}

void PrintYearInfo(int Year,int Days, int Hours, int Minutes, int Seconds) {
	 
	cout << "\nNumber of Days      in year [" << Year << "] is " << Days;
	cout << "\nNumber of Hours     in year [" << Year << "] is " << Hours;
	cout << "\nNumber of Minutes   in year [" << Year << "] is " << Minutes;
	cout << "\nNumber of Seconds   in year [" << Year << "] is " << Seconds;

}				  
int main()		  
{
	int Year = ReadNumber();
	
	int Days = DaysOfYear(IsLeapYear(Year));
	int Hours = HoursOfYear(Days);
	int Minutes = MinutesOfYear(Days);
	int Seconds = SecondsOfYear(Days);

	PrintYearInfo(Year, Days, Hours, Minutes, Seconds);
}

