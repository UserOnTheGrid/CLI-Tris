#include "GameArea.h"
#include <thread>
#include <chrono>

using namespace std;

GameArea::GameArea(){
    for(int r = 0; r < width; r++){
        string colorCol(height, '-');
        vector<int> numCol(height, 0);
        colorGrid.push_back(colorCol);
        numGrid.push_back(numCol);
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
    init_pair(8, COLOR_WHITE, COLOR_WHITE); // T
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

void GameArea::Update(){
    // MAIN GAME LOOP:
    // While timer is still running:
    //      Listen for player input
    // If time reaches zero: Drop tetromino by 1 space and reset timer
    // If tetromino collides with stage boundary or other tetromino, stop moving tetromino
    while(true){
        for(int s = _currGameSpeed; s >= 0; s--){
            InputDirections();
            this_thread::sleep_for(chrono::microseconds(1000));
        }
        if(CheckYCollision(_activeTetromino->GetBlockCoordinates(0)) && CheckYCollision(_activeTetromino->GetBlockCoordinates(1)) && CheckYCollision(_activeTetromino->GetBlockCoordinates(2)) && CheckYCollision(_activeTetromino->GetBlockCoordinates(3))){
            MoveTetrominoDown();
            Render();
            //_currGameSpeed = _gameSpeed;
        } else {
            for(int i = 0; i < 4; i++){
                numGrid[_activeTetromino->GetBlockCoordinates(i)[0]][_activeTetromino->GetBlockCoordinates(i)[1]] = 2;
            }
            CheckLineClears();
            break;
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
        case 'W':
            cp = 8;
            break;
        default:
            break;
    }
    wattron(gameWindow, COLOR_PAIR(cp));
    if(numGrid[r][height - c - 1] == 0){
        mvwprintw(gameWindow, c + 1, r + 1, "."); // Without characters
    } else {
        mvwprintw(gameWindow, c + 1, r + 1, " "); // Without characters
    }
    //mvwprintw(gameWindow, c + 1, r + 1, "%c", colorGrid[r][height - c - 1]); // With literal characters
    //mvwprintw(gameWindow, c + 1, r + 1, "%i", numGrid[r][height - c - 1]); // With numbers
    wattroff(gameWindow, COLOR_PAIR(cp));
}

void GameArea::SpawnTetromino(){
    //int c1x = _spawnPoint[0] - t->GetChild(0).coordinates.x;
    for(int i = 0; i < 4; i++){
        _activeTetromino->SetCoordinates(i, _activeTetromino->GetBlockCoordinates(i)[0] + _spawnPoint[0], _activeTetromino->GetBlockCoordinates(i)[1] + _spawnPoint[1]);
        colorGrid[_activeTetromino->GetBlockCoordinates(i)[0]][_activeTetromino->GetBlockCoordinates(i)[1]] = _activeTetromino->GetColor();
    }
}

void GameArea::InputDirections(){
    int n = getch();
    switch(n){
        case KEY_LEFT: MoveTetrominoLeft(); break;
        case KEY_RIGHT: MoveTetrominoRight(); break;
        case 'a': RotateTetrominoCounterClockwise(); break;
        case 'd': RotateTetrominoClockwise(); break;
        case KEY_DOWN: MoveTetrominoDown(); break;
        default: break;
    }
    //napms(100);
}

void GameArea::CheckLineClears(){
    vector<int> linesToClear;
    for(int r = 0; r < height; r++){
        if(IsLineFull(r)){
            // Remove line and append column string with new row
            linesToClear.push_back(r);
        }
    }

    // If there are no rows to clear, stop the method's flow of control
    if(linesToClear.empty()){
        return;
    }

    // FUTURE: Print the following messages when lines are being cleared
    // 2 lines clear: Two-in-a-row
    // 3 lines clear: Three-in-a-row
    // 4 lines clear: TETRIS

    for(int c = 0; c < width; c++){
        for(int i = 0; i < linesToClear.size(); i++){
            colorGrid.at(c).at(linesToClear.at(i)) = 'W';
        }
        Render();
        this_thread::sleep_for(chrono::milliseconds(100));
    }

    while(!linesToClear.empty()){
        int i = linesToClear.back();
        for(int c = 0; c < width; c++){
            vector<int>& currCol = numGrid.at(c);
            currCol.erase(currCol.begin() + i);
            currCol.push_back(0);

            colorGrid.at(c).erase(i, 1);
            colorGrid.at(c)+='-';
        }
        linesToClear.pop_back();
    }

    // for(int i = 0; i < linesToClear.size(); i++){
    //     // Remove line
    //     for(int c = 0; c < width; c++){
    //         vector<int>& currCol = numGrid.at(c);
    //         currCol.erase(currCol.begin() + linesToClear.at(i));
    //         currCol.push_back(0);

    //         colorGrid.at(c).erase(linesToClear.at(i), 1);
    //         colorGrid.at(c)+='-';
    //     }
    // }
    Render();
    this_thread::sleep_for(chrono::milliseconds(500));
}

// Return true if the line is filled with blocks. Otherwise if an empty space is detected, return false
bool GameArea::IsLineFull(int i){
    for(int c = 0; c < width; c++){
        if(numGrid[c][i] == 0){
            return false;
        }
    }
    return true;
}

void GameArea::MoveTetrominoLeft(){
    // Store the Tetromino's current position, remove the blocks from the game grid, move the Tetromino's position down one space, and print the blocks in the new position
    if(CheckLeftCollision(_activeTetromino->GetBlockCoordinates(0)) && CheckLeftCollision(_activeTetromino->GetBlockCoordinates(1)) && CheckLeftCollision(_activeTetromino->GetBlockCoordinates(2)) && CheckLeftCollision(_activeTetromino->GetBlockCoordinates(3))){
        float _currX; float _currY;
        for(int i = 0; i < 4; i++){
            _currX = _activeTetromino->GetBlockCoordinates(i)[0];
            _currY = _activeTetromino->GetBlockCoordinates(i)[1];
    
            colorGrid[_currX][_currY] = '-';
            numGrid[_currX][_currY] = 0;
        }
    
        _activeTetromino->Left();
    
        for(int i = 0; i < 4; i++){
            colorGrid[_activeTetromino->GetBlockCoordinates(i)[0]][_activeTetromino->GetBlockCoordinates(i)[1]] = _activeTetromino->GetColor();
            numGrid[_activeTetromino->GetBlockCoordinates(i)[0]][_activeTetromino->GetBlockCoordinates(i)[1]] = 1;
        }
        Render();
    }
}

void GameArea::MoveTetrominoRight(){
    // Store the Tetromino's current position, remove the blocks from the game grid, move the Tetromino's position down one space, and print the blocks in the new position
    if(CheckRightCollision(_activeTetromino->GetBlockCoordinates(0)) && CheckRightCollision(_activeTetromino->GetBlockCoordinates(1)) && CheckRightCollision(_activeTetromino->GetBlockCoordinates(2)) && CheckRightCollision(_activeTetromino->GetBlockCoordinates(3))){
        float _currX; float _currY;
        for(int i = 0; i < 4; i++){
            _currX = _activeTetromino->GetBlockCoordinates(i)[0];
            _currY = _activeTetromino->GetBlockCoordinates(i)[1];
    
            colorGrid[_currX][_currY] = '-';
            numGrid[_currX][_currY] = 0;
        }
    
        _activeTetromino->Right();
    
        for(int i = 0; i < 4; i++){
            colorGrid[_activeTetromino->GetBlockCoordinates(i)[0]][_activeTetromino->GetBlockCoordinates(i)[1]] = _activeTetromino->GetColor();
            numGrid[_activeTetromino->GetBlockCoordinates(i)[0]][_activeTetromino->GetBlockCoordinates(i)[1]] = 1;
        }
        Render();
    }
}

void GameArea::MoveTetrominoDown(){
    // Store the Tetromino's current position, remove the blocks from the game grid, move the Tetromino's position down one space, and print the blocks in the new position
    if(CheckYCollision(_activeTetromino->GetBlockCoordinates(0)) && CheckYCollision(_activeTetromino->GetBlockCoordinates(1)) && CheckYCollision(_activeTetromino->GetBlockCoordinates(2)) && CheckYCollision(_activeTetromino->GetBlockCoordinates(3))){
        float _currX; float _currY;
        for(int i = 0; i < 4; i++){
            _currX = _activeTetromino->GetBlockCoordinates(i)[0];
            _currY = _activeTetromino->GetBlockCoordinates(i)[1];
    
            colorGrid[_currX][_currY] = '-';
            numGrid[_currX][_currY] = 0;
        }
    
        _activeTetromino->Down();
    
        for(int i = 0; i < 4; i++){
            colorGrid[_activeTetromino->GetBlockCoordinates(i)[0]][_activeTetromino->GetBlockCoordinates(i)[1]] = _activeTetromino->GetColor();
            numGrid[_activeTetromino->GetBlockCoordinates(i)[0]][_activeTetromino->GetBlockCoordinates(i)[1]] = 1;
        }
        Render();
    }

}

// TODO: Check if Tetromino will collide after rotation
// If colliding on the right: Move it to the left
// If colliding on the left: Move it to the right
// If colliding on both sides: Do not perform rotation

void GameArea::RotateTetrominoClockwise(){
    float _currX; float _currY;
    for(int i = 0; i < 4; i++){
        _currX = _activeTetromino->GetBlockCoordinates(i)[0];
        _currY = _activeTetromino->GetBlockCoordinates(i)[1];

        colorGrid[_currX][_currY] = '-';
        numGrid[_currX][_currY] = 0;
    }

    _activeTetromino->Clockwise();

    if(CheckRightCollision(_activeTetromino->GetBlockCoordinates(0)) || CheckRightCollision(_activeTetromino->GetBlockCoordinates(1)) || CheckRightCollision(_activeTetromino->GetBlockCoordinates(2)) || CheckRightCollision(_activeTetromino->GetBlockCoordinates(3))){
        _activeTetromino->Left();
    }

    if(CheckLeftCollision(_activeTetromino->GetBlockCoordinates(0)) || CheckLeftCollision(_activeTetromino->GetBlockCoordinates(1)) || CheckLeftCollision(_activeTetromino->GetBlockCoordinates(2)) || CheckLeftCollision(_activeTetromino->GetBlockCoordinates(3))){
        _activeTetromino->Right();
    }

    for(int i = 0; i < 4; i++){
        colorGrid[_activeTetromino->GetBlockCoordinates(i)[0]][_activeTetromino->GetBlockCoordinates(i)[1]] = _activeTetromino->GetColor();
        numGrid[_activeTetromino->GetBlockCoordinates(i)[0]][_activeTetromino->GetBlockCoordinates(i)[1]] = 1;
    }
    Render();
}

void GameArea::RotateTetrominoCounterClockwise(){
    float _currX; float _currY;
    for(int i = 0; i < 4; i++){
        _currX = _activeTetromino->GetBlockCoordinates(i)[0];
        _currY = _activeTetromino->GetBlockCoordinates(i)[1];

        colorGrid[_currX][_currY] = '-';
        numGrid[_currX][_currY] = 0;
    }

    _activeTetromino->CounterClockwise();

    for(int i = 0; i < 4; i++){
        colorGrid[_activeTetromino->GetBlockCoordinates(i)[0]][_activeTetromino->GetBlockCoordinates(i)[1]] = _activeTetromino->GetColor();
        numGrid[_activeTetromino->GetBlockCoordinates(i)[0]][_activeTetromino->GetBlockCoordinates(i)[1]] = 1;
    }
    Render();
}

bool GameArea::CheckTetrominoCollision(Tetromino*& t){
    return CheckBlockCollision(t->GetBlockCoordinates(0)) && CheckBlockCollision(t->GetBlockCoordinates(1)) && CheckBlockCollision(t->GetBlockCoordinates(2)) && CheckBlockCollision(t->GetBlockCoordinates(3));
}

bool GameArea::CheckBlockCollision(array<float, 2> c){
    return CheckLeftCollision(c) && CheckRightCollision(c) && CheckYCollision(c);
}

bool GameArea::CheckLeftCollision(array<float, 2> c){
    if(c[0] > 0.5){
        if(numGrid[c[0] - 1][c[1]] <= 1){
            return true;
        }
    }
    return false;
}

bool GameArea::CheckRightCollision(array<float, 2> c){
    if(c[0] < width - 1){
        if(numGrid[c[0] + 1][c[1]] <= 1){
            return true;
        }
    }
    return false;
}

bool GameArea::CheckYCollision(array<float, 2> c){
    return numGrid[c[0]][c[1] - 1] <= 1 && c[1] > 0.5;
}