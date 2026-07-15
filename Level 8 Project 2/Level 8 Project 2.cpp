
#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <iomanip>
using namespace std;

const string ClientsFileName = "Clients.txt";
string ClientAccountNumber ;

struct sClient {
    string AccountNumber;
    string Pin;
    double Balance=0;
};
enum enATMOptions{eQuickWithdraw=1,eNormalWithdraw,eDeposite,eCheckBalance,eLogout};
enum enQuickWithdrawOptions{e20=1,e50,e100,e200,e400,e600,e800,e1000,eExit};

void ShowLoginScreen();
void GoBackToATMMainMenue();
void ShowATMMainMenueScreen();


vector<string> SplitString(string S1, string Delim)
{

    vector<string> vString;

    short pos = 0;
    string sWord; // define a string variable  

    // use find() function to get the position of the delimiters  
    while ((pos = S1.find(Delim)) != std::string::npos)
    {
        sWord = S1.substr(0, pos); // store the word   
        if (sWord != "")
        {
            vString.push_back(sWord);
        }

        S1.erase(0, pos + Delim.length());  /* erase() until positon and move to next word. */
    }

    if (S1 != "")
    {
        vString.push_back(S1); // it adds last word of the string.
    }

    return vString;

}
sClient ConvertLinetoRecord(string Line, string Seperator = "#//#")
{

    sClient Client;
    vector<string> vClientData;

    vClientData = SplitString(Line, Seperator);

    Client.AccountNumber = vClientData[0];
    Client.Pin = vClientData[1];
    Client.Balance = stod(vClientData[2]);
        
    return Client;

}
string ConvertRecordToLine(sClient Client, string Seperator = "#//#")
{

    string stClientRecord = "";

    stClientRecord += Client.AccountNumber + Seperator;
    stClientRecord += Client.Pin + Seperator;
    stClientRecord += to_string(Client.Balance);

    return stClientRecord;

}

vector <sClient> SaveCleintsDataToFile(string FileName, vector <sClient> vClients)
{

    fstream MyFile;
    MyFile.open(FileName, ios::out);//overwrite

    string DataLine;

    if (MyFile.is_open())
    {

        for (sClient C : vClients)
        {

            
                DataLine = ConvertRecordToLine(C);
                MyFile << DataLine << endl;

           

        }

        MyFile.close();

    }

    return vClients;

}
vector <sClient> LoadCleintsDataFromFile(string FileName)
{

    vector <sClient> vClients;

    fstream MyFile;
    MyFile.open(FileName, ios::in);//read Mode

    if (MyFile.is_open())
    {

        string Line;
        sClient Client;

        while (getline(MyFile, Line))
        {

            Client = ConvertLinetoRecord(Line);

            vClients.push_back(Client);
        }

        MyFile.close();

    }

    return vClients;

}

//Perform Functions:
bool CheckToDoTransaction() {

    char Answer;
    cout << "\n\nAre you sure you want perform this transaction? y/n? ";
    cin >> Answer;
    return toupper(Answer) == 'Y';
}

sClient ReadAccountNumberAndPin() {

    sClient Client;
    cout << "\nEnter Account Number? ";
    getline(cin>>ws, Client.AccountNumber);
    cout << "Enter Pin? ";
    getline(cin >> ws, Client.Pin);

    return Client;
}
bool FindClientByAccountNumberAndPin(sClient Client, vector<sClient>vClient) {

    for (sClient C : vClient) {

        if ((C.AccountNumber == Client.AccountNumber) && (C.Pin == Client.Pin) ){

            return true;
        }
    }
    return false;
}

double GetClientBalance(vector<sClient>vClient) {

    for (sClient C : vClient) {

        if (C.AccountNumber == ClientAccountNumber){

            return C.Balance;
        }
    }

}

