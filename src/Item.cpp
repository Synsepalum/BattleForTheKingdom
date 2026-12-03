#include "Item.h"
//=================================
Item::Item(const string& name) 
{
    this->name = name;
}
//=================================
Item::~Item() = default;
//=================================
string Item::getName() const 
{
    return name;
}
//=================================
