#include<iostream>
#include<string>
#include<cctype>
#include<iomanip>
using namespace std;

const int PLAYERS = 6, MATCHES = 3;

//returns the total kills of one player
int getTotal(int kills[][3], int player){
	int sum = 0;
	for(int i = 0; i<MATCHES; i++){
		sum += kills[player][i];
	}
	
	return sum;
}

//Display Leaderboard
void showTable(string names[], int kills[PLAYERS][MATCHES]){
	
	cout<<setw(5)<<left<<"Rank"<<setw(10)<<"Name"<<setw(5)<<right<<"M1"<<setw(5)<<"M2"<<setw(5)<<"M3"<<setw(7)<<"Total"<<setw(7)<<"Avg"<<endl;
		for(int i = 0; i<PLAYERS; i++){
			
			cout<<setw(5)<<left<<i+1<<setw(10)<<names[i];
		int total = 0;
		double avg = 0;
		for(int j = 0; j<MATCHES; j++){
			cout<<setw(5)<<right<<kills[i][j];
			
		}
			total = getTotal(kills, i);
			avg = static_cast<double>(total)/MATCHES;
			cout<<setw(7)<<right<<total<<setw(7)<<setprecision(2)<<fixed<<avg;	
			
			cout<<endl;
	}
}

//Sort the leaderboard
void sortPlayers(string names[], int kills[][MATCHES]){
	
	for(int i = 0; i<PLAYERS-1; i++){
	
		for(int j = 0; j<PLAYERS-i-1; j++){
			int total1 = getTotal(kills, j);
			int total2 = getTotal(kills, j+1);
			
			if(total1 < total2){
				//Sort Names
				string tempName = names[j];
				names[j] = names[j+1];
				names[j+1] = tempName;
				
				//Sort Kills
				for(int k = 0; k<MATCHES; k++){
					int temp = kills[j][k];
					kills[j][k] = kills[j+1][k];
					kills[j+1][k] = temp;
				}
				
			}

		}
	}
}


//Check whether the choice is out of range or not
bool checkChoice(int choice){
	if(choice<0 || choice>4){
		return false;
	}
	return true;
}

//Lowercase the string
void lowercaseName(string &name){
	for(int i = 0; i<name.length(); i++){
		name[i] = tolower(name[i]);
	}
	
}

//Search the key
int searchName(string key, string arr[]){
	for(int i = 0; i<PLAYERS; i++){
		string temp = arr[i];
		lowercaseName(temp);
		lowercaseName(key);
		if(key == temp){
			return i;
		}
	}
	return -1;
}

//Find Most valuable player
int findMVP(int kills[][MATCHES]){
	int index = 0;
	for(int i = 1; i<PLAYERS; i++){
		
		int total1 = getTotal(kills, index);
		int total2 = getTotal(kills, i);
		if(total2>total1)
			index = i;
			
	}	
	return index;
}

int main(){
	
	cout<<"Group: 023-26-0197"<<endl;
	
	string names[PLAYERS] = {"Disha", "Deepa", "Krishna","Gauri", "Komal", "Diya"};
	int kills[PLAYERS][MATCHES] = {
	{7, 5, 9},
	{2, 6, 9},
	{5, 3, 7},
	{8, 9, 0},
	{3, 7, 10},
	{2, 8, 1}
	
	};
	
	cout<<"=== SQUAD LEADERBOARD ==="<<endl;
	
	int choice;
	do{
		cout<<"1) Show 2) Sort 3) Search 4) MVP 0) Exit"<<endl;
		cout<<"Choice: ";
		cin>>choice;
		
		if(cin.fail()){
    	cin.clear();                 // error ki halat hatao
    	cin.ignore(1000, '\n');      // galat likha hua saaf karo
    	choice = -1;                 // checkChoice ise invalid maan lega
		}
		
		if(!(checkChoice(choice))){
			cout<<"Invalid choice, pick 0 to 4."<<endl;
		
		}
		
		string key;
		int idx, max_index, max_total;
		double max_avg;
		switch(choice){
			case 1:
				showTable(names,kills);
				cout<<endl;
				break;
				
			case 2:
				sortPlayers(names, kills);
				showTable(names, kills);
				cout<<endl;
				break;
			case 3:
				cout<<"Search name: ";
				cin>>key;
				idx = searchName(key, names);
				if(idx == -1){
					cout<<key<<" is not in the squad."<<endl;
				} else{
					cout<<names[idx]<<" is rank "<<idx+1<<" with "<<getTotal(kills, idx)<<" Kills."<<endl;
				}
				cout<<endl;
				break;
			case 4:	
				max_index = findMVP(kills);
				max_total = getTotal(kills, max_index);
				max_avg = static_cast<double>(max_total)/MATCHES;
				cout<<"MVP: "<<names[max_index]<<" - "<<max_total<<" kills."<<endl;
				cout<<"Average per match "<<setprecision(2)<<fixed<<max_avg<<endl;
				cout<<endl;
				break;
		}
		
	} while(choice != 0);
	
	if(choice == 0){
		cout<<"Goodbye!";
	}
}