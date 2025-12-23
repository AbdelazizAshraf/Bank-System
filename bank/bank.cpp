
#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>
using namespace std;

enum enChoices {showClientList = 1, addNewClient, deleteClient, updateClientInfo, findClient, transactions, manageUsers, Exit};
enum enTransactions{deposite = 1, withdraw , totalBalancies, ExitTransaction};
enum enManageUsers {listUsers = 1, addNewUser, deleteUser, updateUser, findUser, mainMenuBack };
struct stClientsData {
	string accountNumber,
		pincode,
		name,
		phone,
		accountBalance;
};

struct stUserData {
	string name;
	string password;
	signed int permission;
};
void mainMenu(stUserData userData);
struct user {
	string username;
	string password;
};
short readNumber(string Msg) {

	cout << Msg << "\n";
	short int number;
	cin >> number;
	return number;
}

vector<string> splitString(string line) {
	vector <string>splittedWords;
	short pos;
	string temp;
	while((pos = line.find("#//#")) != string::npos) {
		temp = line.substr(0, pos);

			line.erase(0, pos  + 4);
			splittedWords.push_back(temp);
	}
	if (line.length() != 0) {
		splittedWords.push_back(line);

	}
	return splittedWords;
}
stClientsData convertLineToRecord(string line) {
	stClientsData client;
	vector<string> splittedData = splitString(line);
	client.accountNumber = splittedData.at(0);
	client.pincode = splittedData.at(1);
	client.name= splittedData.at(2);
	client.phone = splittedData.at(3);
	client.accountBalance = splittedData.at(4);
	return client;
}

void printClientData(vector<stClientsData> &clients){
		cout << "============================================================================\n";
		cout << "                      Client List Are " << clients.size() << "              \n";
		cout << "============================================================================\n";
		cout << left << setw(17) << "|Account Number " << setw(13) << "|Pin code " << setw(18) << "|Name" << setw(12) << "|Phone" << setw(10)<< left << "|Account Balance"  <<"\n";
		cout << "============================================================================\n";

	for (stClientsData &client : clients) {
		
		cout << left<< setw(17) << client.accountNumber << left <<   setw(13) << client.pincode << left << setw(18) << client.name  << setw(12) << left << client.phone<< setw(10) << left << client.accountBalance << "\n";

}
	cout << "============================================================================\n";

}


void showClientListFun() {




	fstream file;
	vector<stClientsData> clients;
	string line;
	file.open("clients.txt", ios::in);
	if (file.is_open()) {
		while(getline(file, line)){
			if (line.length() == 0) {
				continue;
			}
			else {

		clients.push_back(convertLineToRecord(line));
			}
		}
		file.close();
	}
	printClientData(clients);
}


vector<string> getAllAccountsNumber(vector<stClientsData> clients){
	vector<string> AccountNumbers;
	for(stClientsData &client: clients){
		AccountNumbers.push_back(client.accountNumber);
	}
	return AccountNumbers;

}

string convertUserStructureToALine(stUserData user) {
	string line = "";
	line += user.name + "#//#";
	line += user.password + "#//#";
	line += to_string(user.permission);
	return line;
}

bool checkIfExist(string accountNumber) {

	vector<stClientsData> Clients;
	fstream file;
	string line;
	file.open("clients.txt", ios::in);
	if(file.is_open()){

		while (getline(file, line))
		{
			if (line.length() != 0) {

			Clients.push_back(convertLineToRecord(line));
			}
			else {
				continue;
			}
		}
		file.close();
	}

	vector <string> accountsNumber = getAllAccountsNumber(Clients);
	for (string accountNum : accountsNumber) {
		if (accountNum == accountNumber) {
			return true;
		}
	}
	return false;
}

