#ifndef _FCBOT_MINMAX_H_
#define _FCBOT_MINMAX_H_

// Глобальные константы
static const int WIN_LINES[8][3] = {
    {0,1,2}, {3,4,5}, {6,7,8},
    {0,3,6}, {1,4,7}, {2,5,8},
    {0,4,8}, {2,4,6}
};

// Вспомогательные функции
FCDEF bool has_won_board(char board[3][3], char player) {
    for (int i = 0; i < 8; i++) {
        bool win = true;
        for (int j = 0; j < 3; j++) {
            int r = WIN_LINES[i][j] / 3;
            int c = WIN_LINES[i][j] % 3;
            if (board[r][c] != player) {
                win = false;
                break;
            }
        }
        if (win) return true;
    }
    return false;
}

FCDEF bool is_full(char board[3][3]) {
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[i][j] == ' ') return false;
    return true;
}


FCDEF int minimax_recursive(char board[3][3], char player) {
    
    if (has_won_board(board, 'O')) return 10;  // AI выиграл
    if (has_won_board(board, 'X')) return -10; // Игрок выиграл
    if (is_full(board)) return 0;              // Ничья

    int best = (player == 'O') ? INT_MIN : INT_MAX;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == ' ') {

                board[i][j] = player;
                int score = minimax_recursive(board, (player == 'O') ? 'X' : 'O');
                board[i][j] = ' ';

                if (player == 'O') {
                    if (score > best) best = score;
                } else {
                    if (score < best) best = score;
                }
            }
        }
    }
    return best;
}

FCDEF void FcMiniMax_Move3x3(int move[2], char board[3][3], char player) {
    int bestVal = (player == 'O') ? INT_MIN : INT_MAX;
    move[0] = -1; move[1] = -1;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == ' ') {
                board[i][j] = player;
                int eval = minimax_recursive(board, (player == 'O') ? 'X' : 'O');
                board[i][j] = ' ';

                if ((player == 'O' && eval > bestVal) ||
                    (player == 'X' && eval < bestVal)) {
                    bestVal = eval;
                    move[0] = i;
                    move[1] = j;
                }
            }
        }
    }
}

#endif //_FCBOT_MINMAX_H_