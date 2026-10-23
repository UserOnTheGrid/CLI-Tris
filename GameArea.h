#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <ncurses.h>

#include "Tetromino.h"

using namespace std;

class GameArea {
    public:
        GameArea();
        void Render();
        void PrintGridBlock(int r, int c);
        void SpawnTetromino(Tetromino*& t);
    private:
        int width = 10;
        int height = 20;
        int _spawnPoint[2] = {4, 18};
        vector<string> playGrid = vector<string>(width);
        WINDOW *gameWindow;
};