void readNewClientData(stClientsData &client){


	cout << "Account Number  : ";
	getline(cin, client.accountNumber);

	while (checkIfExist(client.accountNumber))
	{
		system("cls");
		cout << "The Account Number You Have Entered Is Already Taken\n";
		cout << "Please Sir Enter Another Again ^-^\n";
		cout << "Account Number  : ";
		getline(cin, client.accountNumber);
	}


	cout << "Pin Code        : ";
	getline(cin, client.pincode);
	
	while (client.pincode.length() == 0)
	{
		cout << "Sorry Sir You Must Enter A Value! ^-^\n";
		cout << "Pin Code        : ";
		getline(cin, client.pincode);
	}

	cout << "Name            : ";
	getline(cin, client.name);

	while (client.name.length() == 0)
	{
		cout << "Sorry Sir You Must Enter A Value! ^-^\n";
		cout << "Name        : ";
		getline(cin, client.name);
	}
	cout << "Phone           : ";
	getline(cin, client.phone);
	while (client.phone.length() == 0)
	{
		cout << "Sorry Sir You Must Enter A Value! ^-^\n";
		cout << "Phone     : ";
		getline(cin, client.phone);
	}
	cout << "Account Balance : ";
	getline(cin, client.accountBalance);
	while (client.accountBalance.length() == 0)
	{
		cout << "Sorry Sir You Must Enter A Value! ^-^\n";
		cout << "Account Balance      : ";
		getline(cin, client.accountBalance);
	}
}


string convertRecordAsALine(stClientsData client, string sep){
	string line = "";
	line += client.accountNumber + sep;
	line += client.pincode + sep;
	line += client.name+ sep;
	line += client.phone+ sep;
	line += client.accountBalance;
	return line;
}


void addNewClientFun() {
	fstream file;
	stClientsData client;
	readNewClientData(client);
	string clientAsRecord = convertRecordAsALine(client, "#//#");
	file.open("clients.txt", ios::app);
	if (file.is_open()) {
		file << "\n" << clientAsRecord ;
		file.close();
	}
}

void writeNewDataToFile(vector<stClientsData> clients){

	fstream file;
	file.open("clients.txt", ios::out);
	if (file.is_open()) {
		for(stClientsData &client: clients){
		
			file << (convertRecordAsALine(client, "#//#")) << "\n";

		}
		file.close();
	}

}

void modifyClientData(stClientsData &client){

	cout << "Pin Code        : ";
	getline(cin, client.pincode);

	while (client.pincode.length() == 0)
	{
		cout << "Sorry Sir You Must Enter A Value! ^-^\n";
		cout << "Pin Code        : ";
		getline(cin, client.pincode);
	}

	cout << "Name            : ";
	getline(cin, client.name);

	while (client.name.length() == 0)
	{
		cout << "Sorry Sir You Must Enter A Value! ^-^\n";
		cout << "Name        : ";
		getline(cin, client.name);
	}
	cout << "Phone           : ";
	getline(cin, client.phone);
	while (client.phone.length() == 0)
	{
		cout << "Sorry Sir You Must Enter A Value! ^-^\n";
		cout << "Phone     : ";
		getline(cin, client.phone);
	}
	cout << "Account Balance : ";
	getline(cin, client.accountBalance);
	while (client.accountBalance.length() == 0)
	{
		cout << "Sorry Sir You Must Enter A Value! ^-^\n";
		cout << "Account Balance      : ";
		getline(cin, client.accountBalance);
	}

}

void deleteClientFun(){

	cout << "Enter The Account Number That you Want to Delete\n";
	string number;
	char contAnswer = 'n';
	cin >> number;
	if (!checkIfExist(number)) {
		cout << "It's Doesn't Exist\n";
		cout << "Do You Want To Delte Another Account? Y | N\n";
		cin >> contAnswer;
		if (contAnswer == 'y' || contAnswer == 'Y')
		{
			deleteClientFun();
		}
		else {
			return;
		}
	}



	vector<stClientsData> clients;
	vector<stClientsData>::iterator ite ;
	fstream file;
	string line;
	file.open("clients.txt", ios::in);
	if(file.is_open()) {
		while (getline(file, line))
		{
			if (line.length() == 0) {
				continue;
			}
			else {

				clients.push_back(convertLineToRecord(line));
			}
		}
		file.close();
	}
	

	for (ite = clients.begin(); ite != clients.end();) {
	
		if (ite->accountNumber == number) {
			ite = clients.erase(ite);
		}
		else {
			ite++;
		}

	}
	writeNewDataToFile(clients);

}

