#ifndef _FCBOT_MINMAX_H_
#define _FCBOT_MINMAX_H_

#include <stdlib.h>


int MiniMax_checkWinner3x3(char (*pBoard)[3][3]) {

    for (int i = 0; i < 3; ++i) {
        if ((*pBoard)[i][0] == (*pBoard)[i][1] && (*pBoard)[i][1] == (*pBoard)[i][2] && (*pBoard)[i][0] != ' ')
            return (*pBoard)[i][0] == 'X' ? 10 : -10;
        if ((*pBoard)[0][i] == (*pBoard)[1][i] && (*pBoard)[1][i] == (*pBoard)[2][i] && (*pBoard)[0][i] != ' ')
            return (*pBoard)[0][i] == 'X' ? 10 : -10;
    }
    if ((*pBoard)[0][0] == (*pBoard)[1][1] && (*pBoard)[1][1] == (*pBoard)[2][2] && (*pBoard)[0][0] != ' ')
        return (*pBoard)[0][0] == 'X' ? 10 : -10;
    if ((*pBoard)[0][2] == (*pBoard)[1][1] && (*pBoard)[1][1] == (*pBoard)[2][0] && (*pBoard)[0][2] != ' ')
        return (*pBoard)[0][2] == 'X' ? 10 : -10;

    return 0;
}

bool isMoves(char (*pBoard)[3][3]) {
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            if ((*pBoard)[i][j] == ' ') return true;
    return false;
}

int MiniMax(char (*pBoard)[3][3], bool isMaximizing) {
    int score = MiniMax_checkWinner3x3(pBoard);

    // Если победа X (человек) — возвращаем -10
    if (score == 10) return -10;
    // Если победа O (бот) — возвращаем +10
    if (score == -10) return 10;
    // Если ничья — возвращаем 0

    if (!isMoves(pBoard)) return 0;

    if (isMaximizing) {
        int best = -1000;
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                if ((*pBoard)[i][j] == ' ') {
                    (*pBoard)[i][j] = 'O';
                    best = max(best, MiniMax(pBoard, false));
                    (*pBoard)[i][j] = ' ';
                }
            }
        }
        return best;
    }
    else {
        int best = 1000;
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                if ((*pBoard)[i][j] == ' ') {
                    (*pBoard)[i][j] = 'X';
                    best = min(best, MiniMax(pBoard, true));
                    (*pBoard)[i][j] = ' ';
                }
            }
        }
        return best;
    }
}

void findBestMove(int (*pBestMove)[2], char (*pBoard)[3][3]) {
    int bestValue = -1000;
    (*pBestMove)[0] = -1;
    (*pBestMove)[1] = -1;

    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            if ((*pBoard)[i][j] == ' ') {
                (*pBoard)[i][j] = 'O';
                int moveValue = MiniMax(pBoard, false);
                (*pBoard)[i][j] = ' ';

                if (moveValue > bestValue) {
                    (*pBestMove)[0] = i;
                    (*pBestMove)[1] = j;
                };
                bestValue = moveValue;
            }
        }
    }

}



#endif //_FCBOT_MINMAX_H_