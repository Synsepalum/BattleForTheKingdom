#include "Menu.h"
#include "Exceptions.h"
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <vector>
#include <cctype>
using namespace std;

// Thrown when the player picks "Exit" or the input ends.
// run() catches it and stops the game cleanly. It isn't an error,
// so it doesn't inherit from GameException.
struct ExitRequested {};

//=================================
// Constructor
//=================================
Menu::Menu(Game& game) : game(game) {}

//=================================
// readLine
//=================================
string Menu::readLine(const string& prompt)
{
    cout << prompt;
    string line;
    if (!getline(cin, line))
    {
        throw ExitRequested();   // no more input
    }
    return line;
}

//=================================
// readInt
// stoi() throws if the text isn't a number, and "pos" tells us if
// there was extra text after the number (like "2abc"). Both count as bad input.
//=================================
int Menu::readInt(const string& prompt, int min, int max)
{
    while (true)
    {
        string line = readLine(prompt);
        try
        {
            size_t pos = 0;
            int value = stoi(line, &pos);
            while (pos < line.size() && isspace((unsigned char)line[pos]))
            {
                pos++;
            }
            if (pos == line.size() && value >= min && value <= max)
            {
                return value;
            }
        }
        catch (const exception&)
        {
            // not a number, falls through to the message below
        }
        cout << "Please enter a number from " << min << " to " << max << "." << endl;
    }
}

//=================================
// readPosition
// Commas and parentheses are turned into spaces, so "3 4", "3,4"
// and "(3, 4)" all work.
//=================================
bool Menu::readPosition(const string& prompt, Position& result)
{
    while (true)
    {
        string line = readLine(prompt);
        for (char& ch : line)
        {
            if (ch == ',' || ch == '(' || ch == ')')
            {
                ch = ' ';
            }
        }

        istringstream in(line);
        string first;
        if (!(in >> first))
        {
            return false;   // empty line = go back
        }

        istringstream numbers(line);
        int row, col;
        string extra;
        if (numbers >> row >> col && !(numbers >> extra))
        {
            result = Position(row, col);
            return true;
        }
        cout << "Please type a row and a column, like: 3 4 (or press Enter to go back)" << endl;
    }
}

//=================================
// showTurnInfo
// Uses operator<< for the Board and for each Character.
//=================================
void Menu::showTurnInfo() const
{
    cout << endl << "==================================================" << endl;
    cout << "Turn: " << game.getTurnNumber()
         << "    Current Player: Player " << game.getCurrentPlayerId() << endl << endl;
    cout << game.getBoard() << endl;

    for (int id = 1; id <= 2; id++)
    {
        const Player& player = game.getPlayer(id);
        cout << "Player " << id << ":" << endl;
        for (int i = 0; i < player.getCharacterCount(); i++)
        {
            const Character* character = player.getCharacter(i);
            cout << "  " << *character
                 << "  Items: " << character->getInventory().getSize() << "/3" << endl;
        }
    }
    cout << endl;
}

//=================================
// chooseCharacter
// Only living characters are listed.
//=================================
Character* Menu::chooseCharacter()
{
    vector<Character*> alive = game.getCurrentPlayer().getAliveCharacters();

    cout << "Select a character:" << endl;
    for (size_t i = 0; i < alive.size(); i++)
    {
        cout << "  " << (i + 1) << ". " << alive[i]->getType()
             << " (HP: " << alive[i]->getHealth() << "/" << alive[i]->getMaxHealth() << ")" << endl;
    }
    cout << "  0. Exit game" << endl;

    int choice = readInt("Selection: ", 0, static_cast<int>(alive.size()));
    if (choice == 0)
    {
        return nullptr;
    }
    return alive[choice - 1];
}

