
#include <iostream>
#include <string>
using namespace std;
struct stDate {
    int Day=0;
    int month=0;
    int Year=0;
};

string ReadDateString() {

    string Date;
    cout << "Please enter date dd/mm/yyyy? ";
    getline(cin, Date);
    return Date;
   
}

stDate StringToDate(string Date) {

    stDate struDate;
    short SlashIndex = 0;
    string Part = "";

    SlashIndex = Date.find("/");
    Part = Date.substr(0, SlashIndex);
    struDate.Day = stoi(Part);
    Date.erase(0, SlashIndex + 1);

    SlashIndex = Date.find("/");
    Part = Date.substr(0, SlashIndex);
    struDate.month = stoi(Part);
    Date.erase(0, SlashIndex + 1);

    struDate.Year = stoi(Date);

    return struDate;
}
string DateToString(stDate struDate){

    string Date="";
 

    Date += to_string(struDate.Day) +"/"+ to_string(struDate.month) +"/"+ to_string(struDate.Year);
    return Date;
 }

int main()
{
    string Date = ReadDateString();
    stDate struDate = StringToDate(Date);

    cout << "\nDay: " << struDate.Day;
    cout << "\nMonth: " << struDate.month;
    cout << "\nYear: " << struDate.Year;

    cout << "\n\nyou entered: " << DateToString(struDate) << endl << endl;
}

