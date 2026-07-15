


#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
using namespace std;

const string ClientsFileName = "Clients.txt";
const string UsersFileName = "Users.txt";


struct sClient
{
    string AccountNumber;
    string PinCode;
    string Name;
    string Phone;
    double AccountBalance = 0;
    bool MarkForDelete = false;


};
enum enTransactionsMenueOptions { eDeposit = 1, eWithdraw = 2, eShowTotalBalance = 3, eShowMainMenue = 4 };
enum enMainMenueOptions { eListClients = 1, eAddNewClient = 2, eDeleteClient = 3, eUpdateClient = 4, eFindClient = 5, eShowTransactionsMenue = 6, eManageUser = 7, eLogout = 8 };
enum enPermissions
{
    pListClients = 1,
    pAddNewClient = 2,
    pDeleteClient = 4,
    pUpdateClient = 8,
    pFindClient = 16,
    pTransactions = 32,
    pManageUsers = 64
};
enum enManageUsersOptions { eListUsers = 1, eAddNewUser, eDeleteUser, eUpdateUser, eFindUser, eMainMenue };

struct sUser
{
    string Username;
    string Password;
    int Permission = 0;
    bool MarkForDelete = false;
};

void ShowMainMenue();
void ShowTransactionsMenue();
void ShowLoginScreen();
void ShowManageUsers();
bool CheckPermission(enMainMenueOptions MainMenueOption);
int CurrentUserPermission = 0;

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
    Client.PinCode = vClientData[1];
    Client.Name = vClientData[2];
    Client.Phone = vClientData[3];
    Client.AccountBalance = stod(vClientData[4]);//cast string to double


    return Client;

}
string ConvertRecordToLine(sClient Client, string Seperator = "#//#")
{

    string stClientRecord = "";

    stClientRecord += Client.AccountNumber + Seperator;
    stClientRecord += Client.PinCode + Seperator;
    stClientRecord += Client.Name + Seperator;
    stClientRecord += Client.Phone + Seperator;
    stClientRecord += to_string(Client.AccountBalance);

    return stClientRecord;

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
vector <sClient> SaveCleintsDataToFile(string FileName, vector <sClient> vClients)
{

    fstream MyFile;
    MyFile.open(FileName, ios::out);//overwrite

    string DataLine;

    if (MyFile.is_open())
    {

        for (sClient C : vClients)
        {

            if (C.MarkForDelete == false)
            {
                //we only write records that are not marked for delete.  
                DataLine = ConvertRecordToLine(C);
                MyFile << DataLine << endl;

            }

        }

        MyFile.close();

    }

    return vClients;

}

bool ClientExistsByAccountNumber(string AccountNumber, string FileName)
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
            if (Client.AccountNumber == AccountNumber)
            {
                MyFile.close();
                return true;
            }


            vClients.push_back(Client);
        }

        MyFile.close();

    }

    return false;


}
sClient ReadNewClient()
{
    sClient Client;

    cout << "Enter Account Number? ";

    // Usage of std::ws will extract allthe whitespace character
    getline(cin >> ws, Client.AccountNumber);

    while (ClientExistsByAccountNumber(Client.AccountNumber, ClientsFileName))
    {
        cout << "\nClient with [" << Client.AccountNumber << "] already exists, Enter another Account Number? ";
        getline(cin >> ws, Client.AccountNumber);
    }


    cout << "Enter PinCode? ";
    getline(cin, Client.PinCode);

    cout << "Enter Name? ";
    getline(cin, Client.Name);

    cout << "Enter Phone? ";
    getline(cin, Client.Phone);

    cout << "Enter AccountBalance? ";
    cin >> Client.AccountBalance;

    return Client;

}
void AddDataLineToFile(string FileName, string  stDataLine)
{
    fstream MyFile;
    MyFile.open(FileName, ios::out | ios::app);

    if (MyFile.is_open())
    {

        MyFile << stDataLine << endl;

        MyFile.close();
    }

}


void PrintClientRecordLine(sClient Client)
{

    cout << "| " << setw(15) << left << Client.AccountNumber;
    cout << "| " << setw(10) << left << Client.PinCode;
    cout << "| " << setw(40) << left << Client.Name;
    cout << "| " << setw(12) << left << Client.Phone;
    cout << "| " << setw(12) << left << Client.AccountBalance;

}

