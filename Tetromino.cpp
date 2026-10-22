#include "Tetromino.h"

Tetromino::Tetromino(char n, array<array<float, 2>, 3> c){
    _name = n;
    switch(n){
        case 'L':
            _color = 'O';
            break;
        case 'R':
            _color = 'B';
            break;
        case 'I':
            _color = 'C';
            break;
        case 'O':
            _color = 'Y';
            break;
        case 'S':
            _color = 'G';
            break;
        case 'Z':
            _color = 'R';
            break;
        case 'T':
            _color = 'M';
            break;
        default:
            _color = 'W';
            break;
    }

    SetCoordinates(0,     0.0,     0.0);
    SetCoordinates(1, c[0][0], c[0][1]);
    SetCoordinates(2, c[1][0], c[1][1]);
    SetCoordinates(3, c[2][0], c[2][1]);

    // _coordinates[1].x = c1[0]; _coordinates[1].y = c1[1];
    // _coordinates[2].x = c1[0]; _coordinates[2].y = c1[1];
    // _coordinates[0].x = c1[0]; _coordinates[0].y = c1[1];
};