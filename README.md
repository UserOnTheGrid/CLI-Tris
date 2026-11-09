# CLI-Tris
A Command Line port of the Russian mind game, Tetris.
# Introduction
## History
![An Early Amiga Advertisement for Tetris, playing on Cold War Tensions in its marketing](Cold-War-Tetris.jpg)

Created by Alexei Pajitnov in 1984, what started as a fun personal project morphed into a tangled web of competing copyrights and legal disputes against the backdrop of the Cold War. The iconic seven Tetrominos came from the mind of Solomon Golomb, who described these shapes at the Harvard Mathematics Club in 1953 and subsequently published in *Scientific American* six years later. Pajitnov adopted these blocky shapes in a falling puzzle game for the Electronika 60. However, because the Soviet government controlled all media distribution, Pajitnov self-published the game on floppy discs. These early copies of Tetris then spread throughout the Soviet Union and the rest of the Eastern Bloc before reaching Hungary. There, Robert Stein of the British-based company, Andromeda Software, was visiting the Hungarian Institute of Technology when he saw the game and envisioned its best-selling potential.

After the Soviet-run software company, Elektronorgtechnica (ELORG), granted Stein the licensing rights to the game, *Tetris* was distributed for the first time on western computer systems. However, as *Tetris* grew in popularity and was ported over to more computer systems, the game's licensing rights switched across numerous hands throughout the 1980s, from Mirrorsoft and Spectrum Holobyte, to Atari and Sega, and finally to Nintendo, who ported *Tetris* to the NES and the Game Boy, the latter being the system's best-seller. After the collapse of the Soviet Union, the ultimate ownership of *Tetris* reverted from ELORG back to Pajitnov. He and Henk Rogers would soon form The Tetris Company in 1996 as the game's sole owner and distributor. Today, *Tetris* is one of the the best-selling puzzle series of all time, having sold 520 million copies, more than twice of *Grand Theft Auto V*. For over four decades, the game has been ported to hundreds of home computers and gaming systems, with some versions even shaking up the original Tetris formula through additional game modes and new features.
## Purpose
I first developed this project out of a desire to have Tetris on my Linux kernel. My initial plan for displaying the Tetrominos was to print the grid's values directly through cout. However, that changed when I came across the ncurses library, which allows me to print clean software graphics through elegant function calls. Around the same time, I was also learning about multiple threads to increase performance. CLI-Tris is my first project where I experimented with both. Despite there being similar TUI-based Tetris applications, this CLI port of Tetris hopes to enhance the familiar block-falling puzzle gameplay with multithreaded performance, modern game features, and more.
## Scope
The first version of CLI-Tris includes all of the essential features of the original Tetris, including movement, soft dropping, a high score, and a next piece indicator. It will not include hard dropping and S/Z Tetromino spin maneuvers, both of which will be present in newer versions.
## Definitions
- **Tetromino**: Any falling piece that has four blocks arranged in various shapes, such as I, J, L, O, S, T, and Z.
- **Block**: A part of a Tetromino
- **Tetris**: A four-line clear that can only be initiated using an 'I' Tetromino.
- **Game Grid**: The play area where Tetrominos are placed and cleared
- **Color Grid**: The graphical grid that displays the Tetrominos and grid spaces, implemented as a vector of strings where each char determines the color of each grid space.
- **Number Grid**: This special grid determines the collision of the Tetromino by determining the individual state of each block, with 0 being no block, 1 being active, and 2 being inactive (Collision-enabled)


# Overview
CLI-Tris is a C++-build TUI Tetris port made specifically to run on kernel applications. In this application, the user tries to clear as many lines as possible using Tetrominos as they fall faster. The application ends when the grid is filled with Tetrominos.

## Use Cases
### Use Case 1: Render Game Grid
- Actors: GameArea script
- Outcome: Print the current frame of the game grid.

**Typical Course of Events**:
1. After every couple of milliseconds, call the Render() function.
2. Render() creates a new thread that draws the current grid frame.
3. Referencing the characters of the Color Grid, print each grid space as a colored space (if a block is there) or black otherwise.
4. Rendering thread is joined to the main thread.
5. Repeat rendering until the game is over (Game grid is filled up with blocks).


### Use Case 2: Move Tetromino
- Actors: User
- Outcome: Translate the Tetromino one space left, right, or down.

**Typical Course of Events**:
1. This Use Case starts in the main game loop before Case 1.
2. Listen for player input and determine the next course of action.
3. If the program detects the left key and there is no block on the left, move the Tetromino one space left.
4. If the program detects the right key and there is no block on the right, move the Tetromino one space right.
5. If the program detects the down key and no blocks are below, move the Tetromino one space down.

**Alternative Courses**:
* Steps 3 - 5: If any three of those inputs is recorded and there is a block in the way, do not move the Tetromino.


### Use Case 3: Clear Lines
- Actors: GameArea Script
- Outcome: Remove full rows and award the user points.

**Typical Course of Events**:
1. This case executes in the main game loop after a Tetromino block is placed.
2. Parse through the Number Grid row by row, keeping track of all filled lines that have inactive blocks.
3. Clear from both color and number grids the lines that are full of inactive blocks.
4. For each full line cleared, push back a new empty row into both the color and number grids.

**Alternative Courses**:
* Step 3: If four or more lines are being cleared, print "TETRIS!" on the top of the game grid.


### Use Case 4: Rotate Tetromino
- Actors: User
- Outcome: Rotate the Tetromino clockwise or counter-clockwise, depending on the key pressed.

**Typical Course of Events**:
1. This case runs alongside Case 2.
2. If the D key is pressed, start rotating the Tetromino clockwise by flipping the coordinates of all the Tetromino's blocks.
3. If the A key is pressed, start rotating the Tetromino counter-clockwise by flipping the coordinates of all the Tetromino's blocks.

**Alternative Courses**:
* Step 2: If the Tetromino is overlapping with another block, kick it in the opposite direction.
  1. Overlap on right: One space left.
  2. Overlap on left: One space right.
  3. Overlap below: One space up.
  4. Overlap above: One space down.
  5. If there is something in the opposite direction, do not perform the rotation.

# Controls
- Left and Right Arrow Keys: Move Tetromino left or right
- Down Arrow Key: Move Tetromino down (Soft Drop)
- A and D Keys: Rotate Tetromino Counter-Clockwise or Clockwise
- P Key: Pause Game

# Future Plans
- Add Hard Dropping
- Add T-Spins
- Add Multiplayer

# Sources
- Wikipedia (For Numerical Info)
- [The MIT Press Reader](https://thereader.mitpress.mit.edu/the-bizarre-murky-history-of-soviet-born-tetris/)
- [Tetris.com: The History of Tetris](https://tetris.com/news/the-history-of-tetris)
- [Tetris.com: Corporate Bios](https://tetris.com/corporate-bios)
- [Sky History](https://www.history.co.uk/articles/the-history-of-tetris)
- [Livescience.com](https://www.livescience.com/56481-strange-history-of-tetris.html)
