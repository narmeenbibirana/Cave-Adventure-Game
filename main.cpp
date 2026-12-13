#include<iostream>
#include<fstream>
#include<string>
#include<ctime>
#include<cstdlib>
using namespace std;

// Player State
string name;
int hp = 20, gold = 0, torches = 2;
bool hasSword = false, hasKey = false, foundEmerald = false;
int score = 0;
int stage = 0;   

// file handling
void saveGame() {
    ofstream f("savegame.txt");
    f << name << "\n" << hp << " " << gold << " " << torches << "\n";
    f << hasSword << " " << hasKey << " " << foundEmerald << " " << score << " " << stage << "\n";
    f.close();
    cout << "\n  >> Game saved to 'savegame.txt' <<\n";
}


bool loadGame() {
    ifstream f("savegame.txt");
    if (!f.is_open()) return false;
    getline(f, name);
    f >> hp >> gold >> torches;
    f >> hasSword >> hasKey >> foundEmerald >> score >> stage;
    f.close();
    return name.length() > 0;
}


void pauseStory() {
    cout << "\n  (press ENTER to continue)";
    string dummy;
    getline(cin, dummy);
    cout << "\n";
}

void showStats() {
    cout << "==============================================================\n";
    cout << " " << name << "  |  HP: " << hp << "  |  Gold: " << gold
         << "  |  Torches: " << torches << "\n";
    cout << "==============================================================\n";
}
// TOPIC: function with a return value + random numbers
int rollDice(int sides) {
    return rand() % sides + 1;
}

// TOPIC: string manipulation with a for loop
string toLowerCase(string text) {
    for (int i = 0; i < (int)text.length(); i++) {
        if (text[i] >= 'A' && text[i] <= 'Z') text[i] = text[i] - 'A' + 'a';
    }
    return text;
}
void printCave() {
    cout << R"ART(

        .      *         .           *        .      *
      _.--''''''''''''''''''''''''''''''''--._
   .-'    .       *          .        .       '-.
 .'   .      __.---''''''''''''''''---.__    .    '.
/    .   .-''   VVV  VVVV  VVV  VVVV  VVV  ''-.     \
|  \|/   /   VV                          VV   \  \|/ |
|  -O-   | V                                  V |  -O- |
|  /|\   | |                                  | |  /|\ |
|   |    | |    .    .     .     .     .     | |   |  |
|___|____|_|__________________________________|_|___|_|
 /\  ^^  /\  ~~   ^^   /\    ~~    ^^   /\  ~~  /\  ^^

)ART";
}
void printDragon() {
    cout << "\n"
         << "        /  \\__\n"
         << "        \\__( o )____\n"
         << "            /|  FIRE |\\___\n"
         << "           / |      |    \\\n"
         << "      THE DRAGON EMBERMAW AWAKENS!\n\n";
}

void printGoblin() {
    cout << R"ART(

     ,___                          ___,
     \   `-._      _______     _.-'   /
      \   .-'    .'  ___  '.   '-.   /
       `-'      /  ,'   `.  \      `-'
               |  | (@) (@) |  |
               |   \  ,_,  /   |
               |    \ \_/ /    |
                \  .-`VvVvV'-. /
                 `-._______.-'
                   /|  |  |\
             _____/ |  |  | \_____
            /  ,--. | _|_ | .--,  \
           /  /    \|/   \|/    \  \    /|
          (  (  |)  |     |  (|  )  )  / |
           \  \_/   |_____|   \_/  /  /__|
            \_/     /  |  \     \_/    ||
                   /   |   \            ||
                  /_/\_|_/\_\
                   ||     ||
                  _||_   _||_
                 (____) (____)

  A WILD GOBLIN ATTACKS!

)ART";
}
void crossroads() {
    cout << "\n  The tunnel splits into three ways:\n"
         << "  [1] Wet passage (water sounds)\n"
         << "  [2] Warm passage (smoke smells)\n"
         << "  [3] Narrow passage (bones crunch)\n";
    int choice;
    cout << "  Which way? (1-3): ";
    cin >> choice;
    cin.ignore();

    
    if (choice == 1) {
        if (torches > 0) {                       
            torches--;
            cout << "\n  You light a torch and swim the cold water.\n"
                 << "  You find 10 gold in an old boot! (-2 HP)\n";
            gold += 10; hp -= 2;
        } else {
            cout << "\n  No torches! The dark water scares you back.\n";
        }
    } else if (choice == 2) {
        cout << "\n  A goblin campfire! You sneak past and grab 5 gold.\n";
        gold += 5;
    } else {
        cout << "\n  Bats swarm you! You duck and cover. (-3 HP, +1 torch)\n";
        hp -= 3; torches++;
    }
    pauseStory();
}

void forge(){
    cout<<"\n A dwarven forge! 'Wares: [1] Sword - 10g [2] Leave'\n";
    int choice;
    cout<<"What do you do? (1-2): ";
    cin>>choice;
    cin.ignore();
}

//Topic: Switch Statement
switch (choice){
    case 1:
        if (gold >= 10) {
            gold -= 10;
            hasSword = true;
            cout<<"\nThe sword hums in your hand. Fine steel!\n";
        }
        else{
            cout<<"\n'Not enough gold, surface-dweller!'\n";
        }
        break;
        case 2:
            cout<<"\nThe shopkeeper waves you away.\n";
            break;
        default:
            cout<<"\nThe shopkeeper blinks, confused.\n";
    }
    pauseStory();
}
