#include <iostream>
#include <ncurses.h>
#include <chrono>
#include <thread>
#include <array>
#include <map>

#include "GameArea.h"
#include "Tetromino.h"

using namespace std;

static GameArea GAME_AREA;
vector<Tetromino> TETROMINO_DICTIONARY = {
	//				   Origin,   Child1,     Child2,     Child3
	Tetromino('I', { 0.5,   0, 1.5,   0, -0.5,    0, -1.5,    0}), // 0 = I
	Tetromino('J', {   0,   0,   0,   1,   0,    -1,   -1,   -1}), // 1 = J
	Tetromino('L', {   0,   0,   0,   1,   0,    -1,    1,   -1}), // 2 = L
	Tetromino('O', {-0.5, 0.5, 0.5, 0.5, 0.5,  -0.5, -0.5, -0.5}), // 3 = O
	Tetromino('S', {   0, 0.5,   1, 0.5,   0,  -0.5,   -1, -0.5}), // 4 = S
	Tetromino('T', {   0, 0.5,  -1, 0.5,   1,   0.5,    0, -0.5}), // 5 = T
	Tetromino('Z', {   0, 0.5,  -1, 0.5,   0,  -0.5,    1, -0.5}), // 6 = Z
};


int main(int argc, char * argv[]) {
	srand(time(0));
	// initscr();
	// WINDOW *win = newwin(15, 30, 0, 0);
	// refresh();
	// box(win, 0, 0);
	// mvwprintw(win, 0, 1, "Hello");
	// wrefresh(win);
	// mvwprintw(win, 1, 1, "This is one window");
	// wrefresh(win);
	// getch();
	// endwin();
	GAME_AREA.Start();
	for(int i = 0; i < 50; i++){
		int randomIndex = rand() % TETROMINO_DICTIONARY.size();
		Tetromino* sample = new Tetromino(TETROMINO_DICTIONARY.at(randomIndex));
		GAME_AREA.SetActiveTetromino(sample);
		GAME_AREA.SpawnTetromino();
		GAME_AREA.Update();
		delete sample;
		sample = NULL;
	}

	endwin();
	return 0;
}
