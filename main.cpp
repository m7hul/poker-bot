#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Cards {
    int rank;
    int suits;
};

vector<Cards> makeDeck();          
string toString(const Cards& c);
int main() {
    Cards aceOfSpades{14, 3};
    Cards sevenOfHearts{7, 2};

    cout << aceOfSpades.rank << " " << aceOfSpades.suits << '\n';

    vector<Cards> deck = makeDeck();
    cout << deck.size() << '\n';
    cout << deck[0].rank << " " << deck[0].suits << '\n';
    cout << toString(sevenOfHearts);
    return 0;
}

vector<Cards> makeDeck() {             
    vector<Cards> deck;
    for (int i = 0; i <= 3; i++) {     // i for suit
        for (int j = 2; j <= 14; j++) { // and j am using for rank
            deck.push_back(Cards{j, i}); 
        }
    }
    return deck;
}
string toString(const Cards& c) {
    const string ranks = "23456789TJQKA";
    const string suitLetters = "cdhs";
    string finalCard;
    finalCard = finalCard + ranks[c.rank-2];
    finalCard = finalCard + suitLetters[c.suits];

    return finalCard;
}
