#include "GameArea.h"
#include <thread>
#include <chrono>

using namespace std;

GameArea::GameArea(){
    for(int r = 0; r < width; r++){
        string col = "";
        //vector<char> col;
        for(int c = 0; c < height; c++){
            //col += to_string(r);
            col += "-";
            //colorGrid.back().push_back('-');
        }
        colorGrid.push_back(col);
        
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

    raw();
	keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);
	noecho();

    refresh();
}

GameArea::~GameArea(){
    endwin();
    _activeTetromino = NULL;
    for(Tetromino* t : _storedTetrominos){
        delete t;
        t = NULL;
    }
    _storedTetrominos.clear();
    // for(string& c : colorGrid){
    //     c = "";
    // };
    colorGrid.clear();
}

void GameArea::DrawStage(){
    for(int c = 0; c < height; c++){
        for(int r = 0; r < width; r++){
            PrintGridBlock(r, c);
        }
    }
    wrefresh(gameWindow);
}

void GameArea::Start(){
    _currGameSpeed = _gameSpeed;
    Render();
    //this_thread::sleep_for(chrono::milliseconds(_currGameSpeed));
}

// TODO: Make input-tracking independent of Tetromino drop delay 

void GameArea::Update(){
    // MAIN GAME LOOP:
    // Listen for player input
    // Subtract 1 from current time
    // If time reaches zero: Drop tetromino by 1 space and reset timer
    while(_activeTetromino->GetBlockCoordinates(0)[1] > 0 && _activeTetromino->GetBlockCoordinates(1)[1] > 0 && _activeTetromino->GetBlockCoordinates(2)[1] > 0 && _activeTetromino->GetBlockCoordinates(3)[1] > 0){
        if(_currGameSpeed >= 0){
            InputDirections();
            this_thread::sleep_for(chrono::microseconds(1000));
            _currGameSpeed--;
        } else {
            MoveTetrominoDown();
            Render();
            _currGameSpeed = _gameSpeed;
        }
    }
}

void GameArea::Render(){
    thread RenderGraphics(&GameArea::DrawStage, this);
    RenderGraphics.join();
}

void GameArea::PrintGridBlock(int r, int c){
    int cp = 0;
    switch(colorGrid[r][height - c - 1]){
        case 'O':
            cp = 1;
            break;
        case 'B':
            cp = 2;
            break;
        case 'C':
            cp = 3;
            break;
        case 'Y':
            cp = 4;
            break;
        case 'G':
            cp = 5;
            break;
        case 'R':
            cp = 6;
            break;
        case 'M':
            cp = 7;
            break;
        default:
            break;
    }
    wattron(gameWindow, COLOR_PAIR(cp));
    //mvwprintw(gameWindow, c + 1, r + 1, "%c", colorGrid[r][height - c - 1]); // With literal characters
    mvwprintw(gameWindow, c + 1, r + 1, " "); // Without characters
    wattroff(gameWindow, COLOR_PAIR(cp));
}

void GameArea::SpawnTetromino(){
    //int c1x = _spawnPoint[0] - t->GetChild(0).coordinates.x;
    
    _activeTetromino->SetCoordinates(0, _spawnPoint[0], _spawnPoint[1]);
    colorGrid[_spawnPoint[0]][_spawnPoint[1]] = _activeTetromino->GetColor();
    for(int i = 1; i < 4; i++){
        _activeTetromino->SetCoordinates(i, _activeTetromino->GetBlockCoordinates(i)[0] + _spawnPoint[0], _activeTetromino->GetBlockCoordinates(i)[1] + _spawnPoint[1]);
        colorGrid[_activeTetromino->GetBlockCoordinates(i)[0]][_activeTetromino->GetBlockCoordinates(i)[1]] = _activeTetromino->GetColor();
    }
}

void GameArea::InputDirections(){
    int n = getch();
    switch(n){
        case KEY_LEFT: MoveTetrominoLeft(); break;
        case KEY_RIGHT: MoveTetrominoRight(); break;
        default: break;
    }
    //napms(100);
}

void GameArea::MoveTetrominoLeft(){
    // Store the Tetromino's current position, remove the blocks from the game grid, move the Tetromino's position down one space, and print the blocks in the new position
    if(CheckXCollision(_activeTetromino->GetBlockCoordinates(0)) && CheckXCollision(_activeTetromino->GetBlockCoordinates(1)) && CheckXCollision(_activeTetromino->GetBlockCoordinates(2)) && CheckXCollision(_activeTetromino->GetBlockCoordinates(3))){
        float _currX; float _currY;
        for(int i = 0; i < 4; i++){
            _currX = _activeTetromino->GetBlockCoordinates(i)[0];
            _currY = _activeTetromino->GetBlockCoordinates(i)[1];
    
            colorGrid[_currX][_currY] = '-';
        }
    
        _activeTetromino->Left();
    
        for(int i = 0; i < 4; i++){
            colorGrid[_activeTetromino->GetBlockCoordinates(i)[0]][_activeTetromino->GetBlockCoordinates(i)[1]] = _activeTetromino->GetColor();
        }
        Render();
    }
}

void GameArea::MoveTetrominoRight(){
    // Store the Tetromino's current position, remove the blocks from the game grid, move the Tetromino's position down one space, and print the blocks in the new position
    if(CheckXCollision(_activeTetromino->GetBlockCoordinates(0)) && CheckXCollision(_activeTetromino->GetBlockCoordinates(1)) && CheckXCollision(_activeTetromino->GetBlockCoordinates(2)) && CheckXCollision(_activeTetromino->GetBlockCoordinates(3))){
        float _currX; float _currY;
        for(int i = 0; i < 4; i++){
            _currX = _activeTetromino->GetBlockCoordinates(i)[0];
            _currY = _activeTetromino->GetBlockCoordinates(i)[1];
    
            colorGrid[_currX][_currY] = '-';
        }
    
        _activeTetromino->Right();
    
        for(int i = 0; i < 4; i++){
            colorGrid[_activeTetromino->GetBlockCoordinates(i)[0]][_activeTetromino->GetBlockCoordinates(i)[1]] = _activeTetromino->GetColor();
        }
        Render();
    }
}

void GameArea::MoveTetrominoDown(){
    // Store the Tetromino's current position, remove the blocks from the game grid, move the Tetromino's position down one space, and print the blocks in the new position
    float _currX; float _currY;
    for(int i = 0; i < 4; i++){
        _currX = _activeTetromino->GetBlockCoordinates(i)[0];
        _currY = _activeTetromino->GetBlockCoordinates(i)[1];

        colorGrid[_currX][_currY] = '-';
    }

    _activeTetromino->Down();

    for(int i = 0; i < 4; i++){
        colorGrid[_activeTetromino->GetBlockCoordinates(i)[0]][_activeTetromino->GetBlockCoordinates(i)[1]] = _activeTetromino->GetColor();
    }

}

bool GameArea::CheckTetrominoCollision(Tetromino*& t){
    return CheckBlockCollision(t->GetBlockCoordinates(0)) && CheckBlockCollision(t->GetBlockCoordinates(1)) && CheckBlockCollision(t->GetBlockCoordinates(2)) && CheckBlockCollision(t->GetBlockCoordinates(3));
}

bool GameArea::CheckBlockCollision(array<float, 2> c){
    return CheckXCollision(c) && CheckYCollision(c);
}

bool GameArea::CheckXCollision(array<float, 2> c){
    return c[0] < width - 1 && c[0] > 0;
}

bool GameArea::CheckYCollision(array<float, 2> c){
    return c[1] < height - 1 && c[1] > 0;
}