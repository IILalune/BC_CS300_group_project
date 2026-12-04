#include "Battle.h"

#include "../Character/Monster.h"
#include "../Items and Skills/Skill/Skill.h"
#include "../Navigation/Room.h"

#include <istream>
#include <optional>
#include <ostream>
#include <sstream>
#include <string>

namespace {
// Read the entire line so an extra word cannot become a second action.
bool readChoice(std::istream& input, std::string& choice) {
  std::string line;
  if (!std::getline(input, line)) return false;
  std::istringstream words(line);
  std::string extra;
  if (!(words >> choice) || words >> extra) choice.clear();
  return true;
}

void strike(Character& attacker, Character& target, AttackStyle style,
            std::ostream& out) {
  const int before = target.getHealth();
  const bool physical = style == AttackStyle::Physical;
  if (physical)
    attacker.physicalAttack(target);
  else
    attacker.magicalAttack(target);
  const int after = target.getHealth();
  out << attacker.getName() << " uses a " << (physical ? "physical" : "magic")
      << " attack on " << target.getName() << " for " << before - after
      << " damage (" << target.getName() << " HP " << before << " -> "
      << after << ").\n";
}

bool drinkPotion(Character& player, std::istream& input, std::ostream& out) {
  const int count = player.getConsumableItemCount();
  if (count == 0) {
    out << "No consumables in your bag.\n";
    return false;
  }

  out << "Consumables:\n";
  for (int slot = 1; slot <= count; ++slot) {
    const BaseItem* item = player.getConsumableItem(slot);
    out << "  " << slot << ". " << item->getItemName()
        << " (" << item->getHeal() << " HP, " << item->getManaRestore() << " MP)\n";
  }
  out << "Drink which potion? Enter a slot, or b to go back: " << std::flush;
  std::string choice;
  if (!readChoice(input, choice) || choice == "b" || choice == "B" || choice == "0")
    return false;

  std::istringstream number(choice);
  int slot;
  char extra;
  if (!(number >> slot) || number >> extra || slot < 1 || slot > count) {
    out << "Invalid potion slot. Back to battle.\n";
    return false;
  }
  const int beforeHP = player.getHealth();
  const int beforeMP = player.getMana();
  const std::string name = player.getConsumableItem(slot)->getItemName();
  if (!player.useConsumableItem(slot)) {
    out << "Cannot use " << name << ".\n";
    return false;
  }
  out << player.getName() << " used " << name << " (HP " << beforeHP << " -> "
      << player.getHealth() << ", MP " << beforeMP << " -> " << player.getMana() << ").\n";
  return true;
}

bool castSpell(Character& player, Monster& enemy, std::istream& input, std::ostream& out) {
  out << "Spells (" << player.getMana() << " MP):\n";
  for (const auto& spell : spellCatalog) {
    const int level = player.getSkillLevel(spell.id);
    out << "  " << spell.name << " (" << spell.manaCost << " MP) ";
    if (level > 0) out << "level " << level;
    else out << "locked";
    out << '\n';
  }
  out << "Enter a spell name, or b to go back: " << std::flush;
  std::string choice;
  if (!readChoice(input, choice) || choice == "b" || choice == "B" || choice == "0")
    return false;
  const auto* spell = findSpell(choice);
  if (!spell) {
    out << "Unknown spell.\n";
    return false;
  }
  if (player.getSkillLevel(spell->id) == 0) {
    out << spell->name << " is locked. Use k in the main menu to learn it.\n";
    return false;
  }
  const int mana = player.getMana();
  const int health = enemy.getHealth();
  if (mana < spell->manaCost) {
    out << "Not enough MP for " << spell->name << ".\n";
    return false;
  }
  if (!player.useSkill(spell->id, enemy)) return false;
  out << player.getName() << " casts " << spell->name << " on " << enemy.getName()
      << " for " << health - enemy.getHealth() << " damage (MP " << mana
      << " -> " << player.getMana() << ").\n";
  return true;
}

// Only a successful attack, spell or potion advances the battle.
std::optional<PlayerAction> takePlayerTurn(Character& player, Monster& enemy,
                                           std::istream& input, std::ostream& out) {
  std::string choice;
  while (true) {
    out << "Choose [p]hysical, [m]agic attack, [s]pell, or [i]nventory: " << std::flush;
    if (!readChoice(input, choice)) return std::nullopt;
    if (choice == "p" || choice == "P" || choice == "1") {
      strike(player, enemy, AttackStyle::Physical, out);
      return PlayerAction::Physical;
    }
    if (choice == "m" || choice == "M" || choice == "2") {
      strike(player, enemy, AttackStyle::Magic, out);
      return PlayerAction::Magic;
    }
    if (choice == "s" || choice == "S") {
      if (castSpell(player, enemy, input, out)) return PlayerAction::Magic;
      if (!input) return std::nullopt;
    } else if (choice == "i" || choice == "I") {
      if (drinkPotion(player, input, out)) return PlayerAction::Potion;
      if (!input) return std::nullopt;
    } else {
      out << "Invalid action. Enter p, m, s, or i.\n";
    }
  }
}
}  // namespace

