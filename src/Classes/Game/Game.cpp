/** 
 * @file Game.cpp 
 */

#include "Game.h"
#include "../Items and Skills/ItemId.h"

#include <iostream>
#include <sstream>
#include <utility>

#include "../Navigation/MapGenerator.h"

Game::Game(std::mt19937 engine) : rng(std::move(engine)) {}

std::string Game::askName() {
    std::cout << "Name your hero: " << std::flush;
    std::string name;
    std::getline(std::cin, name);

    if (name.empty()) {
        return "Hero";
    }
    return name;
}

GameResult Game::run() {
    std::cout << " --- Dungeon Game --- \n";

    //make player character
    const std::string name = askName();
    player = std::make_unique<Character>(name);
    player->addItem(ItemRegistry::inventoryItem(ItemId::HealthPotion));
    player->addItem(ItemRegistry::inventoryItem(ItemId::HealthPotion));
    player->addItem(ItemRegistry::inventoryItem(ItemId::ManaPotion));
    player->addItem(ItemRegistry::inventoryItem(ItemId::ManaPotion));

    std::cout << "\n" << player->getName() << " descends into the dungeon.\n";
    std::cout << "Starting supplies: 2 Health Potions and 2 Mana Potions.\n";

    exploration = std::make_unique<Exploration>(GenerateFloor(rng, std::cout), *player);  //build dungeon
    menuTree = std::make_unique<MenuTree>(*exploration, *player);  //build menu tree
    menus.push(menuTree->tree.getRoot());  //start the menu stack
    std::cout << "Defeat each floor's dragon to unlock the stairs. Enter h for help.\n";

    playing = true;
    std::string line;
    while (playing) {
        //shows current menu title (besides main menu)
        std::cout << "\n";
        if (currentMenu() != &menuTree->main) {
            std::cout << currentMenu()->title() << " ";
        }
        std::cout << "> " << std::flush;

        if (!std::getline(std::cin, line)) {
            std::cout << "\nFarewell.\n";
            return GameResult::Quit;
        }
        processLine(line);
    }
    return result;
}

void Game::processLine(const std::string& line) {
    //command is the first word of the line. anything after it is ignored.
    std::string action;
    std::istringstream(line) >> action;
    if (action.empty()) {
        return;
    }

    // Quit works in every menu.
    if (action == "q" || action == "quit") {
        std::cout << "You leave the dungeon. Farewell.\n";
        finish(GameResult::Quit);
        return;
    }

    //key to open a menu
    const TreeNode<MenuEntry>* submenu = findSubmenu(*menus.peek(), action);
    if (submenu) {
        menus.push(submenu);
        currentMenu()->show();
        return;
    }

    //go back a menu with b. does nothign in main menu
    if (action == "b" && menus.getCurrentSize() > 1) {
        menus.pop();
        currentMenu()->show();
        return;
    }

    if (!currentMenu()->processCommand(action)) {
        std::cout << "Unkown command. Enter h for help.\n";
    }
    endIfOver(menuTree->main.getOutcome());
}

Menu* Game::currentMenu() const {
    return menus.peek()->getItem().menu;
}

void Game::endIfOver(Outcome outcome) {
    switch (outcome) {
        case Outcome::Won:      finish(GameResult::Won); break;
        case Outcome::Lost:     finish(GameResult::Lost); break;
        case Outcome::Quit:     finish(GameResult::Quit); break;
        case Outcome::Continue: break;
    }
}

void Game::finish(GameResult how) {
    result = how;
    playing = false;
}
