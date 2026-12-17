#include "Game.h"
#include "Warrior.h"
#include "HealthPotion.h"
#include "Exceptions.h"
#include <memory>
#include <stdexcept>
using namespace std;

//=================================
// Constructor
// The Board and both Players are created in the initializer list.
// Then every character is placed at its starting square from the
// project layout, and the Warrior and Archer each get a potion.
//=================================
Game::Game()
    : board(), player1(1), player2(2),
      currentPlayerId(1), turnNumber(1), gameOver(false), winnerId(0)
{
    Player* players[2] = { &player1, &player2 };
    for (Player* player : players)
    {
        for (int i = 0; i < player->getCharacterCount(); i++)
        {
            Character* character = player->getCharacter(i);
            board.placeCharacter(character,
                Board::startingPosition(character->getOwner(), character->getType()));
        }
        giveStartingPotions(*player);
    }

    player1.startTurn();   // Player 1 goes first
}

//=================================
// giveStartingPotions
// Each player has 2 potions: one on the Warrior, one on the Archer.
// make_unique creates the potion, and the Inventory takes ownership of it.
//=================================
void Game::giveStartingPotions(Player& player)
{
    for (int i = 0; i < player.getCharacterCount(); i++)
    {
        Character* character = player.getCharacter(i);
        if (character->getType() == "Warrior" || character->getType() == "Archer")
        {
            character->getInventory().addItem(make_unique<HealthPotion>());
        }
    }
}

//=================================
// Getters
//=================================
const Board& Game::getBoard() const { return board; }
Board& Game::getBoard() { return board; }

Player& Game::getPlayer(int id)
{
    return (id == 1) ? player1 : player2;
}

const Player& Game::getPlayer(int id) const
{
    return (id == 1) ? player1 : player2;
}

Player& Game::getCurrentPlayer() { return getPlayer(currentPlayerId); }
const Player& Game::getCurrentPlayer() const { return getPlayer(currentPlayerId); }
Player& Game::getOpponent() { return getPlayer(currentPlayerId == 1 ? 2 : 1); }
int Game::getCurrentPlayerId() const { return currentPlayerId; }
int Game::getTurnNumber() const { return turnNumber; }
bool Game::isOver() const { return gameOver; }
int Game::getWinnerId() const { return winnerId; }

//=================================
// label
// Both players have a "Warrior", so messages always say whose it is.
//=================================
string Game::label(const Character& character)
{
    return "Player " + to_string(character.getOwner()) + "'s " + character.getType();
}

//=================================
// checkCanAct
// Only the current player's living characters can move or act.
//=================================
void Game::checkCanAct(const Character& character) const
{
    if (gameOver)
    {
        throw InvalidActionException("The game is already over.");
    }
    if (character.getOwner() != currentPlayerId)
    {
        throw InvalidActionException("That character belongs to the other player.");
    }
    if (!character.isAlive())
    {
        throw InvalidActionException(label(character) + " is eliminated and can't act.");
    }
}

//=================================
// getTargetAt
// Eliminated characters are removed from the board,
// so anything found here is alive.
//=================================
Character& Game::getTargetAt(const Position& p) const
{
    if (!board.isInBounds(p))
    {
        throw InvalidActionException("That square is off the board.");
    }
    Character* target = board.getCharacterAt(p);
    if (target == nullptr)
    {
        throw InvalidActionException("There's no character on that square.");
    }
    return *target;
}

//=================================
// checkAttackLine
// Board::canAttack() only says yes or no, so the three checks are done
// separately here to tell the player exactly what's wrong.
//=================================
void Game::checkAttackLine(const Character& attacker, const Character& target, int range) const
{
    Position from = attacker.getPosition();
    Position to = target.getPosition();

    if (!from.isStraightLineWith(to))
    {
        throw InvalidActionException(
            "Attacks have to be in a straight line (up, down, left or right). No diagonals.");
    }
    int distance = from.distanceTo(to);
    if (distance > range)
    {
        throw InvalidActionException("That target is " + to_string(distance) +
            " squares away. " + label(attacker) + "'s range is " + to_string(range) + ".");
    }
    if (!board.hasClearLine(from, to))
    {
        throw InvalidActionException("Something is in the way (an obstacle or another character).");
    }
}

