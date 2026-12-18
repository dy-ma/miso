#pragma once
#include <stddef.h>
#include <stdint.h>
typedef uint8_t u8;   typedef uint16_t u16; 
typedef int8_t i8;    typedef int16_t i16;  
typedef uint32_t u32; typedef uint64_t u64;
typedef int32_t i32;  typedef int64_t i64;
typedef float f32;  typedef double f64;
typedef uint32_t b32;
#define MISO_TRUE 1
#define MISO_FALSE 0
static inline i32 max(i32 a, i32 b) {
    return a > b ? a : b;
}
static inline i32 min(i32 a, i32 b) {
    return a < b ? a : b;
}
typedef enum Color {
    WHITE, BLACK
} Color;
typedef enum Piece {
    WPAWN, WKNIGHT, WBISHOP, WROOK, WQUEEN, WKING, 
    BPAWN, BKNIGHT, BBISHOP, BROOK, BQUEEN, BKING,
    NOPIECE
} Piece;
typedef enum CastleTypes {
    BQCASTLE = 1, BKCASTLE = 2,
    WQCASTLE = 4, WKCASTLE = 8
} CastleTypes;
typedef enum Square {
    A1, B1, C1, D1, E1, F1, G1, H1, 
    A2, B2, C2, D2, E2, F2, G2, H2, 
    A3, B3, C3, D3, E3, F3, G3, H3, 
    A4, B4, C4, D4, E4, F4, G4, H4, 
    A5, B5, C5, D5, E5, F5, G5, H5, 
    A6, B6, C6, D6, E6, F6, G6, H6, 
    A7, B7, C7, D7, E7, F7, G7, H7, 
    A8, B8, C8, D8, E8, F8, G8, H8
} Square;
extern const char* squareNames[];
extern const char* moveNames[];
extern const char* pieceNames[];
extern const char* castlingNames[];
extern const char* standardStart;
extern const char* kiwipete;
extern const char* position_3;
extern const char* stickingPoint;
