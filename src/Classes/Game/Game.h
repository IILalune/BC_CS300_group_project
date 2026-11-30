/** @file Game.h
 * @brief Runs one play session: name the hero, explore the floor, win or lose.
 */

#ifndef DUNGEON_GAME_H
#define DUNGEON_GAME_H

#include <memory>
#include <random>
#include <string>

#include "../Character/Character.h"
#include "../../Data Structure/LinkedStack.h"
#include "Exploration.h"
#include "InventoryMenu.h"
#include "Menu.h"

/**
 * @brief result of the game
 */
enum class GameResult { Won, Lost, Quit };

/**
 * @brief Runs play session. Keeps a stack of open menus and sends each
 * command to the main menu or to InventoryMenu. Dungeon actions are
 * carried out by Exploration.
 */
class Game {
  public:
    /**
     * @brief Creates game that generates new floor when run() starts
     * @param rng random generator used to build the floor
     */
    explicit Game(std::mt19937 rng);

    /**
     * @brief Plays until boss or the player is defeated, player quits, or input ends
     * @return how the game ended
     */
    GameResult run();

  private:
    /**
     * @brief Reads next line of input
     * @param line receives the line, without its newline
     * @return true if a line was read; false if input has ended
     */
    bool readLine(std::string& line);

    /**
     * @brief Asks a question until the player answers with a whole number.
     *        Typing "b" cancels.
     * @param question the question to ask, such as "Which room?"
     * @param number receives the answer
     * @return true if a number was entered; false if the player cancelled or input ended
     */
    bool askNumber(const std::string& question, int& number);

    /**
     * @brief Asks player for name.
     * @return name as typed, "Hero" for an empty line,
     *         or an empty string if input has ended
     */
    std::string askName();

    /**
     * @brief Carries out one line the player typed, in the current menu.
     *        q (quit) works in every menu.
     * @param line the line the player typed, such as "g"
     */
    void processLine(const std::string& line);

    /** @brief Prints the main menu's commands. */
    void printHelp() const;

    /**
     * @brief Carries out one of the main menu's own commands
     * @param action the command the player typed, such as "g"
     * @return true if it was a main menu command
     */
    bool processMainMenuCommand(const std::string& action);

    /**
     * @brief Ends the game if a move decided it (Won, Lost or Quit)
     * @param outcome what the move led to
     */
    void endIfOver(Outcome outcome);

    /**
     * @brief Ends the game.
     * @param how how the game ended; run() returns it
     */
    void finish(GameResult how);

    std::mt19937 rng; //random generator to build floor
    std::unique_ptr<Character> player;
    std::unique_ptr<Exploration> exploration;
    std::unique_ptr<InventoryMenu> inventory;
    LinkedStack<Menu> menus;  //menus opened. top is the current menu
    bool playing = false;
    GameResult result = GameResult::Quit;
};

#endif
