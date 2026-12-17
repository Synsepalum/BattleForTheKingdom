#ifndef MENU_H
#define MENU_H

#include <string>
#include "Game.h"
using namespace std;

// Menu: the console interface.
// All the reading and printing happens here, and all the rules happen in Game.
// The Menu USES a Game it doesn't own (association): main() creates the Game
// and passes it in by reference.
//
// Every number and square the player types is checked. Bad input (letters,
// numbers out of range, an illegal move) prints a message and asks again,
// so the program never crashes and the turn isn't lost.
class Menu
{
private:
    Game& game;

    // ---------- Input helpers ----------
    // Reads one line. If input ends (Ctrl+D / Ctrl+Z), it exits the game cleanly.
    string readLine(const string& prompt);

    // Keeps asking until the player types a whole number from min to max
    int readInt(const string& prompt, int min, int max);

    // Reads a square like "3 4" or "3,4". Returns false if the player just
    // presses Enter (meaning "go back"). Keeps asking if the input isn't two numbers.
    bool readPosition(const string& prompt, Position& result);

    // ---------- Screens ----------
    void showTurnInfo() const;            // turn number, current player, board, all characters
    Character* chooseCharacter();         // nullptr means the player chose to exit
    void moveStep(Character& character);  // optional move before the action
    int chooseItem(Character& character); // returns the item index, or -1 to go back

    // Shows the action menu and does the chosen action.
    // Returns true if an action happened, false if it failed or the player went back.
    bool doAction(Character& character);

public:
    explicit Menu(Game& game);

    // Runs the whole game until someone wins or the player exits
    void run();
};

#endif