int ReadQuickWithdrawOption() {

    int Answer = 0;
    cout << "Choose what to Withdraw from [1] to [9]? ";
    cin >> Answer;

    return Answer;

}
bool IsBalanceGreaterThanQuickWithdrawAmount(enQuickWithdrawOptions WithdrawOptions, double Balance) {

    switch (WithdrawOptions) {

    case enQuickWithdrawOptions::e20: {

        if (Balance > 20) {
            return true;
        }
        else {
            cout << "\n\n\nThe amount exceeds your balance, make another choice. ";
            GoBackToATMMainMenue();
            return false;
        }
        break;
    }
    case enQuickWithdrawOptions::e50: {
        if (Balance > 50) {
            return true;
        }
        else {
            cout << "\n\n\nThe amount exceeds your balance, make another choice. ";
            GoBackToATMMainMenue();
            return false;
        }
        break;

    }
    case enQuickWithdrawOptions::e100: {
        if (Balance > 100) {
            return true;
        }
        else {
            cout << "\n\n\nThe amount exceeds your balance, make another choice. ";
            GoBackToATMMainMenue();
            return false;
        }
        break;

    }
    case enQuickWithdrawOptions::e200: {
        if (Balance > 200) {
            return true;
        }
        else {
            cout << "\n\n\nThe amount exceeds your balance, make another choice. ";
            GoBackToATMMainMenue();
            return false;
        }
        break;

    }
    case enQuickWithdrawOptions::e400: {
        if (Balance > 400) {
            return true;
        }
        else {
            cout << "\n\n\nThe amount exceeds your balance, make another choice. ";
            GoBackToATMMainMenue();
            return false;
        }
        break;

    }
    case enQuickWithdrawOptions::e600: {
        if (Balance > 600) {
            return true;
        }
        else {
            cout << "\n\n\nThe amount exceeds your balance, make another choice. ";
            GoBackToATMMainMenue();
            return false;
        }
        break;

    }
    case enQuickWithdrawOptions::e800: {
        if (Balance > 800) {
            return true;
        }
        else {
            cout << "\n\n\nThe amount exceeds your balance, make another choice. ";
            GoBackToATMMainMenue();
            return false;
        }
        break;

    }
    case enQuickWithdrawOptions::e1000: {
        if (Balance > 1000) {
            return true;
        }
        else {
            cout << "\n\n\nThe amount exceeds your balance, make another choice. ";
            GoBackToATMMainMenue();
            return false;
        }
        break;

    }
    case enQuickWithdrawOptions::eExit: {
        GoBackToATMMainMenue();
        break;

    }

    }

}

bool IsBalanceGreaterThanNormalWithdrawAmount(double WithdrawOptions, double Balance) {

    if (Balance > WithdrawOptions) {
        return true;
    }
    else {
        cout << "\n\n\nThe amount exceeds your balance, make another choice. ";
        GoBackToATMMainMenue();
        return false;
    }
}
void PerformNormalWithdraw(double NormalWithdraw) {

    vector<sClient>vClient = LoadCleintsDataFromFile(ClientsFileName);
    double Balance = GetClientBalance(vClient);

    while ((int(NormalWithdraw) % 5) != 0) {
        cout << "\nEnter an amount multiple of 5's? ";
        cin >> NormalWithdraw;
    }
    if (CheckToDoTransaction()) {

        if (IsBalanceGreaterThanNormalWithdrawAmount(NormalWithdraw, Balance)) {
            Balance -= NormalWithdraw;

            for (sClient& C : vClient) {

                if (C.AccountNumber == ClientAccountNumber) {

                    C.Balance = Balance;
                    SaveCleintsDataToFile(ClientsFileName, vClient);
                    cout << "\n\nDone Successfully. ";
                    cout << "New Balance is: " << C.Balance;
                    break;
                }

        }
       }
    }
}
void PerformDeposite() {
    
    vector<sClient>vClient = LoadCleintsDataFromFile(ClientsFileName);
    double Balance = GetClientBalance(vClient);

    double DepositeAmount = 0;
    cout << "\nEnter a positve deposite amount? ";
    cin >> DepositeAmount;

    while (DepositeAmount < 0) {
        cout << "\nEnter a positve deposite amount? ";
        cin >> DepositeAmount;
    }
    if (CheckToDoTransaction()) {

        Balance += DepositeAmount;
        for (sClient& C : vClient) {

            if (C.AccountNumber == ClientAccountNumber) {

                C.Balance = Balance;
                SaveCleintsDataToFile(ClientsFileName, vClient);
                cout << "\n\nDone Successfully. ";
                cout << "New Balance is: " << C.Balance;
                break;
            }

        }

    }
}

//Show Functions:
void ShowBalanceScreen() {

    cout << "\n-----------------------------------\n";
    cout << "\tCheck Balance Screen ";
    cout << "\n-----------------------------------";

    vector<sClient>vClient = LoadCleintsDataFromFile(ClientsFileName);

    cout << "\nYour Balance is: ";
    cout << GetClientBalance(vClient);

}