void AddNewClient()
{
    sClient Client;
    Client = ReadNewClient();
    AddDataLineToFile(ClientsFileName, ConvertRecordToLine(Client));

}
void AddNewClients()
{
    char AddMore = 'Y';
    do
    {
        //system("cls");
        cout << "Adding New Client:\n\n";

        AddNewClient();
        cout << "\nClient Added Successfully, do you want to add more clients? Y/N? ";


        cin >> AddMore;

    } while (toupper(AddMore) == 'Y');

}

string ReadClientAccountNumber()
{
    string AccountNumber = "";

    cout << "\nPlease enter AccountNumber? ";
    cin >> AccountNumber;
    return AccountNumber;

}
bool FindClientByAccountNumber(string AccountNumber, vector <sClient> vClients, sClient& Client)
{

    for (sClient C : vClients)
    {

        if (C.AccountNumber == AccountNumber)
        {
            Client = C;
            return true;
        }

    }
    return false;

}
void PrintClientCard(sClient Client)
{
    cout << "\nThe following are the client details:\n";
    cout << "-----------------------------------";
    cout << "\nAccout Number: " << Client.AccountNumber;
    cout << "\nPin Code     : " << Client.PinCode;
    cout << "\nName         : " << Client.Name;
    cout << "\nPhone        : " << Client.Phone;
    cout << "\nAccount Balance: " << Client.AccountBalance;
    cout << "\n-----------------------------------\n";

}
bool MarkClientForDeleteByAccountNumber(string AccountNumber, vector <sClient>& vClients)
{

    for (sClient& C : vClients)
    {

        if (C.AccountNumber == AccountNumber)
        {
            C.MarkForDelete = true;
            return true;
        }

    }

    return false;

}
bool DeleteClientByAccountNumber(string AccountNumber, vector <sClient>& vClients)
{

    sClient Client;
    char Answer = 'n';

    if (FindClientByAccountNumber(AccountNumber, vClients, Client))
    {

        PrintClientCard(Client);

        cout << "\n\nAre you sure you want delete this client? y/n ? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            MarkClientForDeleteByAccountNumber(AccountNumber, vClients);
            SaveCleintsDataToFile(ClientsFileName, vClients);

            //Refresh Clients 
            vClients = LoadCleintsDataFromFile(ClientsFileName);

            cout << "\n\nClient Deleted Successfully.";
            return true;
        }

    }
    else
    {
        cout << "\nClient with Account Number (" << AccountNumber << ") is Not Found!";
        return false;
    }

}

sClient ChangeClientRecord(string AccountNumber)
{
    sClient Client;

    Client.AccountNumber = AccountNumber;

    cout << "\n\nEnter PinCode? ";
    getline(cin >> ws, Client.PinCode);

    cout << "Enter Name? ";
    getline(cin, Client.Name);

    cout << "Enter Phone? ";
    getline(cin, Client.Phone);

    cout << "Enter AccountBalance? ";
    cin >> Client.AccountBalance;

    return Client;

}
bool UpdateClientByAccountNumber(string AccountNumber, vector <sClient>& vClients)
{

    sClient Client;
    char Answer = 'n';

    if (FindClientByAccountNumber(AccountNumber, vClients, Client))
    {

        PrintClientCard(Client);
        cout << "\n\nAre you sure you want update this client? y/n ? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {

            for (sClient& C : vClients)
            {
                if (C.AccountNumber == AccountNumber)
                {
                    C = ChangeClientRecord(AccountNumber);
                    break;
                }

            }

            SaveCleintsDataToFile(ClientsFileName, vClients);

            cout << "\n\nClient Updated Successfully.";
            return true;
        }

    }
    else
    {
        cout << "\nClient with Account Number (" << AccountNumber << ") is Not Found!";
        return false;
    }

}

