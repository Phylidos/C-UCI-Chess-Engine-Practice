#include "defs.h"

#define HASH_PCE(pce,sq) (pos->posKey ^= (PieceKeys[(pce)][(sq)]))
#define HASH_CA (pos->posKey ^= (CastleKeys[(pos->castlePerm)]))
#define HASH_SIDE (pos->posKey ^= (SideKey))
#define HASH_EP (pos->posKey ^= (PieceKeys[EMPTY][(pos->enPas)]))

static void ClearPiece(const int sq, S_BOARD *pos) {
    int pce = pos->pieces[sq];
    int col = PieceColEmpty[pce];
    int index = 0;
    int t_pceNum = -1;

    HASH_PCE(pce, sq);
    pos->pieces[sq] = EMPTY;
    pos->material[col] -= PieceValEmpty[pce];

    if(PieceBig[pce]) { pos->bigPce[col]--; }
    if(PieceMaj[pce]) { pos->majPce[col]--; }
    if(PieceMin[pce]) { pos->minPce[col]--; }

    for(index = 0; index < pos->pceNum[pce]; ++index) {
        if(pos->pList[pce][index] == sq) {
            t_pceNum = index;
            break;
        }
    }

    ASSERT(t_pceNum != -1);

    pos->pceNum[pce]--;
    pos->pList[pce][t_pceNum] = pos->pList[pce][pos->pceNum[pce]];
}

static void AddPiece(const int sq, S_BOARD *pos, const int pce) {
    int col = PieceColEmpty[pce];

    HASH_PCE(pce, sq);
    pos->pieces[sq] = pce;
    pos->material[col] += PieceValEmpty[pce];

    if(PieceBig[pce]) { pos->bigPce[col]++; }
    if(PieceMaj[pce]) { pos->majPce[col]++; }
    if(PieceMin[pce]) { pos->minPce[col]++; }

    pos->pList[pce][pos->pceNum[pce]++] = sq;
}

static void MovePiece(const int from, const int to, S_BOARD *pos) {
    int index = 0;
    int pce = pos->pieces[from];
    int col = PieceColEmpty[pce];
    
    HASH_PCE(pce, from);
    pos->pieces[from] = EMPTY;

    HASH_PCE(pce, to);
    pos->pieces[to] = pce;

    for(index = 0; index < pos->pceNum[pce]; ++index) {
        if(pos->pList[pce][index] == from) {
            pos->pList[pce][index] = to;
            break;
        }
    }
}

int MakeMove(S_BOARD *pos, int move) {
    int from = FROMSQ(move);
    int to = TOSQ(move);
    int side = pos->side;
    
    pos->history[pos->hisPly].posKey = pos->posKey;
    pos->history[pos->hisPly].move = move;
    pos->history[pos->hisPly].fiftyMove = pos->fiftyMove;
    pos->history[pos->hisPly].enPas = pos->enPas;
    pos->history[pos->hisPly].castlePerm = pos->castlePerm;

    if(move & MFLAGEP) {
        if(side == WHITE) { ClearPiece(to - 10, pos); }
        else { ClearPiece(to + 10, pos); }
    } else if (move & MFLAGCA) {
        switch(to) {
            case C1: MovePiece(A1, D1, pos); break;
            case C8: MovePiece(A8, D8, pos); break;
            case G1: MovePiece(H1, F1, pos); break;
            case G8: MovePiece(H8, F8, pos); break;
            default: ASSERT(FALSE); break;
        }
    }
    
    if(pos->enPas != NO_SQ) HASH_EP;
    HASH_CA;
    
    pos->castlePerm &= CastlePerm[from];
    pos->castlePerm &= CastlePerm[to];
    pos->enPas = NO_SQ;
    
    HASH_CA;
    pos->fiftyMove++;
    
    int captured = CAPTURED(move);
    if(captured != EMPTY && !(move & MFLAGEP)) {
        ClearPiece(to, pos);
        pos->fiftyMove = 0;
    }
    
    if(PieceColEmpty[pos->pieces[from]] == BOTH || pos->pieces[from] == wP || pos->pieces[from] == bP) {
        pos->fiftyMove = 0;
        if((move & MFLAGPS)) {
            if(side == WHITE) {
                pos->enPas = from + 10;
                ASSERT(pos->pieces[pos->enPas] == EMPTY);
            } else {
                pos->enPas = from - 10;
                ASSERT(pos->pieces[pos->enPas] == EMPTY);
            }
            HASH_EP;
        }
    }
    
    MovePiece(from, to, pos);
    
    int prPce = PROMOTED(move);
    if(prPce != EMPTY) {
        ClearPiece(to, pos);
        AddPiece(to, pos, prPce);
    }
    
    if(pos->pieces[to] == wK || pos->pieces[to] == bK) {
        pos->KingSq[side] = to;
    }
    
    pos->side ^= 1;
    HASH_SIDE;
    
    pos->hisPly++;
    pos->ply++;
    
    if(SqAttacked(pos->KingSq[side], pos->side, pos)) {
        TakeMove(pos);
        return FALSE;
    }
    
    return TRUE;
}

void TakeMove(S_BOARD *pos) {
    pos->hisPly--;
    pos->ply--;
    
    int move = pos->history[pos->hisPly].move;
    int from = FROMSQ(move);
    int to = TOSQ(move);
    
    if(pos->enPas != NO_SQ) HASH_EP;
    HASH_CA;
    
    pos->castlePerm = pos->history[pos->hisPly].castlePerm;
    pos->fiftyMove = pos->history[pos->hisPly].fiftyMove;
    pos->enPas = pos->history[pos->hisPly].enPas;
    
    if(pos->enPas != NO_SQ) HASH_EP;
    HASH_CA;
    
    pos->side ^= 1;
    HASH_SIDE;
    
    if(move & MFLAGEP) {
        if(pos->side == WHITE) { AddPiece(to - 10, pos, bP); }
        else { AddPiece(to + 10, pos, wP); }
    } else if (move & MFLAGCA) {
        switch(to) {
            case C1: MovePiece(D1, A1, pos); break;
            case C8: MovePiece(D8, A8, pos); break;
            case G1: MovePiece(F1, H1, pos); break;
            case G8: MovePiece(F8, H8, pos); break;
            default: ASSERT(FALSE); break;
        }
    }
    
    MovePiece(to, from, pos);
    
    if(pos->pieces[from] == wK || pos->pieces[from] == bK) {
        pos->KingSq[pos->side] = from;
    }
    
    int captured = CAPTURED(move);
    if(captured != EMPTY && !(move & MFLAGEP)) {
        AddPiece(to, pos, captured);
    }
    
    int prPce = PROMOTED(move);
    if(prPce != EMPTY) {
        ClearPiece(from, pos);
        AddPiece(from, pos, (pos->side == WHITE ? wP : bP));
    }
}
