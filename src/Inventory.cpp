#include "Inventory.h"
#include "Exceptions.h"
#include <iostream>
#include <utility>
using namespace std;
//=========================================
bool Inventory::isFull() const 
{
    return getSize() >= MAX_CAPACITY;
}
//=========================================
bool Inventory::isEmpty() const 
{
    return items.empty();
}
//=========================================
int Inventory::getSize() const 
{
    return static_cast<int>(items.size());
}
//=========================================
void Inventory::validateIndex(int index) const 
{
    if (index < 0 || index >= getSize()) 
    {
        throw InventoryException("Invalid item selection.");
    }
}
//=========================================
void Inventory::addItem(unique_ptr<Item>&& item) 
{

    if (isFull()) 
    {
        throw InventoryException("Inventory is full.");
    }

    if (!item) 
    {
        throw InventoryException("Invalid item.");
    }

    items.push_back(move(item));
}
//=========================================
void Inventory::removeItem(int index) 
{
    validateIndex(index);

    items.erase(items.begin() + index);
}
//=========================================
int Inventory::useItem(int index, int currentHP, int maxHP) 
{

    validateIndex(index);

    int newHP = items[index]->use(currentHP, maxHP);

    removeItem(index);

    return newHP;
}
//=========================================
void Inventory::transferItem(int index, Inventory& receiver)
{

    validateIndex(index);

    if (this == &receiver) 
    {
        throw InvalidActionException(
            "Cannot transfer an item to yourself."
        );
    }

    if (receiver.isFull()) 
    {
        throw InventoryException(
            "Receiving inventory is full."
        );
    }

    receiver.addItem(move(items[index]));

    removeItem(index);
}
//=========================================
void Inventory::displayInventory() const 
{

    cout << "Inventory: "
         << getSize() << "/"
         << MAX_CAPACITY << endl;

    if (isEmpty()) 
    {
        cout << "Inventory is empty." << endl;
        return;
    }

    for (int i = 0; i < getSize(); i++) {
        cout << i + 1 << ". "
             << items[i]->getName()
             << endl;
    }
}
//=========================================
