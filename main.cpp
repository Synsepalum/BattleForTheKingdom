// Battle for the Kingdom
// Build (from the repo folder):
//   g++ -std=c++17 -Iinclude main.cpp src/*.cpp -o BattleForTheKingdom
// Run:
//   ./BattleForTheKingdom      (Mac/Linux)
//   .\BattleForTheKingdom      (Windows)
//
// main.cpp is in the top folder, not in src/, so the test files can still
// be built with src/*.cpp without having two main() functions.
#include <iostream>
#include "Game.h"
#include "Menu.h"
using namespace std;

int main()
{
    try
    {
        Game game;        // sets up the board, players, characters, and potions
        Menu menu(game);  // the console interface for that game
        menu.run();
    }
    catch (const exception& e)
    {
        // Should never happen, but if setup fails, say why instead of crashing
        cout << "Something went wrong: " << e.what() << endl;
        return 1;
    }
    return 0;
}
