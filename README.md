# Battle for the Kingdom

A two-player, turn-based strategy game for the console, written in C++17.

Each player controls a Warrior, an Archer and a Mage on an 8x8 battlefield. Players take turns moving one character and doing one action: attack, use a special ability, use a potion, give an item to a teammate, defend or pass. The first player to eliminate all three enemy characters wins.

## Team

We worked in three groups of two. Each group built two parts that connect to each other.

| Group | Member | What they built |
|---|---|---|
| 1. The Map | Devon | `Position`, initial and final UML diagrams |
| 1. The Map | Mahir | `Board` (grid, obstacles, starting spots, move and attack-line checks), `BoardTests` |
| 2. The Fighters | Mohammad | `Character` base class, `Warrior`, `Archer`, `FighterTests` |
| 2. The Fighters | Abdullah | `Mage` |
| 3. The Game | Vikunwat | `Item`, `HealthPotion`, `Inventory`, custom exceptions |
| 3. The Game | Jeremy | `Player`, `Game`, `Menu`, `main.cpp`, `PlayerTests`, `GameTests`, repo setup and merging |

Pull requests were reviewed by someone from a different group, so everyone saw code outside their own part.

## How to compile and run

You need a C++17 compiler (g++ 7 or newer). Run these from the main repo folder.

**Build the game:**
```
g++ -std=c++17 -Iinclude main.cpp src/*.cpp -o BattleForTheKingdom
```

**Run it:**
```
./BattleForTheKingdom        (Mac / Linux)
.\BattleForTheKingdom        (Windows)
```

**Build and run a test file** (same pattern for all four):
```
g++ -std=c++17 -Iinclude src/*.cpp tests/GameTests.cpp -o GameTests
./GameTests
```
The test files are `FighterTests`, `BoardTests`, `PlayerTests` and `GameTests`. See [docs/TESTING.md](docs/TESTING.md) for all of them.

`main.cpp` is in the top folder instead of `src/` on purpose. The test files build with `src/*.cpp`, and if `main.cpp` were in `src/` every test build would have two `main()` functions.

## How to play

The game starts right away with Player 1. Each turn looks like this:

1. **Pick a character.** Only living characters are listed. Enter `0` to exit the game.
2. **Move (optional).** Type a row and column like `3 4`, or press Enter to stay where you are.
3. **Pick one action:**
   1. Attack
   2. Special Ability (Shield, Power Shot or Heal)
   3. Use Potion
   4. Transfer Item
   5. Defend
   6. Pass

When an action needs a target, type the square the target is on. Press Enter at any target prompt to go back to the action menu.

If you type something that isn't allowed (letters instead of a number, a square that's too far, attacking your own character), the game explains why and asks again. It does not use up your turn. If your move worked but the action didn't, the move stays and you pick another action.

### The board

```
    0 1 2 3 4 5 6 7
 0  W A M . . . . .
 1  . . . . . . . .
 2  . . . X . . . .
 3  . . . . . . . .
 4  . . . . X . . .
 5  . . . . . . . .
 6  . . . . . . . .
 7  . . . . . w a m
```
`W A M` are Player 1's Warrior, Archer and Mage. `w a m` are Player 2's. `X` is an obstacle. Squares are written as (row, column).

### Characters

| Character | Health | Attack | Move | Attack range | Special |
|---|---|---|---|---|---|
| Warrior | 100 | 25 | 2 | 1 (next to) | Shield |
| Archer | 70 | 20 | 3 | 3 (straight line) | Power Shot |
| Mage | 60 | 30 | 2 | 1 (next to) | Heal |

- **Shield (Warrior):** the next hit does 50% less damage. It ends after one hit or when the Warrior's player starts their next turn. It can't be used while it's already up, and it can't be combined with Defend.
- **Power Shot (Archer):** 35 damage to an enemy up to 3 squares away in a straight line. After using it, the Archer can't use it on that player's next 2 turns. It's ready again on the 3rd.
- **Heal (Mage):** gives 20 health to a teammate (or the Mage itself) up to 2 squares away. It can be used twice per game.
- **Defend (anyone):** the next hit does 25% less damage. It ends after one hit or when that player's next turn starts.
- **Health Potion:** gives 30 health. Each player starts with two, one on the Warrior and one on the Archer. A character can hold up to 3 items.

### Rule decisions we made

The project description left a few things open, so the team agreed on these:

- **Rounding:** Shield takes `damage * 50 / 100` and Defend takes `damage * 75 / 100`, using integer division. For example, 25 damage becomes 12 with Shield and 18 with Defend.
- **When Shield and Defend end:** at the start of the owner's next turn, even if that character isn't the one picked.
- **Power Shot cooldown:** counted in the owner's turns. If Player 1 uses it on turn 1, it's locked on turns 3 and 5 and ready again on turn 7. (The turn number goes up every time either player finishes a turn.)
- **Distance:** counted in up/down/left/right steps. Heal range does not need a clear line, but attacks and Power Shot do.
- **Healing someone at full health** is refused, so the Mage doesn't waste one of its two heals.
- **Transfer** means the active character gives one item to a teammate right next to it.

