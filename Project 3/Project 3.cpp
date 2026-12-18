#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
using namespace std;

const string ClientsFileName = "Clients.txt";

struct sClient
{
	string AccountNumber;
	string PinCode;
	string Name;
	string Phone;
	double AccountBalance;
	bool MarkForDelete = false;

};

string ReadClientAccountNumber(); // تصريح مسبق لأنها مستدعاة قبل تعريفها
void PrintClientCard(sClient Client);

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
		S1.erase(0, pos + Delim.length());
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
	Client.AccountBalance = stod(vClientData[4]); //cast string to double
	return Client;
}

vector <sClient> LoadCleintsDataFromFile(string FileName)
{
	vector <sClient> vClients;
	fstream MyFile;
	MyFile.open(FileName, ios::in); //read Mode
	if (MyFile.is_open())
	{
		string Line;
		sClient Client;
		while (getline(MyFile, Line))
		{
			if (Line != "")
			{
				Client = ConvertLinetoRecord(Line);
				vClients.push_back(Client);
			}
		}
		MyFile.close();
	}
	return vClients;
}

bool SearchClint(vector <sClient> vClients, sClient& Result, string AccountNumber)
{


	for (sClient& Client : vClients)
	{
		if (Client.AccountNumber == AccountNumber)
		{
			Result = Client;
			return true;
		}
	}
	return false;
}

sClient ReadNewClient(vector <sClient> vClients, sClient Result, string AccountNumber)
{
	sClient Client;
	AccountNumber = ReadClientAccountNumber();

	while (SearchClint(vClients, Result, AccountNumber))
	{
		cout << "\nClient With [" << AccountNumber << "] already Exist, Enter another Account Number? ";
		cin >> AccountNumber;
	}

	Client.AccountNumber = AccountNumber;

	cout << "Enter PinCode? ";
	getline(cin >> ws, Client.PinCode);
	cout << "Enter Name? ";
	getline(cin, Client.Name);
	cout << "Enter Phone? ";
	getline(cin, Client.Phone);
	cout << "Enter AccountBalance? ";
	cin >> Client.AccountBalance;
	return Client;
}
sClient ChangeClientRecord(string AccountNumber,sClient &Result)
{
	Result.AccountNumber = AccountNumber;
	cout << "\n\nEnter PinCode? ";
	getline(cin >> ws, Result.PinCode);
	cout << "Enter Name? ";
	getline(cin, Result.Name);
	cout << "Enter Phone? ";
	getline(cin, Result.Phone);
	cout << "Enter AccountBalance? ";
	cin >> Result.AccountBalance;
	return Result;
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

void AddDataLineToFile(string FileName, string stDataLine)
{
	fstream MyFile;
	MyFile.open(FileName, ios::out | ios::app);
	if (MyFile.is_open())
	{
		MyFile << stDataLine << endl;
		MyFile.close();
	}
}

void AddNewClient(vector <sClient>& vClients, sClient Result, string AccountNumber)
{
	sClient Client;
	Client = ReadNewClient(vClients, Result, AccountNumber);
	vClients.push_back(Client);
	AddDataLineToFile(ClientsFileName, ConvertRecordToLine(Client));
}

void AddClients(vector <sClient>& vClients, sClient Result, string& AccountNumber)
{
	char AddMore = 'Y';
	do
	{
		cout << "Adding New Client:\n\n";
		AddNewClient(vClients, Result, AccountNumber);
		cout << "\nClient Added Successfully, do you want to add more clients ? Y / N ? ";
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

int ReadNumberinRange(int From, int To)
{
	int Number = 0;
	do
	{
		cout << "Choose What Do You Want To Do. ..[" << From << " to " << To << "]?" << endl;
		cin >> Number;
	} while (Number < From || Number > To);

	return Number;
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
vector <sClient> SaveCleintsDataToFile(string FileName, vector	<sClient> vClients)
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
				//we only write records that are not marked fordelete.
				DataLine = ConvertRecordToLine(C);
				MyFile << DataLine << endl;
			}
		}
		MyFile.close();
	}
	return vClients;

}

