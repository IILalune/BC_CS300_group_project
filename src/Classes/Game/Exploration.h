/** 
 * @file Exploration.h
 * @brief
 */

#ifndef DUNGEON_EXPLORATION_H
#define DUNGEON_EXPLORATION_H

#include <memory>
#include <vector>

#include "../Character/Character.h"
#include "../Navigation/DungeonMap.h"

/** 
 * @brief What a move led to
 */
enum class Outcome { Continue, Won, Lost, Quit };

/**
 * @brief handles actions for the rooms/loot for Game.h
 */
class Exploration {
  public:
    /**
     * @brief Starts exploring a floor
     * @param floor the floor
     * @param player player name
     */
    Exploration(std::unique_ptr<DungeonMap> floor, Character& player);

    /**
     * @brief Shows current room
     */
    void look();

    /**
     * @brief Lists rooms connected to the current one
     * @return the room numbers the player can move to, smallest first
     */
    std::vector<int> routes();

    /**
     * @brief Moves to a connected room, then handles arriving there.
     * @param room the room number to move to
     * @return how things stand after the move (and any battle)
     */
    Outcome go(int room);

    /**
     * @brief Returns to the previous room, then handles arriving there.
     * @return how things stand after the move (and any battle)
     */
    Outcome back();

    /**
     * @brief Opens the treasure chest in the current room.
     * @return true if a chest was opened
     */
    bool openChest();

    /**
     * @brief Picks up loot left in the current room.
     */
    void takeLoot();

    // At a defeated boss, either descend with the same hero or finish the run.
    Outcome leaveFloor(bool descend);

  private:
    /**
     * @brief shows the treasure hint, or starts battle if room has enemies
     * @return Lost if the hero fell, Quit if input ended mid-battle, otherwise Continue
     */
    Outcome arrive();

    std::unique_ptr<DungeonMap> floor;
    Character& player;
};

#endif
