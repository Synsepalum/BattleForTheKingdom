# OOP Concepts Report

This report covers each OOP concept the project requires. For each one it says where it appears in our code, why we used it, and how it makes the design better.

| Concept | Main places |
|---|---|
| Encapsulation | `Character`, `Inventory`, `Board`, `Game` |
| Abstraction | `Character`, `Item`, `Game` vs `Menu` |
| Inheritance | `Warrior`/`Archer`/`Mage` from `Character`, `HealthPotion` from `Item`, the exception classes |
| Polymorphism | `reduceDamage`, `startTurn`/`endTurn`, `useSpecial`, `printStatus`, `Item::use` |
| Composition / Aggregation | `Game`, `Player`, `Character`, `Inventory`, `Board`, `Menu` |
| Object Lifecycle | Constructors with initializer lists, virtual destructors, deleted copy constructors |
| Operator Overloading | `Position` `==` `!=` `+`, `<<` for `Character` and `Board` |
| Exceptions | `GameException` and its subclasses, the try/catch in `Menu` |
| Memory Management | `unique_ptr` and `make_unique`, moving items, non-owning pointers |
| Const Correctness | Getters, `const` reference parameters, `const` overloads, `static const` values |

---

## 1. Encapsulation

**Where**
- `Character` keeps `health`, `maxHealth`, `attackPower`, `position`, `defending` and `inventory` **private**. The only ways to change health are `takeDamage()` and `restoreHealth()`.
- `Character::reduceDamage()` is **protected**. Derived classes can override it, but outside code can't call it.
- `Inventory` keeps its `items` vector and `validateIndex()` private. Items can only be added through `addItem()`, which refuses a 4th item.
- `Board` keeps the `obstacle` and `occupant` grids private. A character can only be put on the board through `placeCharacter()` and `moveCharacter()`, which check the square first.
- `Game` keeps its helper checks (`checkCanAct()`, `getTargetAt()`, `checkAttackLine()`, `handleElimination()`) private.

**Why**
Each class has rules about what its data is allowed to be. Health has to stay between 0 and the max, an inventory can't hold more than 3 items, and two characters can't be on the same square. If the data were public, any part of the program could break those rules by accident.

**How it helps**
The rules are written in one place. `takeDamage()` stops health at 0 and `restoreHealth()` stops it at the max and refuses to revive, so no other class has to remember to do this. When we tested these rules once in `FighterTests`, they were true for the whole program.

---

## 2. Abstraction

**Where**
- `Character` is an **abstract class**. It has five pure virtual functions (`= 0`): `getSpecialName()`, `getSpecialTarget()`, `getSpecialRange()`, `canUseSpecial()` and `useSpecial()`. You can't create a plain `Character`, only a `Warrior`, `Archer` or `Mage`.
- `Item` is abstract with the pure virtual `use()`.
- `Game` gives `Menu` simple functions like `attack(attacker, square)` and `useSpecial(user, square)`. `Menu` doesn't know how range, line of sight or cooldowns are checked.
- `Board::canMove()` hides the breadth-first search (BFS) it uses to find a path. Callers just get true or false.
- Every class is split into a header (`include/*.h`, what it does) and a source file (`src/*.cpp`, how it does it).

**Why**
Every character has a special ability, but each one works differently. The base class says "every character has one" without saying how. In the same way, `Menu` only needs to know what actions exist, not how they're checked.

**How it helps**
Code that uses a `Character` or an `Item` doesn't depend on the details of any one type. `Menu` could be replaced with a different interface (like a GUI) without touching the rules in `Game`.

---

## 3. Inheritance

**Where**
- `Warrior`, `Archer` and `Mage` inherit from `Character` (public inheritance, "a Warrior **is a** Character"). Each constructor passes its stats up, for example `Warrior(int owner) : Character("Warrior", "Warrior", owner, 100, 25, 2, 1)`.
- `HealthPotion` inherits from `Item`.
- `GameException` inherits from `std::runtime_error`, and `InventoryException` and `InvalidActionException` inherit from `GameException`.

**Why**
All three characters share most of their behavior: health, taking damage, normal attacks, Defend, moving and having an inventory. Only the stats and the special ability are different.

