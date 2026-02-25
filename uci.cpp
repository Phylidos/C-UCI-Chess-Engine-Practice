#include "defs.h"
#include <iostream>
#include <string>
#include <cstring>

using namespace std;

// UCI Protocol Handler
std::string PrMove(const int move) {
    if(move == 0) return "0000";
    
    int ff = (FROMSQ(move) % 10) - 1;
    int rf = (FROMSQ(move) / 10) - 2;
    int ft = (TOSQ(move) % 10) - 1;
    int rt = (TOSQ(move) / 10) - 2;
    int prom = PROMOTED(move);
    
    char mvStr[6];
    if(prom) {
        char pchar = 'q';
        if(IsKn(prom)) pchar = 'n';
        else if(IsRQ(prom) && !IsBQ(prom)) pchar = 'r';
        else if(!IsRQ(prom) && IsBQ(prom)) pchar = 'b';
        snprintf(mvStr, 6, "%c%c%c%c%c", 'a'+ff, '1'+rf, 'a'+ft, '1'+rt, pchar);
    } else {
        snprintf(mvStr, 6, "%c%c%c%c", 'a'+ff, '1'+rf, 'a'+ft, '1'+rt);
    }
    return std::string(mvStr);
}

int ParseMove(char *ptrChar, S_BOARD *pos) {
    if(ptrChar[1] > '8' || ptrChar[1] < '1') return 0;
    if(ptrChar[3] > '8' || ptrChar[3] < '1') return 0;
    if(ptrChar[0] > 'h' || ptrChar[0] < 'a') return 0;
    if(ptrChar[2] > 'h' || ptrChar[2] < 'a') return 0;

    int from = FR2SQ(ptrChar[0] - 'a', ptrChar[1] - '1');
    int to = FR2SQ(ptrChar[2] - 'a', ptrChar[3] - '1');

    S_MOVELIST list[1];
    GenerateAllMoves(pos, list);

    int MoveNum = 0;
    int Move = 0;
    int PromPce = EMPTY;

    for(MoveNum = 0; MoveNum < list->count; ++MoveNum) {
        Move = list->moves[MoveNum].move;
        if(FROMSQ(Move) == from && TOSQ(Move) == to) {
            PromPce = PROMOTED(Move);
            if(PromPce != EMPTY) {
                if(IsRQ(PromPce) && !IsBQ(PromPce) && ptrChar[4] == 'r') {
                    return Move;
                } else if(!IsRQ(PromPce) && IsBQ(PromPce) && ptrChar[4] == 'b') {
                    return Move;
                } else if(IsRQ(PromPce) && IsBQ(PromPce) && ptrChar[4] == 'q') {
                    return Move;
                } else if(IsKn(PromPce) && ptrChar[4] == 'n') {
                    return Move;
                }
                continue;
            }
            return Move;
        }
    }
    return 0;
}

void UciLoop(S_BOARD *pos) {
    setbuf(stdin, NULL);
    setbuf(stdout, NULL);
    
    char line[2000];
    printf("id name %s\n", NAME);
    printf("id author Phyl Engine\n");
    printf("uciok\n");
    
    while(TRUE) {
        memset(&line[0], 0, sizeof(line));
        fflush(stdout);
        
        if (!fgets(line, 2000, stdin))
            continue;
            
        if (line[0] == '\n')
            continue;
            
        if (!strncmp(line, "isready", 7)) {
            printf("readyok\n");
            continue;
        } else if (!strncmp(line, "position", 8)) {
            char *ptrChar = line + 9;
            if(!strncmp(ptrChar, "startpos", 8)) {
                ParseFen(START_FEN_STR, pos);
            } else {
                ptrChar = strstr(line, "fen");
                if(ptrChar != NULL) {
                    ptrChar += 4;
                    ParseFen(ptrChar, pos);
                } else {
                    ParseFen(START_FEN_STR, pos);
                }
            }
            
            ptrChar = strstr(line, "moves");
            int move;
            if(ptrChar != NULL) {
                ptrChar += 5;
                while(*ptrChar) {
                    if (*ptrChar == ' ' || *ptrChar == '\n' || *ptrChar == '\r') {
                        ptrChar++;
                        continue;
                    }
                    move = ParseMove(ptrChar, pos);
                    if(move == 0) break;
                    MakeMove(pos, move);
                    pos->ply = 0;
                    while(*ptrChar && *ptrChar != ' ' && *ptrChar != '\n') ptrChar++;
                }
            }
        } else if (!strncmp(line, "ucinewgame", 10)) {
            ParseFen(START_FEN_STR, pos);
            ClearHashTable(pos->HashTable);
        } else if (!strncmp(line, "go", 2)) {
            // parse "go depth 6" etc
            SearchPosition(pos);
        } else if (!strncmp(line, "quit", 4)) {
            break;
        } else if (!strncmp(line, "uci", 3)) {
            printf("id name %s\n", NAME);
            printf("id author Phyl Engine\n");
            printf("uciok\n");
        }
    }
}
