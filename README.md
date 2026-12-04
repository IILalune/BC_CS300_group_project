# BC_CS300_group_project
This project is a text based dungeon crawler, which takes input from the user and 
translates it into actions for the player. Each floor is randomly generated, and 
upon entering rooms you will encounter enemies you must fight to make it to the end.

# Project Name and Member Names
Dungeon Text Game
Junxuan Chen, Paul Hoang, Jason Kendall

# Installing from a fresh machine:

   Required:
       Platform: Ubuntu Linux (WSL on Windows)
       Compiler: GCC(g++) with C++20
       Build tool: CMake 3.16 or newer
       Libraries: Google Test

    Install compiler, cmake, git
    Type in terminal:
        sudo apt update
        sudo apt install build-essential cmake git

    From the project folder, build:
        cmake -S . -B build
        cmake --build build
    
    Game should be able to be ran by the run widget, or:
        ./build/cs300project
    
    Run tests:
        ./build/cs300project-tests