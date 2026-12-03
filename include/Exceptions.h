#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <stdexcept>
#include <string>
using namespace std;

class InventoryException : public std::runtime_error 
{
public:
    InventoryException(const std::string& message)
        : runtime_error(message) {}
};

class InvalidActionException : public std::runtime_error 
{
public:
    InvalidActionException(const std::string& message)
        : runtime_error(message) {}
};

#endif
