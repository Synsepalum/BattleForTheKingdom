#include "Exceptions.h"
//======================================================
GameException::GameException(const string& message)
    : runtime_error(message) {}
//======================================================
InventoryException::InventoryException(const string& message)
    : GameException(message) {}
//======================================================
InvalidActionException::InvalidActionException(const string& message)
    : GameException(message) {}
