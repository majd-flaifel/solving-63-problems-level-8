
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

bool IsDate1EqualsDate2(stDate Date1, stDate Date2) {

	return (Date1.Year == Date2.Year) ? (Date1.Month == Date2.Month) ? (Date1.Day == Date2.Day) ? true : (false):false:false;
	
}
int main()
{
	stDate Date1 = ReadFullDate();
	cout << "\n\n";
	stDate Date2 = ReadFullDate();

	if (IsDate1EqualsDate2(Date1, Date2)) {
		cout << "\n\nYes,Date1 is Equal to Date2\n";
	}
	else {
		cout << "\n\nNo,Date1 is Not  Equal to Date2\n\n";

	}
}
