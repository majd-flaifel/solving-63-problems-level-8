
#include <iostream>
using namespace std;
int ReadYear() {
	int Num = 0;
	cout << "Enter a Number? ";
	cin >> Num;
	return Num;
}
bool IsLeapYear(int Year) {
	if (Year % 400 == 0) {
		return true;
	}
	else if (Year % 100 == 0) {
		return false;
	}
	else if (Year % 4 ==0) {
		return true;
	}
	else 
		return false;
}
int main()
{
	int Year = ReadYear();
	if (IsLeapYear(Year)) {
		cout << "\n\nYes,Year["<<Year<< "]Leap Year\n\n";
	}
	else
		cout << "\n\nNo,Year[" << Year << "]Leap Year\n\n";

