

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
string MonthShortName(int Month) {

	if (Month < 1 || Month>12) {
		return "";
	}
	string ArrMonth[] = { "Jan","Feb","March","Apr","May","Jun","Jul","Aug","Sep","Oct","Nov","Dec" };

	return ArrMonth[Month - 1];

}
int NumberOfDaysInMonth(int Year, int Month) {

	int Arr[] = { 31,28,31,30,31,30,31,31,30,31,30,31 };

	return Month == 2 ? (IsLeapYear(Year) ? 29 : 28) : Arr[Month - 1];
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

void PrintMonthCalender(int Year, int Month) {

	int CurrentDayOrder = DayOfWeekOrder(Year, Month, 1);
	int NumberOfDaysInAMonth = NumberOfDaysInMonth(Year, Month);

	printf("\n _______________%s_______________\n\n",
		MonthShortName(Month).c_str());

	printf("%5s%5s%5s%5s%5s%5s%5s\n",
		"Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat");
	int i = 0;
	while (i < CurrentDayOrder) {
		cout << "     ";
		i++;
	}

	for (int j = 1; j <= NumberOfDaysInAMonth; j++) {

		printf("%5d", j);
		i++;
		if (i == 7) {

			i = 0;
			cout << endl;
		}
	}
	printf("\n _________________________________\n");


}

void PrintYearCalender(int Year) {

	printf("\n _________________________________\n\n");
	cout << "         Calender - " << Year;
	printf("\n _________________________________\n");

	for (int i = 1; i <= 12; i++) {

		PrintMonthCalender(Year, i);

	}
}
int main()
{

	PrintYearCalender(ReadYear());

}


