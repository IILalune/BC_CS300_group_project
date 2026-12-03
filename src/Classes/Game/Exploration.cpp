/** 
 * @file Exploration.cpp 
 */

#include "Exploration.h"

#include <iostream>
#include <utility>

#include "../Combat/Battle.h"
#include "../Navigation/Room.h"

Exploration::Exploration(std::unique_ptr<DungeonMap> dungeonFloor, Character& hero)
    : floor(std::move(dungeonFloor)), 
      player(hero) {}

void Exploration::look() {
    floor->PrintCurrentRoom();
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

//Entering a room with enemies starts the battle at once, 
//since the player cannot leave a combat room until it is cleared.
Outcome Exploration::arrive() {
    const Room* room = floor->CurrentRoom();
    if (!room) return Outcome::Continue;

    if (room->getType() == RoomType::Treasure && !room->isCleared()) {
        std::cout << "A treasure chest sits here. Enter o to open it.\n";
    }
    if (room->isCleared() || room->enemyCount() == 0) return Outcome::Continue;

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
                std::cout << "\nThe dragon is slain! " << player.getName() << " wins!\n";
                return Outcome::Won;
            }
            break;
        case BattleResult::NoEncounter:
            break;
    }
    return Outcome::Continue;
}
