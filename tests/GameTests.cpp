// Tests for Game: setup, turns, movement, combat, abilities, potions,
// transfers, elimination, invalid actions, and victory.
//
// Build and run (from the repo folder):
//   g++ -std=c++17 -Iinclude src/*.cpp tests/GameTests.cpp -o GameTests
//   ./GameTests        (Windows: .\GameTests)
#include <iostream>
#include <memory>
#include <string>
#include "Game.h"
#include "Warrior.h"
#include "Archer.h"
#include "Mage.h"
#include "HealthPotion.h"
#include "Exceptions.h"
using namespace std;

int passed = 0, failed = 0;

// Records one test result and prints the name only if it fails
void check(bool ok, const string& name)
{
    if (ok) passed++;
    else  { failed++; cout << "FAIL: " << name << endl; }
}

// true if f() throws one of our GameExceptions
template <typename F>
bool throwsGameError(F f)
{
    try { f(); }
    catch (const GameException&) { return true; }
    return false;
}

// Test helper: puts a character on any square without using a turn.
// Uses Board directly with a big range so the test can set up a situation.
void put(Game& game, Character* character, const Position& square)
{
    game.getBoard().moveCharacter(character->getPosition(), square, 30);
}

int main()
{
    // ---------- Setup ----------
    {
        Game game;
        Character* w1 = game.getPlayer(1).getCharacter(0);
        Character* a1 = game.getPlayer(1).getCharacter(1);
        Character* m1 = game.getPlayer(1).getCharacter(2);
        Character* m2 = game.getPlayer(2).getCharacter(2);

        check(game.getTurnNumber() == 1 && game.getCurrentPlayerId() == 1, "Player 1 goes first on turn 1");
        check(!game.isOver() && game.getWinnerId() == 0, "New game isn't over");
        check(game.getBoard().getCharacterAt(Position(0, 0)) == w1, "P1 Warrior placed at (0,0)");
        check(game.getBoard().getCharacterAt(Position(0, 1)) == a1, "P1 Archer placed at (0,1)");
        check(game.getBoard().getCharacterAt(Position(7, 7)) == m2, "P2 Mage placed at (7,7)");
        check(game.getBoard().isObstacle(Position(2, 3)) && game.getBoard().isObstacle(Position(4, 4)),
              "Obstacles at (2,3) and (4,4)");
        check(w1->getInventory().getSize() == 1 && a1->getInventory().getSize() == 1,
              "Warrior and Archer start with 1 potion");
        check(m1->getInventory().getSize() == 0, "Mage starts with no items");
        check(game.getPlayer(2).getCharacter(0)->getInventory().getSize() == 1, "Player 2 gets potions too");
    }

    // ---------- Turns alternate ----------
    {
        Game game;
        game.endTurn();
        check(game.getCurrentPlayerId() == 2 && game.getTurnNumber() == 2, "Player 2 goes next");
        game.endTurn();
        check(game.getCurrentPlayerId() == 1 && game.getTurnNumber() == 3, "Back to Player 1 on turn 3");
    }

    // ---------- Movement ----------
    {
        Game game;
        Character* w1 = game.getPlayer(1).getCharacter(0);
        Character* w2 = game.getPlayer(2).getCharacter(0);

        game.moveCharacter(*w1, Position(2, 0));
        check(w1->getPosition() == Position(2, 0), "Valid move works");
        check(throwsGameError([&] { game.moveCharacter(*w1, Position(6, 0)); }), "Too far is refused");
        check(w1->getPosition() == Position(2, 0), "Refused move doesn't move the character");
        check(throwsGameError([&] { game.moveCharacter(*w1, Position(-1, 0)); }), "Can't leave the board");
        check(throwsGameError([&] { game.moveCharacter(*w2, Position(6, 5)); }),
              "Can't move the other player's character");
        game.moveCharacter(*w1, Position(2, 0));
        check(w1->getPosition() == Position(2, 0), "Moving to the same square counts as staying");
    }

    // ---------- Normal attacks ----------
    {
        Game game;
        Character* w1 = game.getPlayer(1).getCharacter(0);
        Character* a1 = game.getPlayer(1).getCharacter(1);
        Character* w2 = game.getPlayer(2).getCharacter(0);
        Character* a2 = game.getPlayer(2).getCharacter(1);

        put(game, w2, Position(1, 0));   // right below the P1 Warrior
        game.attack(*w1, Position(1, 0));
        check(w2->getHealth() == 75, "Warrior attack does 25");

        check(throwsGameError([&] { game.attack(*w1, Position(0, 1)); }), "Can't attack your own character");
        check(throwsGameError([&] { game.attack(*w1, Position(5, 5)); }), "Can't attack an empty square");

        put(game, a2, Position(1, 1));   // diagonal from the Warrior at (0,0)
        check(throwsGameError([&] { game.attack(*w1, Position(1, 1)); }), "No diagonal attacks");

        put(game, w2, Position(3, 0));   // 3 away from the Warrior
        int before = w2->getHealth();
        check(throwsGameError([&] { game.attack(*w1, Position(3, 0)); }), "Warrior range is 1");
        check(w2->getHealth() == before, "Failed attack does no damage");
        check(game.getCurrentPlayerId() == 1 && game.getTurnNumber() == 1,
              "Failed actions don't end the turn");

        // Archer at (0,1), enemy Warrior moved to (3,1): 3 squares down the column
        put(game, a2, Position(5, 7));
        put(game, w2, Position(3, 1));
        game.attack(*a1, Position(3, 1));
        check(w2->getHealth() == before - 20, "Archer hits from 3 squares away");
        put(game, w2, Position(4, 1));
        check(throwsGameError([&] { game.attack(*a1, Position(4, 1)); }), "Archer range is 3");

        // Obstacle at (2,3) blocks a shot along row 2
        put(game, a1, Position(2, 1));
        put(game, w2, Position(2, 4));
        check(throwsGameError([&] { game.attack(*a1, Position(2, 4)); }), "Obstacles block ranged attacks");

        // A character in between blocks too
        put(game, a1, Position(5, 0));
        put(game, w2, Position(5, 3));
        put(game, w1, Position(5, 1));
        check(throwsGameError([&] { game.attack(*a1, Position(5, 3)); }), "Characters block ranged attacks");
    }

    // ---------- Defend and Shield ----------
    {
        Game game;
        Character* w1 = game.getPlayer(1).getCharacter(0);
        Character* m1 = game.getPlayer(1).getCharacter(2);
        Character* w2 = game.getPlayer(2).getCharacter(0);
        Warrior* warrior1 = dynamic_cast<Warrior*>(w1);

        put(game, w2, Position(1, 0));
        game.defend(*m1);
        check(m1->isDefending(), "Defend turns on");
        check(throwsGameError([&] { game.defend(*m1); }), "Can't Defend twice");

        game.useSpecial(*w1, Position());
        check(warrior1->isShieldActive(), "Shield turns on");
        check(throwsGameError([&] { game.defend(*w1); }), "Defend can't be combined with Shield");
        check(throwsGameError([&] { game.useSpecial(*w1, Position()); }), "Shield can't be used while it's up");

        game.endTurn();                  // Player 2's turn
        game.attack(*w2, Position(0, 0));
        check(w1->getHealth() == 88, "Shield cuts 25 damage to 12");
        check(!warrior1->isShieldActive(), "Shield ends after one hit");

        put(game, w2, Position(1, 2));   // next to the Mage at (0,2)
        game.attack(*w2, Position(0, 2));
        check(m1->getHealth() == 60 - 18, "Defend cuts 25 damage to 18");
        check(!m1->isDefending(), "Defend ends after one hit");
    }

    // ---------- Shield and Defend end when the owner's next turn starts ----------
    {
        Game game;
        Character* w1 = game.getPlayer(1).getCharacter(0);
        Character* a1 = game.getPlayer(1).getCharacter(1);
        Warrior* warrior1 = dynamic_cast<Warrior*>(w1);

        game.useSpecial(*w1, Position());
        game.endTurn();
        check(warrior1->isShieldActive(), "Shield still up during the other player's turn");
        game.endTurn();
        check(!warrior1->isShieldActive(), "Shield ends when Player 1's next turn starts");

        game.defend(*a1);
        game.endTurn();
        game.endTurn();
        check(!a1->isDefending(), "Defend ends when Player 1's next turn starts");
    }

    // ---------- Power Shot and its cooldown ----------
    {
        Game game;
        Character* a1 = game.getPlayer(1).getCharacter(1);
        Character* w1 = game.getPlayer(1).getCharacter(0);
        Character* w2 = game.getPlayer(2).getCharacter(0);

        put(game, w2, Position(3, 1));   // 3 squares below the Archer at (0,1)
        check(throwsGameError([&] { game.useSpecial(*a1, Position(0, 0)); }), "Power Shot can't hit an ally");
        game.useSpecial(*a1, Position(3, 1));
        check(w2->getHealth() == 65, "Power Shot does 35");

        game.endTurn();
        game.endTurn();                  // Player 1's next turn (turn 3)
        check(throwsGameError([&] { game.useSpecial(*a1, Position(3, 1)); }),
              "Power Shot not ready on the 1st turn after");
        game.attack(*a1, Position(3, 1));   // normal attack still works during cooldown
        check(w2->getHealth() == 45, "Archer can still do a normal attack on cooldown");
        game.endTurn();
        game.endTurn();                  // turn 5
        check(!a1->canUseSpecial(), "Power Shot not ready on the 2nd turn after");
        game.endTurn();
        game.endTurn();                  // turn 7
        check(a1->canUseSpecial(), "Power Shot ready again on the 3rd turn after");

        put(game, w2, Position(5, 1));
        check(throwsGameError([&] { game.useSpecial(*a1, Position(5, 1)); }), "Power Shot range is 3");
        (void)w1;
    }

    // ---------- Heal ----------
    {
        Game game;
        Character* w1 = game.getPlayer(1).getCharacter(0);
        Character* m1 = game.getPlayer(1).getCharacter(2);
        Character* w2 = game.getPlayer(2).getCharacter(0);
        Mage* mage1 = dynamic_cast<Mage*>(m1);

        check(throwsGameError([&] { game.useSpecial(*m1, Position(0, 0)); }),
              "Can't heal someone at full health");
        check(mage1->getHealsRemaining() == 2, "Failed heal doesn't use up a heal");

        w1->takeDamage(30);              // Warrior at 70/100, 2 squares from the Mage
        game.useSpecial(*m1, Position(0, 0));
        check(w1->getHealth() == 90, "Heal restores 20");

        put(game, w2, Position(1, 2));
        check(throwsGameError([&] { game.useSpecial(*m1, Position(1, 2)); }), "Can't heal an enemy");

        put(game, w1, Position(3, 0));   // too far now
        check(throwsGameError([&] { game.useSpecial(*m1, Position(3, 0)); }), "Heal range is 2");

        m1->takeDamage(10);
        game.useSpecial(*m1, Position(0, 2));   // the Mage heals itself
        check(m1->getHealth() == 60, "Mage can heal itself (and stops at max)");
        m1->takeDamage(10);
        check(throwsGameError([&] { game.useSpecial(*m1, Position(0, 2)); }), "Only 2 heals per game");
    }

    // ---------- Potions ----------
    {
        Game game;
        Character* w1 = game.getPlayer(1).getCharacter(0);
        Character* m1 = game.getPlayer(1).getCharacter(2);

        check(throwsGameError([&] { game.usePotion(*w1, 0); }), "Can't use a potion at full health");
        check(w1->getInventory().getSize() == 1, "Failed potion stays in the inventory");
        check(throwsGameError([&] { game.usePotion(*m1, 0); }), "Can't use a potion with no items");

        w1->takeDamage(20);              // 80/100
        game.usePotion(*w1, 0);
        check(w1->getHealth() == 100, "Potion heals 30 but stops at max");
        check(w1->getInventory().isEmpty(), "Used potion is removed");
    }

    // ---------- Transfers ----------
    {
        Game game;
        Character* w1 = game.getPlayer(1).getCharacter(0);   // (0,0)
        Character* a1 = game.getPlayer(1).getCharacter(1);   // (0,1)
        Character* m1 = game.getPlayer(1).getCharacter(2);   // (0,2)
        Character* w2 = game.getPlayer(2).getCharacter(0);

        game.transferItem(*a1, 0, Position(0, 2));
        check(a1->getInventory().isEmpty() && m1->getInventory().getSize() == 1,
              "Item moves to the adjacent ally");
        check(throwsGameError([&] { game.transferItem(*a1, 0, Position(0, 0)); }),
              "Can't give an item you don't have");
        check(throwsGameError([&] { game.transferItem(*w1, 0, Position(0, 2)); }),
              "Receiver has to be right next to the giver");

        put(game, w2, Position(1, 0));
        check(throwsGameError([&] { game.transferItem(*w1, 0, Position(1, 0)); }),
              "Can't give items to the enemy");
        check(throwsGameError([&] { game.transferItem(*w1, 0, Position(0, 0)); }),
              "Can't give an item to yourself");

        m1->getInventory().addItem(make_unique<HealthPotion>());
        m1->getInventory().addItem(make_unique<HealthPotion>());   // Mage is now full (3/3)
        put(game, w2, Position(3, 3));
        put(game, m1, Position(1, 0));   // right below the Warrior
        check(throwsGameError([&] { game.transferItem(*w1, 0, Position(1, 0)); }),
              "Can't give to a full inventory");
        check(w1->getInventory().getSize() == 1, "Failed transfer keeps the item");
    }

    // ---------- Elimination ----------
    {
        Game game;
        Character* w1 = game.getPlayer(1).getCharacter(0);
        Character* m2 = game.getPlayer(2).getCharacter(2);

        put(game, m2, Position(1, 0));
        m2->takeDamage(50);              // 10 HP left
        string message = game.attack(*w1, Position(1, 0));
        check(!m2->isAlive() && m2->getHealth() == 0, "Health stops at 0");
        check(message.find("eliminated") != string::npos, "Elimination is announced");
        check(!game.getBoard().isOccupied(Position(1, 0)), "Eliminated character is removed from the board");
        check(game.getPlayer(2).getAliveCharacters().size() == 2, "Eliminated character can't be picked");
        check(throwsGameError([&] { game.attack(*w1, Position(1, 0)); }), "Can't attack an eliminated character");

        game.endTurn();
        check(throwsGameError([&] { game.defend(*m2); }), "Eliminated character can't act");
    }

    // ---------- Victory ----------
    {
        Game game;
        Player& p2 = game.getPlayer(2);
        for (int i = 0; i < p2.getCharacterCount(); i++)
        {
            Character* c = p2.getCharacter(i);
            c->takeDamage(1000);
            game.getBoard().removeCharacter(c->getPosition());
        }
        game.endTurn();
        check(game.isOver() && game.getWinnerId() == 1, "Player 1 wins when Player 2 has no survivors");
        check(throwsGameError([&] { game.endTurn(); }), "Can't keep playing after the game is over");
        check(throwsGameError([&] { game.pass(*game.getPlayer(1).getCharacter(0)); }),
              "No actions after the game is over");
    }

    cout << passed << " passed, " << failed << " failed" << endl;
    return failed == 0 ? 0 : 1;
}