BattleResult RunBattle(Character& player, Room& room, std::istream& input,
                       std::ostream& out) {
  const int roomID = room.getRoomID();
  const int total = room.enemyCount();
  if (total == 0) {
    out << "Room #" << roomID << " has no enemies to fight.\n";
    return BattleResult::NoEncounter;
  }

  auto tickBurn = [&out](Character& target) {
    const int before = target.getHealth();
    if (before <= 0) return;
    target.updateEffects(ElementalType::FIRE);
    const int after = target.getHealth();
    if (after < before) {
      out << target.getName() << " takes " << before - after << " Fire damage (HP "
          << before << " -> " << after << ").\n";
    }
  };

  int round = 1;
  // The room keeps the front monster in its queue until the player defeats it.
  while (room.enemyCount() > 0) {
    auto enemy = room.frontEnemy();
    const int opponent = total - room.enemyCount() + 1;

    while (player.getHealth() > 0 && enemy->getHealth() > 0) {
      out << "Room #" << roomID << ", round " << round << ", opponent "
          << opponent << "/" << total << ": " << enemy->getName() << " ("
          << enemy->getHealth() << " HP). " << player.getName() << " has "
          << player.getHealth() << " HP.\n";
      enemy->printBattleIntent(out);
      const auto action = takePlayerTurn(player, *enemy, input, out);
      if (!action) {
        out << "\nBattle paused in room #" << roomID << ".\n";
        return BattleResult::InputClosed;
      }
      // Resolve the player's existing effects before the monster can apply new ones.
      player.updateEffects(ElementalType::AIR);
      player.updateEffects(ElementalType::ICE);
      player.updateEffects(ElementalType::WATER);
      // Tick after a committed action, before the counter can apply a new burn.
      tickBurn(*enemy);
      tickBurn(player);
      enemy->updateEffects(ElementalType::WATER);
      enemy->updateEffects(ElementalType::LIGHTNING);
      // A surviving monster counters. The next monster waits for a new turn.
      if (player.getHealth() > 0 && enemy->getHealth() > 0) {
        enemy->counterAttack(player, *action, out);
        enemy->updateEffects(ElementalType::ICE);
      }
      ++round;
    }

    if (player.getHealth() <= 0) {
      out << "Defeat in room #" << roomID << ". " << player.getName()
          << " has " << player.getHealth() << " HP.\n";
      return BattleResult::Defeat;
    }

    const int experienceReward = enemy->getExperienceReward();
    const bool wasMaxLevel = player.isMaxLevel();
    const int levelsGained = player.gainExperience(experienceReward);

    room.removeDefeatedEnemy();
    out << enemy->getName() << " defeated. Enemies remaining: "
        << room.enemyCount() << ".\n";
    if (wasMaxLevel) {
      out << player.getName() << " is already at max level; no XP was gained.\n";
    } else {
      out << player.getName() << " gained " << experienceReward << " XP ("
          << player.getExperiencePoints() << "/"
          << player.getExperienceForNextLevel() << " toward the next level).\n";
    }
    if (levelsGained > 0) {
      out << "Level up! " << player.getName() << " is now level "
          << player.getLevel() << ". Health +5, physical attack +5, "
          << "magic attack +2, skill point +1 per level.\n"
          << "Skill points available: " << player.getLevelPoint() << ".\n";
      if (player.isMaxLevel()) {
        out << "All skills are maxed. This is the maximum level.\n";
      }
    }
  }
  return BattleResult::Victory;
}
