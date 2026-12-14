#include "Warrior.h"
#include <stdexcept>
using namespace std;

//=================================
// Constructor
// Passes the Warrior's fixed stats up to the Character constructor:
//   name, type, owner, maxHealth, attack, moveRange, attackRange
//=================================
Warrior::Warrior(int owner)
    : Character("Warrior", "Warrior", owner, 100, 25, 2, 1),
      shieldActive(false)
{
}

//=================================
bool Warrior::isShieldActive() const
{
    return shieldActive;
}

//=================================
// reduceDamage (override)
// Shield: 50% less damage, rounded down. Example: 25 -> 25 * 50 / 100 = 12.
// The Shield is used up by this hit.
// If there's no Shield, call Character's version so Defend still works.
//=================================
int Warrior::reduceDamage(int damage)
{
    if (shieldActive)
    {
        shieldActive = false;               // Shield expires once damage is received
        return damage * 50 / 100;
    }
    return Character::reduceDamage(damage); // no Shield: normal Defend rules
}

//=================================
// startTurn (override)
// First do everything Character::startTurn() does (end Defend),
// then also drop the Shield.
//=================================
void Warrior::startTurn()
{
    Character::startTurn();
    shieldActive = false;
}

//=================================
// Special ability info
//=================================
string Warrior::getSpecialName() const
{
    return "Shield";
}

SpecialTarget Warrior::getSpecialTarget() const
{
    return SpecialTarget::Self;    // Shield only affects the Warrior itself
}

int Warrior::getSpecialRange() const
{
    return 0;                      // no target square needed
}

//=================================
// canUseSpecial
// Not allowed if the Shield is already up, or if the Warrior is Defending
// (Shield and Defend can't be combined).
//=================================
bool Warrior::canUseSpecial() const
{
    return isAlive() && !shieldActive && !isDefending();
}

//=================================
// useSpecial
// The target parameter isn't used because Shield targets the Warrior itself.
// (It's still in the parameter list because every Character's useSpecial
// must have the same signature to override the pure virtual one.)
//
// Throws if Shield can't be used, so the Game can catch it, show the
// message, and let the player pick again without losing the turn.
// TODO: switch runtime_error to the team's custom exception once it's agreed on.
//=================================
void Warrior::useSpecial(Character& /* target */)
{
    // Separate checks so the player sees the real reason
    if (!isAlive())
    {
        throw runtime_error("This Warrior is eliminated and can't use Shield.");
    }
    if (shieldActive)
    {
        throw runtime_error("Shield is already up.");
    }
    if (isDefending())
    {
        throw runtime_error("Shield can't be combined with Defend.");
    }
    shieldActive = true;
}

//=================================
// printStatus (override)
// Print the normal line from Character, then add the Shield status.
//=================================
void Warrior::printStatus(ostream& out) const
{
    Character::printStatus(out);
    if (shieldActive)
    {
        out << " [Shield up]";
    }
}
