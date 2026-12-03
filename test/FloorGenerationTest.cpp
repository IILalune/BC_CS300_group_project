#include <gtest/gtest.h>

#include <random>
#include <set>
#include <sstream>
#include <string>

#include "Classes/Character/Monster.h"
#include "Classes/Navigation/MapGenerator.h"

namespace {
int findBoss(const DungeonMap& floor) {
  for (int id = 1; id <= floor.GetRoomCount(); ++id) {
    if (floor.GetRoom(id)->getType() == RoomType::Boss) return id;
  }
  return 0;
}

// Compare actual room types and passages, independently of descriptions or floor numbers.
std::string layout(const DungeonMap& floor) {
  std::ostringstream result;
  for (int id = 1; id <= floor.GetRoomCount(); ++id) {
    const Room* room = floor.GetRoom(id);
    result << static_cast<int>(room->getType()) << ':';
    const auto& neighbors = room->getNeighbors();
    for (int pos = 1; pos <= neighbors.getLength(); ++pos) result << neighbors.getEntry(pos) << ',';
    result << '|';
  }
  return result.str();
}

class TestExplorer : public Character {
 public:
  TestExplorer() : Character(StartingStats{"Hero", 100, 50, 40, 80, 10000}) {}
};

void clearMainRoute(DungeonMap& floor, TestExplorer& player, int level) {
  const int boss = findBoss(floor);
  ASSERT_GT(boss, 1);
  for (int id = 2; id <= boss; ++id) {
    ASSERT_TRUE(floor.MoveToRoom(id));
    if (floor.CurrentRoom()->enemyCount() == 0) continue;
    if (id == boss) {
      EXPECT_EQ(floor.NextFloor(), nullptr);
      EXPECT_EQ(floor.CurrentRoom()->frontEnemy()->getMaxHealth(), 100 + 15 * (level - 1));
    }
    std::istringstream attacks("m\nm\nm\n");
    ASSERT_EQ(floor.FightCurrentRoom(player, attacks), BattleResult::Victory);
  }
}
}  // namespace

TEST(FloorGenerationTest, SeededLayoutsHaveConnectedMainAndSideRoutesWithTreasureAnywhere) {
  bool treasureAtFirstMain = false;
  bool treasureAtLastMain = false;
  bool treasureAtSideStart = false;
  bool treasureInsideSide = false;
  bool treasureAtSideEnd = false;
  std::set<std::string> layouts;
  for (unsigned seed = 0; seed < 96; ++seed) {
    SCOPED_TRACE(seed);
    std::mt19937 rng(seed), replay(seed);
    std::ostringstream report;
    auto floor = GenerateFloor(rng, report);
    layouts.insert(layout(*floor));
    EXPECT_EQ(layout(*floor), layout(*GenerateFloor(replay, report)));
    ASSERT_TRUE(floor->AllRoomsConnected());
    ASSERT_EQ(floor->CurrentRoom()->getType(), RoomType::Start);

    const int boss = findBoss(*floor);
    ASSERT_GE(boss - 2, 6);
    ASSERT_LE(boss - 2, 8);
    int treasures = 0;
    for (int id = 1; id <= floor->GetRoomCount(); ++id) {
      const Room* room = floor->GetRoom(id);
      if (id < boss) EXPECT_TRUE(room->isConnectedTo(id + 1));
      if (id != 1 && id != boss) {
        EXPECT_TRUE(room->getType() == RoomType::Normal || room->getType() == RoomType::Treasure);
      }
      if (room->getType() == RoomType::Treasure) ++treasures;
      const auto& exits = room->getNeighbors();
      for (int j = 1; j <= exits.getLength(); ++j) {
        const Room* neighbor = floor->GetRoom(exits.getEntry(j));
        ASSERT_NE(neighbor, nullptr);
        EXPECT_TRUE(neighbor->isConnectedTo(id));
      }
    }
    ASSERT_GT(treasures, 0);
    auto isVault = [&](int id) { return floor->GetRoom(id)->getType() == RoomType::Treasure; };
    treasureAtFirstMain |= isVault(2);
    treasureAtLastMain |= isVault(boss - 1);

    int branches = 0;
    for (int first = boss + 1; first <= floor->GetRoomCount();) {
      int last = first;
      while (last < floor->GetRoomCount() && floor->GetRoom(last)->isConnectedTo(last + 1)) ++last;
      const int length = last - first + 1;
      ASSERT_GE(length, 2);
      ASSERT_LE(length, 3);
      treasureAtSideStart |= isVault(first);
      treasureAtSideEnd |= isVault(last);
      if (length == 3) treasureInsideSide |= isVault(first + 1);
      ++branches;
      first = last + 1;
    }
    EXPECT_GE(branches, 1);
    EXPECT_LE(branches, 3);
  }
  EXPECT_GT(layouts.size(), 1u);
  EXPECT_TRUE(treasureAtFirstMain);
  EXPECT_TRUE(treasureAtLastMain);
  EXPECT_TRUE(treasureAtSideStart);
  EXPECT_TRUE(treasureInsideSide);
  EXPECT_TRUE(treasureAtSideEnd);
}

TEST(FloorGenerationTest, SuccessiveFloorsGrowHaveStrongerBossesAndStartWithFreshHistory) {
  for (unsigned seed = 1; seed <= 8; ++seed) {
    SCOPED_TRACE(seed);
    std::mt19937 rng(seed);
    std::ostringstream report;
    auto floor = GenerateFloor(rng, report);
    TestExplorer player;
    for (int level = 1; level <= 6; ++level) {
      SCOPED_TRACE(level);
      ASSERT_EQ(floor->CurrentRoom()->getType(), RoomType::Start);
      EXPECT_FALSE(floor->GoBack());
      EXPECT_EQ(floor->NextFloor(), nullptr);
      ASSERT_TRUE(floor->AllRoomsConnected());
      ASSERT_NO_FATAL_FAILURE(clearMainRoute(*floor, player, level));
      auto next = floor->NextFloor();
      ASSERT_NE(next, nullptr);
      EXPECT_GT(next->GetRoomCount(), floor->GetRoomCount());
      EXPECT_GT(findBoss(*next), findBoss(*floor));  // The main route itself also grew.
      EXPECT_NE(layout(*next), layout(*floor));
      floor = std::move(next);
    }
  }
}

TEST(FloorGenerationTest, ReplayingTheSameSeedAndMovesRecreatesEveryFloor) {
  std::mt19937 firstSeed(42), secondSeed(42);
  std::ostringstream report;
  auto first = GenerateFloor(firstSeed, report);
  auto second = GenerateFloor(secondSeed, report);
  TestExplorer firstHero, secondHero;
  for (int level = 1; level <= 6; ++level) {
    EXPECT_EQ(layout(*first), layout(*second));
    ASSERT_NO_FATAL_FAILURE(clearMainRoute(*first, firstHero, level));
    ASSERT_NO_FATAL_FAILURE(clearMainRoute(*second, secondHero, level));
    first = first->NextFloor();
    second = second->NextFloor();
    ASSERT_NE(first, nullptr);
    ASSERT_NE(second, nullptr);
  }
}
