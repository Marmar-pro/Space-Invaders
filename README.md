Space Invaders – How to Run

Requirements:
Windows
GCC compiler (MinGW / MSYS2)
Console (CMD / PowerShell)

Uses windows.h and conio.h → Windows only.


Files Needed

All files must be in the same folder:
SpaceInvaders_main.c
SpaceInvaders.c
spaceinvaders.h
save.c / save.h
scores.c / scores.h
logger.c / logger.h


Compile:
```bash
make
```
or
```bash
gcc SpaceInvaders_main.c SpaceInvaders.c save.c scores.c logger.c -o spaceinvaders
```

Run:
spaceinvaders
(or spaceinvaders.exe)


Controls:

A / D – Move left / right

SPACE – Shoot

P – Pause menu


Save & Load:

Save game from pause menu

Load game from main menu

Save file: savegame.dat


Scores:

Scores saved after each game

Top 10 scores shown at the end

Stored in scores.dat


Logging:

Game start and runtime logged automatically

Log file: game.log


Unit Tests (optional):
```bash
make tests
```
or
```bash
gcc tests.c SpaceInvaders.c save.c scores.c -o tests
```
Run:

tests.exe
