#include "Position.h"
#include <cstdlib>   
#include <iostream>   

using namespace std;

Position::Position() : row(0), col(0) {}

Position::Position(int row, int col) : row(row), col(col) {}

int Position::getRow() const 
{ 
    return row; 
}

int Position::getCol() const 
{ 
    return col;
}

bool Position::isInBounds() const 
{
    return row >= 0 && row < BOARD_SIZE &&
           col >= 0 && col < BOARD_SIZE;
}

int Position::distanceTo(const Position& other) const 
{
    return abs(row - other.row) + abs(col - other.col);
}

bool Position::isStraightLineWith(const Position& other) const 
{
    return row == other.row || col == other.col;
}

bool Position::operator==(const Position& other) const 
{
    return row == other.row && col == other.col;
}

bool Position::operator!=(const Position& other) const 
{
    return !(*this == other);
}

Position Position::operator+(const Position& other) const 
{
    return Position(row + other.row, col + other.col);
}

void Position::print() const 
{
    cout << "(" << row << ", " << col << ")";
}