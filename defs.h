#ifndef DEFS_H
#define DEFS_H

#include <iostream>
#include <string>

using namespace std;

#define DEBUG

#ifndef DEBUG
#define ASSERT(n)
#else
#define ASSERT(n) \
if(!(n)) { \
printf("%s - Failed",#n); \
printf("On %s ",__DATE__); \
printf("At %s ",__TIME__); \
printf("In File %s ",__FILE__); \
printf("At Line %d\n",__LINE__); \
exit(1);}
#endif

typedef unsigned long long U64;

#define NAME "Phyl 1.0"
#define BRD_SQ_NUM 120
#define MAXGAMEMOVES 2048
#define MAXPOSITIONMOVES 256
#define MAXDEPTH 64

enum { EMPTY, wP, wN, wB, wR, wQ, wK, bP, bN, bB, bR, bQ, bK };
enum { FILE_A, FILE_B, FILE_C, FILE_D, FILE_E, FILE_F, FILE_G, FILE_H, FILE_NONE };
enum { RANK_1, RANK_2, RANK_3, RANK_4, RANK_5, RANK_6, RANK_7, RANK_8, RANK_NONE };
enum { WHITE, BLACK, BOTH };

enum { A1 = 21, B1, C1, D1, E1, F1, G1, H1,
       A2 = 31, B2, C2, D2, E2, F2, G2, H2,
       A3 = 41, B3, C3, D3, E3, F3, G3, H3,
       A4 = 51, B4, C4, D4, E4, F4, G4, H4,
       A5 = 61, B5, C5, D5, E5, F5, G5, H5,
       A6 = 71, B6, C6, D6, E6, F6, G6, H6,
       A7 = 81, B7, C7, D7, E7, F7, G7, H7,
       A8 = 91, B8, C8, D8, E8, F8, G8, H8, NO_SQ, OFFBOARD };

enum { FALSE, TRUE };

enum { WKCA = 1, WQCA = 2, BKCA = 4, BQCA = 8 };

enum { HFNONE, HFALPHA, HFBETA, HFEXACT };

typedef struct {
    U64 posKey;
    int move;
    int score;
    int depth;
    int flags;
} S_HASHENTRY;

typedef struct {
    S_HASHENTRY *pTable;
    int numEntries;
    int newWrite;
    int overWrite;
    int hit;
    int cut;
} S_HASHTABLE;

class S_UNDO {
public:
    int move;
    int castlePerm;
    int enPas;
    int fiftyMove;
    U64 posKey;
};

class S_BOARD {
public:
    int pieces[BRD_SQ_NUM];
    U64 pawns[3];
    int KingSq[2];
    int side;
    int enPas;
    int fiftyMove;
    int ply;
    int hisPly;
    int castlePerm;
    U64 posKey;
    int pceNum[13];
    int bigPce[2];
    int majPce[2];
    int minPce[2];
    int material[2];
    S_UNDO history[MAXGAMEMOVES];
    int pList[13][10];
    S_HASHTABLE HashTable[1];
};

// MACROS
#define FR2SQ(f,r) ( (21 + (f) ) + ( (r) * 10 ) )
#define SQ64(sq120) (Sq120ToSq64[(sq120)])
#define SQ120(sq64) (Sq64ToSq120[(sq64)])
#define POP(b) PopBit(b)
#define CNT(b) CountBits(b)
#define CLRBIT(bb,sq) ((bb) &= ClearMask[(sq)])
#define SETBIT(bb,sq) ((bb) |= SetMask[(sq)])

#define SQOFFBOARD(sq) (Sq120ToSq64[(sq)] == 65)
#define SqOnBoard(sq) (!SQOFFBOARD((sq)))

#define MOVE(f,t,ca,pro,fl) ( (f) | ((t) << 7) | ((ca) << 14) | ((pro) << 20) | (fl))

#define IsBQ(p) (PieceBishopQueen[(p)])
#define IsRQ(p) (PieceRookQueen[(p)])
#define IsKn(p) (PieceKnight[(p)])
#define IsKi(p) (PieceKing[(p)])



// GLOBALS
extern int Sq120ToSq64[BRD_SQ_NUM];
extern int Sq64ToSq120[64];
extern U64 SetMask[64];
extern U64 ClearMask[64];
extern U64 PieceKeys[13][120];
extern U64 SideKey;
extern U64 CastleKeys[16];
extern int CastlePerm[120];

// FUNCTIONS

// init.cpp
extern void AllInit();

// board.cpp
extern void ResetBoard(S_BOARD *pos);
extern int ParseFen(const char *fen, S_BOARD *pos);
extern void PrintBoard(const S_BOARD *pos);
extern const char *START_FEN_STR;
extern int SqAttacked(const int sq, const int side, const S_BOARD *pos);

// phyl.cpp
extern U64 GeneratePosKey(const S_BOARD *pos);

/* GAME MOVE */
/* 
    0000 0000 0000 0000 0000 0111 1111 -> From 0x7F
    0000 0000 0000 0011 1111 1000 0000 -> To >> 7, 0x7F
    0000 0000 0011 1100 0000 0000 0000 -> Captured >> 14, 0xF
    0000 0000 0100 0000 0000 0000 0000 -> EP 0x40000
    0000 0000 1000 0000 0000 0000 0000 -> Pawn Start 0x80000
    0000 1111 0000 0000 0000 0000 0000 -> Promoted Piece >> 20, 0xF
    0001 0000 0000 0000 0000 0000 0000 -> Castle 0x1000000
*/

#define FROMSQ(m) ((m) & 0x7F)
#define TOSQ(m) (((m)>>7) & 0x7F)
#define CAPTURED(m) (((m)>>14) & 0xF)
#define PROMOTED(m) (((m)>>20) & 0xF)

#define MFLAGEP 0x40000
#define MFLAGPS 0x80000
#define MFLAGCA 0x1000000

#define MFLAGCAP 0x7C000 // 0xF << 14
#define MFLAGPROM 0xF00000 // 0xF << 20

class S_MOVE {
public:
    int move;
    int score;
};

class S_MOVELIST {
public:
    S_MOVE moves[MAXPOSITIONMOVES];
    int count;
};

// data.cpp
extern int PieceDir[13][8];
extern int NumDir[13];
extern int PieceValEmpty[13];
extern int PieceColEmpty[13];
extern int PieceKnight[13];
extern int PieceKing[13];
extern int PieceRookQueen[13];
extern int PieceBishopQueen[13];
extern int PieceSlides[13];
extern int LoopSlidePce[8];
extern int LoopNonSlidePce[6];
extern int LoopSlideIndex[2];
extern int LoopNonSlideIndex[2];
extern int PieceBig[13];
extern int PieceMaj[13];
extern int PieceMin[13];
extern int PieceVal[13];
extern int PieceCol[13];

// movegen.cpp
extern void GenerateAllMoves(const S_BOARD *pos, S_MOVELIST *list);

// makemove.cpp
extern int MakeMove(S_BOARD *pos, int move);
extern void TakeMove(S_BOARD *pos);

// evaluate.cpp
extern int EvalPosition(const S_BOARD *pos);

// tt.cpp
extern void InitHashTable(S_HASHTABLE *table);
extern void StoreHashEntry(S_BOARD *pos, const int move, int score, const int flags, const int depth);
extern int ProbeHashEntry(S_BOARD *pos, int *move, int *score, int alpha, int beta, int depth);
extern void ClearHashTable(S_HASHTABLE *table);

// search.cpp
extern void SearchPosition(S_BOARD *pos);

// uci.cpp
extern void UciLoop(S_BOARD *pos);
extern std::string PrMove(const int move);

#endif
