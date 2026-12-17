#include <stdio.h>
#include "board.h"

static void clear_position(Position *position) {
    for (int square = 0; square < 64; square++) {
        (*position).board[square] = EMPTY;
    }
    (*position).side_to_move = WHITE;
    (*position).en_passant_square = NO_SQUARE;
    (*position).castle_rights = 0;
    (*position).halfmove_clock = 0;
    (*position).fullmove_number = 1;
}

static int char_to_piece(char piece_char) {
    switch (piece_char) {
        case 'P': return WHITE_PAWN;
        case 'N': return WHITE_KNIGHT;
        case 'B': return WHITE_BISHOP;
        case 'R': return WHITE_ROOK;
        case 'Q': return WHITE_QUEEN;
        case 'K': return WHITE_KING;
        case 'p': return BLACK_PAWN;
        case 'n': return BLACK_KNIGHT;
        case 'b': return BLACK_BISHOP;
        case 'r': return BLACK_ROOK;
        case 'q': return BLACK_QUEEN;
        case 'k': return BLACK_KING;
        default:  return EMPTY;
    }
}

static char piece_to_char(int piece) {
    switch (piece) {
        case WHITE_PAWN:   return 'P';
        case WHITE_KNIGHT: return 'N';
        case WHITE_BISHOP: return 'B';
        case WHITE_ROOK:   return 'R';
        case WHITE_QUEEN:  return 'Q';
        case WHITE_KING:   return 'K';
        case BLACK_PAWN:   return 'p';
        case BLACK_KNIGHT: return 'n';
        case BLACK_BISHOP: return 'b';
        case BLACK_ROOK:   return 'r';
        case BLACK_QUEEN:  return 'q';
        case BLACK_KING:   return 'k';
        default:           return '.';
    }
}

bool load_fen(Position *position, const char *fen) {
    if (position == NULL || fen == NULL) {
        return false;
    }

    clear_position(position);

    const char *cursor = fen;

    /* 1. Piece placement */
    int rank = 0;
    int file = 0;

    while (*cursor != '\0' && *cursor != ' ') {
        char current_char = *cursor;

        if (current_char == '/') {
            if (file != 8 || rank >= 7) {
                return false;
            }
            rank++;
            file = 0;
        } else if (current_char >= '1' && current_char <= '8') {
            int empty_count = current_char - '0';
            if (file + empty_count > 8) {
                return false;
            }
            file += empty_count;
        } else {
            int piece = char_to_piece(current_char);
            if (piece == EMPTY || file >= 8) {
                return false;
            }
            (*position).board[rank * 8 + file] = piece;
            file++;
        }

        cursor++;
    }

    if (rank != 7 || file != 8) {
        return false;
    }

    /* 2. Side to move */
    if (*cursor != ' ') {
        return false;
    }
    while (*cursor == ' ') {
        cursor++;
    }

    if (*cursor == 'w') {
        (*position).side_to_move = WHITE;
    } else if (*cursor == 'b') {
        (*position).side_to_move = BLACK;
    } else {
        return false;
    }
    cursor++;

    if (*cursor != ' ' && *cursor != '\0') {
        return false;
    }

    /* 3. Castling rights */
    while (*cursor == ' ') {
        cursor++;
    }
    if (*cursor == '\0') {
        return true;
    }

    if (*cursor == '-') {
        cursor++;
    } else {
        while (*cursor != ' ' && *cursor != '\0') {
            switch (*cursor) {
                case 'K': (*position).castle_rights |= CASTLE_WHITE_KINGSIDE;  break;
                case 'Q': (*position).castle_rights |= CASTLE_WHITE_QUEENSIDE; break;
                case 'k': (*position).castle_rights |= CASTLE_BLACK_KINGSIDE;  break;
                case 'q': (*position).castle_rights |= CASTLE_BLACK_QUEENSIDE; break;
                default:  return false;
            }
            cursor++;
        }
    }

    if (*cursor != ' ' && *cursor != '\0') {
        return false;
    }

    /* 4. En passant target square */
    while (*cursor == ' ') {
        cursor++;
    }
    if (*cursor == '\0') {
        return true;
    }

    if (*cursor == '-') {
        (*position).en_passant_square = NO_SQUARE;
        cursor++;
    } else {
        char file_char = cursor[0];
        char rank_char = cursor[1];

        if (file_char < 'a' || file_char > 'h' || rank_char < '1' || rank_char > '8') {
            return false;
        }

        int en_passant_file = file_char - 'a';
        int en_passant_rank = '8' - rank_char;
        (*position).en_passant_square = en_passant_rank * 8 + en_passant_file;
        cursor += 2;
    }

    if (*cursor != ' ' && *cursor != '\0') {
        return false;
    }

    /* 5. Halfmove clock */
    while (*cursor == ' ') {
        cursor++;
    }
    if (*cursor == '\0') {
        return true;
    }

    if (*cursor < '0' || *cursor > '9') {
        return false;
    }
    int halfmove = 0;
    while (*cursor >= '0' && *cursor <= '9') {
        halfmove = halfmove * 10 + (*cursor - '0');
        cursor++;
    }
    (*position).halfmove_clock = halfmove;

    if (*cursor != ' ' && *cursor != '\0') {
        return false;
    }

    /* 6. Fullmove number */
    while (*cursor == ' ') {
        cursor++;
    }
    if (*cursor == '\0') {
        return true;
    }

    if (*cursor < '0' || *cursor > '9') {
        return false;
    }
    int fullmove = 0;
    while (*cursor >= '0' && *cursor <= '9') {
        fullmove = fullmove * 10 + (*cursor - '0');
        cursor++;
    }
    if (fullmove < 1) {
        return false;
    }
    (*position).fullmove_number = fullmove;

    return true;
}

void print_board(const Position *position) {
    if (position == NULL) {
        return;
    }

    printf("\n  +---+---+---+---+---+---+---+---+\n");
    for (int rank = 0; rank < 8; rank++) {
        printf("%d ", 8 - rank);
        for (int file = 0; file < 8; file++) {
            int square = rank * 8 + file;
            printf("| %c ", piece_to_char((*position).board[square]));
        }
        printf("|\n  +---+---+---+---+---+---+---+---+\n");
    }
    printf("    a   b   c   d   e   f   g   h\n\n");

    printf("Side to move : %s\n", (*position).side_to_move == WHITE ? "White" : "Black");
    printf("Castling     : %c%c%c%c\n",
           ((*position).castle_rights & CASTLE_WHITE_KINGSIDE)  ? 'K' : '-',
           ((*position).castle_rights & CASTLE_WHITE_QUEENSIDE) ? 'Q' : '-',
           ((*position).castle_rights & CASTLE_BLACK_KINGSIDE)  ? 'k' : '-',
           ((*position).castle_rights & CASTLE_BLACK_QUEENSIDE) ? 'q' : '-');

    if ((*position).en_passant_square == NO_SQUARE) {
        printf("En passant   : -\n");
    } else {
        int en_passant_file = (*position).en_passant_square % 8;
        int en_passant_rank = 8 - ((*position).en_passant_square / 8);
        printf("En passant   : %c%d\n", 'a' + en_passant_file, en_passant_rank);
    }

    printf("Halfmove     : %d\n", (*position).halfmove_clock);
    printf("Fullmove     : %d\n", (*position).fullmove_number);
}