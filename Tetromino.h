#pragma once
#include <iostream>
#include <array>

using namespace std;

class Tetromino{
    public:
        Tetromino(char n, array<array<float, 2>, 3> c);

        void Down(){
            for(int b = 0; b < _coordinates.size(); b++){
                _coordinates[b][1] -= 1;
            }
        }

        void Left(){
            for(int b = 0; b < _coordinates.size(); b++){
                _coordinates[b][0] -= 1;
            }
        }

        void Right(){
            for(int b = 0; b < _coordinates.size(); b++){
                _coordinates[b][0] += 1;
            }
        }

        void SetCoordinates(int b, float x, float y) {
            _coordinates[b][0] = x;
            _coordinates[b][1] = y; 
        };

        array<float, 2> GetBlockCoordinates(int n){ 
            try{
                if(n < 0 || n > 3){
                    throw n;
                }
                return _coordinates[n];
            } catch (int n) {
                cerr << "ERROR: Tetrominos must have 4 blocks but index " << n << " is referenced." << endl;
            }
            
        
        };
        
        char GetName() { return _name; };
        char GetColor() { return _color; };
    private:
        char _name = 'L';
        char _color = 'R';
        array<array<float, 2>, 4> _coordinates; // First index - Current Block; Second index - (x,y) coordinates
        // Origin is the first block at index 0, and the other 3 blocks are children of it
        u_int8_t rotation = 0; // Number of rotation sprites: 4
};