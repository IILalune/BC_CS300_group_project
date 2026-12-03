#include "MapGenerator.h"

#include <algorithm>
#include <limits>
#include <numeric>
#include <stdexcept>
#include <string>
#include <vector>

namespace {
int drawInt(std::mt19937& rng, int low, int high) {
  return std::uniform_int_distribution<int>(low, high)(rng);
}

void connect(DungeonMap& map, int from, int to) {
  if (!map.ConnectBothRoom(from, to)) {
    throw std::logic_error("Could not connect rooms " + std::to_string(from) +
                           " and " + std::to_string(to));
  }
}
}  // namespace

std::unique_ptr<DungeonMap> GenerateFloor(std::mt19937& rng, std::ostream& report) {
  return DungeonMap::generate(rng, report, 1, 0, 0);
}

std::unique_ptr<DungeonMap> DungeonMap::NextFloor() const {
  const Room* room = CurrentRoom();
  if (!room || room->getType() != RoomType::Boss || !room->isCleared()) return nullptr;

  // Build separately so failed generation leaves this floor and its RNG intact.
  auto rng = encounterRng;
  return generate(rng, out, floorLevel + 1, mainRoomCount, GetRoomCount());
}

std::unique_ptr<DungeonMap> DungeonMap::generate(std::mt19937& rng, std::ostream& report,
                                                int level, int previousMain, int previousTotal) {
  const int branchCount = drawInt(rng, 1, 3);
  std::vector<int> lengths(branchCount);
  for (int& length : lengths) length = drawInt(rng, 2, 3);
  const int sideRooms = std::accumulate(lengths.begin(), lengths.end(), 0);

  // A shorter set of branches must not make the new floor smaller than the last one.
  const long long baseLength = static_cast<long long>(level - 1) + drawInt(rng, 6, 8);
  const long long mainLength = std::max({baseLength, previousMain + 1LL,
                                        previousTotal + 1LL - sideRooms - 2});
  if (mainLength + sideRooms + 2 >= std::numeric_limits<int>::max()) {
    throw std::length_error("Floor exceeds the range of room IDs");
  }

  auto floor = std::make_unique<DungeonMap>(report, std::mt19937(rng()));
  floor->floorLevel = level;
  floor->mainRoomCount = static_cast<int>(mainLength);
  const int mainRooms = floor->mainRoomCount;

  // Assign the chests before building any passages. Every intermediate slot is eligible.
  std::vector<RoomType> roomTypes(mainRooms + sideRooms, RoomType::Normal);
  std::fill_n(roomTypes.begin(), branchCount, RoomType::Treasure);
  std::shuffle(roomTypes.begin(), roomTypes.end(), rng);
  auto addPassage = [&](int from, const std::string& name) {
    const RoomType type = roomTypes.back();
    roomTypes.pop_back();
    const int room = floor->GenerateNewRoom(type, type == RoomType::Treasure ? name + " (vault)" : name);
    connect(*floor, from, room);
    return room;
  };

  std::vector<int> mainRoute{floor->GenerateNewRoom(RoomType::Start, "Dungeon entrance")};
  for (int i = 1; i <= mainRooms; ++i) {
    mainRoute.push_back(addPassage(mainRoute.back(), "Main passage " + std::to_string(i)));
  }
  const int boss = floor->GenerateNewRoom(RoomType::Boss, "The dragon's chamber");
  connect(*floor, mainRoute.back(), boss);

  // Fork at distinct main rooms. Each branch can loop back to a later main room.
  std::vector<int> starts(mainRooms - 1);
  std::iota(starts.begin(), starts.end(), 1);
  std::shuffle(starts.begin(), starts.end(), rng);
  std::bernoulli_distribution rejoin(0.5);
  for (int i = 0; i < branchCount; ++i) {
    const int start = starts[i];
    int last = mainRoute[start];
    for (int j = 1; j <= lengths[i]; ++j) {
      last = addPassage(last, "Side passage " + std::to_string(i + 1) + "." + std::to_string(j));
    }
    if (rejoin(rng)) connect(*floor, last, mainRoute[drawInt(rng, start + 1, mainRooms)]);
  }

  if (!floor->AllRoomsConnected()) throw std::logic_error("Generated an unreachable room");
  report << "Floor " << level << " ready. All " << floor->GetRoomCount()
         << " rooms are reachable from the entrance.\n";
  floor->PrintCurrentRoom();
  return floor;
}
