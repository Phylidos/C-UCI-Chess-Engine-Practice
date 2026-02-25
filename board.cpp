#include <stdio.h>
#include "defs.h"

// Piece representations for FEN and PrintBoard
char PceChar[] = ".PNBRQKpnbrqk";
char SideChar[] = "wb-";
char RankChar[] = "12345678";
char FileChar[] = "abcdefgh";

int PieceBig[13] = { FALSE, FALSE, TRUE, TRUE, TRUE, TRUE, TRUE, FALSE, TRUE, TRUE, TRUE, TRUE, TRUE };
int PieceMaj[13] = { FALSE, FALSE, FALSE, FALSE, TRUE, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, TRUE, TRUE };
int PieceMin[13] = { FALSE, FALSE, TRUE, TRUE, FALSE, FALSE, FALSE, FALSE, TRUE, TRUE, FALSE, FALSE, FALSE };
int PieceVal[13]= { 0, 100, 325, 325, 550, 1000, 50000, 100, 325, 325, 550, 1000, 50000  };
int PieceCol[13] = { BOTH, WHITE, WHITE, WHITE, WHITE, WHITE, WHITE, BLACK, BLACK, BLACK, BLACK, BLACK, BLACK };

enum { START_FEN = 1 };
const char *START_FEN_STR = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";

int SqAttacked(const int sq, const int side, const S_BOARD *pos) {
    int pce, index, t_sq, dir;

    // pawns
    if(side == WHITE) {
        if(!SQOFFBOARD(sq - 9) && pos->pieces[sq - 9] == wP) return TRUE;
        if(!SQOFFBOARD(sq - 11) && pos->pieces[sq - 11] == wP) return TRUE;
    } else {
        if(!SQOFFBOARD(sq + 9) && pos->pieces[sq + 9] == bP) return TRUE;
        if(!SQOFFBOARD(sq + 11) && pos->pieces[sq + 11] == bP) return TRUE;
    }
    
    // knights
    for(index = 0; index < 8; ++index) {
        pce = pos->pieces[sq + PieceDir[wN][index]];
        if(pce != OFFBOARD && IsKn(pce) && PieceColEmpty[pce] == side) return TRUE; 
    }
    
    // rooks, queens
    for(index = 0; index < 4; ++index) {
        dir = PieceDir[wR][index];
        t_sq = sq + dir;
        while(!SQOFFBOARD(t_sq)) {
            pce = pos->pieces[t_sq];
            if(pce != EMPTY) {
                if(IsRQ(pce) && PieceColEmpty[pce] == side) return TRUE;
                break;
            }
            t_sq += dir;
        }
    }
    
    // bishops, queens
    for(index = 0; index < 4; ++index) {
        dir = PieceDir[wB][index];
        t_sq = sq + dir;
        while(!SQOFFBOARD(t_sq)) {
            pce = pos->pieces[t_sq];
            if(pce != EMPTY) {
                if(IsBQ(pce) && PieceColEmpty[pce] == side) return TRUE;
                break;
            }
            t_sq += dir;
        }
    }
    
    // kings
    for(index = 0; index < 8; ++index) {
        pce = pos->pieces[sq + PieceDir[wK][index]];
        if(pce != OFFBOARD && IsKi(pce) && PieceColEmpty[pce] == side) return TRUE; 
    }
    
    return FALSE;
}

