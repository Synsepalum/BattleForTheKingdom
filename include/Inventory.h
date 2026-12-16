#ifndef INVENTORY_H
#define INVENTORY_H

#include "Item.h"
#include <vector>
#include <memory>
using namespace std;

class Inventory 
{
private:
    vector<unique_ptr<Item>> items;
    static const int MAX_CAPACITY = 3;

    void validateIndex(int index) const;

public:
    Inventory() = default;

    bool isFull() const;
    bool isEmpty() const;
    int getSize() const;

    void addItem(unique_ptr<Item>&& item);

    void removeItem(int index);

    int useItem(int index, int currentHP, int maxHP);

    void transferItem(int index, Inventory& receiver);

    void displayInventory() const;
};

#endif