void PerformQuickWithdraw(enQuickWithdrawOptions QuickWithdrawOptions, double Balance) {

    vector<sClient>vClient = LoadCleintsDataFromFile(ClientsFileName);

    if (CheckToDoTransaction()) {

        if (IsBalanceGreaterThanQuickWithdrawAmount(QuickWithdrawOptions, Balance)) {
            switch (QuickWithdrawOptions) {

            case enQuickWithdrawOptions::e20: {
                Balance -= 20;

                break;
            }
            case enQuickWithdrawOptions::e50: {
                Balance -= 50;

                break;

            }
            case enQuickWithdrawOptions::e100: {
                Balance -= 100;

                break;

            }
            case enQuickWithdrawOptions::e200: {
                Balance -= 200;

                break;

            }
            case enQuickWithdrawOptions::e400: {
                Balance -= 400;

                break;

            }
            case enQuickWithdrawOptions::e600: {
                Balance -= 600;

                break;

            }
            case enQuickWithdrawOptions::e800: {
                Balance -= 800;

                break;

            }
            case enQuickWithdrawOptions::e1000: {
                Balance -= 1000;

                break;

            }
            case enQuickWithdrawOptions::eExit: {
                GoBackToATMMainMenue();
                break;

            }

            }

            for (sClient& C : vClient) {

                if (C.AccountNumber == ClientAccountNumber) {

                    C.Balance = Balance;
                    SaveCleintsDataToFile(ClientsFileName, vClient);
                    cout << "\n\nDone Successfully. ";
                    cout << "New Balance is: " << C.Balance;
                    break;
                }
            }
        }

    }


}
void ShowQuickWithdrawScreen() {

    cout << "===========================================\n";
    cout << "\tQuick Withdraw Screen\n";
    cout << "===========================================\n";

    cout << "\t[1] 20\t\t[2] 50\n";
    cout << "\t[3] 100\t\t[4] 200\n";
    cout << "\t[5] 400\t\t[6] 600\n";
    cout << "\t[7] 800\t\t[8] 1000\n";
    cout << "\t[9] Exit\n";
    cout << "===========================================\n";

    vector<sClient>vClient = LoadCleintsDataFromFile(ClientsFileName);

    cout << "\nYour Balance is: ";
    double Balance= GetClientBalance(vClient);
    cout << Balance;

    PerformQuickWithdraw((enQuickWithdrawOptions)ReadQuickWithdrawOption(),Balance);

}
void ShowNormalWithdrawScreen() {

    double NormalWithdraw = 0;

    cout << "===========================================\n";
    cout << "\tQuick Withdraw Screen\n";
    cout << "===========================================\n";

    cout << "\nEnter an amount multiple of 5's? ";
    cin >> NormalWithdraw;

    PerformNormalWithdraw(NormalWithdraw);
}
void ShowDepositeScreen() {

    cout << "===========================================\n";
    cout << "\tDeposite Screen\n";
    cout << "===========================================\n";

    PerformDeposite();
}


void GoBackToATMMainMenue() {

    cout << "\n\n\nPress any key to Go Back To Main Menue... ";
    system("pause>0");
    ShowATMMainMenueScreen();
}
void PerformATMMainMenueScreen(enATMOptions ATMOptions) {

    switch (ATMOptions) {

    case enATMOptions::eQuickWithdraw: {

        system("cls");
        ShowQuickWithdrawScreen();
        GoBackToATMMainMenue();
        break;
    }
    case enATMOptions::eNormalWithdraw: {
       
        system("cls");
        ShowNormalWithdrawScreen();
        GoBackToATMMainMenue();
        break;

    }
    case enATMOptions::eDeposite: {

        system("cls");
        ShowDepositeScreen();
        GoBackToATMMainMenue();
        break;

    }
    case enATMOptions::eCheckBalance: {
        system("cls");
        ShowBalanceScreen();
        GoBackToATMMainMenue();
        break;

    }
    case enATMOptions::eLogout: {
        system("cls");
        ShowLoginScreen();
        break;

    }

    }
}
int ReadATMOption() {

    int Answer = 0;
    cout << "Choose what do you want to do? [1 to 5]? ";
    cin >> Answer;

    return Answer;

}
void ShowATMMainMenueScreen() {

    system("cls");
    cout << "===========================================\n";
    cout << "\tATM Main Menue Screen\n";
    cout << "===========================================\n";

    cout << "\t[1] Quick Withdraw.\n";
    cout << "\t[2] Normal Withdraw.\n";
    cout << "\t[3] Deposite.\n";
    cout << "\t[4] Check Balance.\n";
    cout << "\t[5] Logout.\n";
    cout << "===========================================\n";

    PerformATMMainMenueScreen((enATMOptions)ReadATMOption());
}




void ShowLoginScreen() {

    cout << "\n-----------------------------------\n";
    cout << "\tLogin Screen";
    cout << "\n-----------------------------------";

    vector<sClient>vClient = LoadCleintsDataFromFile(ClientsFileName);
    sClient Client = ReadAccountNumberAndPin();

    while (!(FindClientByAccountNumberAndPin(Client, vClient))) {
        cout << "\n\nInvalid Account Number / Pin Code! ";
        Client = ReadAccountNumberAndPin();
    }

    vClient = LoadCleintsDataFromFile(ClientsFileName);

    for (sClient C : vClient) {

        if ((C.AccountNumber == Client.AccountNumber)) {

            ClientAccountNumber = C.AccountNumber;
        }
    }
    ShowATMMainMenueScreen();
}
int main()
{
    ShowLoginScreen();
    system("pause>0");
    return 0;
}

