#ifndef GAME_H
#define GAME_H

#include <string>
#include "Board.h"
#include "Player.h"
#include "Position.h"
#include "Character.h"
using namespace std;

// Game: runs the rules of one match.
// It OWNS the Board and both Players (composition). When the Game is
// destroyed, they are destroyed too, and each Player deletes its characters.
//
// Game only does the rules. It never prints or reads input. Every action
// returns a message saying what happened, and the Menu decides how to show it.
// That keeps the game logic separate from the console interface.
//
// Every action checks everything first and throws InvalidActionException
// if something is wrong. Because nothing changes before the throw, an
// invalid action doesn't use up the turn. The Menu catches it and lets
// the player pick again.
class Game
{
private:
    Board board;
    Player player1;
    Player player2;
    int currentPlayerId;   // 1 or 2
    int turnNumber;        // starts at 1, goes up by 1 every time a player's turn ends
    bool gameOver;
    int winnerId;          // 0 until someone wins

    // Gives each player's Warrior and Archer one Health Potion.
    // The Mage starts with none.
    void giveStartingPotions(Player& player);

    // Throws if the character can't act this turn
    // (it belongs to the other player, or it's eliminated)
    void checkCanAct(const Character& character) const;

    // Returns the character on that square, or throws if there isn't one
    Character& getTargetAt(const Position& p) const;

    // Throws with a clear reason if "from" can't hit "to" within range:
    // not a straight line, too far, or something in the way
    void checkAttackLine(const Character& attacker, const Character& target, int range) const;

    // If the target was knocked down to 0, takes it off the board
    // and returns the elimination message. Otherwise returns "".
    string handleElimination(Character& target);

    // "Player 2's Archer", used in every message
    static string label(const Character& character);

public:
    // Sets up a new game: creates the board and both players, places
    // all 6 characters at their starting squares, hands out the potions,
    // and starts Player 1's turn.
    Game();

    // A Game can't be copied (it owns the Players, which can't be copied either)
    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;

    // ---------- Getters ----------
    const Board& getBoard() const;
    Board& getBoard();               // non-const version is for tests
    Player& getPlayer(int id);
    const Player& getPlayer(int id) const;
    Player& getCurrentPlayer();
    const Player& getCurrentPlayer() const;
    Player& getOpponent();
    int getCurrentPlayerId() const;
    int getTurnNumber() const;
    bool isOver() const;
    int getWinnerId() const;         // 0 if nobody has won yet

    // ---------- Movement (optional, before the action) ----------
    // Moves up to the character's move range. Moving to the square it's
    // already on counts as staying put.
    void moveCharacter(Character& character, const Position& destination);

    // ---------- Actions (pick ONE per turn) ----------
    // Normal attack on the enemy standing on "target"
    string attack(Character& attacker, const Position& target);

    // Shield (no target), Power Shot (enemy square), or Heal (ally square).
    // For Shield, "target" is ignored.
    string useSpecial(Character& user, const Position& target);

    // Uses the item in that inventory slot (0 = first item)
    string usePotion(Character& user, int itemIndex);

    // Gives the item in that slot to the ally standing on "receiverSquare"
    string transferItem(Character& giver, int itemIndex, const Position& receiverSquare);

    // Next hit does 25% less damage
    string defend(Character& user);

    // Does nothing, just a message
    string pass(const Character& user) const;

    // ---------- Ending the turn ----------
    // Updates durations and cooldowns, checks for a winner, and if the
    // game isn't over, switches to the other player.
    void endTurn();
};

#endif