## Architecture

```
main.cpp
  └── Menu  ── uses ──>  Game
                          ├── Board ··· points to ···> Characters (does not own them)
                          ├── Player 1 ── owns ──> Warrior, Archer, Mage
                          └── Player 2 ── owns ──> Warrior, Archer, Mage
                                                     └── each Character has
                                                         a Position and an Inventory
                                                           └── Inventory owns up to 3 Items
```

| Class | Job |
|---|---|
| `Position` | A square (row, column), with distance and the `==`, `!=` and `+` operators |
| `Board` | The 8x8 grid, obstacles, starting spots, printing, path check for moves (BFS) and clear-line check for attacks |
| `Character` (abstract) | Health, damage, Defend and turn hooks. Declares the special ability as pure virtual functions |
| `Warrior`, `Archer`, `Mage` | Each one's stats and special ability |
| `Item` (abstract), `HealthPotion` | Items a character can carry and use |
| `Inventory` | Up to 3 items per character, with add, use and transfer |
| `GameException`, `InventoryException`, `InvalidActionException` | Our custom errors |
| `Player` | Owns one player's three characters and checks if anyone is still alive |
| `Game` | All the rules: setup, the actions, elimination, turn order and the win check |
| `Menu` | All the console input and output |

UML diagrams are in `docs/uml/`.

## Key design decisions

- **Game does the rules and Menu does the screen.** `Game` never reads input. Each action returns a message, and `Menu` decides how to show it. This made the rules easy to test, since `GameTests` can call `Game` directly without typing anything.
- **Check everything first, then change things.** Every action in `Game` runs all its checks before it changes anything. If a check fails it throws `InvalidActionException`. That's how an invalid action never uses up the turn: nothing has changed yet, so the menu can just ask again.
- **Clear ownership with `unique_ptr`.** `Player` owns its characters and `Inventory` owns its items through `unique_ptr`, so they are deleted automatically and there is no `new` or `delete` anywhere. `Board` only keeps plain pointers to characters because it doesn't own them.
- **Special abilities use polymorphism.** `Game::useSpecial` never checks whether a character is a Warrior, Archer or Mage. It asks the character what kind of target it needs (`getSpecialTarget()`) and calls the virtual `useSpecial()`. Adding a new character type wouldn't need any change there.
- **New items are easy to add.** `Item` is an abstract class, and `Inventory` stores any `Item`. A new item type is one new subclass.
- **Turn hooks.** `Player::startTurn()` and `endTurn()` call `startTurn()`/`endTurn()` on all of that player's living characters. Each class handles its own timing (Shield and Defend end in `startTurn()`, the Power Shot cooldown counts down in `endTurn()`), so `Game` doesn't keep track of any timers.

## Testing

We have four automated test files with 187 checks in total, and all of them pass:

| File | Checks | What it covers |
|---|---|---|
| `tests/FighterTests.cpp` | 42 | Stats, damage, Defend, Shield, Power Shot cooldown, healing limits |
| `tests/BoardTests.cpp` | 44 | Setup, placing, movement, obstacles, attack lines |
| `tests/PlayerTests.cpp` | 26 | Owning characters, survivors, turn hooks |
| `tests/GameTests.cpp` | 75 | Every action, invalid actions, elimination, turns, victory |

There are also manual tests for the menu and a saved input file that plays a full game from start to finish. All of it is in [docs/TESTING.md](docs/TESTING.md).

## Known limitations

- `Mage` and `Inventory` don't have their own test files. Their rules are tested through `GameTests` and the manual tests in `docs/TESTING.md`.
- `Character`, `Warrior`, `Archer`, `Mage` and `Board` still throw the standard `runtime_error` and `invalid_argument`. `Game` turns these into `InvalidActionException` before they reach the menu, so the player always sees a normal error message.
- `Mage::useSpecial` doesn't refuse a target at full health by itself. `Game` checks this before calling it.
- `Item::use()` takes and returns a health number, so it only fits items that change health. An item that does something else (like a damage boost) would need a change to the `Item` interface.
- `Board::display()` and `Inventory::displayInventory()` print straight to the console, so a little bit of output happens outside `Menu`.
- No save/load, no computer opponent, and the board layout is always the same.

## Repo layout

```
include/   header files (.h)
src/       source files (.cpp)
tests/     test files and the full-game input file
docs/      UML, OOP report, testing document
main.cpp   starts the game
```# Battle for the Kingdom

