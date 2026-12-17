# Testing

We tested the game in three ways:

1. **Automated tests:** four test files with 187 checks, run with one command each.
2. **A full-game input file:** a saved list of inputs that plays a whole game, including bad input, from the first turn to the win.
3. **Manual tests:** steps to follow by hand for the menu and error messages, with the expected result for each.

All of these can be repeated by anyone on the team and give the same result every time.

## 1. Automated tests

Run these from the main repo folder. Each one prints the name of any check that fails, then a summary line.

```
g++ -std=c++17 -Iinclude src/*.cpp tests/FighterTests.cpp -o FighterTests
./FighterTests

g++ -std=c++17 -Iinclude src/*.cpp tests/BoardTests.cpp -o BoardTests
./BoardTests

g++ -std=c++17 -Iinclude src/*.cpp tests/PlayerTests.cpp -o PlayerTests
./PlayerTests

g++ -std=c++17 -Iinclude src/*.cpp tests/GameTests.cpp -o GameTests
./GameTests
```
(On Windows, run them with `.\FighterTests` and so on.)

**Current results:**

| File | Result |
|---|---|
| `FighterTests` | 42 passed, 0 failed |
| `BoardTests` | 44 passed, 0 failed |
| `PlayerTests` | 26 passed, 0 failed |
| `GameTests` | 75 passed, 0 failed |
| **Total** | **187 passed, 0 failed** |

### What the automated tests cover

These are grouped by the six areas in Section 14 of the project description. The names in quotes are the exact check names in the test files.

**Initialization (dimensions, positions, attributes, starting inventories)**
- `BoardTests`: "Board is 8x8", "Obstacles at (2,3) and (4,4)", "Corners are in bounds", "Off the edge is out of bounds", and all six starting spots ("P1 Warrior starts (0,0)" through "P2 Mage starts (7,7)"). Also "Row 0 prints W A M" and "Row 7 prints w a m".
- `FighterTests`: "Warrior health 100/100", "Warrior attack 25, move 2, range 1", "Archer health 70/70", "Archer attack 20, move 3, range 3", "Owner must be 1 or 2".
- `PlayerTests`: "Character 0 is the Warrior", "Character 1 is the Archer", "Character 2 is the Mage", "Each player has 3 characters", "Player id must be 1 or 2".
- `GameTests`: "Player 1 goes first on turn 1", "P1 Warrior placed at (0,0)", "P2 Mage placed at (7,7)", "Warrior and Archer start with 1 potion", "Mage starts with no items", "Player 2 gets potions too".

**Movement (valid and invalid moves, boundaries, obstacles, occupied squares)**
- `BoardTests`: "Staying put is allowed", "Straight move within range", "Turning move within range", "Too far", "Can't leave the board", "Can't end on an obstacle", "Can't go through an obstacle", "Can go around an obstacle with enough range", "Can't end on another character", "Can't pass through a character (would need 4 steps)", "Can go around a character with enough range", "moveCharacter refuses bad moves".
- `GameTests`: "Valid move works", "Too far is refused", "Refused move doesn't move the character", "Can't leave the board", "Can't move the other player's character", "Moving to the same square counts as staying".

**Combat (ranges, damage, Shield/Defend reduction, elimination)**
- `BoardTests`: "Adjacent attack", "No diagonal attacks", "Melee range is 1", "Archer range 3 in a line", "Archer can't go past 3", "Obstacle blocks a ranged attack", "A character blocks a ranged attack".
- `FighterTests`: "Normal attack does 25", "Health stops at 0, not negative", "Character at 0 health is eliminated", "Eliminated character takes no more damage", "Defend: 25 damage -> 18", "Shield: 25 damage -> 12", "Shield reduces Power Shot: 35 -> 17".
- `GameTests`: "Warrior attack does 25", "Can't attack your own character", "Can't attack an empty square", "No diagonal attacks", "Warrior range is 1", "Archer hits from 3 squares away", "Archer range is 3", "Obstacles block ranged attacks", "Characters block ranged attacks", "Shield cuts 25 damage to 12", "Defend cuts 25 damage to 18", "Elimination is announced", "Eliminated character is removed from the board", "Can't attack an eliminated character", "Eliminated character can't act".