stClientsData  accessSpecificClient(string accountNumber) {

	vector<stClientsData> Clients;
	fstream file;
	string line;
	file.open("clients.txt", ios::in);
	if (file.is_open()) {
		while (getline(file, line))
		{

			if (line.length() == 0) {
				continue;
			}
			else {

				Clients.push_back(convertLineToRecord(line));
			}
		}
		file.close();
	}
	for (stClientsData& client : Clients) {
		if (client.accountNumber == accountNumber) {
			return client;
	}
	}
}

void updateClientInfoFun(){
	char answer = 'y';
	string accountNumber;
	cout << "enter The Account Number That you want to update\n";
	cin >> accountNumber;


	if (!checkIfExist(accountNumber)) {
		cout << "Sorry Sir This Account Number Doesn't Exist \n ";
		cout << "Do You Want To Continue And Write ANother account number ? Y | N\n";
		cin >> answer;
		if (answer == 'n' || answer == 'N') {
			return;
		}
		else {
			updateClientInfoFun();
		}
	}
	vector<stClientsData> Clients;
	string line;
	fstream file;
	file.open("clients.txt", ios::in);
	if (file.is_open()) {
		while (getline(file, line))
		{
			if (line.length() != 0) {
				Clients.push_back(convertLineToRecord(line));
			}
		}
		file.close();
	}

	// Search For Client To Modify It
	for (stClientsData &client : Clients) {
		if (client.accountNumber == accountNumber) {
			cin.ignore();
			modifyClientData(client);
		}
	}
	/*
	Write The modified Vector in The file
		Check for Accepting Updates
	*/

	cout << "Do You Want To Accept The Modified Data\n";
	cin >> answer;
	if (answer == 'y' || answer == 'Y') {

	writeNewDataToFile(Clients);
	}
	else {
		return;
	}





}

void findClientDataFunc() {
	char answer ;
	string accountNumber;
	stClientsData client;
	cout << "enter The Account Number That you want to SearchOnIt\n";
	cin >> accountNumber;


	if (!checkIfExist(accountNumber)) {
		cout << "Sorry Sir This Account Number Doesn't Exist \n ";
		cout << "Do You Want To Continue And Write ANother account number ? Y | N\n";
		cin >> answer;
		if (answer == 'n' || answer == 'N') {
			return;
		}
		else {
			findClientDataFunc();
		}
	}
	else {

		cout << "It's Exist Sir\n";
		cout << "You Want Me To Bring A Data\n";
		cin >> answer;
		if (answer == 'n' || answer == 'N') {
			return;
		}
		else {
			client = accessSpecificClient(accountNumber);
		}
	}

	// Print client Data
		cout << "Account Number  : " << client.accountNumber << " \n";
		cout << "Pin Code        : " << client.pincode<< " \n";
		cout << "Name            : " << client.name<< " \n";
		cout << "Phone           : " << client.phone<< " \n";
		cout << "Account Balance : " << client.accountBalance<< " \n";

		// Check If You Want To Search For Another Account
		cout << "Do You Want To Search On Another Account \n";
		cin.ignore();
		cin >> answer;
		if (answer == 'y' || answer == 'Y') {
			findClientDataFunc();
		}
		else {
			return;
		}
}


