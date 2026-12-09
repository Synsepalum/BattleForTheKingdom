#include "Player.h"
#include "Warrior.h"
#include "Archer.h"
#include <stdexcept>
using namespace std;

//=================================
// Constructor
// make_unique creates each character and wraps it in a unique_ptr,
// so we never call new or delete ourselves.
// The order matters: getCharacter(0) is the Warrior, 1 the Archer, 2 the Mage.
//=================================
Player::Player(int id) : id(id)
{
    if (id != 1 && id != 2)
    {
        throw invalid_argument("Player id must be 1 or 2");
    }

    characters.push_back(make_unique<Warrior>(id));
    characters.push_back(make_unique<Archer>(id));
    // TODO: add the Mage once Mage.h is merged:
    // characters.push_back(make_unique<Mage>(id));
}

//=================================
// Getters
//=================================
int Player::getId() const
{
    return id;
}

int Player::getCharacterCount() const
{
    return static_cast<int>(characters.size());
}

//=================================
// getCharacter
// .get() gives a plain pointer to the character without giving away ownership.
//=================================
Character* Player::getCharacter(int index) const
{
    if (index < 0 || index >= getCharacterCount())
    {
        return nullptr;
    }
    return characters[index].get();
}

//=================================
// getAliveCharacters
//=================================
vector<Character*> Player::getAliveCharacters() const
{
    vector<Character*> alive;
    for (const auto& character : characters)
    {
        if (character->isAlive())
        {
            alive.push_back(character.get());
        }
    }
    return alive;
}

//=================================
// hasSurvivors
// The game ends when one player has no surviving characters.
//=================================
bool Player::hasSurvivors() const
{
    for (const auto& character : characters)
    {
        if (character->isAlive())
        {
            return true;
        }
    }
    return false;
}

//=================================
// startTurn / endTurn
// startTurn() and endTurn() are virtual in Character, so a Warrior runs
// Warrior::startTurn() (drops Shield) and an Archer runs Archer::endTurn()
// (counts down Power Shot). This is polymorphism through a base-class pointer.
// Eliminated characters are skipped.
//=================================
void Player::startTurn()
{
    for (auto& character : characters)
    {
        if (character->isAlive())
        {
            character->startTurn();
        }
    }
}

void Player::endTurn()
{
    for (auto& character : characters)
    {
        if (character->isAlive())
        {
            character->endTurn();
        }
    }
}

//=================================
// printCharacters
// Uses Character's operator<<, which calls the virtual printStatus(),
// so each character adds its own status (like [Shield up]).
// Numbers start at 1 because that's what the player types in the menu.
//=================================
void Player::printCharacters(ostream& out) const
{
    for (int i = 0; i < getCharacterCount(); i++)
    {
        out << "  " << (i + 1) << ". " << *characters[i] << endl;
    }
}