#include "defs.h"
const char* squareNames[] = {"a1", "b1", "c1", "d1", "e1", "f1", "g1", "h1", 
                                "a2", "b2", "c2", "d2", "e2", "f2", "g2", "h2", 
                                "a3", "b3", "c3", "d3", "e3", "f3", "g3", "h3", 
                                "a4", "b4", "c4", "d4", "e4", "f4", "g4", "h4", 
                                "a5", "b5", "c5", "d5", "e5", "f5", "g5", "h5", 
                                "a6", "b6", "c6", "d6", "e6", "f6", "g6", "h6", 
                                "a7", "b7", "c7", "d7", "e7", "f7", "g7", "h7", 
                                "a8", "b8", "c8", "d8", "e8", "f8", "g8", "h8", "none"};
const char* moveNames[] = {"QUIET", "PAWNDOUBLE", "KCASTLE", "QCASTLE", 
    "CAPTURE", "ENPASS", "ERROR_6", "ERROR_7",
    "PROMO_N", "PROMO_B", "PROMO_R", "PROMO_Q",
  "PROMOCAP_N", "PROMOCAP_B", "PROMOCAP_R", "PROMOCAP_Q"};
const char* pieceNames[] = {"WPAWN", "WKNIGHT", "WBISHOP", "WROOK", "WQUEEN", "WKING", 
"BPAWN", "BKNIGHT", "BBISHOP", "BROOK", "BQUEEN", "BKING", "NOPIECE"};
const char* castlingNames[] = {"--------", "------bQ", "----bK--", "----bKbQ", 
"--wQ----", "--wQ--bQ", "--wQbK--", "--wQbKbQ", "wK------", "wK----bQ", 
"wK--bK--", "wK--bKbQ", "wKwQ----", "wKwQ--bQ", "wKwQbK--", "wKwQbKbQ", };
const char* standardStart = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";
const char* kiwipete = "r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1";
const char* position_3 = "8/2p5/3p4/KP5r/1R3p1k/8/4P1P1/8 w - - 0 1";
const char* stickingPoint = "1B2kb1r/p4ppp/Q1p2n2/n2p1b2/3P4/2N1PP2/P5PP/q3KBNR w Kk - 0 1";