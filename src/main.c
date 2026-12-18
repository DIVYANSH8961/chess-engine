#include <stdio.h>
#include "types.h"
#include "board.h"
#include "attack.h"

int main(void) {
    Position position;

    /* Existing code: load and display the starting position */
    if (!load_fen(&position, START_FEN)) {
        printf("Error: Invalid FEN string.\n");
        return 1;
    }

    print_board(&position);

    /* Reverse radar (attack & check) tests */
    printf("\n--- Attack & Check Tests ---\n");

    /* Test 1: Starting position (already loaded above) */
    printf("1. Start pos     - White in check (expect 0): %d\n", is_king_in_check(&position, WHITE));

    /* Test 2: Black rook on e2 checking White king on e1 */
    load_fen(&position, "4k3/8/8/8/8/8/4r3/4K3 w - - 0 1");
    printf("2. Rook check    - White in check (expect 1): %d\n", is_king_in_check(&position, WHITE));

    /* Test 3: White pawn on e3 blocking Black rook on e4 */
    load_fen(&position, "4k3/8/8/8/4r3/4P3/8/4K3 w - - 0 1");
    printf("3. Blocked rook  - White in check (expect 0): %d\n", is_king_in_check(&position, WHITE));

    /* Test 4: Black pawn on d2 checking White king on e1 */
    load_fen(&position, "4k3/8/8/8/8/8/3p4/4K3 w - - 0 1");
    printf("4. Pawn check    - White in check (expect 1): %d\n", is_king_in_check(&position, WHITE));

    /* Test 5: White knight on f6 checking Black king on e8 */
    load_fen(&position, "4k3/8/5N2/8/8/8/8/4K3 b - - 0 1");
    printf("5. Knight check  - Black in check (expect 1): %d\n", is_king_in_check(&position, BLACK));

    /* Test 6: Black bishop on b4 checking White king on e1 */
    load_fen(&position, "4k3/8/8/8/1b6/8/8/4K3 w - - 0 1");
    printf("6. Bishop check  - White in check (expect 1): %d\n", is_king_in_check(&position, WHITE));

    return 0;
}