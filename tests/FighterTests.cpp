// Tests for the fighters: Character (base), Warrior, and Archer.
// Covers starting stats, damage, Defend, Shield duration, Power Shot cooldown,
// healing limits, and elimination.
//
// Build and run (from the repo folder):
//   g++ -std=c++17 -Iinclude src/position.cpp src/Character.cpp src/Warrior.cpp src/Archer.cpp tests/FighterTests.cpp -o FighterTests
//   .\FighterTests
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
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

// true if running f() throws a runtime_error (our "invalid action" errors)
template <typename F>
bool throwsError(F f)
{
    try { f(); }
    catch (const runtime_error&) { return true; }
    return false;
}

int main()
{
    // ---------- Starting stats ----------
    {
        Warrior w(1);
        Archer a(2);
        check(w.getType() == "Warrior" && w.getOwner() == 1, "Warrior type and owner");
        check(w.getHealth() == 100 && w.getMaxHealth() == 100, "Warrior health 100/100");
        check(w.getAttackPower() == 25 && w.getMoveRange() == 2 && w.getAttackRange() == 1,
              "Warrior attack 25, move 2, range 1");
        check(a.getType() == "Archer" && a.getOwner() == 2, "Archer type and owner");
        check(a.getHealth() == 70 && a.getMaxHealth() == 70, "Archer health 70/70");
        check(a.getAttackPower() == 20 && a.getMoveRange() == 3 && a.getAttackRange() == 3,
              "Archer attack 20, move 3, range 3");
        check(w.getSpecialName() == "Shield" && a.getSpecialName() == "Power Shot",
              "Special ability names");
        bool badOwnerRejected = false;
        try { Warrior bad(3); }
        catch (const invalid_argument&) { badOwnerRejected = true; }
        check(badOwnerRejected, "Owner must be 1 or 2");
    }

    // ---------- Normal attacks and elimination ----------
    {
        Warrior attacker(1);
        Archer target(2);
        check(attacker.attack(target) == 25 && target.getHealth() == 45, "Normal attack does 25");
        attacker.attack(target);
        check(target.getHealth() == 20, "Second attack leaves 20");
        attacker.attack(target);
        check(target.getHealth() == 0, "Health stops at 0, not negative");
        check(!target.isAlive(), "Character at 0 health is eliminated");
        check(target.takeDamage(10) == 0, "Eliminated character takes no more damage");
    }

    // ---------- Defend (25% less, rounded down) ----------
    {
        Warrior attacker(1);
        Archer target(2);
        target.defend();
        check(target.isDefending(), "Defend turns on");
        check(attacker.attack(target) == 18, "Defend: 25 damage -> 18");
        check(!target.isDefending(), "Defend ends after taking damage");
        check(attacker.attack(target) == 25, "Next hit does full damage");

        target.defend();
        target.startTurn();
        check(!target.isDefending(), "Defend ends at the start of the next turn");
    }

    // ---------- Shield (50% less, rounded down) ----------
    {
        Warrior attacker(2);
        Warrior w(1);
        Character* asBase = &w;   // use through a base-class pointer (polymorphism)

        check(asBase->canUseSpecial(), "Shield is available at the start");
        asBase->useSpecial(w);
        check(w.isShieldActive(), "Shield turns on");
        check(throwsError([&] { w.useSpecial(w); }), "Can't use Shield while it's already up");
        check(attacker.attack(w) == 12, "Shield: 25 damage -> 12");
        check(!w.isShieldActive(), "Shield ends after taking damage");
        check(attacker.attack(w) == 25, "Next hit does full damage");

        w.useSpecial(w);
        w.startTurn();
        check(!w.isShieldActive(), "Shield ends at the start of the Warrior's next turn");

        w.defend();
        check(!w.canUseSpecial(), "Can't combine Shield with Defend");
    }

    // ---------- Power Shot (35 damage, cooldown) ----------
    {
        Archer a(1);
        Archer teammate(1);
        Warrior enemy(2);

        check(throwsError([&] { a.useSpecial(teammate); }), "Power Shot can't target allies");
        check(a.canUseSpecial(), "A failed Power Shot doesn't start the cooldown");

        // Turn 1: fire
        a.useSpecial(enemy);
        check(enemy.getHealth() == 65, "Power Shot does 35");
        a.endTurn();
        // Turn 2
        check(!a.canUseSpecial(), "Power Shot unavailable on the 1st turn after");
        check(throwsError([&] { a.useSpecial(enemy); }), "Using Power Shot on cooldown throws");
        a.endTurn();
        // Turn 3
        check(!a.canUseSpecial(), "Power Shot unavailable on the 2nd turn after");
        a.endTurn();
        // Turn 4
        check(a.canUseSpecial(), "Power Shot available again on the 3rd turn after");

        enemy.useSpecial(enemy);
        a.useSpecial(enemy);
        check(enemy.getHealth() == 65 - 17, "Shield reduces Power Shot: 35 -> 17");
    }

    // ---------- Healing limits (used by potions and Heal) ----------
    {
        Warrior w(1);
        check(w.isFullHealth(), "Starts at full health");
        w.takeDamage(30);
        check(w.restoreHealth(20) == 20 && w.getHealth() == 90, "Restores 20");
        check(w.restoreHealth(30) == 10 && w.getHealth() == 100, "Can't go above max health");

        Archer a(2);
        a.takeDamage(100);
        check(a.restoreHealth(20) == 0 && !a.isAlive(), "Can't revive an eliminated character");

        // Eliminated characters can't use specials, and get the right message
        Warrior enemy(1);
        string message;
        try { a.useSpecial(enemy); }
        catch (const runtime_error& e) { message = e.what(); }
        check(message.find("eliminated") != string::npos, "Eliminated Archer gets 'eliminated' message");

        Warrior deadWarrior(1);
        deadWarrior.takeDamage(100);
        message = "";
        try { deadWarrior.useSpecial(deadWarrior); }
        catch (const runtime_error& e) { message = e.what(); }
        check(message.find("eliminated") != string::npos, "Eliminated Warrior gets 'eliminated' message");
    }

    // ---------- Printing with operator<< ----------
    {
        Warrior w(1);
        w.setPosition(Position(0, 0));
        w.useSpecial(w);
        ostringstream out;
        out << w;
        check(out.str().find("HP: 100/100") != string::npos, "operator<< shows health");
        check(out.str().find("[Shield up]") != string::npos, "operator<< uses Warrior's printStatus");
    }

    cout << passed << " passed, " << failed << " failed" << endl;
    return failed == 0 ? 0 : 1;
}