void depositeAction(int amountOfMoney, string accountNumber) {
	fstream file;
	vector<stClientsData> clients;
	string line;
	file.open("clients.txt", ios::in);
	if (file.is_open()) {
		
		while (getline(file, line))
		{
			if (line.length() != 0) {
				clients.push_back(convertLineToRecord(line));
			}
		}



		file.close();
	}

	for(stClientsData &client: clients){

		if (client.accountNumber == accountNumber) {
			client.accountBalance = to_string((stoi(client.accountBalance) + amountOfMoney ));
			
		}

	}
	writeNewDataToFile(clients);

}
void withdrawAction(int amountOfMoney, string accountNumber){

	fstream file;
	vector<stClientsData> clients;
	string line;
	file.open("clients.txt", ios::in);
	if (file.is_open()) {

		while (getline(file, line))
		{
			if (line.length() != 0) {
				clients.push_back(convertLineToRecord(line));
			}
		}



		file.close();
	}

	for (stClientsData& client : clients) {

		if (client.accountNumber == accountNumber) {
			if (stoi(client.accountBalance) < amountOfMoney) {
				cout << "Sorrt Sir There Is A problem in the account\n";
				return;
			}
			else {

			client.accountBalance = to_string((stoi(client.accountBalance) - amountOfMoney));
			}

		}

	}
	writeNewDataToFile(clients);


}


void depositeFun() {
	string accountNumber;
	char answer;
	int amountOfMoney;
	cout << "Enter The Account Number That YOu Want To Deposite \n";
	
	cin >> accountNumber;
	if (!checkIfExist(accountNumber)) {
		cin.ignore();
		cout << "This Account Number doensn't exist\n";
		cout << "Do You Want To Continue And Write Another Account Number\n";
		cin >> answer;
		if (answer == 'y' || answer == 'Y') {
			depositeFun();
		}
		else {
			return;
		}
	}
	else {
		system("cls");
		cout << "It's Exist Sir\n";
		cout << "Enter The Value That You Want To Deposite";
		cin >> amountOfMoney;
		system("cls");
		cout << "Do You Want To Accept This transaction\n";
		cin >> answer;
		if (answer == 'y' || answer == 'Y') {
			depositeAction(amountOfMoney, accountNumber);
			cout << "Successful Transaction\n";
		}
		
	}
	
}


void withdrawFun() {
	string accountNumber;
	char answer;
	int amountOfMoney;
	cout << "Enter The Account Number That YOu Want To Withdraw \n";

	cin >> accountNumber;
	if (!checkIfExist(accountNumber)) {
		cin.ignore();
		cout << "This Account Number doensn't exist\n";
		cout << "Do You Want To Continue And Write Another Account Number\n";
		cin >> answer;
		if (answer == 'y' || answer == 'Y') {
			depositeFun();
		}
		else {
			return;
		}
	}
	else {
		system("cls");
		cout << "It's Exist Sir\n";
		cout << "Enter The Value That You Want To WithdrawFromIt";
		cin >> amountOfMoney;
		system("cls");
		cout << "Do You Want To Accept This transaction\n";
		cin >> answer;
		if (answer == 'y' || answer == 'Y') {
			withdrawAction(amountOfMoney, accountNumber);
			cout << "Successful Transaction\n";
		}

	}

}

void balance() {
	vector<stClientsData> clients;
	fstream file;
	string line;
	file.open("clients.txt", ios::in);
	if (file.is_open()) {

		while (getline(file, line))
		{
			if (line.length() != 0) {

			clients.push_back(convertLineToRecord(line));
			}
		}

		file.close();
	}

	cout << "---------------------------------------------------------------------\n";
	cout << "-----------------------------Clients Balancies-----------------------\n";
	cout << "---------------------------------------------------------------------\n";
	cout << left<< setw(25) << "Name : " << setw(15) << "account Number" << setw(15) << "account balance" << "\n";



	for (stClientsData& client : clients) {
		cout << left << "|" << setw(25)  << client.name << "|" <<  setw(15) << client.accountNumber << "|" << setw(15) << client.accountBalance << "\n";
	}
}




int showTransactionMenu() {
	int number;
	cout << "=============================================\n";
	cout << "        [1] Deposite.                        \n";
	cout << "        [2] Withdraw.                        \n";
	cout << "        [3] Total Balancies.                 \n";
	cout << "        [4] Exit.       				      \n";
	cout << "=============================================\n";
	cout << "Choose The Action That you want to do... ^-^\n";
	cin >> number;
	return number;
}




