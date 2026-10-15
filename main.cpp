#include <iostream>
#include <ncurses.h>
#include <chrono>
#include <thread>

using namespace std;

int main(int argc, char * argv[]) {
	// initscr();
	// WINDOW *win = newwin(15, 30, 0, 0);
	// refresh();
	// box(win, 0, 0);
	// mvwprintw(win, 0, 1, "Hello");
	// wrefresh(win);
	// mvwprintw(win, 1, 1, "This is one window");
	// wrefresh(win);
	
	// WINDOW *win2 = newwin(15, 30, 0, 40);
	// refresh();
	// box(win2, 0, 0);
	// mvwprintw(win2, 0, 1, "Hello again!");
	// wrefresh(win2);
	// mvwprintw(win2, 1, 1, "This is another window");
	// wrefresh(win2);
	// getch();
	// endwin();

	int n;
	initscr();
	raw();
	keypad(stdscr, TRUE);
	//noecho();

	while((n = getch()) != '#'){
		switch(n){
			case KEY_UP: cout << "Up" << endl; break;
			case KEY_DOWN: cout << "Down" << endl; break;
			case KEY_LEFT: cout << "Left" << endl; break;
			case KEY_RIGHT: cout << "Right" << endl; break;
			default: break;
		}
	}
	refresh();
	getch();
	endwin();
	return 0;
}
