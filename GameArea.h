#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <ncurses.h>

using namespace std;

class GameArea {
    public:
        GameArea();
        void Render();
    private:
        int width = 10;
        int height = 20;
        vector<string> playGrid = vector<string>(width);
        WINDOW *gameWindow;
};

GameArea::GameArea(){
    for(int r = 0; r < width; r++){
        string col = "";
        for(int c = 0; c < height; c++){
            col += to_string(r);
        }
        playGrid[r] = col;
    }
    initscr();
    if(has_colors() == FALSE) {
        endwin();
        cout << "Your terminal does not support color" << endl;
        exit(1);
    }
    start_color();
    init_pair(1, COLOR_WHITE, 208); // L
    init_pair(2, COLOR_WHITE, COLOR_BLUE); // R
    init_pair(3, COLOR_WHITE, COLOR_CYAN); // I
    init_pair(4, COLOR_WHITE, COLOR_YELLOW); // O
    init_pair(5, COLOR_WHITE, COLOR_GREEN); // S
    init_pair(6, COLOR_WHITE, COLOR_RED); // Z
    init_pair(7, COLOR_WHITE, COLOR_MAGENTA); // T
    gameWindow = newwin(height+2, width+2, 0, 0);
    box(gameWindow, 0, 0);
    refresh();
}

void GameArea::Render(){
    for(int c = height - 1; c >= 0; c--){
        for(int r = width - 1; r >= 0; r--){
            wattron(gameWindow, COLOR_PAIR(1));
            mvwprintw(gameWindow, c + 1, r + 1, "%c", playGrid[r][c]);
            wattroff(gameWindow, COLOR_PAIR(1));
        }
    }
    wrefresh(gameWindow);
}