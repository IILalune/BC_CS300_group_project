/** @file Game.cpp */

#include "Game.h"

#include <iostream>
#include <sstream>
#include <utility>

#include "../Navigation/MapGenerator.h"

Game::Game(std::mt19937 engine) : rng(std::move(engine)) {}

bool Game::readLine(std::string& line) {
    if (std::getline(std::cin, line)) {
        return true;
    }
    return false;
}

bool Game::askNumber(const std::string& question, int& number) {
    std::string line;
    while (true) {
        std::cout << question << " (b to cancel) " << std::flush;
        if (!std::getline(std::cin, line)) {
            return false;  //Input ended
        }
        if (line == "b") {
            return false;  //Cancelled
        }

        //will ask again if not just a number
        std::istringstream answer(line);
        char leftover;
        if ((answer >> number) && !(answer >> leftover)) {
            return true;
        }
        std::cout << "Please enter a number.\n";
    }
}

std::string Game::askName() {
    std::cout << "Name your hero: " << std::flush;
    std::string name;
    if (!readLine(name)) {
        return "";  // Input ended, so run() quits.
    }
    if (name.empty()) {
        return "Hero";
    }
    return name;
}

GameResult Game::run() {
    std::cout << " --- Dungeon Game --- \n";
    const std::string name = askName();
    if (name.empty()) {
        std::cout << "\nFarewell.\n";
        return GameResult::Quit;
    }
    player = std::make_unique<Character>(name);

    std::cout << "\n" << player->getName() << " descends into the dungeon.\n";
    exploration = std::make_unique<Exploration>(GenerateFloor(rng, std::cout), *player);
    inventory = std::make_unique<InventoryMenu>(*player);
    menus.push(Menu::Main);
    std::cout << "Slay the dragon to win. Enter h for help.\n";

    playing = true;
    std::string line;
    while (playing) {
        //prompt names the current menu once the player is inside one.
        std::cout << "\n";
        if (menus.peek() != Menu::Main) {
            std::cout << menuTitle(menus.peek()) << " ";
        }
        std::cout << "> " << std::flush;

        if (!readLine(line)) {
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

    // The top of the stack is the menu the player is in.
    bool known;
    if (menus.peek() == Menu::Main) {
        known = processMainMenuCommand(action);
    } else {
        known = inventory->processCommand(action, menus);
    }
    if (!known) {
        std::cout << "Unknown command. Enter h for help.\n";
    }
}

bool Game::processMainMenuCommand(const std::string& action) {
    if (action == "l") {
        exploration->look();
    } else if (action == "r") {
        exploration->routes();
    } else if (action == "g") {
        int room;
        if (askNumber("Which room?", room)) {
            endIfOver(exploration->go(room));
        }
    } else if (action == "b") {
        endIfOver(exploration->back());
    } else if (action == "o") {
        exploration->openChest();
    } else if (action == "t") {
        exploration->takeLoot();
    } else if (action == "s") {
        inventory->printStats();
    } else if (action == "i") {
        inventory->open(Menu::Inventory, menus);
    } else if (action == "h") {
        printHelp();
    } else {
        return false;
    }
    return true;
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

void Game::printHelp() const {
    std::cout << "Main commands:\n"
           "  l          look at the current room\n"
           "  r          list routes from this room\n"
           "  g          go to a room (enemies there start a battle)\n"
           "  b          go back to the previous room\n"
           "  o          open the treasure chest here\n"
           "  t          take loot left in this room\n"
           "  s          show your stats\n"
           "  i          open Inventory\n"
           "  h          show this help\n"
           "  q, quit    quit the game\n";
}
