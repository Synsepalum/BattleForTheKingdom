#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include "Player.h"
#include "Warrior.h"
#include "Archer.h"
using namespace std;

int passed = 0, failed = 0;

// Records one test result and prints the name only if it fails
void check(bool ok, const string& name)
{
    if (ok) passed++;
    else  { failed++; cout << "FAIL: " << name << endl; }
}

int main()
{
    // ---------- Starting characters ----------
    {
        Player p1(1);
        Player p2(2);
        check(p1.getId() == 1 && p2.getId() == 2, "Player ids");
        check(p1.getCharacter(0) != nullptr && p1.getCharacter(0)->getType() == "Warrior",
              "Character 0 is the Warrior");
        check(p1.getCharacter(1) != nullptr && p1.getCharacter(1)->getType() == "Archer",
              "Character 1 is the Archer");
        check(p1.getCharacter(2) != nullptr && p1.getCharacter(2)->getType() == "Mage",
              "Character 2 is the Mage");
        check(p1.getCharacterCount() == 3, "Each player has 3 characters");
        check(p1.getCharacter(0)->getOwner() == 1 && p2.getCharacter(0)->getOwner() == 2,
              "Characters belong to the right player");

        bool badIdRejected = false;
        try { Player bad(3); }
        catch (const invalid_argument&) { badIdRejected = true; }
        check(badIdRejected, "Player id must be 1 or 2");
    }

    // ---------- getCharacter with bad indexes ----------
    {
        Player p(1);
        check(p.getCharacter(-1) == nullptr, "Negative index returns nullptr");
        check(p.getCharacter(99) == nullptr, "Index too big returns nullptr");
        check(p.getCharacter(p.getCharacterCount()) == nullptr, "Index one past the end returns nullptr");
    }

    // ---------- Alive characters and the win check ----------
    {
        Player p(2);
        int total = p.getCharacterCount();
        check(p.hasSurvivors(), "New player has survivors");
        check((int)p.getAliveCharacters().size() == total, "Everyone starts alive");

        p.getCharacter(0)->takeDamage(1000);   // eliminate the Warrior
        check((int)p.getAliveCharacters().size() == total - 1, "Eliminated character isn't in the alive list");
        check(p.getCharacter(0) != nullptr && !p.getCharacter(0)->isAlive(),
              "Eliminated character can still be looked up");
        check(p.hasSurvivors(), "Still has survivors after one is eliminated");

        for (int i = 0; i < total; i++)
        {
            p.getCharacter(i)->takeDamage(1000);
        }
        check(p.getAliveCharacters().empty(), "Alive list is empty when everyone is eliminated");
        check(!p.hasSurvivors(), "No survivors once all are eliminated");
    }

    // ---------- Turn hooks reach every character ----------
    {
        Player p(1);
        Warrior* w = dynamic_cast<Warrior*>(p.getCharacter(0));
        Archer* a = dynamic_cast<Archer*>(p.getCharacter(1));
        check(w != nullptr && a != nullptr, "Characters are the right derived types");

        // Shield and Defend should end when the player's next turn starts
        w->useSpecial(*w);
        a->defend();
        p.startTurn();
        check(!w->isShieldActive(), "startTurn drops the Warrior's Shield");
        check(!a->isDefending(), "startTurn ends Defend");

        // Power Shot cooldown counts down at the end of each of the player's turns,
        // even when the Archer isn't the character that acted
        Player enemy(2);
        a->useSpecial(*enemy.getCharacter(0));
        check(a->getPowerShotCooldown() == 3, "Power Shot starts its cooldown");
        p.endTurn();
        check(a->getPowerShotCooldown() == 2, "endTurn counts the cooldown down");
        p.endTurn();
        p.endTurn();
        check(a->canUseSpecial(), "Power Shot is ready again after 3 end-of-turns");
    }

    // ---------- Printing the character list ----------
    {
        Player p(1);
        ostringstream out;
        p.printCharacters(out);
        string text = out.str();
        check(text.find("1. Warrior") != string::npos, "List starts at 1 with the Warrior");
        check(text.find("2. Archer") != string::npos, "Archer is number 2");
        check(text.find("HP: 100/100") != string::npos, "List shows health");
    }

    cout << passed << " passed, " << failed << " failed" << endl;
    return failed == 0 ? 0 : 1;
}