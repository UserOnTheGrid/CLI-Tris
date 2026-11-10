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

        GameArea& getInstance(){
            static GameArea instance;
            return instance;
        }

        void Render();
        void DrawStage();
        void Start();
        void Update();
        void PrintGridBlock(int r, int c);
        void SpawnTetromino();
        void InputDirections();
        void CheckLineClears();
        bool IsLineFull(int i);

        void MoveTetrominoLeft();
        void MoveTetrominoRight();
        void MoveTetrominoDown();

        void RotateTetrominoClockwise();
        void RotateTetrominoCounterClockwise();

        void SetActiveTetromino(Tetromino*& t){ _activeTetromino = t; };

        bool CheckTetrominoCollision(Tetromino*& t);
        bool CheckBlockCollision(array<float, 2> c);
        bool CheckLeftCollision(array<float, 2> c);
        bool CheckRightCollision(array<float, 2> c);
        bool CheckYCollision(array<float, 2> c);
    private:
        int width = 10;
        int height = 20;
        int _spawnPoint[2] = {4, 18};
        int _gameSpeed = 400;
        int _currGameSpeed;
        Tetromino* _activeTetromino;
        vector<Tetromino*> _storedTetrominos;
        vector<string> colorGrid; // Output Grid that displays the colored tetromino blocks
        vector<vector<int>> numGrid; // Measures the current state of every tetromino block and is what ultimately determines collision
        WINDOW *gameWindow;
        
};