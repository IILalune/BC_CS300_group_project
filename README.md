# BC_CS300_group_project

This branch adds dungeon navigation and turn-based combat to the group project. It also includes the changes to shared character, queue and item code needed to run encounters, award loot and drink potions. The change list below uses `Main` at `fb37e16` as its starting point.

## Using the modules from the group game

The group game supplies its own entry point. Compile the `.cpp` files under `src/Classes/` and use the four include directories shown in the test command below. The list and queue headers include their own template `.cpp` files.

1. Create the player and call `GenerateFloor(rng, report)`. Supply an output stream such as `std::cout` or a log file. The map writes room events, combat actions and pickup results to that stream.
2. Use `AvailableRoom()` to list exits and `player.move(*floor, roomID)` to enter a room. After travel, call `floor->FightCurrentRoom(player, input)`. It handles the enemy queue, the first victory and the drops. A safe or cleared room returns `NoEncounter`. On `Defeat`, end the run. On `InputClosed`, stop reading commands.
3. In the main menu, enter `k` and type an element's name to spend a skill point. A new hero has two points. In battle, enter `s` and the spell name to cast it. Both menus show mana costs. The regular `m` magic attack is free, `p` attacks physically, and `i` opens the potion bag. In the spell or potion prompt, `b` or `0` returns to the fight. Only a successful action spends a turn.
4. The group's exploration menu can call `GoBack()` to retrace a step, `OpenCurrentTreasure(player)` to open a chest and `CollectCurrentLoot(player)` to pick up items still in the room.
5. Defeating the dragon unlocks stairs in its room. You can keep exploring, enter `finish` there to end the adventure in victory, or enter `n` there to descend. Descending replaces the old floor and its uncollected loot. The same hero keeps their health, mana, skills, equipment and bags.

## Navigation and combat changes

| File | What to review |
|---|---|
| [MapGenerator.cpp](src/Classes/Navigation/MapGenerator.cpp) and [header](src/Classes/Navigation/MapGenerator.h) | The first floor has 6–8 rooms between the entrance and dragon. Each floor has 1–3 branches of 2–3 rooms, with treasure possible on either route. Every descent increases both the main route length and the total room count. Breadth-first search verifies that every room is reachable. |
| [DungeonMap.cpp](src/Classes/Navigation/DungeonMap.cpp) and [header](src/Classes/Navigation/DungeonMap.h) | `enterRoom` prepares the encounter and updates the backtracking stack. `FightCurrentRoom` calls the battle loop and records the first victory. `OpenCurrentTreasure` and `CollectCurrentLoot` use the current room's stored rewards. The existing linked lists store rooms and exits, and insertion sort orders the available exit IDs. |
| [Room.cpp](src/Classes/Navigation/Room.cpp) and [header](src/Classes/Navigation/Room.h) | Normal rooms queue 1–3 goblins, wisps or cave shamans on first entry. Boss rooms hold one dragon. Each room rolls loot once and keeps items that do not fit in the player's bag. |
| [Battle.cpp](src/Classes/Combat/Battle.cpp) and [header](src/Classes/Combat/Battle.h) | `RunBattle` fights only the front enemy in the course's FIFO queue. After a successful action, that enemy counters if it survived. A defeated enemy leaves the queue and the player goes first against the next one. Defeat ends the run. |
| [Monster.cpp](src/Classes/Character/Monster.cpp) and [header](src/Classes/Character/Monster.h) | A physical hit interrupts a shaman's chant. A dragon uses its claws and charges one fire breath at half health. A magic attack during the charge halves the initial hit. Either hit burns the hero for 5 HP after each of their next three combat actions. Each floor after the first adds 15% of base HP and 10% of base attack. |

At one third of maximum HP or less, a surviving goblin can cast Earth, a wisp Ice, and a cave shaman Water. Each has enough mana for one cast, which uses its usual counterattack. A shaman finishes its announced chant or takes the interruption before it can cast Water on a regular turn. Player spells and the regular magic attack can both weaken a charging dragon's breath.

## Changes to shared group code

These edits are included so teammates can review the integration with their modules separately.

| Shared files | What changed and why |
|---|---|
| [Character.cpp](src/Classes/Character/Character.cpp) and [header](src/Classes/Character/Character.h) | A protected `StartingStats` constructor lets each enemy supply its starting values. The public player constructor keeps its original values. `useConsumableItem` checks the selected bag slot and HP, calls the item's effect and removes one potion after use. The header forward-declares `DungeonMap` to avoid a circular include. |
| [ItemId.cpp](src/Classes/Items%20and%20Skills/ItemId.cpp) and [header](src/Classes/Items%20and%20Skills/ItemId.h) | Added `ItemRegistry::inventoryItem(id)`. Room drops pass this pointer to the existing `Character::addItem` interface. A shared registry keeps the definitions alive while bag slots reference them. The existing item IDs, values and `itemDef` lookup keep their original meanings. |
| [Consumable.cpp](src/Classes/Items%20and%20Skills/ItemTypes/Consumable.cpp) | The original `useItem` produced a message. It now applies the item's heal value, capped at the character's missing HP. The existing health potion restores up to 5 HP. The battle loop spends one turn only when drinking succeeds. |
| [Armor.cpp](src/Classes/Items%20and%20Skills/ItemTypes/Armor.cpp), [Weapon.cpp](src/Classes/Items%20and%20Skills/ItemTypes/Weapon.cpp) and the `Consumable.cpp` constructor | Removed repeated default arguments from the constructor definitions so the source compiles. Callers still get the defaults from the headers. |
| [ArrayQueue.cpp](src/Data%20Structure/ArrayQueue.cpp) and [header](src/Data%20Structure/ArrayQueue.h) | The template definitions are included after the class declaration. `dequeue` and `clear` release stored references so the room queue gives up ownership of defeated enemies. |

The integration uses the existing `Inventory`, `Equipment` and `BaseItem` interfaces. Physical damage, magic damage and the underlying HP subtraction follow the existing character code. The battle loop treats HP at or below zero as defeat.

## First-clear rewards

| First event | Health potion | Equipment |
|---|---:|---:|
| Normal room cleared | 30% | 5% |
| Boss defeated | 100% | 20% |
| Treasure chest opened | 100% | 100% |

Potion and equipment rolls are independent. Each room drops at most one of each. All 17 registered pieces of equipment are equally likely when equipment drops. The first clear or chest opening tries to put each item in its own bag. When a bag is full, the item stays in that room until collected or the player leaves the floor.

## Tests

[Queue tests](test/ArrayQueueTest.cpp) cover FIFO order, wraparound, growth and reference release. [Battle tests](test/BattleTest.cpp) cover room entry, opponent order, boss victory, defeat and interrupted input. [Loot tests](test/LootTest.cpp) cover first rewards, repeat visits, full bags, potion healing and turn use. [Skill menu tests](test/SkillMenuTest.cpp) and [spell battle tests](test/SpellBattleTest.cpp) cover learning, mana costs, turn use and elemental effects.

Google Test supplies the test program's `main()` through `gtest_main`. To run the full suite from the repository root in Bash with a C++20 compiler and Google Test installed:

```bash
mkdir -p build
mapfile -d '' sources < <(find src/Classes -name '*.cpp' -print0)
g++ -std=c++20 -Isrc -I'src/Data Structure' -I'src/Classes/Navigation' \
    -I'src/Classes/Items and Skills' "${sources[@]}" test/*Test.cpp \
    -lgtest_main -lgtest -pthread -o build/dungeon-tests
./build/dungeon-tests
```
