#pragma once
#include "board.h"
#include "engine.h"
#include <string.h>
#include <time.h>
void processPosStr(Board* board, const char* posstr);
void processMoveStr(Board* board, const char* movstr);
f64 timeDiff(struct timespec a, struct timespec b);
typedef struct GoInfo {
    b32 wtime, btime, winc, binc;
    b32 movestogo, depth, nodes, movetime, infinite;
    b32 perft;
    u64 wtimeVal, btimeVal, wincVal, bincVal;
    u64 movestogoVal, depthVal, nodesVal, movetimeVal;
    u64 perftVal;
} GoInfo;
void printGoInfo(GoInfo info);
GoInfo parseGo(const char* line);
void uciSearch(Board* board, GoInfo info);