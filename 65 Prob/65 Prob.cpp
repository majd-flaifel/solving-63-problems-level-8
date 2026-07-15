
#include <iostream>
#include <string>
using namespace std;
struct stDate {
    int Day = 0;
    int month = 0;
    int Year = 0;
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
void FormattingDate(stDate struDate, string Format,char Seperator) {

    short SlashIndex = 0;
    string Part = "";

    while ((SlashIndex = Format.find(Seperator)) != string::npos) {
    
       
        Part = Format.substr(0, SlashIndex);
        Format.erase(0, SlashIndex + 1);
       
        if (Part == "dd") { 
            cout << struDate.Day << Seperator;
    }
        if (Part == "mm") {
            cout << struDate.month << Seperator;
        }

        if (Part == "yyyy") {
            cout << struDate.Year << Seperator;

        }
    }
    if ((SlashIndex = Format.find(Seperator)) == string::npos) {

        
        if (Format == "dd") {
            cout << struDate.Day ;
        }
        if (Format == "mm") {
            cout << struDate.month ;
        }

        if (Format == "yyyy") {
            cout << struDate.Year;

        }
    }

}
int main()
{
    string Date = ReadDateString();
    stDate struDate = StringToDate(Date);

    cout << "\n\n";

    FormattingDate(struDate, "dd/mm/yyyy", '/');
    cout << "\n";
   
    FormattingDate(struDate, "yyyy/dd/mm", '/');
    cout << "\n";

    FormattingDate(struDate, "mm/dd/yyyy", '/');
    cout << "\n";

    FormattingDate(struDate, "mm-dd-yyyy", '-');
    cout << "\n";

    FormattingDate(struDate, "dd-mm-yyyy", '-');
    cout << "\n";

}

