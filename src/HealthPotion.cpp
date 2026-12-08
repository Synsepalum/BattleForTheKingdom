#include "HealthPotion.h"
#include "Exceptions.h"
#include <algorithm>

using namespace std;
//====================================================
HealthPotion::HealthPotion()
    : Item("Health Potion"), healAmount(30) {}
//====================================================
int HealthPotion::use(int currentHP, int maxHP) const 
{

    if (currentHP <= 0) {
        throw InvalidActionException(
            "Eliminated characters cannot use potions."
        );
    }

    if (currentHP >= maxHP) {
        throw InvalidActionException(
            "Character is already at maximum health."
        );
    }

    return min(currentHP + healAmount, maxHP);
}
//====================================================
