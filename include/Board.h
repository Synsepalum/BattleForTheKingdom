#ifndef BOARD_H
#define BOARD_H

#include <iostream>
#include <string>
#include "Position.h"
using namespace std;

class Character;   // Board only points to characters, the Players own them

// Board: the 8x8 battlefield.
// Keeps track of obstacles and which character is on each square,
// prints the map, and checks if moves and attack lines are allowed.
class Board
{
public:
    static const int SIZE = 8;

private:
    bool obstacle[SIZE][SIZE];        // true = obstacle on that square
    Character* occupant[SIZE][SIZE];  // character on that square, or nullptr

    // Gives the letter to print for a character (W/A/M for Player 1, w/a/m for Player 2)
    char symbolFor(const Character* character) const;

public:
    // Constructor: empty 8x8 board with obstacles at (2,3) and (4,4)
    Board();

    // ---------- Starting spots ----------
    // Where a character starts, from the project layout.
    // owner is 1 or 2, type is "Warrior", "Archer" or "Mage".
    static Position startingPosition(int owner, const string& type);

    // ---------- Looking at squares ----------
    bool isInBounds(const Position& p) const;
    bool isObstacle(const Position& p) const;
    bool isOccupied(const Position& p) const;
    bool isEmpty(const Position& p) const;   // in bounds, no obstacle, no character
    Character* getCharacterAt(const Position& p) const;

    // ---------- Changing the board ----------
    // Puts a character on an empty square
    // Throws invalid_argument if the square isn't empty
    void placeCharacter(Character* character, const Position& p);

    // Takes a character off the board (used when it's eliminated)
    void removeCharacter(const Position& p);

    // Moves a character if canMove() says it's allowed
    // Throws invalid_argument if the move isn't allowed
    void moveCharacter(const Position& from, const Position& to, int movementRange);

    // ---------- Rule checks ----------
    // Number of up/down/left/right steps between two squares
    static int distance(const Position& a, const Position& b);

    // true if a character at "from" can reach "to" in at most movementRange steps,
    // only moving up/down/left/right, without going through obstacles or other characters.
    // Staying in place (from == to) is allowed.
    bool canMove(const Position& from, const Position& to, int movementRange) const;

    // true if "from" and "to" are in the same row or column
    // and every square in between is empty (no obstacles, no characters)
    bool hasClearLine(const Position& from, const Position& to) const;

    // true if an attack from "from" can reach "to" within attackRange:
    // straight line, not diagonal, nothing in the way
    bool canAttack(const Position& from, const Position& to, int attackRange) const;

    // Prints the board
    void display() const;

    // Lets us write: cout << board;
    friend ostream& operator<<(ostream& out, const Board& board);
};

#endif
