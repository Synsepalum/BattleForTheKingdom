#ifndef CHARACTER_H
#define CHARACTER_H

#include <iostream>
#include <string>
#include "Position.h"
#include "Inventory.h"
using namespace std;

// Tells the Game who a special ability is aimed at,
// so the menu knows what to ask the player for.
enum class SpecialTarget
{
    Self,    // Warrior's Shield: no target to pick
    Enemy,   // Archer's Power Shot: pick an enemy
    Ally     // Mage's Heal: pick a friendly character (the Mage itself counts)
};

// Character: the ABSTRACT base class for Warrior, Archer, and Mage.
// It holds everything all three have in common (health, attack, movement,
// position, Defend) and declares the special ability as pure virtual
// functions that each derived class must fill in.
// Because it has pure virtual functions, you can't create a plain Character,
// only a Warrior, Archer, or Mage.
class Character
{
private:
    // Private so only Character's own methods can change them.
    // This is what keeps health from ever going below 0 or above max.
    string name;        // e.g. "Warrior"
    string type;        // "Warrior", "Archer", or "Mage" (Board uses the first letter to print W/A/M)
    int owner;          // 1 = Player 1, 2 = Player 2
    int health;         // current health, always between 0 and maxHealth
    int maxHealth;
    int attackPower;    // damage of a normal attack
    int moveRange;      // how many squares it can move per turn
    int attackRange;    // 1 for Warrior/Mage (adjacent), 3 for Archer
    Position position;  // where it is on the board (composition: a Character HAS a Position)
    bool defending;     // true after the Defend action, until hit or next turn starts

    Inventory inventory; // items this character carries, max 3 (composition: a Character HAS an Inventory)

protected:
    // Protected = derived classes can call or override this, but outside code can't.
    // Takes the raw incoming damage and returns how much actually gets through.
    // The base version handles Defend (25% off, rounded down).
    // Warrior overrides it to handle Shield (50% off).
    virtual int reduceDamage(int damage);

public:
    // Constructor: derived classes pass in their own stats
    // (for example, Warrior passes 100 health, 25 attack, 2 move, 1 range).
    Character(const string& name, const string& type, int owner,
              int maxHealth, int attackPower, int moveRange, int attackRange);

    // Virtual destructor: when the game deletes a Warrior through a
    // Character* pointer, this makes sure the Warrior part is cleaned up too.
    virtual ~Character();

    // ---------- Getters (const = they don't change the character) ----------
    string getName() const;
    string getType() const;      // used by Board
    int getOwner() const;        // used by Board
    int getHealth() const;
    int getMaxHealth() const;
    int getAttackPower() const;
    int getMoveRange() const;
    int getAttackRange() const;
    Position getPosition() const;   // used by Board
    bool isDefending() const;

    // Board calls this whenever it places or moves the character
    void setPosition(const Position& newPosition);

    // The character's own inventory. The non-const version lets the Game
    // add, use, or transfer items. The const version is for just looking.
    Inventory& getInventory();
    const Inventory& getInventory() const;

    // ---------- Health checks ----------
    bool isAlive() const;        // health > 0
    bool isFullHealth() const;   // health == maxHealth (can't use a potion then)

    // ---------- Combat ----------
    // Normal attack: deals this character's attackPower to the target.
    // The Game must already have checked range, line of sight, and that the
    // target is a living enemy (those need the Board).
    // Returns the damage the target actually lost.
    int attack(Character& target);

    // Takes damage after Shield/Defend reductions. Health stops at 0.
    // Returns how much health was actually lost.
    int takeDamage(int damage);

    // Adds health (potion or Heal) without going over maxHealth.
    // Does nothing to an eliminated character (no reviving).
    // Returns how much health was actually restored.
    int restoreHealth(int amount);

    // The Defend action: next hit is reduced by 25%
    void defend();

    // ---------- Turn hooks ----------
    // The Game calls startTurn() on each of the current player's characters
    // when their turn begins, and endTurn() when it ends.
    // Base version of startTurn() makes Defend expire.
    // Derived classes override these for Shield expiry and Power Shot cooldown.
    virtual void startTurn();
    virtual void endTurn();

    // ---------- Special ability (pure virtual = "= 0") ----------
    // Each derived class MUST write its own version of these.
    virtual string getSpecialName() const = 0;         // "Shield", "Power Shot", "Heal"
    virtual SpecialTarget getSpecialTarget() const = 0; // Self, Enemy, or Ally
    virtual int getSpecialRange() const = 0;           // 0 for Shield, 3 for Power Shot, 2 for Heal
    virtual bool canUseSpecial() const = 0;            // false if on cooldown, out of uses, or already active
    virtual void useSpecial(Character& target) = 0;    // does the ability

    // Prints one line of info. Virtual so derived classes can add their own
    // status (e.g. "[Shield up]" or "Heals left: 1").
    virtual void printStatus(ostream& out) const;
};

// Operator overloading: lets the game write  cout << *character;
// It calls printStatus(), which is virtual, so a Warrior prints as a Warrior.
ostream& operator<<(ostream& out, const Character& character);

#endif
