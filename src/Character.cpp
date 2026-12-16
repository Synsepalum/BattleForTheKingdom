#include "Character.h"
#include <stdexcept>
using namespace std;

//=================================
// Constructor
// Uses an initializer list to set every member before the body runs.
// A character starts at full health, not defending, at (0,0) until
// the Board places it.
//=================================
Character::Character(const string& name, const string& type, int owner,
                     int maxHealth, int attackPower, int moveRange, int attackRange)
    : name(name), type(type), owner(owner),
      health(maxHealth), maxHealth(maxHealth),
      attackPower(attackPower), moveRange(moveRange), attackRange(attackRange),
      position(), defending(false)
{
    // Only Player 1 or Player 2 can own a character
    if (owner != 1 && owner != 2)
    {
        throw invalid_argument("Owner must be 1 or 2");
    }
}

//=================================
// Destructor
// Nothing to clean up yet (no "new" in this class), but it must exist
// and be virtual so derived objects are destroyed correctly.
//=================================
Character::~Character() = default;

//=================================
// Getters
//=================================
string Character::getName() const { return name; }
string Character::getType() const { return type; }
int Character::getOwner() const { return owner; }
int Character::getHealth() const { return health; }
int Character::getMaxHealth() const { return maxHealth; }
int Character::getAttackPower() const { return attackPower; }
int Character::getMoveRange() const { return moveRange; }
int Character::getAttackRange() const { return attackRange; }
Position Character::getPosition() const { return position; }
bool Character::isDefending() const { return defending; }

//=================================
void Character::setPosition(const Position& newPosition)
{
    position = newPosition;
}

//=================================
// getInventory
// Returns a reference so the Game works on the real inventory, not a copy.
//=================================
Inventory& Character::getInventory()
{
    return inventory;
}

const Inventory& Character::getInventory() const
{
    return inventory;
}

//=================================
bool Character::isAlive() const
{
    return health > 0;
}

//=================================
bool Character::isFullHealth() const
{
    return health == maxHealth;
}

//=================================
// reduceDamage (protected, virtual)
// Base version handles Defend: 25% less damage, rounded down.
// Example: 25 damage -> 25 * 75 / 100 = 18 (integer division rounds down).
// Defend is used up by this hit.
//=================================
int Character::reduceDamage(int damage)
{
    if (defending)
    {
        defending = false;           // Defend expires once damage is received
        return damage * 75 / 100;
    }
    return damage;
}

//=================================
// takeDamage
// 1. Ignore it if already eliminated or the damage isn't positive.
// 2. Let reduceDamage() apply Defend (or Shield, for a Warrior).
//    Because reduceDamage() is virtual, a Warrior's version runs here.
// 3. Subtract, but never let health go below 0.
//=================================
int Character::takeDamage(int damage)
{
    if (!isAlive() || damage <= 0)
    {
        return 0;
    }

    int finalDamage = reduceDamage(damage);

    int healthBefore = health;
    health -= finalDamage;
    if (health < 0)
    {
        health = 0;                  // health can't go below zero
    }
    return healthBefore - health;    // how much was actually lost
}

//=================================
// restoreHealth
// Used by potions and the Mage's Heal. Caps at maxHealth.
//=================================
int Character::restoreHealth(int amount)
{
    if (!isAlive() || amount <= 0)
    {
        return 0;                    // can't revive an eliminated character
    }

    int healthBefore = health;
    health += amount;
    if (health > maxHealth)
    {
        health = maxHealth;          // can't go over max
    }
    return health - healthBefore;    // how much was actually restored
}

//=================================
// attack
// Normal attack. The Game checks range/target first using the Board.
//=================================
int Character::attack(Character& target)
{
    return target.takeDamage(attackPower);
}

//=================================
void Character::defend()
{
    defending = true;
}

//=================================
// startTurn: Defend lasts until the start of this character's next turn
//=================================
void Character::startTurn()
{
    defending = false;
}

//=================================
// endTurn: nothing for the base class.
// Archer overrides this to count down the Power Shot cooldown.
//=================================
void Character::endTurn()
{
}

//=================================
// printStatus
// Example output:  Warrior (Player 1)  HP: 75/100  at (0, 0) [Defending]
//=================================
void Character::printStatus(ostream& out) const
{
    out << name << " (Player " << owner << ")  HP: "
        << health << "/" << maxHealth << "  at ("
        << position.getRow() << ", " << position.getCol() << ")";

    if (!isAlive())
    {
        out << " [Eliminated]";
    }
    if (defending)
    {
        out << " [Defending]";
    }
}

//=================================
// operator<<
// Not a member function: the left side of << is the ostream, not a Character.
//=================================
ostream& operator<<(ostream& out, const Character& character)
{
    character.printStatus(out);
    return out;
}
