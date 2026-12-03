#include "Room.h"

#include <ostream>

#include "../Character/Monster.h"
#include "../Items and Skills/ItemId.h"

namespace {
struct LootCatalog {
  std::vector<int> consumables;
  std::vector<int> equipment;

  LootCatalog() {
    for (int id = 0; id < ItemId::Count; ++id) {
      const auto* item = ItemRegistry::inventoryItem(id);
      if (item->getItemType() == ItemType::Consumable) consumables.push_back(id);
      else if (item->isEquipable()) equipment.push_back(id);
    }
  }
};

int randomDrop(const std::vector<int>& items, std::mt19937& rng) {
  if (items.empty()) return -1;
  if (items.size() == 1) return items.front();
  std::uniform_int_distribution<int> pick(0, static_cast<int>(items.size()) - 1);
  return items[pick(rng)];
}
}  // namespace

Room::Room(int id, RoomType kind, const std::string& text)
    : roomID(id),
      type(kind),
      description(text),
      cleared(kind == RoomType::Start) {}

bool Room::isCombatRoom() const {
  return type == RoomType::Normal || type == RoomType::Boss;
}

bool Room::canLeave() const {
  return !isCombatRoom() || cleared;
}

int Room::enemyCount() const {
  return enemies.getCurrentSize();
}

std::shared_ptr<Monster> Room::frontEnemy() const {
  if (enemies.isEmpty()) return nullptr;
  return enemies.peek();
}

bool Room::removeDefeatedEnemy() {
  auto front = frontEnemy();
  if (!front || front->getHealth() > 0) return false;
  enemies.dequeue();
  return true;
}

void Room::prepareEncounter(std::mt19937& rng, std::ostream& out, int floorLevel) {
  if (!isCombatRoom() || encounterPrepared) return;

  // Create the whole group before adding anyone to the room.
  constexpr MonsterKind normalKinds[] = {
    MonsterKind::Goblin, MonsterKind::Wisp, MonsterKind::CaveShaman
  };
  constexpr int maxEnemies = 3;
  const bool boss = type == RoomType::Boss;
  const int count = boss ? 1 : std::uniform_int_distribution<int>(1, maxEnemies)(rng);
  std::uniform_int_distribution<int> pickKind(0, 2);
  std::shared_ptr<Monster> group[maxEnemies];
  std::string order;
  for (int i = 0; i < count; ++i) {
    const auto kind = boss ? MonsterKind::Dragon : normalKinds[pickKind(rng)];
    group[i] = std::make_shared<Monster>(kind, floorLevel);
    if (i) order += " -> ";
    order += group[i]->getName();
  }
  for (int i = 0; i < count; ++i) enemies.enqueue(group[i]);
  encounterPrepared = true;
  out << "Encounter in room #" << roomID << " (in order): " << order << '\n';
}

bool Room::isConnectedTo(int targetID) const {
  for (int pos = 1; pos <= neighbors.getLength(); ++pos) {
    if (neighbors.getEntry(pos) == targetID) return true;
  }
  return false;
}

void Room::printStatus(std::ostream& out) const {
  out << "Room #" << roomID << " - " << description << ". ";
  switch (type) {
    case RoomType::Start:
      out << "Safe entrance.";
      break;
    case RoomType::Normal:
      out << (cleared ? "Room cleared." : "Enemies remain.");
      break;
    case RoomType::Boss:
      out << (cleared ? "Boss defeated." : "Boss encounter awaits.");
      break;
    case RoomType::Treasure:
      out << (cleared ? "Treasure chest opened." : "Treasure chest sealed.");
      break;
  }
  out << '\n';
}

bool Room::clearEncounter(std::mt19937& lootRng, std::ostream& out) {
  if (!isCombatRoom()) {
    out << "There is no combat encounter here.\n";
    return false;
  }
  if (cleared) {
    out << "Room already cleared.\n";
    return false;
  }

  if (!encounterPrepared || !enemies.isEmpty()) {
    out << "Room #" << roomID << " still has enemies.\n";
    return false;
  }

  finishRoom(lootRng, out);
  return true;
}

bool Room::openTreasure(std::mt19937& lootRng, std::ostream& out) {
  if (type != RoomType::Treasure) {
    out << "There is no treasure chest here.\n";
    return false;
  }
  if (cleared) {
    out << "Treasure already opened.\n";
    return false;
  }

  finishRoom(lootRng, out);
  return true;
}

void Room::finishRoom(std::mt19937& lootRng, std::ostream& out) {
  // Both callers check cleared first, so returning to a room keeps the original drops.
  const int gearChance = type == RoomType::Normal ? 5 : 20;

  // One independent roll per category. Reserve before adding either drop.
  pendingLoot.reserve(2);
  std::uniform_int_distribution<int> percent(1, 100);
  static const LootCatalog catalog;
  const bool consumableDropped = type != RoomType::Normal || percent(lootRng) <= 30;
  const bool gearDropped = type == RoomType::Treasure || percent(lootRng) <= gearChance;
  const int consumable = consumableDropped ? randomDrop(catalog.consumables, lootRng) : -1;
  const int gear = gearDropped ? randomDrop(catalog.equipment, lootRng) : -1;
  if (consumable >= 0) pendingLoot.push_back(consumable);
  if (gear >= 0) pendingLoot.push_back(gear);
  cleared = true;
  out << "Room #" << roomID << " cleared. ";
  if (type == RoomType::Treasure) out << "Treasure chest opened.\n";
  else out << "All enemies defeated.\n";
  if (pendingLoot.empty()) out << "Room #" << roomID << " dropped no loot.\n";
  for (int id : pendingLoot) {
    out << "Room #" << roomID << " dropped: " << ItemRegistry::inventoryItem(id)->getItemName() << ".\n";
  }
}

void Room::collectLoot(Character& player, std::ostream& out) {
  // The registry owns each definition. Character::addItem stores its pointer in the matching bag.
  for (auto item = pendingLoot.begin(); item != pendingLoot.end(); ) {
    BaseItem* definition = ItemRegistry::inventoryItem(*item);
    const auto& name = definition->getItemName();
    const char* bag = definition->getItemType() == ItemType::Consumable ? "consumable" : "gear";
    if (player.addItem(definition)) {
      item = pendingLoot.erase(item);
      out << "Room #" << roomID << ": " << name << " added to " << bag << " bag.\n";
    } else {
      ++item;
      out << "Room #" << roomID << ": " << bag << " bag full. " << name << " left in room.\n";
    }
  }
}
