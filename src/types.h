#ifndef TYPES_H
#define TYPES_H

#include <stdbool.h>

/* Side to move */
enum {
    WHITE = 0,
    BLACK = 1,
    BOTH  = 2
};

/* Piece encoding (0 = empty square) */
enum {
    EMPTY = 0,
    WHITE_PAWN, WHITE_KNIGHT, WHITE_BISHOP, WHITE_ROOK, WHITE_QUEEN, WHITE_KING,
    BLACK_PAWN, BLACK_KNIGHT, BLACK_BISHOP, BLACK_ROOK, BLACK_QUEEN, BLACK_KING
};

/* 4-bit castling rights bitmask */
enum {
    CASTLE_WHITE_KINGSIDE  = 1, /* 0001 */
    CASTLE_WHITE_QUEENSIDE = 2, /* 0010 */
    CASTLE_BLACK_KINGSIDE  = 4, /* 0100 */
    CASTLE_BLACK_QUEENSIDE = 8  /* 1000 */
};

/* Square indices (0 = a8 ... 63 = h1) */
enum {
    a8, b8, c8, d8, e8, f8, g8, h8,
    a7, b7, c7, d7, e7, f7, g7, h7,
    a6, b6, c6, d6, e6, f6, g6, h6,
    a5, b5, c5, d5, e5, f5, g5, h5,
    a4, b4, c4, d4, e4, f4, g4, h4,
    a3, b3, c3, d3, e3, f3, g3, h3,
    a2, b2, c2, d2, e2, f2, g2, h2,
    a1, b1, c1, d1, e1, f1, g1, h1,
    NO_SQUARE = 64
};

/* Complete board state */
typedef struct {
    int board[64];
    int side_to_move;
    int en_passant_square;
    int castle_rights;
    int halfmove_clock;
    int fullmove_number;
} Position;

/* Single chess move */
typedef struct {
    int from_square;
    int to_square;
    int promoted_piece;
    bool is_capture;
    bool is_en_passant;
    bool is_castling;
} Move;

/* Fixed-capacity list of moves for a single position */
typedef struct {
    Move moves[256];
    int count;
} MoveList;

#endif