//=================================
// handleElimination
// A character at 0 health is taken off the board. The Player still owns it
// (and deletes it at the end), it just can't be seen or picked anymore.
//=================================
string Game::handleElimination(Character& target)
{
    if (target.isAlive())
    {
        return "";
    }
    board.removeCharacter(target.getPosition());
    return " " + label(target) + " was eliminated!";
}

//=================================
// moveCharacter
// Board does the real path check (BFS around obstacles and characters).
// Board throws invalid_argument, so it's turned into our own exception here
// so the Menu only has to catch one kind of error from the Game.
//=================================
void Game::moveCharacter(Character& character, const Position& destination)
{
    checkCanAct(character);
    try
    {
        board.moveCharacter(character.getPosition(), destination, character.getMoveRange());
    }
    catch (const invalid_argument& e)
    {
        throw InvalidActionException(e.what());
    }
}

//=================================
// attack
// Normal attack: enemy only, in a straight line, within range, nothing in between.
// Warrior and Mage have range 1 (right next to), Archer has range 3.
//=================================
string Game::attack(Character& attacker, const Position& target)
{
    checkCanAct(attacker);
    Character& defender = getTargetAt(target);

    if (defender.getOwner() == attacker.getOwner())
    {
        throw InvalidActionException("You can't attack your own characters.");
    }
    checkAttackLine(attacker, defender, attacker.getAttackRange());

    // Everything checked, now the attack happens.
    // takeDamage() runs the defender's reduceDamage(), so Shield/Defend apply.
    int damage = attacker.attack(defender);

    string message = label(attacker) + " attacked " + label(defender) + " for " +
        to_string(damage) + " damage (HP " + to_string(defender.getHealth()) + "/" +
        to_string(defender.getMaxHealth()) + ").";
    return message + handleElimination(defender);
}

//=================================
// useSpecial
// The Game doesn't need to know which kind of character this is.
// getSpecialTarget() and useSpecial() are virtual, so the right version
// runs for a Warrior, Archer, or Mage (polymorphism).
//
// The Game checks the things that need the Board (range, line, which square).
// The character's own useSpecial() checks the rest. Those throw runtime_error,
// so they are turned into InvalidActionException here.
//=================================
string Game::useSpecial(Character& user, const Position& target)
{
    checkCanAct(user);
    if (!user.canUseSpecial())
    {
        throw InvalidActionException(label(user) + "'s " + user.getSpecialName() +
            " can't be used right now (it's on cooldown, out of uses, or already active).");
    }

    Character* targetCharacter = &user;   // Shield targets the user itself

    if (user.getSpecialTarget() == SpecialTarget::Enemy)        // Power Shot
    {
        targetCharacter = &getTargetAt(target);
        if (targetCharacter->getOwner() == user.getOwner())
        {
            throw InvalidActionException(user.getSpecialName() + " can't target your own characters.");
        }
        checkAttackLine(user, *targetCharacter, user.getSpecialRange());
    }
    else if (user.getSpecialTarget() == SpecialTarget::Ally)    // Heal
    {
        targetCharacter = &getTargetAt(target);
        if (targetCharacter->getOwner() != user.getOwner())
        {
            throw InvalidActionException(user.getSpecialName() + " can only target your own characters.");
        }
        int distance = user.getPosition().distanceTo(targetCharacter->getPosition());
        if (distance > user.getSpecialRange())
        {
            throw InvalidActionException("That character is " + to_string(distance) +
                " squares away. " + user.getSpecialName() + " reaches " +
                to_string(user.getSpecialRange()) + ".");
        }
        if (targetCharacter->isFullHealth())
        {
            // Team rule: healing someone at full health is an error, so the heal isn't wasted
            throw InvalidActionException(label(*targetCharacter) + " is already at full health.");
        }
    }

    int healthBefore = targetCharacter->getHealth();
    try
    {
        user.useSpecial(*targetCharacter);
    }
    catch (const GameException&)
    {
        throw;   // already our type, pass it on
    }
    catch (const runtime_error& e)
    {
        throw InvalidActionException(e.what());
    }

    // Build the message from what actually changed
    string message = label(user) + " used " + user.getSpecialName();
    if (user.getSpecialTarget() == SpecialTarget::Self)
    {
        message += ".";
    }
    else
    {
        int change = targetCharacter->getHealth() - healthBefore;
        message += " on " + label(*targetCharacter) + ": ";
        message += (change >= 0) ? "+" + to_string(change) + " HP" : to_string(-change) + " damage";
        message += " (HP " + to_string(targetCharacter->getHealth()) + "/" +
            to_string(targetCharacter->getMaxHealth()) + ").";
    }
    return message + handleElimination(*targetCharacter);
}