// Simple FEN parsing
int ParseFen(const char *fen, S_BOARD *pos) {
    ASSERT(fen != NULL);
    ASSERT(pos != NULL);

    int rank = RANK_8;
    int file = FILE_A;
    int piece = 0;
    int count = 0;
    int i = 0; 
    int sq64 = 0; 
    int sq120 = 0;
    ResetBoard(pos);

    while ((rank >= RANK_1) && *fen) {
        count = 1;
        switch (*fen) {
            case 'p': piece = bP; break;
            case 'r': piece = bR; break;
            case 'n': piece = bN; break;
            case 'b': piece = bB; break;
            case 'k': piece = bK; break;
            case 'q': piece = bQ; break;
            case 'P': piece = wP; break;
            case 'R': piece = wR; break;
            case 'N': piece = wN; break;
            case 'B': piece = wB; break;
            case 'K': piece = wK; break;
            case 'Q': piece = wQ; break;

            case '1':
            case '2':
            case '3':
            case '4':
            case '5':
            case '6':
            case '7':
            case '8':
                piece = EMPTY;
                count = *fen - '0';
                break;

            case '/':
            case ' ':
                rank--;
                file = FILE_A;
                fen++;
                continue;              
            default:
                printf("FEN error \n");
                return -1;
        }

        for (i = 0; i < count; i++) {
            sq64 = rank * 8 + file;
            sq120 = SQ120(sq64);
            if (piece != EMPTY) {
                pos->pieces[sq120] = piece;
            }
            file++;
        }
        fen++;
    }

    ASSERT(*fen == 'w' || *fen == 'b');

    pos->side = (*fen == 'w') ? WHITE : BLACK;
    fen += 2;

    for (i = 0; i < 4; i++) {
        if (*fen == ' ') break;
        switch(*fen) {
            case 'K': pos->castlePerm |= WKCA; break;
            case 'Q': pos->castlePerm |= WQCA; break;
            case 'k': pos->castlePerm |= BKCA; break;
            case 'q': pos->castlePerm |= BQCA; break;
            default: break;
        }
        fen++;
    }
    fen++;

    ASSERT(pos->castlePerm >= 0 && pos->castlePerm <= 15);

    if (*fen != '-') {        
        file = fen[0] - 'a';
        rank = fen[1] - '1';
        
        ASSERT(file>=FILE_A && file <= FILE_H);
        ASSERT(rank>=RANK_1 && rank <= RANK_8);
        
        pos->enPas = FR2SQ(file,rank);
    }
    
    // We haven't built pos->posKey generator yet but we parsed FEN basically.
    // For now we assume material arrays update logic will follow.
    extern void UpdateListsMaterial(S_BOARD *pos);
    UpdateListsMaterial(pos);
    
    pos->posKey = GeneratePosKey(pos);
    
    return 0;
}

void UpdateListsMaterial(S_BOARD *pos) {
    int sq, piece, color;
    
    for(int index = 0; index < 13; ++index) {
        pos->pceNum[index] = 0;
    }
    
    for(sq = 0; sq < BRD_SQ_NUM; ++sq) {
        piece = pos->pieces[sq];
        if(piece != OFFBOARD && piece != EMPTY) {
            color = PieceColEmpty[piece];
            
            pos->pList[piece][pos->pceNum[piece]] = sq;
            pos->pceNum[piece]++;
            
            if(piece == wK || piece == bK) {
                pos->KingSq[color] = sq;
            }
        }
    }
}

void ResetBoard(S_BOARD *pos) {
    int index = 0;
    
    for(index = 0; index < BRD_SQ_NUM; ++index) {
        pos->pieces[index] = OFFBOARD;
    }
    
    for(index = 0; index < 64; ++index) {
        pos->pieces[SQ120(index)] = EMPTY;
    }
    
    for(index = 0; index < 2; ++index) {
        pos->bigPce[index] = 0;
        pos->majPce[index] = 0;
        pos->minPce[index] = 0;
        pos->material[index] = 0;
    }
    
    for(index = 0; index < 3; ++index) {
        pos->pawns[index] = 0ULL;
    }
    
    for(index = 0; index < 13; ++index) {
        pos->pceNum[index] = 0;
    }
    
    pos->KingSq[WHITE] = pos->KingSq[BLACK] = NO_SQ;
    pos->side = BOTH;
    pos->enPas = NO_SQ;
    pos->fiftyMove = 0;
    pos->ply = 0;
    pos->hisPly = 0;
    pos->castlePerm = 0;
    pos->posKey = 0ULL;
}

void PrintBoard(const S_BOARD *pos) {
    int sq, file, rank, piece;

    printf("\nGame Board:\n\n");

    for (rank = RANK_8; rank >= RANK_1; rank--) {
        printf("%d  ", rank + 1);
        for (file = FILE_A; file <= FILE_H; file++) {
            sq = FR2SQ(file, rank);
            piece = pos->pieces[sq];
            printf("%3c", PceChar[piece]);
        }
        printf("\n");
    }

    printf("\n   ");
    for (file = FILE_A; file <= FILE_H; file++) {
        printf("%3c", 'a' + file);
    }
    printf("\n");
    printf("side:%c\n", SideChar[pos->side]);
    printf("enPas:%d\n", pos->enPas);
    printf("castle:%c%c%c%c\n",
           pos->castlePerm & WKCA ? 'K' : '-',
           pos->castlePerm & WQCA ? 'Q' : '-',
           pos->castlePerm & BKCA ? 'k' : '-',
           pos->castlePerm & BQCA ? 'q' : '-');
    printf("PosKey:%llX\n", pos->posKey);
}