**Special abilities (Shield duration, Power Shot cooldown, Heal limits)**
- Shield:
  - `FighterTests`: "Can't use Shield while it's already up", "Shield ends after taking damage", "Shield ends at the start of the Warrior's next turn", "Can't combine Shield with Defend"
  - `GameTests`: "Shield still up during the other player's turn", "Shield ends when Player 1's next turn starts", "Defend can't be combined with Shield"
- Power Shot:
  - `FighterTests`: "Power Shot does 35", "Power Shot unavailable on the 1st turn after", "Power Shot unavailable on the 2nd turn after", "Power Shot available again on the 3rd turn after", "A failed Power Shot doesn't start the cooldown"
  - `GameTests`: "Power Shot can't hit an ally", "Power Shot range is 3", "Archer can still do a normal attack on cooldown"
  - `PlayerTests`: "endTurn counts the cooldown down"
- Heal (`GameTests`): "Heal restores 20", "Can't heal an enemy", "Heal range is 2", "Mage can heal itself (and stops at max)", "Only 2 heals per game", "Can't heal someone at full health", "Failed heal doesn't use up a heal"
- Healing limits (`FighterTests`): "Can't go above max health", "Can't revive an eliminated character"

**Inventory (potion use, capacity, transfers, invalid operations)**
- `GameTests`:
  - Potions: "Potion heals 30 but stops at max", "Used potion is removed", "Can't use a potion at full health", "Failed potion stays in the inventory", "Can't use a potion with no items"
  - Transfers: "Item moves to the adjacent ally", "Can't give an item you don't have", "Receiver has to be right next to the giver", "Can't give items to the enemy", "Can't give an item to yourself", "Can't give to a full inventory", "Failed transfer keeps the item"

**Game flow (alternating turns, invalid-action retry, victory, termination)**
- `GameTests`: "Player 2 goes next", "Back to Player 1 on turn 3", "Failed actions don't end the turn", "Failed attack does no damage", "Player 1 wins when Player 2 has no survivors", "Can't keep playing after the game is over", "No actions after the game is over".
- `PlayerTests`: "New player has survivors", "Eliminated character isn't in the alive list", "No survivors once all are eliminated".

## 2. Full-game input file

`tests/full_game_input.txt` holds every keypress for a whole game (29 turns). It feeds those inputs into the real program, so it tests the menu, the game rules and how they work together.

**Run it:**
```
g++ -std=c++17 -Iinclude main.cpp src/*.cpp -o BattleForTheKingdom
./BattleForTheKingdom < tests/full_game_input.txt
```
On Windows, use Command Prompt (`BattleForTheKingdom < tests\full_game_input.txt`) or, in PowerShell:
```
Get-Content tests\full_game_input.txt | .\BattleForTheKingdom
```

**Expected result:** the last line printed is `*** Player 1 wins! ***`.

**What happens in it:**

