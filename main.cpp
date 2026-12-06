#include<iostream>
#include<fstream>
#include<string>
using namespace std;

const int MaxItems = 5; // for inventory
// rows and columns for the map of the game
const int Rows = 3;
const int Columns = 2;
// damage values
const int PlayerHits[5] = {8, 12, 6, 15, 10};
const int GoblinHits[3] = {6, 10, 4};