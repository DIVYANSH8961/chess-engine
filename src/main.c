#include <stdio.h>
#include "types.h"

int main(void) {
    printf("Chess Engine initialized.\n");
    printf("sizeof(Position): %zu bytes | sizeof(Move): %zu bytes\n",
           sizeof(Position), sizeof(Move));
    return 0;
}