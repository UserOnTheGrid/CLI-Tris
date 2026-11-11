#pragma once
#include <iostream>
#include <array>

using namespace std;

class Tetromino{
    public:
        Tetromino(char n, array<array<float, 2>, 4> c); // MAIN CONSTRUCTOR
        Tetromino(const Tetromino& t); // COPY CONSTRUCTOR

        array<array<float, 2>, 4> Down();
        array<array<float, 2>, 4> Left();
        array<array<float, 2>, 4> Right();

        array<array<float, 2>, 4> Clockwise(); // Rotate Right
        array<array<float, 2>, 4> CounterClockwise(); // Rotate Left

        void SetCoordinates(int b, float x, float y);
        array<float, 2> GetBlockCoordinates(int n);
        array<float, 2> FlipCoordinates(array<float, 2> b);
        
        char GetName() { return _name; };
        char GetColor() { return _color; };
    private:
        char _name = 'L';
        char _color = 'R';
        array<array<float, 2>, 4> _coordinates; // First index - Current Block; Second index - (x,y) coordinates
        // Origin is the first block at index 0, and the other 3 blocks are children of it
        array<array<array<float, 2>, 4>, 4> _rotations; // Number of rotation sprites: 4
        int8_t _currRotationIndex = 3;
};