void transactionsMenu(stUserData userData) {

	int numberOfAction = showTransactionMenu();
	switch ((enTransactions)numberOfAction)
	{
	case (enTransactions::deposite): {
		system("cls");
		depositeFun();
		cout << "Press Any Key To Back To The Previous Menu\n";

		system("pause>0");
		system("cls");
		transactionsMenu(userData);
	}

	case (enTransactions::withdraw): {
		system("cls");
		withdrawFun();
		cout << "Press Any Key To Back To The Previous Menu\n";
		system("cls");
		system("pause>0");
		transactionsMenu(userData);
	}
	case (enTransactions::totalBalancies): {
		system("cls");
		balance();
		cout << "Press Any Key To Back To The Previous Menu\n";
    	system("cls");
		system("pause>0");
		transactionsMenu(userData);
	}
	case (enTransactions::ExitTransaction): {
		system("cls");
		mainMenu(userData);
	}
	}



}


stUserData convertLineToStructureUser(string line){
	stUserData userData;
	vector<string> splittedData = splitString(line);
	userData.name = splittedData.at(0);
	userData.password = splittedData.at(1);
	userData.permission = stoi(splittedData.at(2));

	return userData;
}

int showManageUsersScreen() {
	cout << "========================================================\n";
	cout << "        [1] List Users                                  \n";
	cout << "        [2] Add New User                                \n";
	cout << "        [3] Delete Users                                \n";
	cout << "        [4] Update Users                                \n";
	cout << "        [5] Find Users                                  \n";
	cout << "        [6] Main Menu                                   \n";
	cout << "========================================================\n";
	int choose = readNumber("Choose What Do You Want To Do? [1 to 6 ]");
	return choose;
}

void showUsersList(vector<stUserData> usersData){
	cout << "----------------------------------------------------------\n";
	cout << left << setw(16) << "User Name" << setw(16) << "password" << setw(12) << "permissions\n"; 
	cout << "----------------------------------------------------------\n";
	for (stUserData& user : usersData) {
		cout << left << setw(16) << user.name << setw(16) << user.password << setw(12) << user.permission <<"\n";
	cout << "----------------------------------------------------------\n";
	}


}

void listUsersFunc() {
	fstream file;
	vector<stUserData> usersData;
	file.open("Users.txt", ios::in);
	string line = "";
	if (file.is_open()) {

		while (getline(file, line) ) {
			usersData.push_back(convertLineToStructureUser(line));
		}


		file.close();
	}

	showUsersList(usersData);
}

bool isUserExist(string username) {
	fstream file;
	stUserData user;
	file.open("Users.txt", ios::in);
	string line = "";
	if (file.is_open()) {

		while (getline(file, line)) {
			user = convertLineToStructureUser(line);
			if (user.name == username) {
				return true;
			}
		}


		file.close();
	}
	return false;
}


void addingPermissionToUser(signed int &permission) {
	char answer = 'n';
	permission = 0;
	cout << "Answer Y/y For Yes And N/n For No\n";
	cout << "Do You Want To Give Him/Her Full Access?  ";
	cin >> answer;
	if (answer == 'Y' || answer == 'y') {
		permission = -1;
	}
	else {
		cout << "Do You Want To Give Access To: \n ";
		cout << "Show User List: ";
		cin >> answer;
		if (answer == 'y' || answer == 'Y') {
			permission |= 1;
		}
		cout << "Add User : ";
		cin >> answer;
		if (answer == 'y' || answer == 'Y') {
			permission |= 2;
		}
		cout << "Delete User: ";
		cin >> answer;
		if (answer == 'y' || answer == 'Y') {
			permission |= 4;
		}
		cout << "update User: ";
		cin >> answer;
		if (answer == 'y' || answer == 'Y') {
			permission |= 8;
		}
		cout << "Find User: ";
		cin >> answer;
		if (answer == 'y' || answer == 'Y') {
			permission |= 16;
		}
	}



}

