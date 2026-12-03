/** 
 * @file Exploration.cpp 
 */

#include "Exploration.h"

#include <iostream>
#include <utility>

#include "../Combat/Battle.h"
#include "../Navigation/Room.h"

namespace {
constexpr char stairsHint[] =
    "Stairs unlocked. Enter n here to descend and leave this floor behind, "
    "or finish to end the adventure in victory. You can still explore this floor.\n";
}

Exploration::Exploration(std::unique_ptr<DungeonMap> dungeonFloor, Character& hero)
    : floor(std::move(dungeonFloor)), 
      player(hero) {}

void Exploration::look() {
    floor->PrintCurrentRoom();
    const Room* room = floor->CurrentRoom();
    if (room && room->getType() == RoomType::Boss && room->isCleared())
        std::cout << stairsHint;
}

std::vector<int> Exploration::routes() {
    return floor->AvailableRoom();
}

Outcome Exploration::go(int room) {
    //will be denied by DungeonMap::travelTarget if not allowed
    if (!player.move(*floor, room)) {
        return Outcome::Continue; 
    }
    return arrive();
}

Outcome Exploration::back() {
    if (!floor->GoBack()) {
        return Outcome::Continue;
    }
    return arrive();
}

bool Exploration::openChest() {
    return floor->OpenCurrentTreasure(player);
}

void Exploration::takeLoot() {
    floor->CollectCurrentLoot(player);
}

Outcome Exploration::leaveFloor(bool descend) {
    const Room* room = floor->CurrentRoom();
    if (!room || room->getType() != RoomType::Boss || !room->isCleared()) {
        std::cout << "The stairs are in the boss room. Defeat the dragon to unlock them.\n";
        return Outcome::Continue;
    }
    if (!descend) {
        std::cout << player.getName() << " leaves the dungeon victorious.\n";
        return Outcome::Won;
    }

    // Generate the replacement before releasing this floor and its uncollected loot.
    floor = floor->NextFloor();
    return Outcome::Continue;
}

//Entering a room with enemies starts the battle at once, 
//since the player cannot leave a combat room until it is cleared.
Outcome Exploration::arrive() {
    const Room* room = floor->CurrentRoom();
    if (!room) return Outcome::Continue;

    if (room->getType() == RoomType::Treasure && !room->isCleared()) {
        std::cout << "A treasure chest sits here. Enter o to open it.\n";
    }
    if (room->isCleared()) {
        if (room->getType() == RoomType::Boss) std::cout << stairsHint;
        return Outcome::Continue;
    }
    if (room->enemyCount() == 0) return Outcome::Continue;

    std::cout << "\n-- Battle! --\n";
    switch (floor->FightCurrentRoom(player, std::cin)) {
        case BattleResult::Defeat:
            std::cout << "\n" << player.getName() << " has fallen. Game over.\n";
            return Outcome::Lost;
        case BattleResult::InputClosed:
            std::cout << "Farewell.\n";
            return Outcome::Quit;
        case BattleResult::Victory:
            if (room->getType() == RoomType::Boss) {
                std::cout << "\nThe dragon is slain! " << stairsHint;
            }
            break;
        case BattleResult::NoEncounter:
            break;
    }
    return Outcome::Continue;
}
