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
bool isFlush(const vector<Cards>& hand);
bool isStraight(const vector<Cards>& hand);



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
    cout << isFlush(board) << "\n";
    vector<Cards> run  = {{9,0}, {5,1}, {7,2}, {6,3}, {8,0}};
    vector<Cards> gap  = {{2,0}, {3,1}, {4,2}, {5,3}, {7,0}};
    vector<Cards> low  = {{14,0}, {2,1}, {3,2}, {4,3}, {5,0}};
    vector<Cards> wrap = {{12,0}, {13,1}, {14,2}, {2,3}, {3,0}};
    cout << isStraight(run) << " " << isStraight(gap) << "\n";
    cout << isStraight(low) << " " << isStraight(wrap) << "\n";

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
bool isFlush(const vector<Cards>& hand) {
    for(const Cards&c : hand){
        if(c.suits != hand[0].suits) return false;
    }
    return true;
}
bool isStraight(const vector<Cards>& hand) {
    vector<int> ranks;
    for(const Cards&c : hand){
        ranks.push_back(c.rank);
    }
    sort(ranks.begin(),ranks.end());
    vector<int> wheel = {2, 3, 4, 5, 14};
    if(wheel == ranks) return true;
    for(int i = 1; i<5; i++){
        if(ranks[i] != ranks[i-1]+1) return false;
    } 
    return true;
}