stUserData bringSpecificUserData(string username) {
	vector<stUserData> users;
	string line;
	fstream file;
	file.open("Users.txt", ios::in);
	if (file.is_open()) {
		while (getline(file, line)) {
			users.push_back(convertLineToStructureUser(line));
		}

		file.close();
	}

	for (stUserData& user : users) {
		if (user.name == username) {
			return user;
		}
	}
}

void addNewUserFunc() {
	cout << "--------------------------------------\n";
	cout << "         Add New User Screen          \n";
	cout << "--------------------------------------\n";
	cout << "Enter the name of user that you want to add: " ;
	stUserData user;
	cin.ignore();
	getline(cin, user.name);
	if (isUserExist(user.name)) {
		cout << " Sorry Sir It's Exist We Can't Add It\n";
	}
	else {
		cout << "Enter The Password: ";
		getline(cin, user.password);
		addingPermissionToUser(user.permission);
	//convert Structre of The user to line and append it to file
		fstream file;
		file.open("Users.txt", ios::app);
		if (file.is_open()) {
			file << "\n" << user.name + "#//#" + user.password + "#//#" + to_string(user.permission);
			file.close();
		}
	}

}
void deleteUserFromTheSystem() {
	system("cls");
	cout << "--------------------------------------\n";
	cout << "         deletaion User Screen          \n";
	cout << "--------------------------------------\n";
	cout << "Enter The name of user That you want to remove\n";
	string username;
	char answer = 'y';
	cin.ignore();
	cin >> username;
	// CHECK EXISTING 
	if (isUserExist(username)) {
		
	// Bring The UserData
	stUserData user =	bringSpecificUserData(username);
	// Display The User;
	
	cout << "----------------------------------------------------------\n";
	cout << left << setw(16) << "User Name" << setw(16) << "password" << setw(12) << "permissions\n";
	cout << "----------------------------------------------------------\n";
	cout << left << setw(16) << user.name << setw(16) << user.password << setw(12) << user.permission << "\n";
	cout << "----------------------------------------------------------\n";

	// Ensure From Deleting Operation
	cout << "Are You Sure From This Deletation? ";
	cin >> answer;
	if (answer == 'y' || answer == 'Y') {
		// Actually Deleting oPERATION
		vector<stUserData> users;
		string line;
		fstream file;
		file.open("Users.txt", ios::in);
		if (file.is_open()) {
			while (getline(file, line)) {
				users.push_back(convertLineToStructureUser(line));
			}

			file.close();
		}
		for (auto it = users.begin(); it != users.end();) {

			if (it -> name == username) {
				it = users.erase(it);
			}
			else {
				it++;
			}
		}
		



		//  Add The Changes To File;
		file.open("Users.txt", ios::out);
		if (file.is_open()) {
			for (stUserData& user : users) {
				file << (convertUserStructureToALine(user))  << "\n";
			}
			file.close();
		}
	}
	else {
		return;
	}

	}
	else {
		system("cls");
		cout << "sorry Sir We Couldn't found this user\n";
		cout << "Do You Want To Try To Delete Another User? (Y/y | N/n)";
		cin >> answer;
		if (answer == 'y' || answer == 'Y') {
			deleteUserFromTheSystem();
		}
		else {
			return;
		}
	}
}
void updateUserData() {
	cout << "--------------------------------------\n";
	cout << "         updating User Screen          \n";
	cout << "--------------------------------------\n";
	cout << "Enter The username That You want to update\n";
	cin.ignore();
	stUserData user;
	getline(cin, user.name);

	if (isUserExist(user.name)) {
		cout << "Enter The Password: ";
		getline(cin, user.password);
		addingPermissionToUser(user.permission);


		// update The User in the File	
		vector<stUserData> users;
		fstream file;
		string line = "";
		file.open("Users.txt", ios::in );
		if (file.is_open()) {
			// load users

			while (getline(file, line)) {
				users.push_back(convertLineToStructureUser(line));
			}

			// update user Value
			for (stUserData& user_ : users) {
				if (user_.name == user.name) {
					user_.password = user.password;
					user_.permission = user.permission;
				}

			}





			file.close();
		}
		file.open("Users.txt", ios::out | ios::trunc);
		if (file.is_open()) {
			for (stUserData& user_ : users) {
				file << user_.name + "#//#" + user_.password + "#//#" + to_string(user_.permission) << "\n";
			}
			file.close();

		}
	}
	else {
		cout << "Sorry Sir This Doesn't Exist\n";
	}
}
void findUserInfo() {
	cout << "--------------------------------------\n";
	cout << "         FINDING  User Screen          \n";
	cout << "--------------------------------------\n";
		cout << "ENter The User That YOu want to search On It\n";
		string username;
		cin >> username;
		if (isUserExist(username)) {
			system("cls");

			stUserData user = bringSpecificUserData(username);
			cout << "Username: " << user.name << "\n";
			cout << "Password: " << user.password << "\n";
			cout << "Permission: " << user.permission << "\n";
		}
		else {
			system("cls");
			cout << "Sorry Sir This User Doesn't Exist\n";
		}
}
bool isYouHaveThisAccess(stUserData userData, enManageUsers choice){

	if (userData.permission == -1) {
		return true;
	}
	if (((userData.permission >> (int(choice) -1))  & 1 )== 1) {
	return 	true;
	}
	return false;

}
void manageUserFunc(stUserData userData) {
	short choose = showManageUsersScreen();
	switch (choose) {
		case (enManageUsers::listUsers):{
			system("cls");
			if (isYouHaveThisAccess(userData, enManageUsers::listUsers)) {

			listUsersFunc();
			}
			else {
				system("cls");

				cout << "Access Denid I can't read The Data\n";
				cout << ("Press Any Key To Go Back To The Manage User Menu ...");
				system("pause > 0");
				system("cls");
				manageUserFunc(userData);
			}
			cout << " Press Any Key To back To Manage Users Screen\n";
			system("pause > 0");
			system("cls");

			manageUserFunc(userData);
		}
		case (enManageUsers::addNewUser): {
			system("cls");
			if (isYouHaveThisAccess(userData, enManageUsers::addNewUser)) {
			addNewUserFunc();
			}
			else {
				system("cls");
				cout << "Access Denid I can't read The Data\n";
				cout << ("Press Any Key To Go Back To The Manage User Menu ...");
				system("pause > 0");
				system("cls");

				manageUserFunc(userData);
			}
			cout << " Press Any Key To back To Manage Users Screen\n";
			system("pause > 0");
			system("cls");
			manageUserFunc(userData);
		}
		case (enManageUsers::deleteUser): {
			system("cls");
			if (isYouHaveThisAccess(userData, enManageUsers::deleteUser)) {
				deleteUserFromTheSystem();
			}
			else {
				system("cls");
				cout << "Access Denid I can't read The Data\n";
				cout << ("Press Any Key To Go Back To The Manage User Menu ...");
				system("pause > 0");
				system("cls");

				manageUserFunc(userData);
			}
			cout << " Press Any Key To back To Manage Users Screen\n";
			system("pause > 0");
			system("cls");
			manageUserFunc(userData);
		}
		case (enManageUsers::updateUser): {
			system("cls");
			if (isYouHaveThisAccess(userData, enManageUsers::updateUser)) {
				updateUserData();
			}
			else {
				system("cls");
				cout << "Access Denid I can't read The Data\n";
				cout << ("Press Any Key To Go Back To The Manage User Menu ...");
				system("pause > 0");
				system("cls");

				manageUserFunc(userData);
			}
			cout << " Press Any Key To back To Manage Users Screen\n";
			system("pause > 0");
			system("cls");
			manageUserFunc(userData);
		}
		case (enManageUsers::findUser): {
			system("cls");
			if (isYouHaveThisAccess(userData, enManageUsers::findUser)) {
				findUserInfo();
			}
			else {
				system("cls");
				cout << "Access Denid I can't read The Data\n";
				cout << ("Press Any Key To Go Back To The Manage User Menu ...");
				system("pause > 0");
				system("cls");

				manageUserFunc(userData);
			}
			cout << " Press Any Key To back To Manage Users Screen\n";
			system("pause > 0");
			system("cls");
			manageUserFunc(userData);
		}
		case (enManageUsers::mainMenuBack): {
			system("cls");
			mainMenu(userData);
		}
	}
}
void loginScreen();

