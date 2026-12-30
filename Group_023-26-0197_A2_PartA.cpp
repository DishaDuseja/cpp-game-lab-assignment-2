#include <iostream>
#include <string>
#include <cctype>
using namespace std;
const int SIZE = 5;
// turns every letter of a gamertag into a capital letter
void makeUpper(string &tag) {
    int n = tag.length();
    for (int i = 0; i < n; i++) {
        tag[i] = toupper(tag[i]);
    }
}
int main() {
    string names[SIZE] = {"ali", "sara", "zain", "hira", "omar"};
    int scores[SIZE] = {720, 950, 613, 880, 990};
    int total = 0;
    for (int i = 0; i < SIZE; i++) {
        total = total + scores[i];
    }
    double average = static_cast<double>(total) / SIZE;
    int lowest = scores[0];
    for (int i = 1; i < SIZE; i++) {
        if (scores[i] < lowest) {
            lowest = scores[i];
        }
    }
    for (int i = 0; i < SIZE; i++) {
        makeUpper(names[i]);
        char lastLetter = names[i][names[i].length()-1];
        cout << names[i] << " (ends with " << lastLetter << ") scored " << scores[i] << endl;
    }
    cout << "Average score: " << average << endl;
    cout << "Lowest score: " << lowest << endl;
    return 0;
}