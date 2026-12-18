#include "uci.h"
void processPosStr(Board* board, const char* line) {
    const char* currpos = line + 9;
    if(!strncmp(currpos, "startpos", 8)) {
        setToFEN(board, standardStart);
        currpos += 9;
    }
    if(!strncmp(currpos, "fen", 3)) {
        setToFEN(board, line + 13);
        currpos += 4;
    } 
    if(!strncmp(currpos, "moves", 5)) {
        processMoveStr(board, currpos + 6);
    } 
}
void processMoveStr(Board* board, const char* movstr) {
    const char* token = movstr;
    while(token[0]) {
        i32 shift = 5;
        u64 fi, ti;
        u64 promo = NOPIECE;
        fi = (token[0] - 'a') + (token[1] - '1') * 8;
        ti = (token[2] - 'a') + (token[3] - '1') * 8;
        if(token[4] != ' ') {
            shift++;
            switch(token[4]) {
                case 'n':
                    promo = WKNIGHT;
                    break;
                case 'b':
                    promo = WBISHOP;
                    break;
                case 'r':
                    promo = WROOK;
                    break;
                case 'q':
                    promo = WQUEEN;
                    break;
                }
        }
        MoveList ml;
        ml.len = 0;
        getLegalMoves(board, &ml);
        for(int i=0;i<ml.len;i++) {
            u16 move = ml.moves[i];
            if((getFromInd(move) == fi) && (getToInd(move) == ti)) {
                if(isPromo(move) && (getPromoType(move) != promo)) continue;
                makeMove(board, move);
                break;
            }
        }
        token += shift;
    }
}
void printGoInfo(GoInfo info) {
    printf("winc: %d\n", info.winc);
    printf("binc: %d\n", info.binc);
    printf("wtime: %d\n", info.wtime);
    printf("btime: %d\n", info.btime);
    printf("movestogo: %d\n", info.movestogo);
    printf("depth: %d\n", info.depth);
    printf("nodes: %d\n", info.nodes);
    printf("movetime: %d\n", info.movetime);
    printf("infinite: %d\n", info.infinite);
    printf("perft: %d\n", info.perft);
    printf("wincVal: %ld\n", info.wincVal);
    printf("bincVal: %ld\n", info.bincVal);
    printf("wtimeVal: %ld\n", info.wtimeVal);
    printf("btimeVal: %ld\n", info.btimeVal);
    printf("movestogoVal: %ld\n", info.movestogoVal);
    printf("depthVal: %ld\n", info.depthVal);
    printf("nodesVal: %ld\n", info.nodesVal);
    printf("movetimeVal: %ld\n", info.movetimeVal);
    printf("perftVal: %ld\n", info.perftVal);
}
GoInfo parseGo(const char* str) {
    GoInfo info = {0};
    info.winc = MISO_FALSE;
    info.binc = MISO_FALSE;
    info.wtime = MISO_FALSE;
    info.btime = MISO_FALSE;
    info.movestogo = MISO_FALSE;
    info.depth = MISO_FALSE;
    info.nodes = MISO_FALSE;
    info.movetime = MISO_FALSE;
    info.infinite = MISO_FALSE;
    info.perft = MISO_FALSE;
    char line[1024];
    strncpy(line, str, 1023);
    char* token = strtok(line, " ");
    while(token) {
        if(!strncmp(token, "wtime", 5)) {
            info.wtime = MISO_TRUE;
            info.wtimeVal = strtoul(strtok(NULL, " "), NULL, 10);
        }
        if(!strncmp(token, "btime", 5)) {
            info.btime = MISO_TRUE;
            info.btimeVal = strtoul(strtok(NULL, " "), NULL, 10);
        }        
        if(!strncmp(token, "winc", 4)) {
            info.winc = MISO_TRUE;
            info.wincVal = strtoul(strtok(NULL, " "), NULL, 10);
        }        
        if(!strncmp(token, "binc", 4)) {
            info.binc = MISO_TRUE;
            info.bincVal = strtoul(strtok(NULL, " "), NULL, 10);
        }        
        if(!strncmp(token, "movestogo", 9)) {
            info.movestogo = MISO_TRUE;
            info.movestogoVal = strtoul(strtok(NULL, " "), NULL, 10);
        }        
        if(!strncmp(token, "depth", 5)) {
            info.depth = MISO_TRUE;
            info.depthVal = strtoul(strtok(NULL, " "), NULL, 10);
        }        
        if(!strncmp(token, "nodes", 5)) {
            info.nodes = MISO_TRUE;
            info.nodesVal = strtoul(strtok(NULL, " "), NULL, 10);
        }        
        if(!strncmp(token, "movetime", 8)) {
            info.movetime = MISO_TRUE;
            info.movetimeVal = strtoul(strtok(NULL, " "), NULL, 10);
        }
        if(!strncmp(token, "infinite", 8)) {
            info.infinite = MISO_TRUE;
        }
        if(!strncmp(token, "perft", 5)) {
            info.perft = MISO_TRUE;
            info.perftVal = strtoul(strtok(NULL, " "), NULL, 10);
        }
        token = strtok(NULL, " ");
    }
    return info;
}
f64 timeDiff(struct timespec a, struct timespec b) {
    return (a.tv_sec - b.tv_sec) * 1e3 + (a.tv_nsec - b.tv_nsec) * 1e-6;
}
void uciSearch(Board* board, GoInfo info) {
    f64 remaining = 0.0;
    f64 increment = 0.0;
    f64 timeForMove = 0.0;
    if(info.wtime) {
        remaining = board->col ? info.btimeVal : info.wtimeVal;
    }
    if(info.winc) {
        increment = board->col ? info.bincVal : info.wincVal;
        timeForMove += 0.75 * increment;
    }
    if(info.movestogo) {
        timeForMove += remaining / info.movestogoVal;
    }
    else {
        timeForMove += remaining * 0.033;
    }
    struct timespec starttime, ctime;
    timespec_get(&starttime, TIME_UTC);
    timespec_get(&ctime, TIME_UTC);
    u16 bestMove = 0ul;
    u16 depth = 2ul;
    while(timeDiff(ctime, starttime) < timeForMove) {
        bestMove = getBestMove(board, depth);
        printf("info: depth %d\n", depth);
        depth++;
        fflush(stdout);
        timespec_get(&ctime, TIME_UTC);
    }
    printf("bestmove ");
    printMoveTerse(bestMove);
    printf("\n");
    fflush(stdout);
}