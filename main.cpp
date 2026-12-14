#include<iostream>
#include<fstream>
#include<string>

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


string toLowerCase(string text) {
    for (int i = 0; i < (int)text.length(); i++) {
        if (text[i] >= 'A' && text[i] <= 'Z') text[i] = text[i] - 'A' + 'a';
    }
    return text;
}
void heal(int &health, int amount) {
    health += amount;
    if (health > 20) health = 20;
}
bool useTorch(int *torchPtr) {
    if (*torchPtr > 0) {
        (*torchPtr)--;          
        return true;
    }
    return false;
}
void printCave() {
    cout << "\n"
         << "        .      *         .           *        .      *\n"
         << "      _.--''''''''''''''''''''''''''''''''--._\n"
         << "   .-'    .       *          .        .       '-.\n"
         << " .'   .      __.---''''''''''''''''---.__    .    '.\n"
         << "/    .   .-''   VVV  VVVV  VVV  VVVV  VVV  ''-.     \\\n"
         << "|  \\|/   /   VV                          VV   \\  \\|/ |\n"
         << "|  -O-   | V                                  V |  -O- |\n"
         << "|  /|\\   | |                                  | |  /|\\ |\n"
         << "|   |    | |    .    .     .     .     .     | |   |  |\n"
         << "|___|____|_|__________________________________|_|___|_|\n"
         << " /\\  ^^  /\\  ~~   ^^   /\\    ~~    ^^   /\\  ~~  /\\  ^^\n"
         << "\n";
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
    cout << "\n"
         << "     ,___                          ___,\n"
         << "     \\   `-._      _______     _.-'   /\n"
         << "      \\   .-'    .'  ___  '.   '-.   /\n"
         << "       `-'      /  ,'   `.  \\      `-'\n"
         << "               |  | (@) (@) |  |\n"
         << "               |   \\  ,_,  /   |\n"
         << "               |    \\ \\_/ /    |\n"
         << "                \\  .-`VvVvV'-. /\n"
         << "                 `-._______.-'\n"
         << "                   /|  |  |\\\n"
         << "             _____/ |  |  | \\_____\n"
         << "            /  ,--. | _|_ | .--,  \\\n"
         << "           /  /    \\|/   \\|/    \\  \\    /|\n"
         << "          (  (  |)  |     |  (|  )  )  / |\n"
         << "           \\  \\_/   |_____|   \\_/  /  /__|\n"
         << "            \\_/     /  |  \\     \\_/    ||\n"
         << "                   /   |   \\            ||\n"
         << "                  /_/\\_|_/\\_\\\n"
         << "                   ||     ||\n"
         << "                  _||_   _||_\n"
         << "                 (____) (____)\n"
         << "\n"
         << "  A WILD GOBLIN ATTACKS!\n"
         << "\n";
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
        if (useTorch(&torches)) {                // TOPIC: nested if + pointer (&torches = address)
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


bool stalactites(){
    cout<<"\n The ceiling RUMBLES. 'Guess the drips (1-10).'\n"<<"'Guess wrong twice and stones will fall!'\n";
    int secret = rollDice(10);
    int guesses=2;
    bool safe = false;
    while (guesses>0){
        int guess;
        cout<<"Your guess (1-10): ";
        cin>>guess;
        cin.ignore();
        guesses--;

        if (guess== secret){
            cout<<"The rumble stops. You may pass!\n";
            safe = true;
            break;
        }
        else if(guess<secret){
            cout<<"TOO LOW! Guesses left: "<<guesses<<"\n";
        }
        else{
            cout<<"TOO HIGH! Guesses left: "<<guesses<<"\n";
        }
    }
    if (!safe){
        int dmg=rollDice(6);
        cout<<"Stones rain down! You lose"<<dmg<<"HP.\n";
    hp-=dmg;
    }
    pauseStory();
    return hp>0;
}

    void goblinFight(){
        printGoblin();
        int goblinHp=12;
        int round =1;

    do{
        cout<<"--- Round "<<round<< "---\n"
            <<"Goblin HP: " << goblinHp << "  |  Your HP: "<<hp<<"\n"
            <<"Your move:\n"
            <<" [1] Slash attack (2-8 dmg, risky)\n"
            <<" [2] Guarded strike (1-4 dmg, take half damage)\n"
            <<" [3] Throw a torch (needs 1 torch, 3-6 dmg)\n"
            <<" [4] Try to RUN away\n";
            int move;
            cout<<"Choose(1-4): ";
            cin>>move;
            cin.ignore();

            bool ranAway = false;
         
            switch(move){
                case 1:{
                int dmg=hasSword ? rollDice(7)+1 :rollDice(4); 
                cout<<"You strike for "<<dmg<<"damage!\n";
                goblinHp-=dmg;
                break;
            }
            case 2:{
                int dmg=rollDice(4);
                cout<<"Guarded strike for "<<dmg<<"damage.\n";
                goblinHp-=dmg;
                int hit= rollDice(3)/2+ 1;
                cout<<" The goblin scratches you for "<<hit<<"(your guard held!).\n";
                hp-=hit;
                break;
            }
            case 3:
                if(torches > 0){
                    torches--;
                    int dmg=rollDice(4)+2;
                    cout<<"WHOOSH! The burning torch hits for "<<dmg<<"!\n";
                    goblinHp-=dmg;
                }
                else{
                    cout<<" No torches left! The goblin cackles.\n";
                }
                break;
                case 4:{
                int escape=rollDice(10);
                if (escape>6){
                    cout<<"You sprint into a side tunnel and escape!\n";
                    ranAway=true;
                }
                else{
                    int hit=rollDice(4);
                    cout<<"Too slow! It slashes you for "<<hit<<" as you flee!\n";
                    hp -=hit;
                }
                break;
            }
            default:
                cout<<"You hesitate... the goblin takes a free swing!\n";
                hp -=rollDice(4);
        }
        if(ranAway || goblinHp< 0 || hp <= 0) break;
        if (goblinHp>0){
            int hit=rollDice(5);
            cout<<"The goblin claws you for "<<hit<<" damage.\n";
            hp -=hit;
        }
        round++;
        pauseStory();
    }


    
    }