//=================================
// usePotion
// The potion works out the new health (capped at max) and the Inventory
// removes it after use. restoreHealth() adds the difference.
//=================================
string Game::usePotion(Character& user, int itemIndex)
{
    checkCanAct(user);
    Inventory& inventory = user.getInventory();

    if (inventory.isEmpty())
    {
        throw InventoryException(label(user) + " doesn't have any items.");
    }
    if (user.isFullHealth())
    {
        throw InvalidActionException(label(user) + " is already at full health.");
    }

    int healthBefore = user.getHealth();
    int newHealth = inventory.useItem(itemIndex, healthBefore, user.getMaxHealth());
    user.restoreHealth(newHealth - healthBefore);

    return label(user) + " used a Health Potion: +" + to_string(user.getHealth() - healthBefore) +
        " HP (HP " + to_string(user.getHealth()) + "/" + to_string(user.getMaxHealth()) + ").";
}

//=================================
// transferItem
// Gives one item to an ally standing right next to the giver.
// Inventory::transferItem() moves the unique_ptr, so the item changes owner
// without being copied or deleted. It also throws if the receiver is full.
//=================================
string Game::transferItem(Character& giver, int itemIndex, const Position& receiverSquare)
{
    checkCanAct(giver);
    if (giver.getInventory().isEmpty())
    {
        throw InventoryException(label(giver) + " doesn't have any items to give.");
    }

    Character& receiver = getTargetAt(receiverSquare);
    if (&receiver == &giver)
    {
        throw InvalidActionException("A character can't give an item to itself.");
    }
    if (receiver.getOwner() != giver.getOwner())
    {
        throw InvalidActionException("You can only give items to your own characters.");
    }
    if (giver.getPosition().distanceTo(receiver.getPosition()) != 1)
    {
        throw InvalidActionException(
            "The two characters have to be right next to each other (up, down, left or right).");
    }

    giver.getInventory().transferItem(itemIndex, receiver.getInventory());
    return label(giver) + " gave an item to " + label(receiver) + ".";
}

//=================================
// defend
// Defend and Shield can't be on at the same time.
// dynamic_cast returns nullptr if the character isn't a Warrior.
//=================================
string Game::defend(Character& user)
{
    checkCanAct(user);
    if (user.isDefending())
    {
        throw InvalidActionException(label(user) + " is already defending.");
    }
    const Warrior* warrior = dynamic_cast<const Warrior*>(&user);
    if (warrior != nullptr && warrior->isShieldActive())
    {
        throw InvalidActionException("Defend can't be combined with Shield.");
    }

    user.defend();
    return label(user) + " is defending. The next hit does 25% less damage.";
}

//=================================
string Game::pass(const Character& user) const
{
    checkCanAct(user);
    return label(user) + " passed.";
}

//=================================
// endTurn
// 1. Count down durations and cooldowns for the player who just went
//    (Archer's Power Shot cooldown, in Archer::endTurn()).
// 2. Check for a winner.
// 3. Switch players, and start the new player's turn, which ends their
//    old Defend and Shield (in Character/Warrior::startTurn()).
//=================================
void Game::endTurn()
{
    if (gameOver)
    {
        throw InvalidActionException("The game is already over.");
    }

    getCurrentPlayer().endTurn();

    if (!getOpponent().hasSurvivors())
    {
        gameOver = true;
        winnerId = currentPlayerId;
        return;
    }

    currentPlayerId = (currentPlayerId == 1) ? 2 : 1;
    turnNumber++;
    getCurrentPlayer().startTurn();
}