//Perform Functions for Transactions Choice:
bool DepositBalanceToClientByAccountNumber(string AccountNumber, double Amount, vector <sClient>& vClients)
{


    char Answer = 'n';


    cout << "\n\nAre you sure you want perfrom this transaction? y/n ? ";
    cin >> Answer;
    if (Answer == 'y' || Answer == 'Y')
    {

        for (sClient& C : vClients)
        {
            if (C.AccountNumber == AccountNumber)
            {
                C.AccountBalance += Amount;
                SaveCleintsDataToFile(ClientsFileName, vClients);
                cout << "\n\nDone Successfully. New balance is: " << C.AccountBalance;

                return true;
            }

        }


        return false;
    }

}
void PrintClientRecordBalanceLine(sClient Client)
{

    cout << "| " << setw(15) << left << Client.AccountNumber;
    cout << "| " << setw(40) << left << Client.Name;
    cout << "| " << setw(12) << left << Client.AccountBalance;

}

//Show Functions for Transactions Choice:
void ShowDepositScreen()
{
    cout << "\n-----------------------------------\n";
    cout << "\tDeposit Screen";
    cout << "\n-----------------------------------\n";


    sClient Client;

    vector <sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);
    string AccountNumber = ReadClientAccountNumber();


    while (!FindClientByAccountNumber(AccountNumber, vClients, Client))
    {
        cout << "\nClient with [" << AccountNumber << "] does not exist.\n";
        AccountNumber = ReadClientAccountNumber();
    }


    PrintClientCard(Client);

    double Amount = 0;
    cout << "\nPlease enter deposit amount? ";
    cin >> Amount;

    DepositBalanceToClientByAccountNumber(AccountNumber, Amount, vClients);

}
void ShowWithDrawScreen()
{
    cout << "\n-----------------------------------\n";
    cout << "\tWithdraw Screen";
    cout << "\n-----------------------------------\n";

    sClient Client;

    vector <sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);
    string AccountNumber = ReadClientAccountNumber();


    while (!FindClientByAccountNumber(AccountNumber, vClients, Client))
    {
        cout << "\nClient with [" << AccountNumber << "] does not exist.\n";
        AccountNumber = ReadClientAccountNumber();
    }

    PrintClientCard(Client);

    double Amount = 0;
    cout << "\nPlease enter withdraw amount? ";
    cin >> Amount;

    //Validate that the amount does not exceeds the balance
    while (Amount > Client.AccountBalance)
    {
        cout << "\nAmount Exceeds the balance, you can withdraw up to : " << Client.AccountBalance << endl;
        cout << "Please enter another amount? ";
        cin >> Amount;
    }

    DepositBalanceToClientByAccountNumber(AccountNumber, Amount * -1, vClients);

}
void ShowTotalBalances()
{

    vector <sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);

    cout << "\n\t\t\t\t\tBalances List (" << vClients.size() << ") Client(s).";
    cout << "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;

    cout << "| " << left << setw(15) << "Accout Number";
    cout << "| " << left << setw(40) << "Client Name";
    cout << "| " << left << setw(12) << "Balance";
    cout << "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;

    double TotalBalances = 0;

    if (vClients.size() == 0)
        cout << "\t\t\t\tNo Clients Available In the System!";
    else

        for (sClient Client : vClients)
        {

            PrintClientRecordBalanceLine(Client);
            TotalBalances += Client.AccountBalance;

            cout << endl;
        }

    cout << "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;
    cout << "\t\t\t\t\t   Total Balances = " << TotalBalances;

}
void ShowTotalBalancesScreen()
{

    ShowTotalBalances();

}

