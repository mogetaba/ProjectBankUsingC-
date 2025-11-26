#ifndef MYLIBRARY_H_INCLUDED
#define MYLIBRARY_H_INCLUDED

#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <fstream>
#include <termios.h>
#include <unistd.h>



using namespace std ;


const string ClientFilePathName = "Clients.txt" ;


struct stAccountBank
{
	string AccountNumber ;
	string PinCode ;
	string Name ;
	string Phone ;
	double AccountBalance ;
	bool MarkForDelete = false ;
	bool MarkForUpdate = false ;
};


void PrintItems( stAccountBank Client )
 	{
 		cout << "\n\n===========================\n" ;
 		cout << "Card Clinet : \n" ;
 		cout << "===========================\n" ;

 		cout << "Account Number  : " << Client.AccountNumber << "\n";     
 		cout << "Pin Code        : " << Client.PinCode << "\n";     
 		cout << "Name            : " << Client.Name << "\n";     
 		cout << "Phone           : " << Client.Phone << "\n";     
 		cout << "Account Balance : " << Client.AccountBalance << "\n";

 		cout << "==========================\n" ;
 	}

void PrintItemsInStructure( stAccountBank Client )
 {
 	cout << "| " << setw(15) << left << Client.AccountNumber;     
 	cout << "| " << setw(10) << left << Client.PinCode;     
 	cout << "| " << setw(22) << left << Client.Name;     
 	cout << "| " << setw(12) << left << Client.Phone;     
 	cout << "| " << setw(12) << left << Client.AccountBalance;
 }

vector <string> vSplitVector ( string S1 , string delim = " " )
 	{
 		int pos = 0 ;
 		string sWord ;

 		vector <string> vSplit ;

 		while( (pos = S1.find(delim)) != std::string::npos )
 		{
 			sWord = S1.substr(0 , pos) ;

 			if ( sWord != "" )
			{
 				vSplit.push_back(sWord) ;
 			}

 			S1.erase(0 , pos + delim.length() ) ;
 		}


 		if ( S1 != "" )
 		{
 			vSplit.push_back(S1) ;
 		}	

 	
 		return vSplit ;
 	
 	}

stAccountBank FillStructureFromString ( string S1 , string delim = "#//#" )
 	{
 		stAccountBank stClinet ;

 		vector <string> vSplit = vSplitVector(S1 , delim) ;

 		stClinet.AccountNumber = vSplit[0] ;
 		stClinet.PinCode = vSplit[1] ;
 		stClinet.Name = vSplit[2] ;
 		stClinet.Phone = vSplit[3] ;
 		stClinet.AccountBalance = stod(vSplit[4]) ;

 		return stClinet ;
 	}

 	vector <stAccountBank> ReadFromFile( string FilePathName )
	{
		vector <stAccountBank> vClients ;
		
	

		fstream MyFile ;
		MyFile.open(FilePathName , ios::in) ;

		if (MyFile.is_open())
		{
			string Line ;
			stAccountBank Client ;

			while(getline(MyFile , Line))
			{
				Client = FillStructureFromString(Line) ;
				vClients.push_back(Client) ;
			}


			MyFile.close() ;
		}

		return vClients ;
	}

string ConvertRecordToLine(stAccountBank Client, string Seperator = "#//#") 
 { 
	string stClientRecord = "";     
	stClientRecord += Client.AccountNumber + Seperator;     
	stClientRecord += Client.PinCode + Seperator;     
	stClientRecord += Client.Name + Seperator;     
	stClientRecord += Client.Phone + Seperator;     
	stClientRecord += to_string(Client.AccountBalance); 

	return stClientRecord; 	
 }

string FillStringFromStructure( stAccountBank &AccountBank , string Spereator = "#//#" )
 {
 	string S1 = "" ;
  	S1 += AccountBank.AccountNumber + Spereator ; 
  	S1 += AccountBank.PinCode + Spereator ; 
  	S1 += AccountBank.Name + Spereator ; 
  	S1 += AccountBank.Phone + Spereator ; 
  	S1 += to_string(AccountBank.AccountBalance) ;

  	return S1 ;
 }

void FillFileFromString( string FilePathName , string Line )
	{
		fstream MyFile ;
		MyFile.open(FilePathName , ios::app ) ;

		if ( MyFile.is_open() )
		{
			MyFile << Line << endl ;

			MyFile.close() ;
		}
	}

bool SearcheClient(string NumberClient , stAccountBank &Client , vector <stAccountBank> &vClients )
 {

	for ( stAccountBank &Clien : vClients )
	{
		if ( Clien.AccountNumber == NumberClient )
		{
			Client = Clien ;
			return true ;
		}
	}


	return false ;
 }


void ClearScreen()
 {
    system("clear");
 }


