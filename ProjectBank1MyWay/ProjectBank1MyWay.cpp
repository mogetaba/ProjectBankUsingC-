#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <cstdlib>

#include "ShowLib.h"


using namespace std ;
using namespace ShowClient ;
using namespace Add ;
using namespace Delete ;
using namespace Update ;
using namespace Find ;





enum enChoice
{
	Show = 1 ,
	AddClient ,
	DeleteClient ,
	UpdateChangeData ,
	FindClient ,
	Exit
};


int ChoiceUserToOpereator()
 {
 	short Num ;

 	do
 	{
 		cout << "Choose what do you want to do [1 to 6] ? " ;
 		cin >> Num ;
 	}
 	while( Num <= 0 || Num > 6 ) ;

 	return Num ;
 }





void PrintMenueChoiceBank ( enChoice &Choose )
 {
 	cout << "\n=============================================\n" ;
 	cout << "	Main Menue Screen 				\n" ;
 	cout << "==============================================\n" ;

 	cout << "\t[1]Show Client \n" ;
 	cout << "\t[2]Add Client \n" ;
 	cout << "\t[3]Delete Client \n" ;
 	cout << "\t[4]Update Client \n" ;
 	cout << "\t[5]Find Client \n" ;
 	cout << "\t[6]Exit \n" ;

 	cout << "==============================================\n" ;

 	
 	Choose = enChoice(ChoiceUserToOpereator()) ;

 }


void ShowData()
 {
 	vector <stAccountBank> vClients = ReadFromFile(ClientFilePathName) ;
 	PrintAllClientsData(vClients) ;

 }



void DeleteData()
{
	cout << "\n----------------------\n" ;
 	cout << "  Deleted Data Client\n" ;
 	cout << "------------------------\n" ;

	stAccountBank sClients ;
	vector <stAccountBank> vClients = ReadFromFile(ClientFilePathName) ;

	string NumbCl = AccountNumberClient() ; 

	AreYouHaveDelete(NumbCl , sClients , vClients ) ;
}


void UpdateClientData( vector <stAccountBank> vClients , stAccountBank Client  )
 {
 	cout << "\n----------------------\n" ;
 	cout << "  Update Data Client\n" ;
 	cout << "------------------------\n" ;

 	string NumbCl = AccountNumberClient() ;


 	UpdateDataClients(NumbCl , vClients , Client) ;
 }


void CheckChooseUser( enChoice Choose , stAccountBank Client , vector <stAccountBank> vClients , string NumberClient = "" )
 {
 	string NumbCl ;
 	
 	switch(Choose)
 	{
 		case Show :

 			ClearScreen() ;

 			ShowData() ;
 			AnyKyesToMainMenue("Enter Any Keys To Main Menue....\n") ;

 			PrintMenueChoiceBank(Choose) ;
 			CheckChooseUser(Choose , Client , vClients ) ;

 		break ;

 
 		case AddClient :

 			ClearScreen() ;

 			AgainAddOpereation() ;
 			PrintMenueChoiceBank(Choose) ;
 			CheckChooseUser(Choose , Client , vClients ) ;
 			

 		break ;

 		case DeleteClient : 

 			ClearScreen() ;
 			
 			
 			DeleteData() ;
 			PrintMenueChoiceBank(Choose) ;

 			CheckChooseUser(Choose , Client , vClients , NumbCl) ;

 		break ;

 		case UpdateChangeData :
			
			ClearScreen();

 			UpdateClientData(vClients , Client) ;
 			getche() ;

 			ClearScreen() ;
 			PrintMenueChoiceBank(Choose) ;

 			CheckChooseUser(Choose , Client , vClients , NumbCl) ;

 		break ;


 		case FindClient :

 			ClearScreen() ;
 			FindClientFromDataFile( Client , vClients) ;

 			PrintMenueChoiceBank(Choose) ;
 			CheckChooseUser(Choose , Client , vClients , NumbCl) ;


 		case Exit :

 			ClearScreen() ;
 			cout << "\n---------------------------------------\n" ;
 			cout << "Thank you for using our system :-) \n" ;
 			cout << "---------------------------------------\n" ;

 			AnyKyesToMainMenue("\nEnter Any Keys To Exit.... \n") ;
 			exit(0) ;

 		break ;

 	}
 }





int main(int argc, char const *argv[])
{
	vector <stAccountBank> vClients = ReadFromFile(ClientFilePathName) ;


	enChoice Choose ;
	PrintMenueChoiceBank(Choose) ;


	stAccountBank Client ;

	CheckChooseUser(Choose , Client , vClients ) ;
	
	return 0;
}			