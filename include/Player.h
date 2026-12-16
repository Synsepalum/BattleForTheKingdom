#ifndef PLAYER_H
#define PLAYER_H

#include <iostream>
#include <memory>
#include <vector>
#include "Character.h"
using namespace std;

class Player
{
private:
    int id;                                   // 1 = Player 1, 2 = Player 2
    vector<unique_ptr<Character>> characters; // Warrior, Archer, Mage (in that order)

public:
    // Creates the player's Warrior, Archer, and Mage.
    // Throws invalid_argument if id isn't 1 or 2.
    explicit Player(int id);

    Player(const Player&) = delete;
    Player& operator=(const Player&) = delete;

    // ---------- Getters ----------
    int getId() const;
    int getCharacterCount() const;

    // Returns the character at that index (0 = Warrior, 1 = Archer, 2 = Mage),
    Character* getCharacter(int index) const;

    vector<Character*> getAliveCharacters() const;

    // false once all of this player's characters are eliminated (the win check)
    bool hasSurvivors() const;

    void startTurn();
    void endTurn();

    void printCharacters(ostream& out) const;
};

#endif