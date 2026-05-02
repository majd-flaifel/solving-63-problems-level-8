
#include <iostream>
using namespace std;

int ReadYear() {
	float Num = 0;
	cout << "Enter a Number? ";
	cin >> Num;
	return Num;
}
string NumberToText(int Num) {

	if (Num == 0) {
		return "";
	}
	if (Num >= 1 && Num <= 19) {

		string arr[] = { "","one","two","three","four","five","six","seven"
		,"eight","nine","ten","eleven","twelve","thirteen","fourteen"
		,"fifteen","sixteen","seventeen","eightenn","nineteen" };

		return arr[Num] + " ";
	}
	if (Num >= 20 && Num <= 99) {

		string arr[] = { "","","twenty","thirty","fourty","fifty","sixty",
		"seventy","eighty","ninety"};

		return arr[Num / 10] + " " + NumberToText(Num % 10);
	}
	if (Num >= 100 && Num <= 199) {

		return "One hundred " + NumberToText(Num % 100);
	}
	if (Num >= 200 && Num <= 999) {
		return NumberToText(Num / 100) + "hundreds " + NumberToText(Num % 100);
	}
	if (Num >= 1000 && Num <= 1999) {
		return "One thousand " + NumberToText(Num % 1000);
	}
	if (Num >= 2000 && Num <= 999999) {
		return NumberToText(Num / 1000) + "thousands " + NumberToText(Num & 1000);
	}
	if (Num <= 1000000 && 1999999) {
		return "One million " + NumberToText(Num % 1000000);
	}
	if (Num >= 2000000 && Num <= 999999999) {
		return NumberToText(Num / 1000000) + "millions " + NumberToText(Num & 1000000);
	}
}
int main()
{
	int Num = ReadYear();
	cout << NumberToText(Num);
}