char getche() {
    char buf = 0;
    struct termios old = {0};
    if (tcgetattr(0, &old) < 0)
        perror("tcsetattr()");
    old.c_lflag &= ~ICANON;
    old.c_lflag |= ECHO;
    old.c_cc[VMIN] = 1;
    old.c_cc[VTIME] = 0;
    if (tcsetattr(0, TCSANOW, &old) < 0)
        perror("tcsetattr ICANON");
    if (read(0, &buf, 1) < 0)
        perror("read()");
    old.c_lflag |= ICANON;
    old.c_lflag |= ECHO;
    if (tcsetattr(0, TCSADRAIN, &old) < 0)
        perror("tcsetattr ~ICANON");
    return buf;
}


void AnyKyesToMainMenue( string Message )
 {
 	 
 	cout << Message ;
 	getche();
 	ClearScreen() ;		

 }


string AccountNumberClient ()
 {
 	string NumberClient = "" ;

 	cout << "Enter Number Client : " ;
 	getline( cin >> ws , NumberClient) ;

 	return NumberClient ;
 }

namespace ShowClient 
 {



	void PrintAllClientsData ( vector <stAccountBank> vClients )
 	{
 		cout << "\n\t\t\t\t\tClient List (" << vClients.size() << ") Client(s).";     
 		cout << "\n_______________________________________________________";     
 		cout << "___________________________________\n" << endl;     
 		cout << "| " << left << setw(15) << "Accout Number";     
 		cout << "| " << left << setw(10) << "Pin Code";     
 		cout << "| " << left << setw(22) << "Client Name";     
 		cout << "| " << left << setw(12) << "Phone";     
 		cout << "| " << left << setw(12) << "Balance";     
 		cout << "\n_______________________________________________________";     
 		cout << "__________________________________\n" << endl;


 		for ( stAccountBank Client : vClients )
 		{
 			PrintItemsInStructure(Client) ;
 			cout << endl ;
 		}

 		cout << "_______________________________________________________";     
 		cout << "________________________\n" << endl;
 	}
 }


namespace Add
 {

 	bool checkAccounNumber( vector <stAccountBank> vClients , string NumberClient )
 	 {

 	 	for ( stAccountBank &C : vClients )
 	 	{
 	 		if (C.AccountNumber == NumberClient)
 	 		{
 	 			return true ;
 	 		}
 	 	}

 	 	return false ;

 	 }
 	

	stAccountBank ReadNewClient ()
 	{
 		stAccountBank AccountBank ;
 		vector <stAccountBank> vClients = ReadFromFile(ClientFilePathName) ;

 		cout << "Enter Account Number : " ;
 		getline(cin >> ws , AccountBank.AccountNumber) ;

 		while(checkAccounNumber(vClients , AccountBank.AccountNumber))
 		{
 			cout << "Error The Account Number is found , enter Account Number other : " ;
 			cin >> AccountBank.AccountNumber ;
 		}
 	
 		cout << "Enter Pin Code : " ;
 		getline(cin >> ws , AccountBank.PinCode) ;

 		cout << "Enter Name : " ;
 		getline(cin , AccountBank.Name) ;
 	
 		cout << "Enter Phone : " ;
 		getline(cin , AccountBank.Phone) ;


 		cout << "Enter Your Balance : " ;
 		cin >> AccountBank.AccountBalance;

 	
 		return AccountBank ;
 	}


	void AddNewClient()
 	{
 		ClearScreen() ;

 		cout << "\n---------------------\n" ;
 		cout << "   Add Data Client \n" ;
 		cout << "---------------------\n" ;

 		stAccountBank Client ;
 		Client = ReadNewClient() ;

 		FillFileFromString(ClientFilePathName , FillStringFromStructure(Client)) ;
 	}

 	void AgainAddOpereation()

 	 {
 	 	char Answer = 'Y' ;

 	 	while( toupper(Answer) == 'Y' )
 	 	{
 	 		AddNewClient() ;

 	 		cout << "Do you want add more Client ? [y/n] " ;
 	 		cin >> Answer ;

 	 		ClearScreen() ;
 	 	}

 	 	if (Answer != 'Y')
 	 	{
 	 		AnyKyesToMainMenue("Enter Any Kyes To Main Menue...\n") ;
 	 	}
 	 }
 }


namespace Delete 
{
	bool MarkToDelete(vector <stAccountBank> &vClients , string NumberClient)
 	{
 		for ( stAccountBank &C : vClients )

 		{
 			if (C.AccountNumber == NumberClient)
 			{
 				C.MarkForDelete = true ;
 				return true ;
 			}
 		}

 		return false ;
 	}

 	void SaveClientsDataInFile(vector <stAccountBank> &vClients)
 	{
 		fstream MyFile ;
 		MyFile.open(ClientFilePathName , ios::out) ;

 		if (MyFile.is_open())
 		{
 			string DataLine ;

 			for ( stAccountBank &C : vClients )

 			{
 				if (C.MarkForDelete == false)
 				{
 					DataLine = ConvertRecordToLine(C) ;
 					MyFile <<  DataLine << endl ;
 				}
 			}
 		}
 	}


