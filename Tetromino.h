#pragma once

class Tetromino{
    public:
        Tetromino(char n, float[3], float[3], float[3]);
    private:
        char _name = 'L';
        char _color = 'R';
        Transform _children[3];
};

struct Transform{
    float x = 0.0;
    float y = 0.0;

    // Left = Counter-Clockwise, Right = Clockwise
    int rotation = 0; // Quadrants of rotation: 0-3 (Corresponds to Quadrants I (+, +), II (-, +), III (-, -), IV (+, -))
};