bool DeleteClientByAccountNumber(vector <sClient> &vClients, sClient& Result, string& AccountNumber)
{
	AccountNumber = ReadClientAccountNumber();

	char Answer = 'n';
	if (SearchClint(vClients, Result, AccountNumber))
	{
		PrintClientCard(Result);
		cout << "\n\nAre you sure you want delete this client? y/n ? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{
			MarkClientForDeleteByAccountNumber(AccountNumber,
				vClients);
			SaveCleintsDataToFile(ClientsFileName, vClients);
			//Refresh Clients
			vClients = LoadCleintsDataFromFile(ClientsFileName);
			cout << "\n\nClient Deleted Successfully.";
			return true;
		}
	}
	else
	{
		cout << "\nClient with Account Number (" << AccountNumber
			<< ") is Not Found!";
		return false;
	}
}
bool UpdateClientByAccountNumber(vector <sClient>& vClients, sClient& Result, string& AccountNumber)
{


	AccountNumber = ReadClientAccountNumber();

	
	char Answer = 'n';
	if (SearchClint(vClients, Result, AccountNumber))
	{
		PrintClientCard(Result);
		cout << "\n\nAre you sure you want update this client? y/n		? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{
			for (sClient& C : vClients)
			{
				if (C.AccountNumber == AccountNumber)
				{
					C = ChangeClientRecord(AccountNumber,Result);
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
		cout << "\nClient with Account Number (" << AccountNumber
			<< ") is Not Found!";
		return false;
	}
}
void ChoseWhatDoYouWant(vector <sClient>& vClients, sClient Result, string AccountNumber);
void AddNewClientPage()
{
	cout << "_______________________________________________________";
	cout << "\n_______________________________________________________\n";
	cout << "\t\t" << setw(10) << "Add New Client" << "\t\t\t\t\t\t\n";
	cout << "\n_______________________________________________________";
	cout << "\n_______________________________________________________\n";

}
void ExitPage()
{
	cout << "_______________________________________________________";
	cout << "\n_______________________________________________________\n";
	cout << "\t\t" << setw(10) << "Program end. . . ." << "\t\t\t\t\t\t\n";
	cout << "\n_______________________________________________________";
	cout << "\n_______________________________________________________\n";

}

void FindClientPage()
{
	cout << "_______________________________________________________";
	cout << "\n_______________________________________________________\n";
	cout << "\t\t" << setw(10) << "Find Client" << "\t\t\t\t\t\t\n";
	cout << "\n_______________________________________________________";
	cout << "\n_______________________________________________________\n";

}
void UpdateClientPage()
{
	cout << "_______________________________________________________";
	cout << "\n_______________________________________________________\n";
	cout << "\t\t" << setw(10) << "Update Client" << "\t\t\t\t\t\t\n";
	cout << "\n_______________________________________________________";
	cout << "\n_______________________________________________________\n";

}



void DeletAccountPage()
{
	cout << "_______________________________________________________";
	cout << "\n_______________________________________________________\n";
	cout << "\t\t" << setw(10) << "Delet Account" << "\t\t\t\t\t\t\n";
	cout << "\n_______________________________________________________";
	cout << "\n_______________________________________________________\n";

}
void PrintClientRecord(sClient Client)
{
	cout << "| " << setw(15) << left << Client.AccountNumber;
	cout << "| " << setw(10) << left << Client.PinCode;
	cout << "| " << setw(40) << left << Client.Name;
	cout << "| " << setw(12) << left << Client.Phone;
	cout << "| " << setw(12) << left << Client.AccountBalance;
}
void PrintClintDataIfFound(vector <sClient> vClients, sClient Result, string AccountNumber)
{
AccountNumber=ReadClientAccountNumber();
	if (SearchClint(vClients, Result, AccountNumber) == true)
	{

		cout << "\n\n";
		cout << "\n_______________________________________________________\n";

		cout << "\nThe following are the client details:\n";
		cout << "\n_______________________________________________________\n";

		cout << "\nAccout Number: " << Result.AccountNumber;
		cout << "\nPin Code : " << Result.PinCode;
		cout << "\nName : " << Result.Name;
		cout << "\nPhone : " << Result.Phone;
		cout << "\nAccount Balance: " << Result.AccountBalance;
		cout << "\n_______________________________________________________\n";

		cout << endl;
	}
	else
	{

		cout << "\n\n";

		cout << "Client With Account Numbe ( " << AccountNumber << " ) Not Found" << endl;


	}
}


void PrintAllClientsData(vector <sClient> vClients)
{
	cout << "\n\t\t\t\t\tClient List (" << vClients.size() << ")Client(s).";
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;
	cout << "| " << left << setw(15) << "Accout Number";
	cout << "| " << left << setw(10) << "Pin Code";
	cout << "| " << left << setw(40) << "Client Name";
	cout << "| " << left << setw(12) << "Phone";
	cout << "| " << left << setw(12) << "Balance";
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;
	for (sClient Client : vClients)
	{
		PrintClientRecord(Client);
		cout << endl;
	}
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;
}

void PrintMainMenu()
{
	cout << "_______________________________________________________";
	cout << "\n_______________________________________________________\n";
	cout << "\t\t" << setw(10) << "Main Menu Screen" << "\t\t\t\t\t\t\n";
	cout << "\n_______________________________________________________";
	cout << "\n_______________________________________________________\n";
	cout << "\t\t" << setw(15) << "[1]Show Clients List." << "\t\t\t\n";
	cout << "\t\t" << setw(15) << "[2]Add New Client." << "\t\t\t\n";
	cout << "\t\t" << setw(15) << "[3]Delet Client." << "\t\t\t\n";
	cout << "\t\t" << setw(15) << "[4]Update Client Info." << "\t\t\t\n";
	cout << "\t\t" << setw(15) << "[5]Find Client." << "\t\t\t\n";
	cout << "\t\t" << setw(8) << "[6]Exit." << "\t\t\t\n";
	cout << "\n_______________________________________________________";
	cout << "\n_______________________________________________________\n";
}


void GoBackToMeniu(vector <sClient>& vClients, sClient Result, string AccountNumber)
{
	cout << "Press Any Key To Go Back Menu. . . " << endl;
	system("pause>nul");
	system("cls");
	ChoseWhatDoYouWant(vClients, Result, AccountNumber);
}
void PrintClientCard(sClient Client)
{
	cout << "\n_______________________________________________________\n";

	cout << "\nThe following are the client details:\n";
	cout << "\n_______________________________________________________\n";

	cout << "\nAccout Number: " << Client.AccountNumber;
	cout << "\nPin Code : " << Client.PinCode;
	cout << "\nName : " << Client.Name;
	cout << "\nPhone : " << Client.Phone;
	cout << "\nAccount Balance: " << Client.AccountBalance;
	cout << "\n_______________________________________________________\n";

}

void ChoseWhatDoYouWant(vector <sClient>& vClients, sClient Result, string AccountNumber)
{
	PrintMainMenu();
	int Choice = ReadNumberinRange(1, 6);

	switch (Choice)
	{
	case 1:
		system("cls");
		PrintAllClientsData(vClients);
		GoBackToMeniu(vClients, Result, AccountNumber);
		break;

	case 2:
		system("cls");
		AddNewClientPage();
		AddClients(vClients, Result, AccountNumber);
		GoBackToMeniu(vClients, Result, AccountNumber);
		break;

	case 3:
		system("cls");
		DeletAccountPage();
		DeleteClientByAccountNumber(vClients,Result,AccountNumber);
		GoBackToMeniu(vClients, Result, AccountNumber);
		break;

	case 4:
		system("cls");
		UpdateClientPage();
		UpdateClientByAccountNumber(vClients,Result,AccountNumber);
		GoBackToMeniu(vClients, Result, AccountNumber);
		break;

	case 5:
		system("cls");
		FindClientPage();
		PrintClintDataIfFound(vClients, Result, AccountNumber);
		GoBackToMeniu(vClients, Result, AccountNumber);
		break;

	case 6:
		 ExitPage();

		break;
	}
}

int main()
{
	vector <sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);
	string AccountNumber;
	sClient Result;

	ChoseWhatDoYouWant(vClients, Result, AccountNumber);

	system("pause>0");
	return 0;
}