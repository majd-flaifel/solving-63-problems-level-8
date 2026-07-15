

#include <iostream>
#include <string>
#include<vector>
using namespace std;
struct stDate {
    int Day = 0;
    int month = 0;
    int Year = 0;
};

string ReadDateString(string Massage) {

    string Date;
    cout << Massage;
    getline(cin>>ws, Date);
    return Date;

}

vector<string> SplitString(string Date,string Seperator) {

    vector<string> vString;
    string sWord;
    short Pos = 0;

    while ((Pos = Date.find(Seperator)) != string::npos) {

       sWord = Date.substr(0, Pos);
        if (sWord != "") {
            vString.push_back(sWord);
        }
       
        Date = Date.erase(0, Pos + Seperator.length());

    }
    if (Date != "") {
        vString.push_back(Date);
   }
    return vString;
}
stDate StringToDate(string Date) {

    stDate struDate;
    vector<string> VecS1 = SplitString(Date, "/");

    struDate.Day = stoi(VecS1[0]);
    struDate.month = stoi(VecS1[1]);
    struDate.Year = stoi(VecS1[2]);

    return struDate;
}

string DateToString(stDate struDate) {

    string Date = "";


    Date += to_string(struDate.Day) + "/" + to_string(struDate.month) + "/" + to_string(struDate.Year);
    return Date;
}

int main()
{
    string Date = ReadDateString("Please enter date dd/mm/yyyy? ");
    stDate struDate = StringToDate(Date);

    cout << "\nDay: " << struDate.Day;
    cout << "\nMonth: " << struDate.month;
    cout << "\nYear: " << struDate.Year;

    cout << "\n\nyou entered: " << DateToString(struDate) << endl << endl;
}


