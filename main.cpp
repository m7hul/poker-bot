#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <random>

#include <array>
using namespace std;

struct Cards {
    int rank;
    int suits;
};

vector<Cards> makeDeck();          
string toString(const Cards& c);
bool isFlush(const vector<Cards>& hand);
bool isStraight(const vector<Cards>& hand);
vector<int> groupSizes(const vector<Cards>& hand);
string handName(const vector<Cards>& hand);
vector<int> handScore(const vector<Cards>& hand);
vector<int> bestScore(const vector<Cards>& player, const vector<Cards>& board);


int main() {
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

    cout << "board: ";
    for(const Cards& c : board){
        cout << toString(c) << " ";
    }
    cout << "\n";
    
    vector <int> bestscore1 = bestScore(player1,board);
    vector <int> bestscore2 = bestScore(player2,board);

    if(bestscore1>bestscore2){
        cout << "player 1 wins";
    }
    else if (bestscore2 > bestscore1){
        cout << "player 2 wins";
    } else{
        cout << " Its a tie";
    }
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
    vector<int> wheel = {2, 3, 4, 5, 14}; // case for ace and 12345..
    if(wheel == ranks) return true;
    for(int i = 1; i<5; i++){
        if(ranks[i] != ranks[i-1]+1) return false;
    } 
    return true;
}

vector<int> groupSizes(const vector<Cards>& hand){
    array<int,15> count{};
    for(const Cards& c:hand){
        count[c.rank]++;
    }
    vector<int> groups;
    for(int n:count){
        if(n>=1)groups.push_back(n);
    }
    sort(groups.rbegin(),groups.rend());
    return groups;
}
string handName(const vector<Cards>& hand){
    bool flush = isFlush(hand);
    bool straight = isStraight (hand);
    vector<int> g = groupSizes(hand);

    if(flush && straight) return "Straight Flush";
    if(g[0] == 4) return "Four of a Kind";
    if(g[0] == 3 && g[1] == 2) return "Full house";
    if(flush) return "Flush";
    if(straight) return "Straight";
    if(g[0] == 3) return "Three Of a kind";
    if(g[0] == 2 && g[1] == 2) return "Two Pair";
    if(g[0] == 2) return "Pair";
    return "high card";
}
vector<int> handScore(const vector<Cards>& hand){
    bool flush = isFlush(hand); bool straight = isStraight(hand);

    array<int,15> count{};
    for (const Cards& c : hand) count[c.rank]++;

    vector<int> g = groupSizes(hand);
    int category = 0; // for high caard
    if (flush && straight)           category = 8;
    else if (g[0] == 4)                 category = 7;
    else if (g[0] == 3 && g[1] == 2)     category = 6;
    else if (flush)                     category = 5;
    else if (straight)                  category = 4;
    else if (g[0] == 3)                  category = 3;
    else if (g[0] == 2 && g[1] == 2)    category = 2;
    else if (g[0] == 2)                 category = 1;
    

    vector<int> score = {category};
    for(int size = 4 ; size>=1; size--){
        for(int r= 14 ; r>=2 ; r--){
            if(count[r] == size) score.push_back(r);
        }
    }
    if (straight && count[14] && count[2]) score = {category, 5};

    return score;
}
vector<int> bestScore(const vector<Cards>& player, const vector<Cards>& board) {
    vector <Cards> all = player;

    all.insert(all.end(),board.begin(),board.end());
    vector<int> best;
    for(int i = 0 ; i<7 ; i++){
        for(int j= i+1 ; j<7 ; j++){
            vector<Cards> hand;
            for(int k=0 ; k<7 ; k++){
                if(k != i && k!=j) hand.push_back(all[k]);
            }
            vector<int> score = handScore(hand);
            if(score > best) best = score;
        }
    }
    return best;
}