**How it helps**
The shared code is written once in `Character`. `Warrior.cpp`, `Archer.cpp` and `Mage.cpp` are short because they only contain what's special about them. A bug fix in `Character::takeDamage()` fixes it for all three. Because the exceptions share a base class, one `catch (const GameException&)` catches every kind of game error.

---

## 4. Polymorphism

**Where**
- **`reduceDamage()`:** `Character::takeDamage()` calls the virtual `reduceDamage()`. For most characters this runs the base version (Defend, 25% less). For a Warrior it runs `Warrior::reduceDamage()` (Shield, 50% less), which falls back to the base version if Shield isn't up.
- **Turn hooks:** `Player::startTurn()` and `Player::endTurn()` loop over `Character*` pointers and call the virtual `startTurn()`/`endTurn()`. A Warrior's Shield ends in `Warrior::startTurn()`, and an Archer's cooldown counts down in `Archer::endTurn()`.
- **Special abilities:** `Game::useSpecial()` works with a `Character&`. It calls `getSpecialTarget()`, `getSpecialRange()` and `useSpecial()`, and the right version runs for each type.
- **Printing:** `operator<<` for `Character` calls the virtual `printStatus()`. A Warrior adds `[Shield up]`, an Archer adds its Power Shot status, and a Mage adds its heals left.
- **Items:** `Inventory::useItem()` calls `use()` through a `unique_ptr<Item>`, which runs `HealthPotion::use()`.

**Why**
`Player`, `Game` and `Menu` hold characters as `Character*` or `Character&` and don't need to know the exact type. The behavior that's different for each type lives in that type's class.

**How it helps**
There are no long `if (type == "Warrior") ... else if (type == "Archer")` chains in `Game`. Adding a new character would mean writing one new subclass, without changing `Game::useSpecial()` or `Player`.

There's one place where we check the exact type: `Game::defend()` uses `dynamic_cast<const Warrior*>` to stop Defend while Shield is up. Only Warriors have a Shield, so this rule only applies to them.

---

## 5. Composition and Aggregation

**Where (composition, the owner creates and destroys the part)**
- `Game` **has** a `Board` and two `Player` objects as members.
- `Player` **owns** its three characters through `vector<unique_ptr<Character>>`.
- `Character` **has** a `Position` and an `Inventory` as members.
- `Inventory` **owns** its items through `vector<unique_ptr<Item>>`.

