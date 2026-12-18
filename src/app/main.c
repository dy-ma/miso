#include <stdio.h>
#include <string.h>
#include "atkgen.h"
#include "board.h"
#include "perft.h"
#include "uci.h"
int main(int argc, char** argv) {
    char line[1024];
    initRays();
    Board* board = newBoard();
    while(fgets(line, sizeof(line), stdin)) {
        if(!strncmp(line, "uci", 3)) {
            printf("id name miso\nid author paroxysmic\nuciok\n");
            fflush(stdout);
        }
        if(!strncmp(line, "isready", 7)) {
            printf("readyok\n");
            fflush(stdout);
        }
        if(!strncmp(line, "position ", 9)) {
            processPosStr(board, line);
        }
        if(!strncmp(line, "go ", 3)) {
            GoInfo info = parseGo(line);
            if(info.perft) {
                terseDiv(board, info.perftVal);
                fflush(stdout);
            }
            else {
                uciSearch(board, info);
            }
        }
        if(!strncmp(line, "quit", 4)) {
            break;
        }
    }
    freeBoard(board);
    return 0;
}