short ReadTransactionsMenueOption()
{
    cout << "Choose what do you want to do? [1 to 4]? ";
    short Choice = 0;
    cin >> Choice;

    return Choice;
}
void GoBackToTransactionsMenue()
{
    cout << "\n\nPress any key to go back to Transactions Menue...";
    system("pause>0");
    ShowTransactionsMenue();

}
void PerfromTranactionsMenueOption(enTransactionsMenueOptions TransactionMenueOption)
{
    switch (TransactionMenueOption)
    {
    case enTransactionsMenueOptions::eDeposit:
    {
        system("cls");
        ShowDepositScreen();
        GoBackToTransactionsMenue();
        break;
    }

    case enTransactionsMenueOptions::eWithdraw:
    {
        system("cls");
        ShowWithDrawScreen();
        GoBackToTransactionsMenue();
        break;
    }


    case enTransactionsMenueOptions::eShowTotalBalance:
    {
        system("cls");
        ShowTotalBalancesScreen();
        GoBackToTransactionsMenue();
        break;
    }


    case enTransactionsMenueOptions::eShowMainMenue:
    {

        ShowMainMenue();

    }
    }

}
void ShowTransactionsMenue()
{
    system("cls");
    cout << "===========================================\n";
    cout << "\t\tTransactions Menue Screen\n";
    cout << "===========================================\n";
    cout << "\t[1] Deposit.\n";
    cout << "\t[2] Withdraw.\n";
    cout << "\t[3] Total Balances.\n";
    cout << "\t[4] Main Menue.\n";
    cout << "===========================================\n";
    PerfromTranactionsMenueOption((enTransactionsMenueOptions)ReadTransactionsMenueOption());
}
//Finish Transactions Functions


void ShowAllClientsScreen()
{


    vector <sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);

    cout << "\n\t\t\t\t\tClient List (" << vClients.size() << ") Client(s).";
    cout << "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;

    cout << "| " << left << setw(15) << "Accout Number";
    cout << "| " << left << setw(10) << "Pin Code";
    cout << "| " << left << setw(40) << "Client Name";
    cout << "| " << left << setw(12) << "Phone";
    cout << "| " << left << setw(12) << "Balance";
    cout << "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;

    if (vClients.size() == 0)
        cout << "\t\t\t\tNo Clients Available In the System!";
    else

        for (sClient Client : vClients)
        {

            PrintClientRecordLine(Client);
            cout << endl;
        }

    cout << "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;

}
void ShowAddNewClientsScreen()
{
    cout << "\n-----------------------------------\n";
    cout << "\tAdd New Clients Screen";
    cout << "\n-----------------------------------\n";

    AddNewClients();

}
void ShowDeleteClientScreen()
{
    cout << "\n-----------------------------------\n";
    cout << "\tDelete Client Screen";
    cout << "\n-----------------------------------\n";

    vector <sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);
    string AccountNumber = ReadClientAccountNumber();
    DeleteClientByAccountNumber(AccountNumber, vClients);

}
void ShowUpdateClientScreen()
{
    cout << "\n-----------------------------------\n";
    cout << "\tUpdate Client Info Screen";
    cout << "\n-----------------------------------\n";

    vector <sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);
    string AccountNumber = ReadClientAccountNumber();
    UpdateClientByAccountNumber(AccountNumber, vClients);

}
void ShowFindClientScreen()
{
    cout << "\n-----------------------------------\n";
    cout << "\tFind Client Screen";
    cout << "\n-----------------------------------\n";

    vector <sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);
    sClient Client;
    string AccountNumber = ReadClientAccountNumber();
    if (FindClientByAccountNumber(AccountNumber, vClients, Client))
        PrintClientCard(Client);
    else
        cout << "\nClient with Account Number[" << AccountNumber << "] is not found!";

}
void ShowEndScreen()
{
    cout << "\n-----------------------------------\n";
    cout << "\tProgram Ends :-)";
    cout << "\n-----------------------------------\n";

}

