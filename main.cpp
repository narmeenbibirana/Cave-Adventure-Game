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
// function with arrays 

bool hasItem(string items[], int count, string name) {
    for (int i = 0; i < count; i++) {
        if (items[i] == name) {
            return true;
        }
    }
    return false;
}


void addItem(string items[], int *count, string name) {
    if (*count < MAX_ITEMS) {
        items[*count] = name;
        (*count)++;
    } else {
        cout << "Your inventory is full!\n";
    }
}

void drawInventory(string items[], int count) {
    cout << "Items: ";
    if (count == 0) {
        cout << "(empty)";
    }
    for (int i = 0; i < count; i++) {
        cout << "[" << items[i] << "] ";
    }
    cout << "\n";
}


void drawHealthBar(int health) {
    int filled = health / 5;          // 100 health = 20 blocks
    if (filled < 0) {
        filled = 0;
    }

    string color = GREEN;
    if (health <= 50) {
        color = YELLOW;
    }
    if (health <= 25) {
        color = RED;
    }

    cout << "HP: " << color << "[";
    printRepeat('#', filled);
    printRepeat('-', 20 - filled);
    cout << "]" << RESET << " " << health << "/100\n";
}