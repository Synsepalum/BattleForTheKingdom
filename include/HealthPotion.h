#ifndef HEALTHPOTION_H
#define HEALTHPOTION_H

#include "Item.h"
using namespace std;
class HealthPotion : public Item 
{
private:
    int healAmount;

public:
    HealthPotion();
    int use(int currentHP, int maxHP) const override;
};

#endif
