#include <iostream>
#include <ncurses.h>
#include <chrono>
#include <thread>

#include "GameArea.h"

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

	
	GAME_AREA.Render();
	//endwin();
	return 0;
}
