#include "Tetromino.h"

Tetromino::Tetromino(char n, array<array<float, 2>, 4> c){
    _name = n;
    switch(n){
        case 'L':
            _color = 'O';
            break;
        case 'J':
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

    SetCoordinates(0, c[0][0], c[0][1]);
    SetCoordinates(1, c[1][0], c[1][1]);
    SetCoordinates(2, c[2][0], c[2][1]);
    SetCoordinates(3, c[3][0], c[3][1]);

    array<array<float, 2>, 4> rotationCoordinates = _coordinates;

    for(int r = 0; r < 4; r++){
        for(int b = 0; b < 4; b++){
            float c_x = rotationCoordinates[b][0];
            float c_y = rotationCoordinates[b][1];
            float temp = c_x;
            if(c_x > 0.0 && c_y > 0.0){ // Quadrant I - Quadrant II
                c_x = c_y;
                c_y = temp * -1;
            } else if (c_x > 0.0 && c_y < 0.0){ // Quadrant II - Quadrant III
                c_x = c_y * -1;
                c_y = temp * -1;
            } else if (c_x < 0.0 && c_y < 0.0){ // Quadrant III - Quadrant IV
                c_x = c_y * -1;
                c_y = temp * -1;
            } else if (c_x < 0.0 && c_y > 0.0){ // Quadrant IV - Quadrant I
                c_x = c_y;
                c_y = temp * -1;
            }
            
            _rotations[r][b][0] = c_x - rotationCoordinates[b][0];
            _rotations[r][b][1] = c_y - rotationCoordinates[b][1];
            
            rotationCoordinates[b][0] = c_x;
            rotationCoordinates[b][1] = c_y;
        }
    }

    // _coordinates[1].x = c1[0]; _coordinates[1].y = c1[1];
    // _coordinates[2].x = c1[0]; _coordinates[2].y = c1[1];
    // _coordinates[0].x = c1[0]; _coordinates[0].y = c1[1];
}

Tetromino::Tetromino(const Tetromino& t){
    _name = t._name;
    switch(_name){
        case 'L':
            _color = 'O';
            break;
        case 'J':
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

    _coordinates = t._coordinates;
    _rotations = t._rotations;

    // SetCoordinates(0, c[0][0], c[0][1]);
    // SetCoordinates(1, c[1][0], c[1][1]);
    // SetCoordinates(2, c[2][0], c[2][1]);
    // SetCoordinates(3, c[3][0], c[3][1]);
}

void Tetromino::Down(){
    for(int b = 0; b < _coordinates.size(); b++){
        _coordinates[b][1] -= 1;
    }
}

void Tetromino::Left(){
    for(int b = 0; b < _coordinates.size(); b++){
        _coordinates[b][0] -= 1;
    }
}

void Tetromino::Right(){
    for(int b = 0; b < _coordinates.size(); b++){
        _coordinates[b][0] += 1;
    }
}

void Tetromino::Clockwise(){
    for(int b = 0; b < 4; b++){
        _coordinates[b][0] += _rotations[_currRotationIndex][b][0];
        _coordinates[b][1] += _rotations[_currRotationIndex][b][1];
    }

    _currRotationIndex++;
    if(_currRotationIndex >= 4){
        _currRotationIndex = 0;
    }
    
    // for(int b = 0; b < 4; b++){
    //     float c_x = _coordinates[b][0];
    //     float c_y = _coordinates[b][1];
    //     float temp = c_x;
    //     if(c_x >= 0.0 && c_y >= 0.0){ // Quadrant I - Quadrant II
    //         c_x = c_y;
    //         c_y = temp * -1;
    //     } else if (c_x >= 0.0 && c_y < 0.0){ // Quadrant II - Quadrant III
    //         c_x = c_y * -1;
    //         c_y = temp * -1;
    //     } else if (c_x < 0.0 && c_y < 0.0){ // Quadrant III - Quadrant IV
    //         c_x = c_y * -1;
    //         c_y = temp * -1;
    //     } else if (c_x < 0.0 && c_y >= 0.0){ // Quadrant IV - Quadrant I
    //         c_x = c_y;
    //         c_y = temp * -1;
    //     }
    //     _coordinates[b][0] = c_x;
    //     _coordinates[b][1] = c_y;
    // }
}

void Tetromino::CounterClockwise(){
    _currRotationIndex--;
    if(_currRotationIndex < 0){
        _currRotationIndex = 3;
    }
    
    for(int b = 0; b < 4; b++){
        _coordinates[b][0] += _rotationSprites[_currRotationIndex][b][0];
        _coordinates[b][1] += _rotationSprites[_currRotationIndex][b][1];
    }
}

void Tetromino::SetCoordinates(int b, float x, float y) {
    _coordinates[b][0] = x;
    _coordinates[b][1] = y; 
};

array<float, 2> Tetromino::GetBlockCoordinates(int n){ 
    try{
        if(n < 0 || n > 3){
            throw n;
        }
        return _coordinates[n];
    } catch (int n) {
        cerr << "ERROR: Tetrominos must have 4 blocks but index " << n << " is referenced." << endl;
    }
};

array<float, 2> Tetromino::FlipCoordinates(array<float, 2> b){
    float temp = b[0];
    b[0] = b[1];
    b[1] = temp;
    return b;
}