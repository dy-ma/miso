#include "engine.h"
i32 valueMove(Board* board, u16 move) {
    i32 val = 0;
    i32 pvals[] = {100, 320, 330, 500, 900, 0};
    if(getMoveType(move) == ENPASS) return 0;
    if(isCapture(move)) {
        Piece ptype, ctype;
        u64 from = 1ul << getFromInd(move);
        u64 to = 1ul << getToInd(move);
        for(int i=0;i<6;i++) {
            u8 indShift = board->col ? 6 : 0;
            if(board->bb[i + indShift] & from) ptype = i;
            if(board->bb[i + 6 - indShift] & to) ctype = i;
        }
        val += 10 * pvals[ctype] - pvals[ptype];
    }
    if(isPromo(move)) {
        val += pvals[getPromoType(move) + 1];
    }
    return val;
}
u16 yankBestMove(Board* board, MoveList* ml, u16 start) {
    int best = start;
    for(int i=start+1;i<ml->len;i++) {
        if(valueMove(board, ml->moves[i]) > 
            valueMove(board, ml->moves[best])) {
            best = i;
        }
    }
    u16 tmp = ml->moves[start];
    ml->moves[start] = ml->moves[best];
    ml->moves[best] = tmp;
    return ml->moves[start];
}
i32 quiesce(Board* board, i32 alpha, i32 beta) {
    MoveList ml, tml;
    tml.len = 0;
    ml.len = 0;
    getLegalMoves(board, &tml);
    if(getCheckers(board, board->col)) {
        if(tml.len == 0) return -ENGINE_INF + board->ply;
        for(int i=0;i<tml.len;i++) {
            pushMove(&ml, tml.moves[i]);
        }
    }
    else {
        i32 val = evalPos(board);
        if(val >= beta) return beta;
        if(val > alpha) alpha = val;
        if(tml.len == 0) return 0;
        for(int i=0;i<tml.len;i++) {
            if(isCapture(tml.moves[i]) || isPromo(tml.moves[i])) pushMove(&ml, tml.moves[i]);
        }
    }
    for(int i=0;i<ml.len;i++) {
        yankBestMove(board, &ml, i);
        u32 move = ml.moves[i];
        makeMove(board, move);
        i32 score = -quiesce(board, -beta, -alpha);
        unmakeMove(board, move);
        if(score >= beta) return beta;
        alpha = max(alpha, score);
    }
    return alpha;
}  
i32 search(Board* board, u16 depth, i32 alpha, i32 beta) {
    if(depth == 0) return quiesce(board, alpha, beta);
    u64 key = board->hashes[board->ply];
    transpEntry* entry = searchTT + (key & (TT_SIZE - 1));
    if((entry->key == board->hashes[board->ply]) && (entry->depth >= depth)) {
        switch(entry->flag) {
            case TT_EXACT:
                return entry->score;
                break;
            case TT_UPPER:
                if(entry->score <= alpha) return entry->score;
                break;
            case TT_LOWER:
                if(entry->score >= beta) return entry->score;
                break;
        }
    }
    i32 originalAlpha = alpha;
    MoveList ml;
    ml.len = 0;
    getLegalMoves(board, &ml);
    if(ml.len == 0) {
        if(getCheckers(board, board->col)) return -ENGINE_INF + board->ply;
        return 0;
    }
    i32 best = -ENGINE_INF;
    u16 bestMove = ml.moves[0];
    for(int i=0;i<ml.len;i++) {
        yankBestMove(board, &ml, i);
        u16 move = ml.moves[i];
        makeMove(board, move);
        i32 score = -search(board, depth - 1, -beta, -alpha);
        unmakeMove(board, move);
        if(score > best) {
            best = score;
            bestMove = move;
        }
        alpha = max(alpha, score);
        if(alpha >= beta) break;
    }
    u8 flag = TT_EXACT;
    if(best <= originalAlpha) flag = TT_UPPER;
    if(best >= beta) flag = TT_LOWER;
    entry->depth = depth;
    entry->flag = flag;
    entry->move = bestMove;
    entry->score = best;
    entry->key = key;
    return best;
}
i32 evalPos(Board* board) {
    i32 mgPosVal = 0;
    i32 egPosVal = 0;
    i32 gamePhase = 0;
    for(int i=0;i<6;i++) {
        u64 cwbb = board->bb[i];
        u64 cbbb = board->bb[i + 6];
        i64 wpNum = getBitCount(cwbb);
        i64 bpNum = getBitCount(cbbb);
        gamePhase += (wpNum + bpNum) * gamePhaseIncrement[i];
        mgPosVal += (wpNum - bpNum) * mgBaseVals[i];
        egPosVal += (wpNum - bpNum) * egBaseVals[i];
        for(int j=0;j<wpNum;j++) {
            u64 cind = popLSBInd(&cwbb);
            mgPosVal += mgPiecePSQT[i][cind];
            egPosVal += egPiecePSQT[i][cind];
        }
        for(int j=0;j<bpNum;j++) {
            u64 cind = popLSBInd(&cbbb);
            mgPosVal -= mgPiecePSQT[i][cind ^ 56];
            egPosVal -= egPiecePSQT[i][cind ^ 56];
        }
    }
    i32 posVal = (mgPosVal * gamePhase + egPosVal * (24 - gamePhase)) / 24;
    return (board->col) ? -posVal : posVal;
}
u16 getBestMove(Board* board, u16 depth) {
    MoveList ml;
    ml.len = 0;
    getLegalMoves(board, &ml);
    i32 currbest = -ENGINE_INF;
    u16 bestMove = 0;
    for(int i=0;i<ml.len;i++) {
        yankBestMove(board, &ml, i);
        u16 move = ml.moves[i];
        makeMove(board, move);
        i32 currval = -search(board, depth - 1, -ENGINE_INF, ENGINE_INF);
        if(currbest < currval) {
            currbest = currval;
            bestMove = move;
        }
        unmakeMove(board, move);
    }
    return bestMove;
}
