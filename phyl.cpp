#include "defs.h"
#include <iostream>

using namespace std;

// Generate Zobrist Hash key from position state
U64 GeneratePosKey(const S_BOARD *pos) {
    int sq = 0;
    U64 finalKey = 0;
    int piece = EMPTY;

    // hash pieces
    for (sq = 0; sq < BRD_SQ_NUM; ++sq) {
        piece = pos->pieces[sq];
        if (piece != NO_SQ && piece != EMPTY && piece != OFFBOARD) {
            ASSERT(piece >= wP && piece <= bK);
            finalKey ^= PieceKeys[piece][sq];
        }
    }

    // hash side to move
    if (pos->side == WHITE) {
        finalKey ^= SideKey;
    }

    // hash en_passant
    if (pos->enPas != NO_SQ) {
        ASSERT(pos->enPas >= 0 && pos->enPas < BRD_SQ_NUM);
        finalKey ^= PieceKeys[EMPTY][pos->enPas];
    }

    // hash castling rights
    ASSERT(pos->castlePerm >= 0 && pos->castlePerm <= 15);
    finalKey ^= CastleKeys[pos->castlePerm];

    return finalKey;
}

int main() {
    AllInit();

    S_BOARD board[1];
    InitHashTable(board->HashTable);
    
    printf("Phyl Chess Engine v1.0 by Antigravity\n");
    printf("Type 'uci' for engine info\n");
    
    UciLoop(board);

    return 0;
}