void mainMenu(stUserData userData) {

	cout << "---------------------------------------------\n";
	cout << "                Main Menu Screen             \n";
	cout << "---------------------------------------------\n";
	cout << "        [1] Show Client List.                \n";
	cout << "        [2] Add New Client.                  \n";
	cout << "        [3] Delete Client.                   \n";
	cout << "        [4] Update client Info.              \n";
	cout << "        [5] Find Client.                     \n";
	cout << "        [6] Transactions.				      \n";
	cout << "        [7] Manage Users.				      \n";
	cout << "        [8] Logout.    					  \n";
	cout << "=============================================\n";
	int number = readNumber("Choose What do you want to do? [1 : 6] ? ");
	cin.ignore();
	switch (number)
	{

	case (enChoices::showClientList): {
		system("cls");

		showClientListFun();

		cout << ("Press Any Key To Go Back To The Main Menu ...");
		system("pause > 0");
		system("cls");
		mainMenu( userData);
	}
	case (enChoices::addNewClient): {
		system("cls");

			addNewClientFun();


		cout << ("Press Any Key To Go Back To The Main Menu ...");
		system("pause > 0");
		system("cls");
		mainMenu( userData);
	}
	case (enChoices::deleteClient): {
		system("cls");

		deleteClientFun();
	
		cout << ("Press Any Key To Go Back To The Main Menu ...");
		system("pause > 0");
		system("cls");
		mainMenu( userData);
	}
	case (enChoices::updateClientInfo): {
		system("cls");

			updateClientInfoFun();


		cout << ("Press Any Key To Go Back To The Main Menu ...");
		system("pause > 0");
		system("cls");
		mainMenu( userData);
	}
	case (enChoices::findClient): {
		system("cls");


		findClientDataFunc();
	

		cout << ("Press Any Key To Go Back To The Main Menu ...");
		system("pause > 0");
		system("cls");
		mainMenu( userData);
	}
	case (enChoices::transactions): {
		system("cls");

		transactionsMenu(userData);

		cout << ("Press Any Key To Go Back To The Main Menu ...");
		system("pause > 0");
		system("cls");
		mainMenu( userData);
	}
	case (enChoices::manageUsers): {
		system("cls");

		manageUserFunc(userData);

		cout << ("Press Any Key To Go Back To The Main Menu ...");
		system("pause > 0");
		system("cls");
		mainMenu( userData);
	}
	case (enChoices::Exit): {
		system("cls");
		loginScreen();
		break;
	}
	}


}

