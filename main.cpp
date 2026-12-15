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
    }
    else if(choice == 2) {
        cout << "\n  A goblin campfire! You sneak past and grab 5 gold.\n";
        gold += 5;
    }
    else {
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

unsigned int seed = 12345;
int rollDice(int sides) {
    seed = seed * 1103515245 + 12345;
    return (seed / 65536) % sides + 1;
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

while(goblinHp>0 && hp>0);


//Topic: fofr loop to collect loot
if(goblinHp <=0 && hp>0){
    int loot =0;
    for(int i=0;i<3;i++) loot +=4;
    cout<<"\n The goblin drops "<<loot<<" gold coins!\n";
    gold+=loot;
    score+=10; 
}
pauseStory();
}



//Topic: function with a 1D array

bool isStrongRope(int arr[], int size, int pick) {
    if (pick<1 || pick>size) return false;
    return arr[pick-1]==1;
}


bool ropeBridge() {
    cout << "\n  Three ropes hold the bridge. One is strong, two snap!\n"
         << "  Rope [1]  Rope [2]  Rope [3]\n";



//Topic: 1D array
    int ropes[3]={0, 0, 0};
    ropes[1]=1;  //the middle rope (rope 2) is always the strong one

    int pick;
    cout<<"  Which rope do you trust? (1-3): ";
    cin>>pick;
    cin.ignore();

    if (pick<1 || pick>3){
        cout<<"  You pull at empty air and tumble! (-5 HP)\n";
        hp-=5;
    }
    else if (isStrongRope(ropes, 3, pick)){    // passing the array to a function
        cout<<" The rope holds firm! You swing across safely.\n";
        score+=10;
    }
    else{
        cout<<"  SNAP! You fall, losing 4 HP.\n";
        hp-=4;
    }
    pauseStory();
    return hp>0;
}



//Topic: recursion - this function calls ITSELF
int unlockDoor(int level){
    if (level>3) {                            // base case - stops recursion
        cout<<"  The last rune glows. The door rumbles open!\n";
        return 0;
    }
    cout<<"\n  Rune question " << level << " of 3:\n";
    int answer;
    if (level==1){
        cout<<"  'I add 3 to myself and get 7. What am I?' ";
        cin>>answer;
        cin.ignore();
        if(answer==4){
            cout<<"  Correct! Blue glow.\n";
            return unlockDoor(level + 1); }
    }
    else if(level==2){
        cout<<" 'What is 5 times 3 minus 2?' ";
        cin>>answer;
        cin.ignore();
        if(answer==13){
            cout<<"  Correct! Green glow.\n";
            return unlockDoor(level + 1);
        }
    }
    else{
        cout<<" 'I am not alive but I eat wood. What am I? (1 word) ' ";
        string w;
        cin>>w;
        w=toLowerCase(w);
        cin.ignore();
        if(w=="fire"){
            cout<<"  Correct! Red glow.\n";
            return unlockDoor(level+1);
        }
    }
    cout<<"  The rune dims. 'Try again, mortal.'\n";
    return unlockDoor(level);//recursive call-repeats
}


void skeletonDoor(){
    cout<<"\n A SKELETON GUARDIAN rises! 'Answer 3 riddles for the key!'\n";
    unlockDoor(1);
    cout<<"\n The skeleton bows and hands you the ANCIENT KEY.\n";
    hasKey=true;
    score+=15;
    pauseStory();
}




//Topic: Function with 2D array-the column size(3)must be written
int checkTile(int g[][3], int row,int col){
    return g[row-1][col- 1];
}


//Topic: Pass by reference- fills both row and col for the caller
void readPosition(int &row, int &col){
    cout<<"Dig where? Row (1-3): ";
    cin>>row;
    cin.ignore();
    cout<<"Dig where? Column (1-3): ";
    cin>>col;
    cin.ignore();
}


bool spiderGrid(){
    cout<<"\n A 3x3 grid of stone tiles. One hides the EMERALD HEART,\n"
        <<"one hides a spider nest!\n"
        <<"   col  1   2   3\n"
        <<"row 1  [ ] [ ] [ ]\n"
        <<"row 2  [ ] [ ] [ ]\n"
        <<"row 3  [ ] [ ] [ ]\n";
//Topic: 2D array + nested for loops
    int grid[3][3];
    for(int r=0; r<3; r++)
        for(int c=0; c<3;c++)
            grid[r][c]=0;
    grid[1][2]=1;  //emerald: always row 2,column 3
    grid[0][0]=2;   //spider nest: always row 1, column 1

    int row;
    int col;
    readPosition(row, col);                    //the row and col are filled by reference
if (row>=1 && row<=3 && col>=1 && col<=3){
        int tile=checkTile(grid, row, col);  //passing the 2D array to a function
        if(tile==1){
            cout<<"\n THE EMERALD HEART! It glows brighter than any torch!\n";
            foundEmerald=true;
            score+=50;
        }
        else if(tile==2){
            int dmg=2;
            cout<<" SPIDER NEST! You flee, bitten. (-"<<dmg<<" HP)\n";
            hp-=dmg;
        }
        else{
            cout<<"Just cold stone. Try again another time.\n";
        }
    }
    else{
        cout<<"You dig outside the grid. Nothing happens.\n";
    }
    pauseStory();
    return hp>0;
}

bool dragonFight() {
    printDragon();
    if (hasSword) {
        cout << "  Your sword gleams! You strike true...\n"
             << "  The dragon staggers... and FALLS. You win its respect!\n";
        return true;
    }
    cout << "  Bare-handed against a dragon?! It bats you aside! (-10 HP)\n";
    hp -= 10;
    return hp > 0;
}


void gameOver() {
    cout << "\n   __                         _\n"
         << "  / _| _ _ _ _ _   _   / _ \\_   ____ _ __\n"
         << " | |  _ / ` | ' ` _ \\ / _ \\ | | | \\ \\ / / _ \\ '__|\n"
         << "  \\__|\\_,|| || ||\\__|  \\_/  \\/ \\__|_|\n\n"
         << "  Explorer: " << name << "  |  Score: " << score << "\n\n";
}

void victory() {
    cout << "\n _   ____  _   _  _        ____ _   _  __\n"
         << " \\ \\ / / _ \\| | | | \\ \\      / /_ | \\ | |/ __|\n"
         << "  \\ V / | | | | | |  \\ \\ /\\ / / | ||  \\| | |  _\n"
         << "   | || || | || |   \\ V  V /  | || |\\  | |_|\n"
         << "   || \\__/ \\_/     \\/\\/  |_|| \\|\\__|\n\n"
         << "  You escaped with the EMERALD HEART!\n"
         << "  Explorer: " << name << "  |  Gold: " << gold
         << "  |  FINAL SCORE: " << score + 100 << "\n\n";
}


int main() {
    cout << "\n  ~~ THE LEGEND OF THE EMERALD HEART ~~\n"
    << "  A cave adventure written in C++ for students.\n";
    printCave();

    // TOPIC: file handling  offer to resume a saved game
    if (loadGame()) {
        string ans;
        cout << "  A saved journey was found! Resume it? (y/n): ";
        getline(cin, ans);
        if (toLowerCase(ans) != "y") {
            cout << "\n  Explorer, what is your name? ";
            getline(cin, name);
            hp = 20; gold = 0; torches = 2;
            hasSword = hasKey = foundEmerald = false; score = 0; stage = 0;
        } else {
            cout << "\n  Welcome back, " << name << "!\n";
        }
    } else {
        cout << "  Explorer, what is your name? ";
        getline(cin, name);
    }

    pauseStory();

    // TOPIC: POINTER and REFERENCE variables
    int *hpPtr = &hp;        // pointer: stores the ADDRESS of hp
    int &goldRef = gold;     // reference: another NAME for gold
    cout << "  (Your health lives at memory address " << hpPtr
         << " and holds " << *hpPtr << " HP. Gold: " << goldRef << ")\n";

    bool running = true;

    // TOPIC: the main game loop
    while (running) {
        showStats();
        cout << "\n  MAIN MENU\n"
             << "   [1] Explore deeper\n"
             << "   [2] Rest (+2 HP)\n"
             << "   [3] Check backpack\n"
             << "   [4] Shop: buy torch (5 gold)\n"
             << "   [5] Save game\n"
             << "   [6] Quit\n";
        int choice;
        cout << "  Your choice (1-6): ";
        cin >> choice; cin.ignore();

        // TOPIC: switch drives the menu
        switch (choice) {
            case 1: {
                // TOPIC: switch picks the next story event in a fixed order
                switch (stage) {
                    case 0: crossroads();   stage++; break;
                    case 1: goblinFight();  stage++; break;
                    case 2: stalactites();  stage++; break;
                    case 3: ropeBridge();   stage++; break;
                    case 4: forge();        stage++; break;
                    case 5: skeletonDoor(); stage++; break;
                    case 6:
                        spiderGrid();
                        if (foundEmerald) stage++;   // dig again until you find it
                        break;
                    default:                         
                        if (dragonFight()) victory();
                        else gameOver();
                        running = false;
                }
                if (hp <= 0 && running) { gameOver(); running = false; }
                break;
            }
            case 2:
                if (hp < 20) { heal(hp, 2);     // TOPIC: pass by reference
                    cout << "\n  You rest by the fire. HP is now " << hp << ".\n"; }
                else cout << "\n  You are already at full health!\n";
                pauseStory();
                break;
            case 3: {
                cout << "\n  --- BACKPACK ---\n";
                cout << (hasSword ? "  * Steel Sword\n" : "  - (no sword)\n");
                cout << (hasKey ? "  * Ancient Key\n" : "  - (no key)\n");
                cout << (foundEmerald ? "  * THE EMERALD HEART!\n" : "  - (Emerald Heart not found yet)\n");
                cout << "  * " << torches << " torch(es)\n";
                pauseStory();
                break;
            }
            case 4:
                if (gold >= 5) {
                    gold -= 5; torches++;
                    cout << "\n  You buy a crackling torch. Torches: " << torches << "\n";
                } else {
                    cout << "\n  Not enough gold (need 5). Go fight goblins!\n";
                }
                pauseStory();
                break;
            case 5:
                saveGame();
                break;
            case 6:
                saveGame();
                cout << "\n  Your progress has been saved. See you soon!\n\n";
                running = false;
                break;
            default:
                cout << "\n  The cave ignores your confusion. Pick 1 to 6.\n";
        }
    }
    return 0;
}

