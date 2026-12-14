#include "Board.h"
#include "Character.h"
#include <cctype>
#include <cstdlib>
#include <queue>
#include <stdexcept>
using namespace std;

//======================================
// Constructor
// Every square starts empty, then the two
// obstacles from the project layout are added
//======================================
Board::Board()
{
    for (int r = 0; r < SIZE; r++)
    {
        for (int c = 0; c < SIZE; c++)
        {
            obstacle[r][c] = false;
            occupant[r][c] = nullptr;
        }
    }

    obstacle[2][3] = true;
    obstacle[4][4] = true;
}

//======================================
// Starting spots
// Player 1: Warrior (0,0), Archer (0,1), Mage (0,2)
// Player 2: Warrior (7,5), Archer (7,6), Mage (7,7)
//======================================
Position Board::startingPosition(int owner, const string& type)
{
    int col;
    if (type == "Warrior")
        col = 0;
    else if (type == "Archer")
        col = 1;
    else if (type == "Mage")
        col = 2;
    else
        throw invalid_argument("Unknown character type: " + type);

    if (owner == 1)
        return Position(0, col);
    if (owner == 2)
        return Position(SIZE - 1, col + 5);

    throw invalid_argument("Owner must be player 1 or 2.");
}

//======================================
// Looking at squares
//======================================
bool Board::isInBounds(const Position& p) const
{
    return p.getRow() >= 0 && p.getRow() < SIZE &&
           p.getCol() >= 0 && p.getCol() < SIZE;
}

bool Board::isObstacle(const Position& p) const
{
    return isInBounds(p) && obstacle[p.getRow()][p.getCol()];
}

bool Board::isOccupied(const Position& p) const
{
    return isInBounds(p) && occupant[p.getRow()][p.getCol()] != nullptr;
}

bool Board::isEmpty(const Position& p) const
{
    return isInBounds(p) && !isObstacle(p) && !isOccupied(p);
}

Character* Board::getCharacterAt(const Position& p) const
{
    if (!isInBounds(p))
        return nullptr;
    return occupant[p.getRow()][p.getCol()];
}

//======================================
// Puts a character on the board
//======================================
void Board::placeCharacter(Character* character, const Position& p)
{
    if (character == nullptr)
        throw invalid_argument("No character to place.");

    if (!isInBounds(p))
        throw invalid_argument("That square is off the board.");

    if (isObstacle(p))
        throw invalid_argument("That square has an obstacle.");

    if (isOccupied(p))
        throw invalid_argument("That square already has a character.");

    occupant[p.getRow()][p.getCol()] = character;
    character->setPosition(p);
}

//======================================
// Takes a character off the board
// (doesn't delete it, the Player owns it)
//======================================
void Board::removeCharacter(const Position& p)
{
    if (isInBounds(p))
        occupant[p.getRow()][p.getCol()] = nullptr;
}

//======================================
// Moves a character after checking the move
//======================================
void Board::moveCharacter(const Position& from, const Position& to, int movementRange)
{
    Character* mover = getCharacterAt(from);
    if (mover == nullptr)
        throw invalid_argument("There's no character on that square.");

    if (!isInBounds(to))
        throw invalid_argument("You can't move off the board.");

    if (from == to)
        return;   // choosing not to move is allowed

    if (isObstacle(to))
        throw invalid_argument("You can't move onto an obstacle.");

    if (isOccupied(to))
        throw invalid_argument("That square already has a character.");

    if (!canMove(from, to, movementRange))
        throw invalid_argument("That square is too far or the way is blocked.");

    occupant[from.getRow()][from.getCol()] = nullptr;
    occupant[to.getRow()][to.getCol()] = mover;
    mover->setPosition(to);
}

//======================================
// Up/down/left/right steps between two squares
//======================================
int Board::distance(const Position& a, const Position& b)
{
    return abs(a.getRow() - b.getRow()) + abs(a.getCol() - b.getCol());
}