**Where (aggregation and association, using something it doesn't own)**
- `Board` keeps `Character* occupant[8][8]`. It points to the characters standing on each square but never deletes them, because the `Player` owns them.
- `Menu` keeps a `Game&` reference. `main()` creates the `Game`, and `Menu` only uses it.

**Why**
Every object needs one clear owner, so it gets deleted exactly once. A character belongs to a player for the whole game. The board only needs to know where characters are, and characters move around and get removed from the board without being destroyed.

**How it helps**
Each part's lifetime is easy to follow. When the `Game` ends, it destroys its `Player`s, which destroy their characters, which destroy their inventories and items. When a character is eliminated, `Game::handleElimination()` takes it off the `Board`, but the `Player` still has it, so it can be shown as `[Eliminated]` and deleted safely at the end.

---

## 6. Object Lifecycle

**Where**
- **Constructors with initializer lists:** `Character`'s constructor sets every member before its body runs, and checks that the owner is 1 or 2. `Game::Game()` creates the board and players in its initializer list, then places all six characters and hands out potions, so a new `Game` is ready to play.
- **Virtual destructors:** `Character` and `Item` both have virtual destructors. Characters and items are deleted through base-class pointers (`unique_ptr<Character>`, `unique_ptr<Item>`), and the virtual destructor makes sure the derived part is destroyed too.
- **Deleted copy constructors:** `Player` and `Game` delete their copy constructor and copy assignment (`= delete`).

**Why**
An object should be valid from the moment it's created. A `Player` can't be copied, because two copies would both try to own and delete the same characters.

**How it helps**
There's no half-built state to worry about: a `Game` has its full board and characters right after construction. The compiler stops anyone from copying a `Player` or `Game` by mistake.

---

## 7. Operator Overloading

**Where**
- `Position::operator==` and `operator!=` compare two squares. `Board` uses them all the time, for example `if (from == to)` in `Board::canMove()`.
- `Position::operator+` adds two positions (row + row, column + column). It's there for stepping by an offset, though the current code builds new positions directly instead.
- `operator<<` for `Character` prints a character's status line, like `cout << *character`.
- `operator<<` for `Board` (a `friend` function) prints the whole grid, like `cout << game.getBoard()`.

**Why**
Comparing and printing squares, characters and boards happens all over the program, and these are natural things to do with those types.

**How it helps**
`if (current == to)` is easier to read than comparing rows and columns by hand every time. Printing with `<<` works like printing any other value, and because the `Character` version calls the virtual `printStatus()`, it automatically shows each type's extra status.

---

## 8. Exceptions

**Where**
- **Custom exception classes** in `Exceptions.h`:
  - `GameException`, which inherits from `std::runtime_error`, is the base for all game errors.
  - `InventoryException` is for item problems: a full inventory, a bad item slot, having no items.
  - `InvalidActionException` is for actions the rules don't allow.
- **throw:**
  - `Inventory::addItem()` throws `InventoryException("Inventory is full.")`.
  - `HealthPotion::use()` throws `InvalidActionException` at full health.
  - Every action in `Game` throws `InvalidActionException` when a check fails, for example "You can't attack your own characters."
- **try/catch:**
  - `Menu::doAction()` wraps every action in one try/catch. When it catches a `GameException`, it shows the message and lets the player pick again.
  - `Game::moveCharacter()` catches `Board`'s `invalid_argument` and throws it again as an `InvalidActionException`.
  - `Game::useSpecial()` does the same with the `runtime_error`s from `Warrior`, `Archer` and `Mage`.
  - `Menu::readInt()` catches the error from `stoi()` when the player types letters.

**Why**
An invalid action can be found deep inside the game, like inside `Inventory` or `Board`, but it has to be shown to the player at the top, in `Menu`. Exceptions carry the error and its message up to where it can be handled.

**How it helps**
Every action in `Game` does all its checks before changing anything, so when an exception is thrown, nothing has changed. That's why an invalid action doesn't use up the turn: the menu catches it and asks again. Turning the standard exceptions into our own means `Menu` only has to catch `GameException` for game rules. We still use normal `if` checks for simple input, like `readInt()` checking the number range.

---

## 9. Memory Management

**Where**
- `Player` creates its characters with `make_unique<Warrior>(id)`, `make_unique<Archer>(id)` and `make_unique<Mage>(id)`.
- `Game::giveStartingPotions()` creates potions with `make_unique<HealthPotion>()`, and `Inventory::addItem()` takes them over with `move()`.
- `Inventory::transferItem()` moves the `unique_ptr` to the other inventory, so the item changes owner without being copied or deleted.
- `Board` and `Menu` use plain pointers and references that don't own anything.
- There is no `new` or `delete` anywhere in the project.

**Why**
Manual `new`/`delete` makes it easy to leak memory or delete something twice. `unique_ptr` deletes its object automatically when its owner is destroyed.

**How it helps**
Ownership is visible in the code. A `unique_ptr` means "I own this" and a plain pointer means "I'm only looking at this." We ran a full game with AddressSanitizer (`g++ -fsanitize=address`), and it reported no leaks or memory errors.

---

## 10. Const Correctness

**Where**
- **const methods:** all getters (`getHealth() const`, `getOwner() const`, `getPosition() const`), the checks in `Board` (`isEmpty() const`, `canMove() const`, `hasClearLine() const`), and `Player::hasSurvivors() const`.
- **const reference parameters:** `Board` and `Game` take squares as `const Position&`, and `Character`'s constructor takes `const string&`.
- **const and non-const overloads:**
  - `Character::getInventory()` has a `const` version that only allows looking, and a non-const version that lets `Game` use and transfer items.
  - `Game::getBoard()` works the same way: the `const` version is for code that only reads the board, like printing it, and the non-const version is for tests that need to set up a situation.
- **static const values:** `Board::SIZE = 8`, `Inventory::MAX_CAPACITY = 3`, and `Archer::POWER_SHOT_DAMAGE`, `POWER_SHOT_RANGE` and `POWER_SHOT_COOLDOWN`.

**Why**
It makes clear which functions only read and which ones change things, and it avoids copying objects when they're passed into a function.

**How it helps**
The compiler catches mistakes. For example, `Board::canMove()` is a `const` function, so checking whether a move is legal can never move a character by accident. The game's numbers have names instead of being typed out in many places.