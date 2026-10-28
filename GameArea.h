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
        ~GameArea();
        void Render();
        void DrawStage();
        void Start();
        void Update();
        void PrintGridBlock(int r, int c);
        void SpawnTetromino();
        void InputDirections();

        void MoveTetrominoLeft();
        void MoveTetrominoRight();
        void MoveTetrominoDown();

        void SetActiveTetromino(Tetromino*& t){ _activeTetromino = t; };

        bool CheckTetrominoCollision(Tetromino*& t);
        bool CheckBlockCollision(array<float, 2> c);
        bool CheckXCollision(array<float, 2> c);
        bool CheckYCollision(array<float, 2> c);
    private:
        int width = 10;
        int height = 20;
        int _spawnPoint[2] = {4, 18};
        int _currGameSpeed = 500;
        Tetromino* _activeTetromino;
        vector<Tetromino*> _storedTetrominos;
        vector<string> playGrid;
        WINDOW *gameWindow;
};