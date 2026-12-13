#ifndef MAGE_H
#define MAGE_H

#include "Character.h"

class Mage : public Character
{
private:
    int healsRemaining;

public:
    explicit Mage(int owner);

    int getHealsRemaining() const;

    // Special ability
    string getSpecialName() const override;
    SpecialTarget getSpecialTarget() const override;
    int getSpecialRange() const override;
    bool canUseSpecial() const override;
    void useSpecial(Character& target) override;

    void printStatus(ostream& out) const override;
};

#endif
