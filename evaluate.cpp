#include "defs.h"

// Piece-Square Tables for standard positioning bonuses (simplified to center control)
// White pawns get bonus for moving up
const int PawnTable[120] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 5, 10, 10, -20, -20, 10, 10, 5, 0,
    0, 5, -5, -10, 0, 0, -10, -5, 5, 0,
    0, 0, 0, 0, 20, 20, 0, 0, 0, 0,
    0, 5, 5, 10, 25, 25, 10, 5, 5, 0,
    0, 10, 10, 20, 30, 30, 20, 10, 10, 0,
    0, 50, 50, 50, 50, 50, 50, 50, 50, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};

int EvalPosition(const S_BOARD *pos) {
    int pce, pceNum, sq;
    int score = pos->material[WHITE] - pos->material[BLACK];
    
    // Evaluate White Pawns
    pce = wP;
    for(pceNum = 0; pceNum < pos->pceNum[pce]; ++pceNum) {
        sq = pos->pList[pce][pceNum];
        score += PawnTable[sq];
    }
    
    // Evaluate Black Pawns
    pce = bP;
    for(pceNum = 0; pceNum < pos->pceNum[pce]; ++pceNum) {
        sq = pos->pList[pce][pceNum];
        // Mirror square for black pawns: flip rank
        // SQ120(SQ64(sq)^56) is roughly MIRROR64(SQ64) -> SQ120
        int mirror64 = Sq120ToSq64[sq] ^ 56;
        score -= PawnTable[Sq64ToSq120[mirror64]];
    }

    if(pos->side == WHITE) {
        return score;
    } else {
        return -score;
    }
}