struct returendUserPermissionAndValOfCheckUserExistence {
	bool Yes;
	signed int permission;
};



returendUserPermissionAndValOfCheckUserExistence checkUserExistence(string username, string password) {
	fstream file;
	vector<stUserData> users;

	string line;
	file.open("Users.txt", ios::in);
	if (file.is_open()) {
		while (getline(file, line)) {
			users.push_back(convertLineToStructureUser(line));
		}
	}
	// Validation
	for (stUserData user : users) {
		if (user.name == username && user.password == password) {
			return { true, user.permission };
		}
	}
	return{ false , 0 };
}

void loginScreen(){
	stUserData userData;
	cout << "------------------------------------------\n";
	cout << "                 login screen             \n";
	cout << "------------------------------------------\n";
	cout << "Enter The Username: ";
	cin >> userData.name;

	cout << "Enter The Password: ";

	cin >> userData.password;


	auto resultOfCheckingExistence = (checkUserExistence(userData.name, userData.password));
	if (resultOfCheckingExistence.Yes) {
		userData.permission = resultOfCheckingExistence.permission;
		system("cls");
		mainMenu(userData);
	}
	else {
		system("cls");
		cout << "Invalid userName Or Password\n";
		loginScreen();
	}


}
int main(){
	loginScreen();

}