short ReadMainMenueOption()
{
    cout << "Choose what do you want to do? [1 to 8]? ";
    short Choice = 0;
    cin >> Choice;

    return Choice;
}
void GoBackToATMMainMenue()
{
    cout << "\n\nPress any key to go back to Main Menue...";
    system("pause>0");
    ShowMainMenue();

}
void PrintDenied() {

    cout << "----------------------------------------------\n";
    cout << "Accsses Denied,\n";
    cout << "you dont have permission to do this,\n";
    cout << "please contact your Admin.\n";
    cout << "----------------------------------------------\n";

}
void PerfromMainMenueOption(enMainMenueOptions MainMenueOption)
{
    switch (MainMenueOption)
    {
    case enMainMenueOptions::eListClients:
    {
        system("cls");

        if (CheckPermission(eListClients)) {
            ShowAllClientsScreen();
            GoBackToATMMainMenue();
            break;
        }
        else {
            PrintDenied();
            GoBackToATMMainMenue();
            break;

        }
    }
    case enMainMenueOptions::eAddNewClient:
    {
        system("cls");
        if (CheckPermission(eAddNewClient)) {
            ShowAddNewClientsScreen();
            GoBackToATMMainMenue();
            break;

        }
        else {
            PrintDenied();
            GoBackToATMMainMenue();
            break;

        }
    }

    case enMainMenueOptions::eDeleteClient:
    {
        system("cls");
        if (CheckPermission(eDeleteClient)) {
            ShowDeleteClientScreen();
            GoBackToATMMainMenue();
            break;
        }
        else {
            PrintDenied();
            GoBackToATMMainMenue();
            break;

        }
    }

    case enMainMenueOptions::eUpdateClient:
    {
        system("cls");
        if (CheckPermission(eUpdateClient)) {
            ShowUpdateClientScreen();
            GoBackToATMMainMenue();
            break;
        }
        else {
            PrintDenied();
            GoBackToATMMainMenue();
            break;

        }
    }

    case enMainMenueOptions::eFindClient:
    {
        system("cls");
        if (CheckPermission(eFindClient)) {
            ShowFindClientScreen();
            GoBackToATMMainMenue();
            break;
        }
        else {
            PrintDenied();
            GoBackToATMMainMenue();
            break;

        }
    }

    case enMainMenueOptions::eShowTransactionsMenue:
    {
        system("cls");
        if (CheckPermission(eShowTransactionsMenue)) {
            ShowTransactionsMenue();
            break;
        }
        else {
            PrintDenied();
            GoBackToATMMainMenue();
            break;

        }
    }

    case enMainMenueOptions::eManageUser:
    {
        system("cls");
        if (CheckPermission(eManageUser)) {
            ShowManageUsers();
            break;
        }
        else {
            PrintDenied();
            GoBackToATMMainMenue();
            break;

        }
    }
    case enMainMenueOptions::eLogout:
    {
        system("cls");
        ShowLoginScreen();
        break;
    }

    }
}
void ShowMainMenue()
{
    system("cls");
    cout << "===========================================\n";
    cout << "\t\tMain Menue Screen\n";
    cout << "===========================================\n";
    cout << "\t[1] Show Client List.\n";
    cout << "\t[2] Add New Client.\n";
    cout << "\t[3] Delete Client.\n";
    cout << "\t[4] Update Client Info.\n";
    cout << "\t[5] Find Client.\n";
    cout << "\t[6] Transactions.\n";
    cout << "\t[7] Manage User.\n";
    cout << "\t[8] Logout.\n";

    cout << "===========================================\n";
    PerfromMainMenueOption((enMainMenueOptions)ReadMainMenueOption());
}

//Project8:
sUser ConvertLinetoRecordUser(string Line, string Seperator = "#//#")
{

    sUser User;
    vector<string> vUser;

    vUser = SplitString(Line, Seperator);

    User.Username = vUser[0];
    User.Password = vUser[1];
    User.Permission = stoi(vUser[2]);


    return User;

}
string ConvertRecordToLine(sUser User, string Seperator = "#//#")
{

    string stUserRecord = "";

    stUserRecord += User.Username + Seperator;
    stUserRecord += User.Password + Seperator;
    stUserRecord += to_string(User.Permission);

    return stUserRecord;

}
vector <sUser> LoadUsersDataFromFile(string FileName)
{

    vector <sUser> vUsers;

    fstream MyFile;
    MyFile.open(FileName, ios::in);//read Mode

    if (MyFile.is_open())
    {

        string Line;
        sUser User;

        while (getline(MyFile, Line))
        {

            User = ConvertLinetoRecordUser(Line);

            vUsers.push_back(User);
        }

        MyFile.close();

    }

    return vUsers;

}
vector <sUser> SaveUsersDataToFile(string FileName, vector <sUser> vUsers)
{

    fstream MyFile;
    MyFile.open(FileName, ios::out);//overwrite

    string DataLine;

    if (MyFile.is_open())
    {

        for (sUser U : vUsers)
        {

            if (U.MarkForDelete == false)
            {
                //we only write records that are not marked for delete.  
                DataLine = ConvertRecordToLine(U);
                MyFile << DataLine << endl;

            }

        }

        MyFile.close();

    }

    return vUsers;

}



