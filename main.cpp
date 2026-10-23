#include <iostream>
#include <ncurses.h>
#include <chrono>
#include <thread>
#include <array>

#include "GameArea.h"
#include "Tetromino.h"

using namespace std;

static GameArea GAME_AREA;

int main(int argc, char * argv[]) {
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
	Tetromino* sample = new Tetromino('T', {-1, 0, 1, 0, 0, -1});
	GAME_AREA.SpawnTetromino(sample);
	GAME_AREA.Render();
	getch();
	
	sample->Down();
	GAME_AREA.Render();
	delete sample;
	sample = NULL;
	getch();
	endwin();
	
	return 0;
}
