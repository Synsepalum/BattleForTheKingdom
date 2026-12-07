#ifndef WARRIOR_H
#define WARRIOR_H

#include "Character.h"
using namespace std;

// Warrior: a Character with high health and the Shield special ability.
// Stats: 100 health, 25 attack, moves 2, attacks adjacent squares (range 1).
//
// Shield:
//  - Uses the action. The next successful enemy hit does 50% less damage (rounded down).
//  - Ends when the Warrior takes damage OR at the start of the Warrior's next turn.
//  - Can be used again later, but not while it's already up.
//  - Can't be combined with Defend.
class Warrior : public Character    // public inheritance: a Warrior IS-A Character
{
private:
    bool shieldActive;   // true while Shield is up

protected:
    // Overrides Character's version: if Shield is up, cut the damage in half
    // and drop the Shield. Otherwise fall back to Character's Defend logic.
    int reduceDamage(int damage) override;

public:
    // Only the owner is needed. The stats are always the same for a Warrior.
    explicit Warrior(int owner);

    // Lets the menu show whether the Shield is up
    bool isShieldActive() const;

    // Shield expires at the start of the Warrior's next turn
    void startTurn() override;

    // ---------- Special ability (fills in Character's pure virtuals) ----------
    string getSpecialName() const override;
    SpecialTarget getSpecialTarget() const override;
    int getSpecialRange() const override;
    bool canUseSpecial() const override;
    void useSpecial(Character& target) override;

    // Adds "[Shield up]" to the normal status line
    void printStatus(ostream& out) const override;
};

#endif