//=================================
// moveStep
// Moving is optional. Pressing Enter skips it.
// A bad move prints the reason and asks again.
//=================================
void Menu::moveStep(Character& character)
{
    while (true)
    {
        Position destination;
        string prompt = "Move " + character.getType() + " (up to " +
            to_string(character.getMoveRange()) + " squares). Enter row and column, or press Enter to stay: ";
        if (!readPosition(prompt, destination))
        {
            return;   // chose not to move
        }

        try
        {
            game.moveCharacter(character, destination);
            cout << character.getType() << " is now at (" << destination.getRow()
                 << ", " << destination.getCol() << ")." << endl << endl;
            cout << game.getBoard() << endl;
            return;
        }
        catch (const exception& e)
        {
            cout << "Can't move there: " << e.what() << endl;
        }
    }
}

//=================================
// chooseItem
//=================================
int Menu::chooseItem(Character& character)
{
    Inventory& inventory = character.getInventory();
    inventory.displayInventory();
    if (inventory.isEmpty())
    {
        return -1;
    }
    int choice = readInt("Which item? (0 to go back): ", 0, inventory.getSize());
    return choice - 1;   // 0 becomes -1, which means go back
}

//=================================
// doAction
// One try/catch covers every action. Game throws InvalidActionException
// or InventoryException (both are GameExceptions) when an action isn't
// allowed, and nothing has changed yet when that happens. So the message
// is shown, false is returned, and the player picks again.
//=================================
bool Menu::doAction(Character& character)
{
    cout << "Choose an action for " << character.getType() << ":" << endl;
    cout << "  1. Attack  2. Special Ability (" << character.getSpecialName() << ")" << endl;
    cout << "  3. Use Potion  4. Transfer Item" << endl;
    cout << "  5. Defend  6. Pass" << endl;
    int choice = readInt("Action: ", 1, 6);

    try
    {
        string message;
        Position target;

        switch (choice)
        {
        case 1:
            if (!readPosition("Attack which square? (row col, Enter to go back): ", target))
                return false;
            message = game.attack(character, target);
            break;

        case 2:
            if (character.getSpecialTarget() != SpecialTarget::Self &&
                !readPosition("Use " + character.getSpecialName() +
                              " on which square? (row col, Enter to go back): ", target))
                return false;
            message = game.useSpecial(character, target);
            break;

        case 3:
        {
            int item = chooseItem(character);
            if (item < 0)
                return false;
            message = game.usePotion(character, item);
            break;
        }

        case 4:
        {
            int item = chooseItem(character);
            if (item < 0)
                return false;
            if (!readPosition("Give it to the ally on which square? (row col, Enter to go back): ", target))
                return false;
            message = game.transferItem(character, item, target);
            break;
        }

        case 5:
            message = game.defend(character);
            break;

        case 6:
            message = game.pass(character);
            break;
        }

        cout << message << endl;
        return true;
    }
    catch (const GameException& e)
    {
        cout << "Not allowed: " << e.what() << endl << "Pick another action." << endl;
    }
    catch (const exception& e)
    {
        // safety net for any other error, so the game never crashes
        cout << "Error: " << e.what() << endl << "Pick another action." << endl;
    }
    return false;
}

//=================================
// run
// One loop = one turn: pick a character, maybe move, do one action,
// then the Game ends the turn and switches players.
//=================================
void Menu::run()
{
    cout << "=== Battle for the Kingdom ===" << endl;
    cout << "Player 1 is W/A/M (top), Player 2 is w/a/m (bottom)." << endl;

    try
    {
        while (!game.isOver())
        {
            showTurnInfo();

            Character* character = chooseCharacter();
            if (character == nullptr)
            {
                cout << "Game exited. Goodbye!" << endl;
                return;
            }

            moveStep(*character);

            while (!doAction(*character))
            {
                // keep asking until an action works (Pass always works)
            }

            game.endTurn();
        }

        cout << endl << game.getBoard() << endl;
        cout << "*** Player " << game.getWinnerId() << " wins! ***" << endl;
    }
    catch (const ExitRequested&)
    {
        cout << endl << "Input ended. Exiting the game." << endl;
    }
}
