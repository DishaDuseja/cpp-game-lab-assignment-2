#include<iostream>
#include<iomanip>
#include<string>
#include<cctype>
using namespace std;

const int MAX_SHOTS = 10, SHIPS = 4, GRID_SIZE = 5;

//Display grid 
void displayGrid(char sea[5][5]){
	int count = 0;
	char ch = 'A'-1;
	for (int i=0; i<=GRID_SIZE; i++){

		for(int j =0; j<=GRID_SIZE; j++){
			if(i==0&&j==0){
				cout<<"  ";
			}
			else if(i == 0 && j >= 1){
				cout<<++count<<" ";
			}
			else if(i>=1 && j == 0){
				cout<<char(ch+i)<<" ";
			}
			else if(i >= 1 && j>=1){
					cout<<sea[i-1][j-1]<<" ";
				}
				
			}
			cout<<endl;
		}
		
	}

//Extract position 
void extractString(string pos, char &row, char &col){
	
	row = toupper(pos[0]);
	col = pos[1];
}

//Check if Input is valid
bool checkInput(string pos, char row, char col, char sea[5][5]){
	
	//Srf 2 character input keliye
	if(pos.length() != 2)
		return false;
		
	//Should not exceed range of grid	
	if(row<'A' || row>'E' || col < '1' || col > '5' )
		return false;
		
	//Given Input should not be repeated
	if (sea[row-'A'][col-'1'] != '~')
		return false;
		
	return true;
	
}

//check if the target is ship
bool targetisShip(char ship[5][5], char row, char col){
	if(ship[row-'A'][col-'1'] == 'S')
		return true;
	
	return false;
}

//Calculte results accuracy
double calculateAccuracy(int hits, int shotsFired){
	if(shotsFired == 0)
		return 0;
	double avg = (static_cast<double>(hits)/shotsFired)*100;
	return avg;
}


int main(){
	
	cout<<"Group: 023-26-0197"<<endl;
	
	char sea[5][5] = {
	{'~', '~', '~', '~', '~'},
	{'~', '~', '~', '~', '~'},
	{'~', '~', '~', '~', '~'},
	{'~', '~', '~', '~', '~'},
	{'~', '~', '~', '~', '~'},
	};
	
	char ship[5][5] = {
	{'~', 'S', '~', '~', '~'},
	{'~', '~', 'S', '~', '~'},
	{'~', 'S', '~', '~', '~'},
	{'~', '~', '~', 'S', '~'},
	{'~', '~', '~', '~', '~'},
	};
	
	int HITS = 0, shotsLeft = MAX_SHOTS, shotsFired = 0;
	
	cout<<"==== BATTLE GRID ===="<<endl;
	do{	
	displayGrid(sea);
	cout<<"\nShots Left: "<<shotsLeft<<setw(10)<<"Hits: "<<HITS<<"/4";
	string pos;
	cout<<"\nFire at (e.g. B3): ";
	cin>>pos;
	
	char row, col;
	extractString(pos, row, col);
	
	if(!(checkInput(pos,row,col,sea))){
		cout<<"Invalid Square, try again\n";
	}
	else if(targetisShip(ship,row,col)){
		cout<<"HIT! Ship at "<<row<<col<<" sunk.\n";
		HITS++;
		shotsLeft--;
		sea[row-'A'][col-'1'] = 'X';
	}
	else{
		cout<<"You missed the ship!\n";
		shotsLeft--;
		sea[row-'A'][col-'1'] = 'o';
	}
		
	} while(HITS<SHIPS && (shotsLeft>0));
	displayGrid(sea);

	cout<<"==== GAME STATUS ===="<<endl;
	if(HITS == SHIPS ){
		cout<<"You won the Game!"<<endl;
		shotsFired = MAX_SHOTS - shotsLeft;
		double acc = calculateAccuracy(HITS, shotsFired);
		cout<<"Accuracy rate: "<<setprecision(2)<<fixed<<acc<<"%";
	}
	else{
		cout<<"Game Over! You lost the game";
	}
	

	
}