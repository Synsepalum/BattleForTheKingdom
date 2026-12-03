#ifndef ITEM_H
#define ITEM_H

#include <string>
using namespace std;

class Item 
{
private:
    std::string name;

public:
    Item(const std::string& name);

    virtual ~Item();

    string getName() const;

    virtual int use(int currentHP, int maxHP) const = 0;
};

#endif