//Perform Functions for Project8:
sUser ReadUserInfo(bool IsNewUser = false) {

    sUser User;
    vector <sUser>vUsers = LoadUsersDataFromFile(UsersFileName);

    cout << "\n\nEnter Username? ";
    getline(cin >> ws, User.Username);
    if (IsNewUser) {

        for (sUser U : vUsers) {
            if (U.Username == User.Username) {

                cout << "User with [" << User.Username << "] already exists, Enter another Username? ";
                cout << "\n\nEnter Username? ";
                getline(cin >> ws, User.Username);
                continue;
            }
        }
    }

    cout << "\n\nEnter Password? ";
    getline(cin >> ws, User.Password);

    return User;

}
bool FindUserByUsernameAndPassword(string Username, string Password, vector <sUser> vUser)
{

    for (sUser U : vUser)
    {

        if ((Username == U.Username) && (Password == U.Password))
        {
            return true;
        }

    }
    return false;

}

void PrintUserCard(sUser U) {

    cout << "| " << left << setw(15) << U.Username;
    cout << "| " << left << setw(10) << U.Password;
    cout << "| " << left << setw(40) << U.Permission;
}


int GivePermissions() {

    char Answer='n ';
    int Permission = 0;
    cout << "\n\nDo you want to give full access? y/n? ";
    cin >> Answer;
    if (toupper(Answer) == 'Y') {

        Permission = -1;

        return Permission;
    }

    char Access;

    cout << "\n\nDo you want to give access to: ";

    cout << "\nShow client list? y/n? ";
    cin >> Access;
    if (toupper(Access) == 'Y') {
        Permission |= enPermissions::pListClients;
    }

    cout << "\nAdd new client ? y/n? ";
    cin >> Access;
    if (toupper(Access) == 'Y') {
        Permission |= enPermissions::pAddNewClient;
    }

    cout << "\nDelete client ? y/n? ";
    cin >> Access;
    if (toupper(Access) == 'Y') {
        Permission |= enPermissions::pDeleteClient;
    }

    cout << "\nUpdate client ? y/n? ";
    cin >> Access;
    if (toupper(Access) == 'Y') {
        Permission |= enPermissions::pUpdateClient;
    }

    cout << "\nFind client ? y/n? ";
    cin >> Access;
    if (toupper(Access) == 'Y') {
        Permission |= enPermissions::pFindClient;
    }

    cout << "\nTransactions? y/n? ";
    cin >> Access;
    if (toupper(Access) == 'Y') {
        Permission |= enPermissions::pTransactions;
    }

    cout << "\nManage users? y/n? ";
    cin >> Access;
    if (toupper(Access) == 'Y') {
        Permission |= enPermissions::pManageUsers;
    }
    return  Permission;
}
bool CheckPermission(enMainMenueOptions MainMenueOption) {


    if (CurrentUserPermission == -1) {
        return true;
    }

    if(MainMenueOption== enMainMenueOptions::eListClients){

        if (CurrentUserPermission & enPermissions::pListClients) {

            return true;
        }
        else {
            return false;
        }
    }
   
    if (MainMenueOption == enMainMenueOptions::eAddNewClient) {

        if (CurrentUserPermission & enPermissions::pAddNewClient) {

            return true;
        }
        else {
            return false;
        }
    }
    
    if (MainMenueOption == enMainMenueOptions::eDeleteClient) {

        if (CurrentUserPermission & enPermissions::pDeleteClient) {

            return true;
        }
        else {
            return false;
        }
    }
   
    if (MainMenueOption == enMainMenueOptions::eUpdateClient) {

        if (CurrentUserPermission & enPermissions::pUpdateClient) {

            return true;
        }
        else {
            return false;
        }
    }
    
    if (MainMenueOption == enMainMenueOptions::eFindClient) {

        if (CurrentUserPermission & enPermissions::pFindClient) {

            return true;
        }
        else {
            return false;
        }
    }
   
    if (MainMenueOption == enMainMenueOptions::eShowTransactionsMenue) {

        if (CurrentUserPermission & enPermissions::pTransactions) {

            return true;
        }
        else {
            return false;
        }
    }
   
    if (MainMenueOption == enMainMenueOptions::eManageUser) {

        if (CurrentUserPermission & enPermissions::pManageUsers) {

            return true;
        }
        else {
            return false;
        }
    }
    
}
void AddNewUser() {

    sUser User = ReadUserInfo(true);
    User.Permission = GivePermissions();

    AddDataLineToFile(UsersFileName, ConvertRecordToLine(User));

}
void AddNewUsers() {

    char Choice = 'y';

    while (toupper(Choice) == 'Y') {

        cout << "\nAdding New User:\n\n";
        AddNewUser();
        cout << "\n\nUser Added Successfully, do you want to add more usres? y//n? ";
        cin >> Choice;
    }


}

