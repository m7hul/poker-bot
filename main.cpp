#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <random>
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

    vector<Cards> deck = makeDeck();
    mt19937 rng(42);
    shuffle(deck.begin(),deck.end(),rng);
    
    vector <Cards> player1, player2, board;

    for(int i =0 ; i<2; i++){
        player1.push_back(deck.back());
        deck.pop_back();
    }
    for(int i =0 ; i<2; i++){
        player2.push_back(deck.back());
        deck.pop_back();
    }
    for(int i =0 ; i<5; i++){
        board.push_back(deck.back());
        deck.pop_back();
    }

    cout << "player 1: ";
    for ( const Cards& c : player1){
        cout << toString(c) << " ";
    }
    cout << "\n";

    cout << "player 2: ";
    for ( const Cards& c : player2){
        cout << toString(c) << " ";
    }
    cout << "\n";

    cout << "Deck size: " << deck.size() << "\n";
    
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