 	bool AreYouHaveDelete( string NumberClient , stAccountBank Client , vector <stAccountBank> &vClients)
 	{
		char Delete = 'n' ;

		if (SearcheClient(NumberClient , Client , vClients))
		{
			PrintItems(Client) ;

			cout << "Are You have delete Client ? [Y/N] " ;
			cin >> Delete ;

			if (Delete == 'Y' || Delete == 'y')
			{
				MarkToDelete(vClients , NumberClient) ;
				SaveClientsDataInFile(vClients) ;

				vClients = ReadFromFile(ClientFilePathName) ;

				cout << "\nDelete Client done Successfully ! \n" << endl ;
				AnyKyesToMainMenue("Enter Any Kyes To Main Menue...\n") ;
				return true ;
			}
			
			
			AnyKyesToMainMenue("Enter Any Kyes To Main Menue...\n"); 
			
		}

		else 
		{
			cout << "The AccountNumber (" << NumberClient << ") isn't found ! \n";
			AnyKyesToMainMenue("Enter Any Kyes To Main Menue...\n") ;
			return false ;
		}
 	}

}


namespace Update 
{
	vector <stAccountBank> SaveDataClientsInFile( vector <stAccountBank> &vClients )
	{
		fstream MyFile ;
 		MyFile.open(ClientFilePathName , ios::out) ;

 		if (MyFile.is_open())
 		{
 			for( stAccountBank &C : vClients )

 			{
 				MyFile << ConvertRecordToLine(C) << endl ;
 			}

 			MyFile.close() ;
 		}

 		return vClients ;
	}

	bool MarkToUpdate(string NumberClient , vector <stAccountBank> &vClients)
 	{
 		for ( stAccountBank &C : vClients )

 		{
 			if (C.AccountNumber == NumberClient)
 			{
 				C.MarkForUpdate = true ;
 				return true ;
 			}
 		}

 		return false ;
 	}


 	void FillDataClientNew( stAccountBank &Client )
 	{

 		cout << "\n\nEnter PinCode : " ;
 		cin >> Client.PinCode ;

 		cout << "Enter Name : " ;
 		getline(cin >> ws , Client.Name) ;

 		cout << "Enter Phone : " ;
 		cin >> Client.Phone ;

 		cout << "Enter Account Balance : " ;
 		cin >> Client.AccountBalance ;
 	}


 	void UpdateClient(vector <stAccountBank> &vClients )
 	{
 		for (stAccountBank &C : vClients)
 		{
 			if (C.MarkForUpdate == true)
 			{
 				FillDataClientNew(C) ;
 				break ; 
 			}
 		}
 	}



 	void PrintToUpdateNow()
 	 {
 	 	ClearScreen() ;

 	 	cout << "\n-----------------------------\n" ;
 	 	cout << "  To Update Data Clinet now \n" ;
 	 	cout << "-----------------------------\n" ;
 	 }




	bool UpdateDataClients( string NumberClient , vector <stAccountBank> &vClients , stAccountBank Client )
 	{
 		char Answer = 'n' ;

 		if(SearcheClient(NumberClient , Client , vClients ))
 		{
			PrintItems(Client) ;

			cout << "\nAre you have update data Client ? [Y/N]" ;
			cin >> Answer ;

			if (Answer == 'Y' || Answer == 'y')
			{
				PrintToUpdateNow() ;

				MarkToUpdate(NumberClient , vClients) ;
				UpdateClient(vClients) ;

				SaveDataClientsInFile(vClients) ;

				vClients = ReadFromFile(ClientFilePathName) ;

				cout << "To Update Client Done Successfully ! \n" ;
				return true ;
			}

			else 
			{
				cout << "The Number Client (" << NumberClient << ") isn't found :-( \n" ;
				return false ;
			}

 		}

		else
		{
			cout << "Client with Number Account (" << NumberClient << ") isn't found :-( \n" ;
			return false ;
		}

 	}


}



namespace Find 
{
	string ReadAccountNumberToFind ()
	{
		cout << "\n---------------------\n" ;
	  	cout << "    Find Clients \n" ;
	  	cout << "---------------------\n\n" ;

	 	string NumbCl = AccountNumberClient() ;

	 	return NumbCl;
	}

	void FindClientFromDataFile( stAccountBank sClients , vector <stAccountBank> vClients)
	 {
	 	string NumbCl = ReadAccountNumberToFind() ;

	  	if (SearcheClient(NumbCl , sClients , vClients))
	  	{
	  		ClearScreen() ;


	  		char Answer = 'n' ;

	  		do
	  		{
	  			PrintItems(sClients) ;

	  			cout << "Do you want find Client more ? [y/n] " ;
	  			cin >> Answer ;

	  			if (toupper(Answer) == 'Y')
	  			{
	  				ClearScreen() ;
	  				NumbCl = ReadAccountNumberToFind() ;
	  			}
	  			else
	  			{
	  				AnyKyesToMainMenue("Enter Any Keys To Main Menue....\n") ;
	  				break ; 
	  			}

	  		}
	  		while(Answer == 'Y' || Answer == 'y') ;


	  		


	  	}

	  	else
	  	{
	  		cout << "\nThe Number Client (" << NumbCl << ") is not found :-( \n" ;
	  		AnyKyesToMainMenue("Enter Any Keys To Main Menue....\n") ;
	  	}
 	 }
}


#endif // MYLIBRARY_H_INCLUDED