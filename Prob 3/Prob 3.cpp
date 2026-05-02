


#include <iostream>
using namespace std;
int ReadNumber() {
	int Num = 0;
	cout << "Enter a year to check? ";
	cin >> Num;
	return Num;
}
bool IsLeapYear(int Year) {

	return ((Year % 400 == 0)||(Year%100!=0 && Year%4==0));

}
int main()
{
	int Year = ReadNumber();
	if (IsLeapYear(Year)) {
		cout << "\n\nYes, Year [ " << Year << " ] is a Leap Year\n\n";
	}
	else
		cout << "\n\nNo,Year [" << Year << "] is NOT a Leap Year\n\n";
}

