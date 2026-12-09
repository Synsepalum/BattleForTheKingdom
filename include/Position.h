#ifndef POSITION_H
#define POSITION_H

// A square on the 8x8 battlefield, written as (row, col).
class Position 
{
public:
    static const int BOARD_SIZE = 8;

    // Constructors
    Position();               
    Position(int row, int col);

    // Getters 
    int getRow() const;
    int getCol() const;

    // True if the square is on the 8x8 board
    bool isInBounds() const;

    // Number of steps between two squares, up/down/left/right only
    int distanceTo(const Position& other) const;

    // True if both squares are in the same row or the same column
    bool isStraightLineWith(const Position& other) const;

    // Operator overloading
    bool operator==(const Position& other) const;
    bool operator!=(const Position& other) const;
    Position operator+(const Position& other) const;   

    void print() const;

private:
    int row;
    int col;
};

#endif