A two-player, turn-based strategy game for the console, written in C++17.

Each player controls a Warrior, an Archer and a Mage on an 8x8 battlefield. Players take turns moving one character and doing one action: attack, use a special ability, use a potion, give an item to a teammate, defend or pass. The first player to eliminate all three enemy characters wins.

## Team

We worked in three groups of two. Each group built two parts that connect to each other.

| Group | Member | What they built |
|---|---|---|
| 1. The Map | Devon | `Position`, initial and final UML diagrams |
| 1. The Map | Mahir | `Board` (grid, obstacles, starting spots, move and attack-line checks), `BoardTests` |
| 2. The Fighters | Mohammad | `Character` base class, `Warrior`, `Archer`, `FighterTests` |
| 2. The Fighters | Abdullah | `Mage` |
| 3. The Game | Vikunwat | `Item`, `HealthPotion`, `Inventory`, custom exceptions |
| 3. The Game | Jeremy | `Player`, `Game`, `Menu`, `main.cpp`, `PlayerTests`, `GameTests`, repo setup and merging |

Pull requests were reviewed by someone from a different group, so everyone saw code outside their own part.

## How to compile and run

You need a C++17 compiler (g++ 7 or newer). Run these from the main repo folder.

**Build the game:**
```
g++ -std=c++17 -Iinclude main.cpp src/*.cpp -o BattleForTheKingdom
```

**Run it:**
```
./BattleForTheKingdom        (Mac / Linux)
.\BattleForTheKingdom        (Windows)
```

**Build and run a test file** (same pattern for all four):
```
g++ -std=c++17 -Iinclude src/*.cpp tests/GameTests.cpp -o GameTests
./GameTests
```
The test files are `FighterTests`, `BoardTests`, `PlayerTests` and `GameTests`. See [docs/TESTING.md](docs/TESTING.md) for all of them.

`main.cpp` is in the top folder instead of `src/` on purpose. The test files build with `src/*.cpp`, and if `main.cpp` were in `src/` every test build would have two `main()` functions.

## How to play

The game starts right away with Player 1. Each turn looks like this:

1. **Pick a character.** Only living characters are listed. Enter `0` to exit the game.
2. **Move (optional).** Type a row and column like `3 4`, or press Enter to stay where you are.
3. **Pick one action:**
   1. Attack
   2. Special Ability (Shield, Power Shot or Heal)
   3. Use Potion
   4. Transfer Item
   5. Defend
   6. Pass

When an action needs a target, type the square the target is on. Press Enter at any target prompt to go back to the action menu.

If you type something that isn't allowed (letters instead of a number, a square that's too far, attacking your own character), the game explains why and asks again. It does not use up your turn. If your move worked but the action didn't, the move stays and you pick another action.

### The board

```
    0 1 2 3 4 5 6 7
 0  W A M . . . . .
 1  . . . . . . . .
 2  . . . X . . . .
 3  . . . . . . . .
 4  . . . . X . . .
 5  . . . . . . . .
 6  . . . . . . . .
 7  . . . . . w a m
```
`W A M` are Player 1's Warrior, Archer and Mage. `w a m` are Player 2's. `X` is an obstacle. Squares are written as (row, column).

### Characters

| Character | Health | Attack | Move | Attack range | Special |
|---|---|---|---|---|---|
| Warrior | 100 | 25 | 2 | 1 (next to) | Shield |
| Archer | 70 | 20 | 3 | 3 (straight line) | Power Shot |
| Mage | 60 | 30 | 2 | 1 (next to) | Heal |

- **Shield (Warrior):** the next hit does 50% less damage. It ends after one hit or when the Warrior's player starts their next turn. It can't be used while it's already up, and it can't be combined with Defend.
- **Power Shot (Archer):** 35 damage to an enemy up to 3 squares away in a straight line. After using it, the Archer can't use it on that player's next 2 turns. It's ready again on the 3rd.
- **Heal (Mage):** gives 20 health to a teammate (or the Mage itself) up to 2 squares away. It can be used twice per game.
- **Defend (anyone):** the next hit does 25% less damage. It ends after one hit or when that player's next turn starts.
- **Health Potion:** gives 30 health. Each player starts with two, one on the Warrior and one on the Archer. A character can hold up to 3 items.

### Rule decisions we made

The project description left a few things open, so the team agreed on these:

- **Rounding:** Shield takes `damage * 50 / 100` and Defend takes `damage * 75 / 100`, using integer division. For example, 25 damage becomes 12 with Shield and 18 with Defend.
- **When Shield and Defend end:** at the start of the owner's next turn, even if that character isn't the one picked.
- **Power Shot cooldown:** counted in the owner's turns. If Player 1 uses it on turn 1, it's locked on turns 3 and 5 and ready again on turn 7. (The turn number goes up every time either player finishes a turn.)
- **Distance:** counted in up/down/left/right steps. Heal range does not need a clear line, but attacks and Power Shot do.
- **Healing someone at full health** is refused, so the Mage doesn't waste one of its two heals.
- **Transfer** means the active character gives one item to a teammate right next to it.

