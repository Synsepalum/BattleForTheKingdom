#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <stdexcept>
#include <string>
using namespace std;

class GameException : public runtime_error 
{
public:
    GameException(const string& message);
};

class InventoryException : public GameException 
{
public:
    InventoryException(const string& message);
};

class InvalidActionException : public GameException 
{
public:
    InvalidActionException(const string& message);
};

#endif
