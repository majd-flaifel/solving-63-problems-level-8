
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
int ReadDay() {
	int Num = 0;
	cout << "Please Enter a day to check? ";
	cin >> Num;
	return Num;
}

int DayOfWeekOrder(int Year, int Month, int Day) {
	
	int a = (14 - Month) / 12;
	int y = Year - a;
	int m = Month + (12 * a) - 2;

	return (Day + y + (y / 4) - (y / 100) + (y / 400) + ((31 * m) / 12)) % 7;
	
}
string DayShortName(int d) {

	string DayShortName[] = { "Sun" ,"Mon" ,"Tue" ,"Wed" ,"Thu" ,"Fri" ,"Sat" };
	return DayShortName[d];
}
int main()
{
	int Year = ReadYear();
	int Month = ReadMonth();
	int Day = ReadDay();

	int DayOrder = DayOfWeekOrder(Year, Month, Day);

	cout << "\n\nDate      : " << Day << "/" << Month << "/" << Year;
	cout << "\nDay Order : " << DayOrder;
	cout << "\nDay Name  : " << DayShortName(DayOrder);
}

