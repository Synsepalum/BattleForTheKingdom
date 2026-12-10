// Tests for Board: setup, movement, and attack lines.
// Build: g++ -std=c++17 -Iinclude src/*.cpp tests/BoardTests.cpp -o BoardTests
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include "Board.h"
#include "Character.h"
using namespace std;

// A simple stand-in fighter for these tests, so the Board tests
// don't depend on Warrior, Archer, or Mage. It only needs a type
// ("Warrior", "Archer" or "Mage") and an owner (1 or 2).
class TestPiece : public Character
{
public:
    TestPiece(const string& type, int owner)
        : Character(type, type, owner, 100, 10, 2, 1) {}

    string getSpecialName() const override { return "None"; }
    SpecialTarget getSpecialTarget() const override { return SpecialTarget::Self; }
    int getSpecialRange() const override { return 0; }
    bool canUseSpecial() const override { return false; }
    void useSpecial(Character&) override {}
};

int passed = 0, failed = 0;

void check(bool ok, const string& name)
{
    if (ok) passed++;
    else  { failed++; cout << "FAIL: " << name << endl; }
}

template <typename F>
bool throwsInvalid(F f)
{
    try { f(); }
    catch (const invalid_argument&) { return true; }
    return false;
}

int main()
{
    // ---------- Setup ----------
    {
        Board b;
        check(Board::SIZE == 8, "Board is 8x8");
        check(b.isObstacle(Position(2, 3)) && b.isObstacle(Position(4, 4)), "Obstacles at (2,3) and (4,4)");
        check(!b.isObstacle(Position(0, 0)), "Other squares have no obstacle");
        check(b.isInBounds(Position(0, 0)) && b.isInBounds(Position(7, 7)), "Corners are in bounds");
        check(!b.isInBounds(Position(-1, 0)) && !b.isInBounds(Position(8, 3)) &&
              !b.isInBounds(Position(3, 8)), "Off the edge is out of bounds");

        check(Board::startingPosition(1, "Warrior") == Position(0, 0), "P1 Warrior starts (0,0)");
        check(Board::startingPosition(1, "Archer")  == Position(0, 1), "P1 Archer starts (0,1)");
        check(Board::startingPosition(1, "Mage")    == Position(0, 2), "P1 Mage starts (0,2)");
        check(Board::startingPosition(2, "Warrior") == Position(7, 5), "P2 Warrior starts (7,5)");
        check(Board::startingPosition(2, "Archer")  == Position(7, 6), "P2 Archer starts (7,6)");
        check(Board::startingPosition(2, "Mage")    == Position(7, 7), "P2 Mage starts (7,7)");
    }

    // ---------- Placing and display ----------
    {
        Board b;
        TestPiece w("Warrior", 1), a("Archer", 1), m("Mage", 1);
        TestPiece w2("Warrior", 2), a2("Archer", 2), m2("Mage", 2);
        Character* all[6] = { &w, &a, &m, &w2, &a2, &m2 };
        for (Character* c : all)
            b.placeCharacter(c, Board::startingPosition(c->getOwner(), c->getType()));

        check(b.getCharacterAt(Position(0, 1)) == &a, "Character is on its square");
        check(a.getPosition() == Position(0, 1), "Placing updates the character's position");

        ostringstream out;
        out << b;
        string text = out.str();
        check(text.find(" 0  W A M . . . . .") != string::npos, "Row 0 prints W A M");
        check(text.find(" 2  . . . X . . . .") != string::npos, "Row 2 prints obstacle");
        check(text.find(" 7  . . . . . w a m") != string::npos, "Row 7 prints w a m");

        TestPiece extra("Mage", 1);
        check(throwsInvalid([&] { b.placeCharacter(&extra, Position(0, 0)); }), "Can't place on a character");
        check(throwsInvalid([&] { b.placeCharacter(&extra, Position(2, 3)); }), "Can't place on an obstacle");
        check(throwsInvalid([&] { b.placeCharacter(&extra, Position(8, 0)); }), "Can't place off the board");
    }

    // ---------- Movement ----------
    {
        Board b;
        TestPiece w("Warrior", 1);   // move range 2 in the real game
        b.placeCharacter(&w, Position(0, 0));

        check(b.canMove(Position(0, 0), Position(0, 0), 2), "Staying put is allowed");
        check(b.canMove(Position(0, 0), Position(2, 0), 2), "Straight move within range");
        check(b.canMove(Position(0, 0), Position(1, 1), 2), "Turning move within range");
        check(!b.canMove(Position(0, 0), Position(3, 0), 2), "Too far");
        check(!b.canMove(Position(0, 0), Position(-1, 0), 2), "Can't leave the board");

        check(!b.canMove(Position(2, 2), Position(2, 3), 3), "Can't end on an obstacle");
        check(!b.canMove(Position(2, 2), Position(2, 4), 2), "Can't go through an obstacle");
        check(b.canMove(Position(2, 2), Position(2, 4), 4), "Can go around an obstacle with enough range");

        TestPiece blocker("Archer", 2);
        b.placeCharacter(&blocker, Position(0, 1));
        check(!b.canMove(Position(0, 0), Position(0, 1), 2), "Can't end on another character");
        check(!b.canMove(Position(0, 0), Position(0, 2), 2), "Can't pass through a character (would need 4 steps)");
        check(b.canMove(Position(0, 0), Position(0, 2), 4), "Can go around a character with enough range");

        b.moveCharacter(Position(0, 0), Position(1, 0), 2);
        check(b.getCharacterAt(Position(1, 0)) == &w && !b.isOccupied(Position(0, 0)), "moveCharacter moves it");
        check(w.getPosition() == Position(1, 0), "moveCharacter updates the character's position");
        check(throwsInvalid([&] { b.moveCharacter(Position(1, 0), Position(5, 0), 2); }), "moveCharacter refuses bad moves");
        check(throwsInvalid([&] { b.moveCharacter(Position(6, 6), Position(6, 5), 2); }), "moveCharacter needs a character");
    }

    // ---------- Attack lines ----------
    {
        Board b;
        check(b.canAttack(Position(0, 0), Position(0, 1), 1), "Adjacent attack");
        check(!b.canAttack(Position(0, 0), Position(1, 1), 1), "No diagonal attacks");
        check(!b.canAttack(Position(0, 0), Position(0, 2), 1), "Melee range is 1");
        check(b.canAttack(Position(0, 0), Position(0, 3), 3), "Archer range 3 in a line");
        check(!b.canAttack(Position(0, 0), Position(0, 4), 3), "Archer can't go past 3");
        check(!b.canAttack(Position(2, 1), Position(2, 4), 3), "Obstacle blocks a ranged attack");
        check(!b.canAttack(Position(1, 1), Position(4, 4), 6), "Ranged attacks can't go diagonal");

        TestPiece between("Mage", 1);
        b.placeCharacter(&between, Position(5, 2));
        check(!b.canAttack(Position(5, 0), Position(5, 3), 3), "A character blocks a ranged attack");
        check(b.canAttack(Position(5, 0), Position(5, 1), 3), "Clear line before the blocker");
    }

    // ---------- Elimination ----------
    {
        Board b;
        TestPiece m("Mage", 2);
        b.placeCharacter(&m, Position(7, 7));
        b.removeCharacter(Position(7, 7));
        check(!b.isOccupied(Position(7, 7)) && b.isEmpty(Position(7, 7)), "Removed character frees the square");
    }

    cout << passed << " passed, " << failed << " failed" << endl;
    return failed == 0 ? 0 : 1;
}
