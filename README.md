# Minesweeper (Clone)
A minesweeper clone created with C++ and SDL2 tools. A custom engine that supports:
- Image objects
- Text objects
- Button objects
- Rectangle objects
- Window object
- Random number generator
<p>
    <img src="demo.gif" alt="Minesweeper Example">
</p>

## Features
One thing done differant is the case that the bombs spawn when the game is started\
and not when the user first picks a square. This makes the user prone to losing on\
the first pick.

## How to Play
If you want to take a gander at the game and mess around with the files you can clone\
the repository and run build_run.bat in the root of the project. This will compile\
the game into an executable in the 'Debug' folder inside 'build' where you can then\
run it. Most settings for the game will be in Globals.hpp if you want to modify to\
your liking.

You will have to have the SDL2 package integrated into the project. I used\
vcpkg to manage my packages/libraries, you can use a differant method you will\
have to modify the CMakeLists.txt file to understand where your SDL2 libraries are.
