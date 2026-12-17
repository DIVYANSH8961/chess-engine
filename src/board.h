#ifndef BOARD_H
#define BOARD_H

#include <stdbool.h>
#include "types.h"

#define START_FEN "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1"

bool load_fen(Position *position, const char *fen);
void print_board(const Position *position);

#endif