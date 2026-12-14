#ifndef ARCHER_H
#define ARCHER_H

#include "Character.h"
using namespace std;

// Archer: a long-range Character with the Power Shot special ability.
// Stats: 70 health, 20 attack, moves 3, attacks up to 3 squares away in a straight line.
//
// Power Shot:
//  - Deals 35 damage to an enemy up to 3 squares away (straight line, nothing in the way).
//  - Uses the action. Can't target allies.
//  - After using it, the Archer must go two full turns without it,
//    and it's available again on the turn after that.
//    Example: used on turn 1 -> not on turns 2 and 3 -> available on turn 4.
class Archer : public Character
{
private:
    // How many more end-of-turns must pass before Power Shot is ready.
    // 0 = ready to use.
    int powerShotCooldown;

    static const int POWER_SHOT_DAMAGE = 35;
    static const int POWER_SHOT_RANGE = 3;
    // 3, not 2: endTurn() also counts down at the end of the turn Power Shot is used,
    // so 3 leaves two full turns without it (full timeline in Archer.cpp, above endTurn()).
    static const int POWER_SHOT_COOLDOWN = 3;

public:
    explicit Archer(int owner);

    // Turns left before Power Shot is ready (0 = ready)
    int getPowerShotCooldown() const;

    // Counts the cooldown down by one at the end of each of the player's turns
    void endTurn() override;

    // ---------- Special ability ----------
    string getSpecialName() const override;
    SpecialTarget getSpecialTarget() const override;
    int getSpecialRange() const override;
    bool canUseSpecial() const override;
    void useSpecial(Character& target) override;

    // Adds the Power Shot status to the normal status line
    void printStatus(ostream& out) const override;
};

#endif
