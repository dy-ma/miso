#include "perft.h"
u64 divPerft(Board* board, u8 depth) {
    if(depth == 0) return 1ul;
    MoveList ml;
    ml.len = 0;
    getLegalMoves(board, &ml);
    u64 nodes = 0;
    for(int i=0;i<ml.len;i++) {
        u16 move = ml.moves[i];
        makeMove(board, move);
        u64 cnode = perft(board, depth - 1);
        nodes += cnode;
        printMove(move);
        printHexU16(move);
        printMoveTerse(move);
        printf(": %lu\n", cnode);
        unmakeMove(board, move);
    }
    printf("Nodes total: %lu\n", nodes);
    return nodes;
}
u64 terseDiv(Board* board, u8 depth) {
    if(depth == 0) return 1ul;
    MoveList ml;
    ml.len = 0;
    getLegalMoves(board, &ml);
    u64 nodes = 0;
    for(int i=0;i<ml.len;i++) {
        u16 move = ml.moves[i];
        Board prevState = *board;
        makeMove(board, move);
        u64 cnode = perft(board, depth - 1);
        nodes += cnode;
        printMoveTerse(move);
        printf(":%lu\n", cnode);
        unmakeMove(board, move);
        printBoardDiff(board, &prevState);
    }
    printf("Nodes searched: %lu\n", nodes);
    return nodes;
}
u64 perft(Board* board, u8 depth) {
    if(depth == 0) return 1ul; 
    u64 nodes = 0ul;
    MoveList mlist;
    mlist.len = 0;
    getLegalMoves(board, &mlist);
    if(depth == 1) return mlist.len;
    u64 key = board->hashes[board->ply];
    transpPerftEntry entry = perftTT[key & (TT_SIZE - 1)];
    if(entry.key == key && entry.depth == depth) {
        return entry.nodes;
    }
    for(int i=0;i<mlist.len;i++) {
        u16 move = mlist.moves[i];
        makeMove(board, move);
        nodes += perft(board, depth - 1);
        unmakeMove(board, move);
    }
    perftTT[key & (TT_SIZE - 1)].key = key;
    perftTT[key & (TT_SIZE - 1)].depth = depth;
    perftTT[key & (TT_SIZE - 1)].nodes = nodes;
    return nodes;
}
 
void perftTest(void) {
    Board* board = newBoard();
    setToFEN(board, position_3);
    u64 nodes = terseDiv(board, 5);
    printf("nodes:%ld\n", nodes);
    freeBoard(board);
}