//======================================
// Checks a move using a breadth-first search (BFS):
// spread out one step at a time from the start,
// only onto empty squares, and see if we reach
// the destination within movementRange steps.
//======================================
bool Board::canMove(const Position& from, const Position& to, int movementRange) const
{
    if (!isInBounds(from) || !isInBounds(to) || movementRange < 0)
        return false;

    if (from == to)
        return true;   // staying put is always allowed

    if (!isEmpty(to))
        return false;  // can't end on an obstacle or another character

    if (distance(from, to) > movementRange)
        return false;  // too far even in a straight path

    int steps[SIZE][SIZE];
    for (int r = 0; r < SIZE; r++)
        for (int c = 0; c < SIZE; c++)
            steps[r][c] = -1;   // -1 = not reached yet

    queue<Position> toVisit;
    toVisit.push(from);
    steps[from.getRow()][from.getCol()] = 0;

    const int rowChange[4] = { -1, 1, 0, 0 };
    const int colChange[4] = { 0, 0, -1, 1 };

    while (!toVisit.empty())
    {
        Position current = toVisit.front();
        toVisit.pop();
        int used = steps[current.getRow()][current.getCol()];

        if (current == to)
            return true;

        if (used == movementRange)
            continue;   // out of moves on this path

        for (int i = 0; i < 4; i++)
        {
            Position next(current.getRow() + rowChange[i],
                          current.getCol() + colChange[i]);

            if (isEmpty(next) && steps[next.getRow()][next.getCol()] == -1)
            {
                steps[next.getRow()][next.getCol()] = used + 1;
                toVisit.push(next);
            }
        }
    }

    return false;
}

//======================================
// Checks the squares between two spots
// in the same row or column
//======================================
bool Board::hasClearLine(const Position& from, const Position& to) const
{
    if (!isInBounds(from) || !isInBounds(to))
        return false;

    bool sameRow = from.getRow() == to.getRow();
    bool sameCol = from.getCol() == to.getCol();
    if (!sameRow && !sameCol)
        return false;   // diagonal or anywhere else isn't a straight line

    int rowStep = 0;
    int colStep = 0;
    if (to.getRow() > from.getRow()) rowStep = 1;
    if (to.getRow() < from.getRow()) rowStep = -1;
    if (to.getCol() > from.getCol()) colStep = 1;
    if (to.getCol() < from.getCol()) colStep = -1;

    Position current(from.getRow() + rowStep, from.getCol() + colStep);
    while (!(current == to))
    {
        if (!isEmpty(current))
            return false;   // obstacle or character in the way

        current = Position(current.getRow() + rowStep, current.getCol() + colStep);
    }

    return true;
}

//======================================
// Attack check: straight line, within range,
// nothing in between
//======================================
bool Board::canAttack(const Position& from, const Position& to, int attackRange) const
{
    if (from == to)
        return false;

    if (distance(from, to) > attackRange)
        return false;

    return hasClearLine(from, to);
}

//======================================
// Letter for a character on the map
//======================================
char Board::symbolFor(const Character* character) const
{
    char letter = character->getType()[0];   // 'W', 'A' or 'M'

    if (character->getOwner() == 1)
        return toupper(letter);
    return tolower(letter);
}

//======================================
// Prints the board
//======================================
void Board::display() const
{
    cout << *this;
}

ostream& operator<<(ostream& out, const Board& board)
{
    out << "    ";
    for (int c = 0; c < Board::SIZE; c++)
        out << c << ' ';
    out << '\n';

    for (int r = 0; r < Board::SIZE; r++)
    {
        out << ' ' << r << "  ";
        for (int c = 0; c < Board::SIZE; c++)
        {
            Position p(r, c);
            char symbol = '.';

            if (board.isObstacle(p))
                symbol = 'X';
            else if (board.isOccupied(p))
                symbol = board.symbolFor(board.getCharacterAt(p));

            out << symbol << ' ';
        }
        out << '\n';
    }

    out << "W/A/M = Player 1   w/a/m = Player 2   X = obstacle   . = empty\n";
    return out;
}
