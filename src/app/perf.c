#include "perft.h"
#include "uci.h"
int main(void) {
    initRays();
    Board* board = newBoard();
    setToFEN(board, standardStart);
    u64 pc = perft(board, 7);
    printf("%ld\n", pc);
    freeBoard(board);
    return 0; 
} 