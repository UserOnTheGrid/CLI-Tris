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
    gameWindow = newwin(height+2, width+2, 0, 0);
    box(gameWindow, 0, 0);
    refresh();
}

void GameArea::Render(){
    for(int c = height - 1; c >= 0; c--){
        for(int r = width - 1; r >= 0; r--){
            mvwprintw(gameWindow, c + 1, r + 1, "%c", playGrid[r][c]);
        }
    }
    wrefresh(gameWindow);
}