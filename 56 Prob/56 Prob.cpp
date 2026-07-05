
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

bool IsDate1BeforeDate2(stDate Date1, stDate Date2)
{
	return (Date1.Year < Date2.Year) ? true : ((Date1.Year ==
		Date2.Year) ? (Date1.Month < Date2.Month ? true : (Date1.Month ==
			Date2.Month ? Date1.Day < Date2.Day : false)) : false);
}
bool IsDate1EqualDate2(stDate Date1, stDate Date2)
{
	return (Date1.Year == Date2.Year) ? ((Date1.Month ==
		Date2.Month) ? ((Date1.Day == Date2.Day) ? true : false) : false)
		: false;
}
bool IsDate1AfterDate2(stDate Date1, stDate Date2) {

	return !(IsDate1BeforeDate2(Date1,Date2)&&(IsDate1EqualDate2(Date1,Date2)));
}
int main()
{
	cout << "Enter Date1:\n";
	stDate Date1 = ReadFullDate();
	cout << "\n\nEnter Date2:\n";
	stDate Date2 = ReadFullDate();

	if (IsDate1AfterDate2(Date1, Date2)) {
		cout << "\n\n\nYes,Date1 is after Date2\n\n";
	}
	else {
		cout << "\n\n\nNo,Date1 is NOT after Date2\n\n";

	}
}

