#include <stdio.h>
#include "types.h"
#include "board.h"

int main(void) {
    Position position;

    if (!load_fen(&position, START_FEN)) {
        printf("Error: Invalid FEN string.\n");
        return 1;
    }

    print_board(&position);
    return 0;
}