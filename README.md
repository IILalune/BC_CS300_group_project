# BC_CS300_group_project
This project is a text based CLI dungeon crawler game. Each floor is randomly generated, 
and upon entering rooms you will encounter enemies you must fight to make it to the end.

The project is part of the course work of CS300 Fall, at the Bellevue College taught 
by Dr. Pedrito Maynard-Zhang.

# A VERY BORING RPG - The game.
by Junxuan Chen, Paul Hoang and Jason Kendall.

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
    
    Game should be able to run with:
        ./build/cs300project
    
    Run tests:
        ./build/cs300project-tests