## Architecture

```
main.cpp
  └── Menu  ── uses ──>  Game
                          ├── Board ··· points to ···> Characters (does not own them)
                          ├── Player 1 ── owns ──> Warrior, Archer, Mage
                          └── Player 2 ── owns ──> Warrior, Archer, Mage
                                                     └── each Character has
                                                         a Position and an Inventory
                                                           └── Inventory owns up to 3 Items
```

| Class | Job |
|---|---|
| `Position` | A square (row, column), with distance and the `==`, `!=` and `+` operators |
| `Board` | The 8x8 grid, obstacles, starting spots, printing, path check for moves (BFS) and clear-line check for attacks |
| `Character` (abstract) | Health, damage, Defend and turn hooks. Declares the special ability as pure virtual functions |
| `Warrior`, `Archer`, `Mage` | Each one's stats and special ability |
| `Item` (abstract), `HealthPotion` | Items a character can carry and use |
| `Inventory` | Up to 3 items per character, with add, use and transfer |
| `GameException`, `InventoryException`, `InvalidActionException` | Our custom errors |
| `Player` | Owns one player's three characters and checks if anyone is still alive |
| `Game` | All the rules: setup, the actions, elimination, turn order and the win check |
| `Menu` | All the console input and output |

UML diagrams are in `docs/uml/`.

## Key design decisions

- **Game does the rules and Menu does the screen.** `Game` never reads input. Each action returns a message, and `Menu` decides how to show it. This made the rules easy to test, since `GameTests` can call `Game` directly without typing anything.
- **Check everything first, then change things.** Every action in `Game` runs all its checks before it changes anything. If a check fails it throws `InvalidActionException`. That's how an invalid action never uses up the turn: nothing has changed yet, so the menu can just ask again.
- **Clear ownership with `unique_ptr`.** `Player` owns its characters and `Inventory` owns its items through `unique_ptr`, so they are deleted automatically and there is no `new` or `delete` anywhere. `Board` only keeps plain pointers to characters because it doesn't own them.
- **Special abilities use polymorphism.** `Game::useSpecial` never checks whether a character is a Warrior, Archer or Mage. It asks the character what kind of target it needs (`getSpecialTarget()`) and calls the virtual `useSpecial()`. Adding a new character type wouldn't need any change there.
- **New items are easy to add.** `Item` is an abstract class, and `Inventory` stores any `Item`. A new item type is one new subclass.
- **Turn hooks.** `Player::startTurn()` and `endTurn()` call `startTurn()`/`endTurn()` on all of that player's living characters. Each class handles its own timing (Shield and Defend end in `startTurn()`, the Power Shot cooldown counts down in `endTurn()`), so `Game` doesn't keep track of any timers.

## Testing

We have four automated test files with 187 checks in total, and all of them pass:

| File | Checks | What it covers |
|---|---|---|
| `tests/FighterTests.cpp` | 42 | Stats, damage, Defend, Shield, Power Shot cooldown, healing limits |
| `tests/BoardTests.cpp` | 44 | Setup, placing, movement, obstacles, attack lines |
| `tests/PlayerTests.cpp` | 26 | Owning characters, survivors, turn hooks |
| `tests/GameTests.cpp` | 75 | Every action, invalid actions, elimination, turns, victory |

There are also manual tests for the menu and a saved input file that plays a full game from start to finish. All of it is in [docs/TESTING.md](docs/TESTING.md).

## Known limitations

- `Mage` and `Inventory` don't have their own test files. Their rules are tested through `GameTests` and the manual tests in `docs/TESTING.md`.
- `Character`, `Warrior`, `Archer`, `Mage` and `Board` still throw the standard `runtime_error` and `invalid_argument`. `Game` turns these into `InvalidActionException` before they reach the menu, so the player always sees a normal error message.
- `Mage::useSpecial` doesn't refuse a target at full health by itself. `Game` checks this before calling it.
- `Item::use()` takes and returns a health number, so it only fits items that change health. An item that does something else (like a damage boost) would need a change to the `Item` interface.
- `Board::display()` and `Inventory::displayInventory()` print straight to the console, so a little bit of output happens outside `Menu`.
- No save/load, no computer opponent, and the board layout is always the same.

## Repo layout

```
include/   header files (.h)
src/       source files (.cpp)
tests/     test files and the full-game input file
docs/      UML, OOP report, testing document
main.cpp   starts the game
```