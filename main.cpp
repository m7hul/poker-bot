#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Cards {
    int rank;
    int suits;
};

vector<Cards> makeDeck();          

int main() {
    Cards aceOfSpades{14, 3};
    Cards sevenOfHearts{7, 2};

    cout << aceOfSpades.rank << " " << aceOfSpades.suits << '\n';

    vector<Cards> deck = makeDeck();
    cout << deck.size() << '\n';
    cout << deck[0].rank << " " << deck[0].suits << '\n';

    return 0;
}

vector<Cards> makeDeck() {             
    vector<Cards> deck;
    for (int i = 0; i <= 3; i++) {     // i = suit
        for (int j = 2; j <= 14; j++) { // j = rank
            deck.push_back(Cards{j, i}); 
        }
    }
    return deck;
}