#include "attack.h"

int is_square_attacked(const Position *position, int square, int attacking_side) {
    int start_rank = square / 8;
    int start_file = square % 8;

    int enemy_pawn;
    int enemy_knight;
    int enemy_bishop;
    int enemy_rook;
    int enemy_queen;
    int enemy_king;

    if (attacking_side == WHITE) {
        enemy_pawn   = WHITE_PAWN;
        enemy_knight = WHITE_KNIGHT;
        enemy_bishop = WHITE_BISHOP;
        enemy_rook   = WHITE_ROOK;
        enemy_queen  = WHITE_QUEEN;
        enemy_king   = WHITE_KING;
    } else {
        enemy_pawn   = BLACK_PAWN;
        enemy_knight = BLACK_KNIGHT;
        enemy_bishop = BLACK_BISHOP;
        enemy_rook   = BLACK_ROOK;
        enemy_queen  = BLACK_QUEEN;
        enemy_king   = BLACK_KING;
    }

    /* 1. Pawn attacks */
    int pawn_rank;
    if (attacking_side == WHITE) {
        pawn_rank = start_rank + 1;
    } else {
        pawn_rank = start_rank - 1;
    }

    if (pawn_rank >= 0 && pawn_rank < 8) {
        if (start_file - 1 >= 0) {
            int left_square = pawn_rank * 8 + (start_file - 1);
            if ((*position).board[left_square] == enemy_pawn) {
                return 1;
            }
        }
        if (start_file + 1 < 8) {
            int right_square = pawn_rank * 8 + (start_file + 1);
            if ((*position).board[right_square] == enemy_pawn) {
                return 1;
            }
        }
    }

    /* 2. Knight attacks (8 L-shaped jumps) */
    int knight_rank_offsets[8] = {-2, -2, -1, -1,  1,  1,  2,  2};
    int knight_file_offsets[8] = {-1,  1, -2,  2, -2,  2, -1,  1};

    for (int index = 0; index < 8; index++) {
        int scan_rank = start_rank + knight_rank_offsets[index];
        int scan_file = start_file + knight_file_offsets[index];

        if (scan_rank >= 0 && scan_rank < 8 && scan_file >= 0 && scan_file < 8) {
            int scan_square = scan_rank * 8 + scan_file;
            if ((*position).board[scan_square] == enemy_knight) {
                return 1;
            }
        }
    }

    /* 3. King attacks (8 adjacent squares) */
    int king_rank_offsets[8] = {-1, -1, -1,  0,  0,  1,  1,  1};
    int king_file_offsets[8] = {-1,  0,  1, -1,  1, -1,  0,  1};

    for (int index = 0; index < 8; index++) {
        int scan_rank = start_rank + king_rank_offsets[index];
        int scan_file = start_file + king_file_offsets[index];

        if (scan_rank >= 0 && scan_rank < 8 && scan_file >= 0 && scan_file < 8) {
            int scan_square = scan_rank * 8 + scan_file;
            if ((*position).board[scan_square] == enemy_king) {
                return 1;
            }
        }
    }

    /* 4. Diagonal sliders (Bishop and Queen - 4 directions) */
    int bishop_rank_steps[4] = {-1, -1,  1,  1};
    int bishop_file_steps[4] = {-1,  1, -1,  1};

    for (int direction = 0; direction < 4; direction++) {
        int scan_rank = start_rank + bishop_rank_steps[direction];
        int scan_file = start_file + bishop_file_steps[direction];

        while (scan_rank >= 0 && scan_rank < 8 && scan_file >= 0 && scan_file < 8) {
            int piece = (*position).board[scan_rank * 8 + scan_file];
            if (piece != EMPTY) {
                if (piece == enemy_bishop || piece == enemy_queen) {
                    return 1;
                }
                break;
            }
            scan_rank = scan_rank + bishop_rank_steps[direction];
            scan_file = scan_file + bishop_file_steps[direction];
        }
    }

    /* 5. Straight sliders (Rook and Queen - 4 directions) */
    int rook_rank_steps[4] = {-1,  1,  0,  0};
    int rook_file_steps[4] = { 0,  0, -1,  1};

    for (int direction = 0; direction < 4; direction++) {
        int scan_rank = start_rank + rook_rank_steps[direction];
        int scan_file = start_file + rook_file_steps[direction];

        while (scan_rank >= 0 && scan_rank < 8 && scan_file >= 0 && scan_file < 8) {
            int piece = (*position).board[scan_rank * 8 + scan_file];
            if (piece != EMPTY) {
                if (piece == enemy_rook || piece == enemy_queen) {
                    return 1;
                }
                break;
            }
            scan_rank = scan_rank + rook_rank_steps[direction];
            scan_file = scan_file + rook_file_steps[direction];
        }
    }

    return 0;
}

int is_king_in_check(const Position *position, int side) {
    int target_king;
    int attacking_side;

    if (side == WHITE) {
        target_king = WHITE_KING;
        attacking_side = BLACK;
    } else {
        target_king = BLACK_KING;
        attacking_side = WHITE;
    }

    for (int square = 0; square < 64; square++) {
        if ((*position).board[square] == target_king) {
            return is_square_attacked(position, square, attacking_side);
        }
    }

    return 0;
}