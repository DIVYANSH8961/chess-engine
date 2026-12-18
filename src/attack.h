#ifndef ATTACK_H
#define ATTACK_H

#include "types.h"

int is_square_attacked(const Position *position, int square, int attacking_side);
int is_king_in_check(const Position *position, int side);

#endif