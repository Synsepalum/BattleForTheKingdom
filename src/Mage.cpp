#include "Mage.h"
#include <stdexcept>

// Constructor
Mage::Mage(int owner)
    : Character("Mage", "Mage", owner, 60, 30, 2, 1),
      healsRemaining(2)
{
}

int Mage::getHealsRemaining() const
{
    return healsRemaining;
}

string Mage::getSpecialName() const
{
    return "Heal";
}

SpecialTarget Mage::getSpecialTarget() const
{
    return SpecialTarget::Ally;
}

int Mage::getSpecialRange() const
{
    return 2;
}

bool Mage::canUseSpecial() const
{
    return isAlive() && healsRemaining > 0;
}

// Heal ability
void Mage::useSpecial(Character& target)
{
    if (!isAlive())
        throw runtime_error("Eliminated Mage cannot heal.");

    if (healsRemaining <= 0)
        throw runtime_error("No heals remaining.");

    if (getOwner() != target.getOwner())
        throw runtime_error("Cannot heal an enemy.");

    if (!target.isAlive())
        throw runtime_error("Cannot revive an eliminated character.");

    if (getPosition().distanceTo(target.getPosition()) > getSpecialRange())
        throw runtime_error("Target is out of healing range.");

    target.restoreHealth(20);
    healsRemaining--;
}

// Display Mage status
void Mage::printStatus(ostream& out) const
{
    Character::printStatus(out);
    out << " [Heals left: " << healsRemaining << "]";
}