| Turn | What it tests | Expected |
|---|---|---|
| 1 | Types `abc`, then `9` at "Select a character" | "Please enter a number from 0 to 3." both times |
| 1 | Moves to `9 9`, then types `hello` | "Can't move there: You can't move off the board.", then "Please type a row and a column..." |
| 1 | Picks action `7`, then attacks the empty square `5 5`, then presses Enter at the target prompt | "Please enter a number from 1 to 6.", then "Not allowed: There's no character on that square.", then back to the action menu. Still Player 1's turn |
| 2 | Player 2's Warrior uses Shield | "used Shield" |
| 4 | Player 2's Warrior uses a potion at full health, then passes | "Not allowed: ... already at full health.", turn not lost |
| 5 | Player 1's Archer moves to (4,5) and uses Power Shot on (7,5) | 35 damage, Warrior at 65/100 |
| 8 | Player 2's Warrior uses its potion | +30 HP |
| 15 | Archer's attack eliminates Player 2's Warrior | "Player 2's Warrior was eliminated!" |
| 16 | Player 2's Archer gives its potion to the Mage next to it | "gave an item to Player 2's Mage" |
| 17 | Power Shot again (it was last used on turn 5, so it's ready) | 35 damage |
| 18 | Player 2's Archer Defends | turn 19's attack does 15 instead of 20 |
| 21, 29 | Eliminates the Archer, then the Mage | "was eliminated!" each time |
| 29 | Last enemy is gone | `*** Player 1 wins! ***` |

**Memory check (optional).** On Mac or Linux, build it with AddressSanitizer and run the same file. It should finish with no leak or error report:
```
g++ -std=c++17 -fsanitize=address -Iinclude main.cpp src/*.cpp -o BattleASan
./BattleASan < tests/full_game_input.txt
```

## 3. Manual tests

Start the game with `./BattleForTheKingdom` and follow each row from a new game. "Turn kept" means it is still the same player's turn afterward.

| # | Steps | Expected result |
|---|---|---|
| 1 | At "Select a character", type `hi` | "Please enter a number from 0 to 3." and it asks again |
| 2 | At "Select a character", type `5` | "Please enter a number from 0 to 3." |
| 3 | Pick the Warrior (1). At the move prompt, type `0 3` (3 steps away) | "Can't move there: That square is too far or the way is blocked." Asks again |
| 4 | Pick the Warrior. Move to `0 1` (where the Archer is) | "Can't move there: That square already has a character." |
| 5 | Pick the Archer (2). Move to `2 3` | "Can't move there: You can't move onto an obstacle." |
| 6 | Pick the Warrior, press Enter to stay, choose 1 (Attack), target `0 1` | "Not allowed: You can't attack your own characters." Turn kept |
| 7 | Pick the Warrior, stay, Attack `7 5` (diagonal from it) | "Not allowed: Attacks have to be in a straight line (up, down, left or right). No diagonals." Turn kept |
| 8 | Pick the Mage (3), stay, choose 2 (Heal), target `0 0` | "Not allowed: Player 1's Warrior is already at full health." The Mage still shows "Heals left: 2" |
| 9 | Pick the Mage, stay, choose 3 (Use Potion) | "Inventory is empty." and back to the action menu |
| 10 | Pick the Warrior, stay, choose 5 (Defend). Then on Player 2's turn, pick any character and Pass | Player 1's Warrior shows "[Defending]" during Player 2's turn and not after Player 1's next turn starts |
| 11 | Pick the Warrior, stay, choose 2 (Shield). Then on Player 2's turn, pick any character and Pass | "Player 1's Warrior used Shield." The Warrior shows "[Shield up]" during Player 2's turn and not after Player 1's next turn starts |
| 12 | Pick the Archer, stay, choose 4 (Transfer), item 1, target `0 2` (the Mage) | "Player 1's Archer gave an item to Player 1's Mage." The Archer shows Items 0/3, the Mage 1/3 |
| 13 | Pick the Warrior, stay, Transfer item 1 to `0 2` (2 squares away) | "Not allowed: The two characters have to be right next to each other..." |
| 14 | At "Select a character", type `0` | "Game exited. Goodbye!" |
| 15 | During any prompt, press Ctrl+D (Mac/Linux) or Ctrl+Z then Enter (Windows) | "Input ended. Exiting the game." and the program closes without crashing |

## Not covered by automated tests

- `Mage` and `Inventory` don't have their own test files. Their rules are covered through `GameTests` (the Heal, Potions and Transfers sections) and manual tests 8, 9, 12 and 13.
- Adding a 4th item straight to an inventory is refused by `Inventory::addItem()`, but in a normal game a character can't get a 4th item (each player only has 2 potions). The full-inventory case is tested through a transfer in "Can't give to a full inventory".
- In a real game, Shield and Defend can never be on at the same time, because both end when the owner's next turn starts. The rule that blocks combining them is still tested directly in "Can't combine Shield with Defend" and "Defend can't be combined with Shield".
- How the board and menus look is checked by eye during the manual tests and the full-game run.