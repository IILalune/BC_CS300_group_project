/**
 * @file MainMenu.cpp
 */

#include "MainMenu.h"

#include <iostream>


MainMenu::MainMenu(Exploration& dungeon, Character& character)
    : exploration(dungeon),
      player(character) {}

const char* MainMenu::title() const {
    return "Main";
}

void MainMenu::show() const {}

bool MainMenu::processCommand(const std::string& action) {
    if (action == "l") {
        exploration.look();
    } else if (action == "r") {
        exploration.routes();
    } else if (action == "g") {
        int room;
        if (askNumber("Which room?", room)) {
            outcome = exploration.go(room);
        }
    } else if (action == "b") {
        outcome = exploration.back();
    } else if (action == "o") {
        exploration.openChest();
    } else if (action == "t") {
        exploration.takeLoot();
    } else if (action == "n" || action == "finish") {
        outcome = exploration.leaveFloor(action == "n");
    } else if (action == "s") {
        printStats(player);
    } else if (action == "h") {
        printHelp();
    } else {
        return false;
    }
    return true;
}

Outcome MainMenu::getOutcome() const {
    return outcome;
}

void MainMenu::printHelp() const {
    std::cout << "Main commands:\n"
                 "  l          look at the current room\n"
                 "  r          list routes from this room\n"
                 "  g          go to a room (enemies there start a battle)\n"
                 "  b          go back to the previous room\n"
                 "  o          open the treasure chest here\n"
                 "  t          take loot left in this room\n"
                 "  n          descend from a cleared boss room to the next floor\n"
                 "  finish     end the adventure in victory at the unlocked stairs\n"
                 "  s          show your stats\n"
                 "  i          open Inventory\n"
                 "  k          open Skills\n"
                 "  h          show this help\n"
                 "  q, quit    quit the game\n";
}