bool FindUserByUsername(string Username, vector <sUser> vUser, sUser &User)
{

    for (sUser U : vUser)
    {

        if (Username == U.Username)
        {
            User = U;
            return true;
        }

    }
    return false;

}
string ReadUserName() {

    string Username = "";
    cout << "\n\nPlease Enter Username? ";
    getline(cin >> ws, Username);

    return Username;
}
void PrintUserRecordCard(sUser User)
{
    cout << "\nThe following are the user details:\n";
    cout << "-----------------------------------";
    cout << "\nUser Name         : " << User.Username;
    cout << "\nPassword          : " << User.Password;
    cout << "\nPermission        : " << User.Permission;
    cout << "\n-----------------------------------\n";

}
bool MarkUserToDelete(string Username, vector <sUser> &vUser) {

    for (sUser &U : vUser)
    {

        if (Username == U.Username)
        {
            U.MarkForDelete = true;
            return true;
        }

    }
    return false;
}
bool DeleteUserByUserName() {

    vector <sUser>vUsers = LoadUsersDataFromFile(UsersFileName);
    string Username = ReadUserName();
    sUser U;

    char Choice;
    if (FindUserByUsername(Username, vUsers,U)) {

        PrintUserRecordCard(U);
        cout << "\n\n\nAre you sure you want to delete this user? y/n? ";
        cin >> Choice;
        if (toupper(Choice) == 'Y') {

            MarkUserToDelete(Username, vUsers);
            SaveUsersDataToFile(UsersFileName, vUsers);
            cout << "\n\nUser Deleted Successfully.";
            return true;
        }
    }

    else {
        cout << "\n\nUser with username (" << Username << ") is NOT found!";
        return false;
    }

}

sUser ChangePasswordAndPermissionUsers(string Username) {

    sUser U;
    U.Username = Username;
    cout << "\n\nPlease Enter Password? ";
    getline(cin >> ws, U.Password);

    U.Permission=  GivePermissions();

    return U;
}
bool UpdateUserByUserName() {

    vector <sUser>vUsers = LoadUsersDataFromFile(UsersFileName);
    string Username = ReadUserName();
    sUser U;

    char Choice;
    if (FindUserByUsername(Username, vUsers, U)) {

        PrintUserRecordCard(U);
        cout << "\n\n\nAre you sure you want to update this user? y/n? ";
        cin >> Choice;
        if (toupper(Choice) == 'Y') {

            U = ChangePasswordAndPermissionUsers(Username);
            
            for (sUser& User : vUsers) {
                if (User.Username == Username) {
                    User = U;
                    break;
                }
            }
            SaveUsersDataToFile(UsersFileName, vUsers);
            cout << "\n\nUser Updated Successfully.";
            return true;
        }
    }

    else {
        cout << "\n\nUser with username (" << Username << ") is NOT found!";
        return false;
    }
}




