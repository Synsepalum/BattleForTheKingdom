#include "Archer.h"
#include <stdexcept>
using namespace std;

//=================================
// Constructor
//   name, type, owner, maxHealth, attack, moveRange, attackRange
// Power Shot starts ready (cooldown 0).
//=================================
Archer::Archer(int owner)
    : Character("Archer", "Archer", owner, 70, 20, 3, 3),
      powerShotCooldown(0)
{
}

//=================================
int Archer::getPowerShotCooldown() const
{
    return powerShotCooldown;
}

//=================================
// endTurn (override)
// The Game calls this at the END of every one of this player's turns,
// for all of that player's characters (not just the one that acted).
//
// Why the cooldown starts at 3 and not 2:
// endTurn() also runs at the end of the SAME turn Power Shot was used,
// so one count is used up right away.
//   Turn 1: use Power Shot -> cooldown = 3 -> end of turn 1 -> 2
//   Turn 2: can't use (2)                  -> end of turn 2 -> 1
//   Turn 3: can't use (1)                  -> end of turn 3 -> 0
//   Turn 4: ready (0)
// That matches the rule: two full turns without it, ready on the next one.
//=================================
void Archer::endTurn()
{
    Character::endTurn();
    if (powerShotCooldown > 0)
    {
        powerShotCooldown--;
    }
}

//=================================
// Special ability info
//=================================
string Archer::getSpecialName() const
{
    return "Power Shot";
}

SpecialTarget Archer::getSpecialTarget() const
{
    return SpecialTarget::Enemy;
}

int Archer::getSpecialRange() const
{
    return POWER_SHOT_RANGE;   // the Game checks this with board.canAttack()
}

//=================================
bool Archer::canUseSpecial() const
{
    return isAlive() && powerShotCooldown == 0;
}

//=================================
// useSpecial
// The Game must first check range and line of sight with the Board.
// This method checks the rules that only need the characters themselves:
// cooldown, friendly fire, and that the target is still alive.
// Damage goes through target.takeDamage(), so the enemy's Shield or Defend
// still reduces it.
// TODO: switch runtime_error to the team's custom exception once it's agreed on.
//=================================
void Archer::useSpecial(Character& target)
{
    // Two separate checks so the player sees the real reason
    if (!isAlive())
    {
        throw runtime_error("This Archer is eliminated and can't use Power Shot.");
    }
    if (powerShotCooldown > 0)
    {
        throw runtime_error("Power Shot is on cooldown for " +
                            to_string(powerShotCooldown) + " more turn(s).");
    }
    if (target.getOwner() == getOwner())
    {
        throw runtime_error("Power Shot can't target your own characters.");
    }
    if (!target.isAlive())
    {
        throw runtime_error("That character is already eliminated.");
    }

    target.takeDamage(POWER_SHOT_DAMAGE);
    powerShotCooldown = POWER_SHOT_COOLDOWN;   // only set after the shot actually happens
}

//=================================
// printStatus (override)
//=================================
void Archer::printStatus(ostream& out) const
{
    Character::printStatus(out);
    if (powerShotCooldown == 0)
    {
        out << " [Power Shot ready]";
    }
    else
    {
        out << " [Power Shot in " << powerShotCooldown << " turn(s)]";
    }
}
