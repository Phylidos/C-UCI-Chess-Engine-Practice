#include "defs.h"

// Initialize hash table (assuming 2MB size for now)
const int HashSize = 0x100000 * 2;

void ClearHashTable(S_HASHTABLE *table) {
    for(int index = 0; index < table->numEntries; ++index) {
        table->pTable[index].posKey = 0ULL;
        table->pTable[index].move = 0;
        table->pTable[index].depth = 0;
        table->pTable[index].score = 0;
        table->pTable[index].flags = 0;
    }
    table->newWrite = 0;
}

void InitHashTable(S_HASHTABLE *table) {
    int HashEntries = HashSize / sizeof(S_HASHENTRY);
    table->numEntries = HashEntries - 2;
    // free previously allocated memory if needed? Normally done just once.
    table->pTable = (S_HASHENTRY *)malloc(table->numEntries * sizeof(S_HASHENTRY));
    ClearHashTable(table);
    printf("HashTable intialized with %d entries\n", table->numEntries);
}

void StoreHashEntry(S_BOARD *pos, const int move, int score, const int flags, const int depth) {
    int index = pos->posKey % pos->HashTable->numEntries;
    
    if(pos->HashTable->pTable[index].posKey == 0) {
        pos->HashTable->newWrite++;
    } else {
        pos->HashTable->overWrite++;
    }
    
    pos->HashTable->pTable[index].move = move;
    pos->HashTable->pTable[index].posKey = pos->posKey;
    pos->HashTable->pTable[index].flags = flags;
    pos->HashTable->pTable[index].score = score;
    pos->HashTable->pTable[index].depth = depth;
}

int ProbeHashEntry(S_BOARD *pos, int *move, int *score, int alpha, int beta, int depth) {
    int index = pos->posKey % pos->HashTable->numEntries;
    
    if(pos->HashTable->pTable[index].posKey == pos->posKey) {
        *move = pos->HashTable->pTable[index].move;
        if(pos->HashTable->pTable[index].depth >= depth) {
            pos->HashTable->hit++;
            
            *score = pos->HashTable->pTable[index].score;
            if(pos->HashTable->pTable[index].flags == HFALPHA) {
                if(*score <= alpha) {
                    *score = alpha;
                    return TRUE;
                }
            }
            if(pos->HashTable->pTable[index].flags == HFBETA) {
                if(*score >= beta) {
                    *score = beta;
                    return TRUE;
                }
            }
            if(pos->HashTable->pTable[index].flags == HFEXACT) {
                return TRUE;
            }
        }
    }
    return FALSE;
}
