#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <stdexcept>
#include <string>
using namespace std;

class InventoryException : public runtime_error 
{
public:
    InventoryException(const string& message)
        : runtime_error(message) {}
};

class InvalidActionException : public runtime_error 
{
public:
    InvalidActionException(const string& message)
        : runtime_error(message) {}
};

#endif
