#include<iostream>
#include<fstream>
#include<string>
using namespace std;

const int MaxItems = 5; //for inventory
//rows and columns for the map of the game
const int Rows = 3;
const int Columns = 2;
//damage values
const int PlayerHits[5] = {8, 12, 6, 15, 10};
const int GoblinHits[3] = {6, 10, 4};
const string RED ="\033[31m";
const string GREEN="\033[32m";
const string YELLOW="\033[33m"; 
const string BLUE= "\033[34m";
const string RESET= "\033[0m";
//Recursion

void printRepeat(char symbol, int times){
    if (times<=0){
        return;
    }
    cout<<symbol;
    printRepeat(symbol, times-1);
}
//Pointer function

void takeDamage(int *health, int amount){
    *health = *health-amount;
}