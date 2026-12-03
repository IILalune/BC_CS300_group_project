#ifndef DUNGEON_MAP_H
#define DUNGEON_MAP_H

#include <iostream>
#include <memory>
#include <random>
#include <stack>
#include <vector>

#include "Room.h"
#include "../Combat/Battle.h"

class Character;

class DungeonMap {
 public:
  // DungeonMap stores a reference, so the report stream must outlive it.
  explicit DungeonMap(std::ostream& report = std::cout);
  DungeonMap(std::ostream& report, std::mt19937 encounterRng);
  DungeonMap(const DungeonMap&) = delete;
  DungeonMap& operator=(const DungeonMap&) = delete;

  int GenerateNewRoom(RoomType type, const std::string& description);
  bool ConnectBothRoom(int a, int b);
  const Room* GetRoom(int id) const;
  const Room* CurrentRoom() const { return GetRoom(currentRoomID); }
  int GetRoomCount() const { return rooms.getLength(); }
  void PrintCurrentRoom() const;
  std::vector<int> AvailableRoom() const;
  bool MoveToRoom(int id);
  bool GoBack();
  BattleResult FightCurrentRoom(Character& player, std::istream& input);
  bool ClearCurrentRoom();  // Call after the combat system confirms victory.
  bool OpenCurrentTreasure();
  bool OpenCurrentTreasure(Character& player);
  void CollectCurrentLoot(Character& player);
  bool AllRoomsConnected() const;
  // A cleared boss room opens the stairs. The caller owns the replacement floor.
  std::unique_ptr<DungeonMap> NextFloor() const;

 private:
  friend std::unique_ptr<DungeonMap> GenerateFloor(std::mt19937&, std::ostream&);
  static std::unique_ptr<DungeonMap> generate(std::mt19937& rng, std::ostream& report,
                                               int level, int previousMain, int previousTotal);
  std::shared_ptr<Room> findRoom(int id) const;
  std::shared_ptr<Room> currentRoomForAction() const;
  std::shared_ptr<Room> travelTarget(int id) const;
  void enterRoom(const std::shared_ptr<Room>& target, bool backtracking);

  LinkedList<std::shared_ptr<Room>> rooms;
  std::stack<int> history;  // Tracks the route. Room state stays in rooms.
  int currentRoomID = -1;
  int floorLevel = 1;
  int mainRoomCount = 0;  // Intermediate rooms along the generated main route.
  std::ostream& out;
  std::mt19937 encounterRng;
  std::mt19937 lootRng;
};
#endif
