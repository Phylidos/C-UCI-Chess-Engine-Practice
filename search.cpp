#include "defs.h"
#include <iostream>

using namespace std;

#define INFINITE 30000
#define ISMATE (INFINITE - MAXDEPTH)

static void CheckUp() {
    // Allows UCI to interrupt search (implement later)
}

static int Quiescence(int alpha, int beta, S_BOARD *pos) {
    int score = EvalPosition(pos);
    
    if(score >= beta) return beta;
    if(score > alpha) alpha = score;
    
    S_MOVELIST list[1];
    GenerateAllMoves(pos, list);
    
    int MoveNum = 0;
    int Legal = 0;
    int OldAlpha = alpha;
    int BestMove = 0;
    int Score = -INFINITE;
    
    for(MoveNum = 0; MoveNum < list->count; ++MoveNum) {
        int move = list->moves[MoveNum].move;
        // In Quiescence, only search captures (or sometimes prom/check)
        if(CAPTURED(move) == EMPTY) continue;
        
        if(!MakeMove(pos, move)) {
            continue;
        }
        
        Legal++;
        Score = -Quiescence(-beta, -alpha, pos);
        TakeMove(pos);
        
        if(Score >= beta) return beta;
        if(Score > alpha) {
            alpha = Score;
            BestMove = move;
        }
    }
    
    return alpha;
}

static int AlphaBeta(int alpha, int beta, int depth, S_BOARD *pos) {
    if(depth == 0) {
        return Quiescence(alpha, beta, pos);
    }
    
    int InCheck = SqAttacked(pos->KingSq[pos->side], pos->side^1, pos);
    if(InCheck) {
        depth++;
    }
    
    // Check transposition table
    int Score = -INFINITE;
    int PvMove = 0;
    if(ProbeHashEntry(pos, &PvMove, &Score, alpha, beta, depth)) {
        return Score;
    }
    
    S_MOVELIST list[1];
    GenerateAllMoves(pos, list);
    
    int MoveNum = 0;
    int Legal = 0;
    int OldAlpha = alpha;
    int BestMove = 0;
    Score = -INFINITE;
    int bestScore = -INFINITE;
    
    for(MoveNum = 0; MoveNum < list->count; ++MoveNum) {
        int move = list->moves[MoveNum].move;
        
        if(!MakeMove(pos, move)) {
            continue;
        }
        
        Legal++;
        Score = -AlphaBeta(-beta, -alpha, depth - 1, pos);
        TakeMove(pos);
        
        if(Score > bestScore) {
            bestScore = Score;
            BestMove = move;
            if(Score > alpha) {
                if(Score >= beta) {
                    StoreHashEntry(pos, BestMove, beta, HFBETA, depth);
                    return beta;
                }
                alpha = Score;
            }
        }
    }
    
    if(Legal == 0) {
        if(InCheck) {
            return -INFINITE + pos->ply;
        } else {
            return 0; // stalemate
        }
    }
    
    if(alpha != OldAlpha) {
        StoreHashEntry(pos, BestMove, bestScore, HFEXACT, depth);
    } else {
        StoreHashEntry(pos, BestMove, alpha, HFALPHA, depth);
    }
    
    return alpha;
}

void SearchPosition(S_BOARD *pos) {
    int bestMove = 0;
    int bestScore = -INFINITE;
    int currentDepth = 0;
    
    ClearHashTable(pos->HashTable);
    
    // Iterative Deepening
    for(currentDepth = 1; currentDepth <= 6; ++currentDepth) { // Hardcoded depth 6 for now
        bestScore = AlphaBeta(-INFINITE, INFINITE, currentDepth, pos);
        
        // Grab the best move directly from TT
        int index = pos->posKey % pos->HashTable->numEntries;
        if(pos->HashTable->pTable[index].posKey == pos->posKey) {
            bestMove = pos->HashTable->pTable[index].move;
        }
        
        printf("info depth %d score cp %d pv %s\n", currentDepth, bestScore, PrMove(bestMove).c_str());
    }
    
    printf("bestmove %s\n", PrMove(bestMove).c_str());
}
