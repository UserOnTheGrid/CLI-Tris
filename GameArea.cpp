#include "GameArea.h"

GameArea::GameArea(){
    for(int r = 0; r < width; r++){
        string col = "";
        for(int c = 0; c < height; c++){
            //col += to_string(r);
            col += "-";
        }
        playGrid[r] = col;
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
    refresh();
}

void GameArea::Render(){
    for(int c = 0; c < height; c++){
        for(int r = 0; r < width; r++){
            PrintGridBlock(r, c);
        }
    }
    wrefresh(gameWindow);
}

void GameArea::PrintGridBlock(int r, int c){
    int cp = 0;
    switch(playGrid[r][height - c - 1]){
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
    mvwprintw(gameWindow, c + 1, r + 1, "%c", playGrid[r][height - c - 1]); // With literal characters
    //mvwprintw(gameWindow, c + 1, r + 1, " "); // Without characters
    wattroff(gameWindow, COLOR_PAIR(cp));
}

void GameArea::SpawnTetromino(Tetromino*& t){
    //int c1x = _spawnPoint[0] - t->GetChild(0).coordinates.x;
    
    t->SetCoordinates(0, _spawnPoint[0], _spawnPoint[1]);
    playGrid[_spawnPoint[0]][_spawnPoint[1]] = t->GetColor();
    for(int i = 1; i < 4; i++){
        t->SetCoordinates(i, t->GetBlockCoordinates(i)[0] + _spawnPoint[0], t->GetBlockCoordinates(i)[1] + _spawnPoint[1]);
        playGrid[t->GetBlockCoordinates(i)[0]][t->GetBlockCoordinates(i)[1]] = t->GetColor();
    }

}