//Show Functions for Project8:
void ShowListUsers() {

    vector <sUser> vUser = LoadUsersDataFromFile(UsersFileName);

    cout << "\n\t\t\t\t\tUsers List (" << vUser.size() << ") User(s).";
    cout << "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;

    cout << "| " << left << setw(15) << "User Name";
    cout << "| " << left << setw(10) << "Password";
    cout << "| " << left << setw(40) << "Permissions";
    cout << "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;

    for (sUser U : vUser) {

        PrintUserCard(U);
        cout << endl;
    }
    cout << "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;

}
void ShowAddNewUserScreen() {

    cout << "\n-----------------------------------\n";
    cout << "\tAdd New User Screen";
    cout << "\n-----------------------------------";

    AddNewUsers();
}
void ShowDeleteUserScreen() {

    cout << "\n-----------------------------------\n";
    cout << "\tDelete Users Screen";
    cout << "\n-----------------------------------";

    DeleteUserByUserName();
}
void ShowUpdateUserScreen() {

    cout << "\n-----------------------------------\n";
    cout << "\tUpdate Users Screen";
    cout << "\n-----------------------------------";

    UpdateUserByUserName();
}
void ShowFindUserScreen() {

    cout << "\n-----------------------------------\n";
    cout << "\tFind User Screen";
    cout << "\n-----------------------------------";
    
    vector <sUser> vUsers = LoadUsersDataFromFile(UsersFileName);
    string Username = ReadUserName();

    sUser U;
    if (FindUserByUsername(Username, vUsers, U)) {
        PrintUserRecordCard(U);
    }
    else {
        cout << "\n\nUser with username (" << Username << ") is NOT found!";

    }
}



void GoBackToManageUserScreen() {

    cout << "\n\n\nPress any key to go back to Manage User Screen ";
    system("pause > 0");
    ShowManageUsers();
}
short ReadManageUsersOption()
{
    cout << "Choose what do you want to do? [1 to 6]? ";
    short Choice = 0;
    cin >> Choice;

    return Choice;
}
void PerformManageUserOption(enManageUsersOptions ManageUsersOptions) {

    switch (ManageUsersOptions) {

    case enManageUsersOptions::eListUsers:
    {
        system("cls");
        ShowListUsers();
        GoBackToManageUserScreen();
        break;
    }
    case enManageUsersOptions::eAddNewUser:
    {
        system("cls");
        ShowAddNewUserScreen();
        GoBackToManageUserScreen();
        break;
    }
    case enManageUsersOptions::eDeleteUser:
    {
        system("cls");
        ShowDeleteUserScreen();
        GoBackToManageUserScreen();
        break;
    }
    case enManageUsersOptions::eUpdateUser:
    {
        system("cls");
        ShowUpdateUserScreen();
        GoBackToManageUserScreen();
        break;
    }
    case enManageUsersOptions::eFindUser:
    {
        system("cls");
        ShowFindUserScreen();
        GoBackToManageUserScreen();
        break;
    }
    case enManageUsersOptions::eMainMenue:
    {
        system("cls");
        ShowMainMenue();
        break;
    }
    }
}
void ShowManageUsers() {

    system("cls");
    cout << "\n---------------------------------------\n";
    cout << "---------------------------------------\n";
    cout << "\tManage Users Menue Screen";
    cout << "\n---------------------------------------\n";
    cout << "---------------------------------------\n";

    cout << "\t\t[1] List Users\n";
    cout << "\t\t[2] Add New User\n";
    cout << "\t\t[3] Delete User\n";
    cout << "\t\t[4] Update User\n";
    cout << "\t\t[5] Find User\n";
    cout << "\t\t[6] Main Menue\n";
    cout << "---------------------------------------\n";
    cout << "---------------------------------------\n";

    PerformManageUserOption((enManageUsersOptions)ReadManageUsersOption());
}



void ShowLoginScreen() {

    cout << "\n-----------------------------------\n";
    cout << "\tLogin Screen";
    cout << "\n-----------------------------------\n";

    vector <sUser>vUsers = LoadUsersDataFromFile(UsersFileName);
    sUser User = ReadUserInfo();

    while (!(FindUserByUsernameAndPassword(User.Username, User.Password, vUsers))) {

        cout << "Invalid Username/Password!\n\n";
        User = ReadUserInfo();
    }

    vector <sUser> vUser = LoadUsersDataFromFile(UsersFileName);

    for (sUser U : vUser) {
        if (U.Username == User.Username) {

            CurrentUserPermission = U.Permission;

        }
    }
    ShowMainMenue();

}

int main()

{

    ShowLoginScreen();
    system("pause>0");
    return 0;
}