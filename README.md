# Cave-Adventure-Game# The Legend of# The Legend of the Emerald Heart
# The Legend of the Emerald Heart

This is a text-based cave adventure game me and my group members made in C++ for my CS-101 (Computing & AI) semester project.

You play an explorer who goes into a cave to find the legendary Emerald Heart. On the way you choose tunnels, fight a goblin, solve riddles, buy a sword, and face a dragon at the end. Everything runs in the console. I didn't use any random numbers, so the game is the same every time you play it.

## How to run

You need a C++ compiler like g++ (I used MinGW on Windows).

Compile it with:

```
g++ main.cpp -o cave
```

Then run it:

```
./cave
```

On Windows PowerShell use `.\cave.exe` instead.

## How to play

Type a number and press Enter to pick an option. When you see "(press ENTER to continue)", just press Enter.

You start with 20 HP, 0 gold and 2 torches. After every event you go back to the main menu, which has these options:

1. Explore deeper: plays the next event in the cave
2. Rest: heals 2 HP (max is 20)
3. Check backpack: shows your items and torches
4. Shop: buys a torch for 5 gold
5. Save game: saves your progress to savegame.txt
6. Quit: saves and exits

If your HP reaches 0, the game is over.

## The adventure

The events always happen in this order:

1. Crossroads. You pick one of three tunnels. Each one gives you something different, like gold, a torch or damage.
2. Goblin fight. It's a turn-based fight. Each round you can slash, do a guarded strike, throw a torch or run away. If you win you get 12 gold.
3. Stalactites. You guess a number from 1 to 10. You get two tries, or rocks fall on you.
4. Rope bridge. There are three ropes but only one is strong, so pick carefully.
5. Dwarven forge. You can buy a sword for 10 gold. You will need it later.
6. Skeleton door. You answer three riddles to get the Ancient Key. If you get one wrong you try the same riddle again.
7. Spider grid. You dig in a 3x3 grid to find the Emerald Heart. One tile has a spider nest. You can keep digging until you find the heart.
8. The dragon. This is the final boss. If you have the sword, you win.

Tip: don't spend all your gold early. Save some from the crossroads and the goblin fight so you can afford the sword at the forge.

## Saving and loading

The game saves your progress in a text file called savegame.txt in the same folder as the game. It saves your name, HP, gold, torches, items, score and how far you got.

If a save file exists when you start the game, it asks:

```
A saved journey was found! Resume it? (y/n):
```

Type y to continue or n to start a new game. If you want to reset everything, just delete savegame.txt.

## C++ concepts used

Since this is a class project, here is where each concept is used in the code:

- if / else if / else and nested if: crossroads(), stalactites()
- switch: forge(), goblinFight(), and the main menu in main()
- while loop: stalactites() and the main game loop
- do-while loop: goblinFight() (each pass is one round)
- for loop: toLowerCase(), the goblin loot, and filling the grid
- 1D array: int ropes[3] in ropeBridge()
- 2D array: int grid[3][3] in spiderGrid()
- Functions with arrays: isStrongRope(int arr[], ...) and checkTile(int g[][3], ...)
- Recursion: unlockDoor() calls itself for each riddle
- Pointers: useTorch(int *torchPtr) and int *hpPtr = &hp in main()
- References / pass by reference: heal(int &health, ...), readPosition(int &row, int &col), and int &goldRef = gold
- Pass by value: toLowerCase(string text) and unlockDoor(int level)
- Strings: player name, riddle answers, and toLowerCase()
- File handling: saveGame() (ofstream) and loadGame() (ifstream)

## Files

- main.cpp: the full source code of the game
- savegame.txt: created automatically when you save
