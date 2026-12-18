#pragma once
#include <stdio.h>
#include "defs.h"

extern const u64 RANK_1, RANK_2, RANK_3, RANK_4, RANK_5, RANK_6, RANK_7, RANK_8;
extern const u64 FILE_A, FILE_B, FILE_C, FILE_D, FILE_E, FILE_F, FILE_G, FILE_H;
extern const u64 FILE_AB, FILE_GH;

extern const u64 LOW, HIGH, ALL;
extern u64 RAYS[512];
//square between [fromInd][toInd]
extern u64 BETWEEN[64][64];
static const u64 KNIGHT_ATTACKS[64] = {0x0000000000020400ul, 0x0000000000050800ul, 0x00000000000a1100ul, 0x0000000000142200ul, 0x0000000000284400ul, 0x0000000000508800ul, 0x0000000000a01000ul, 0x0000000000402000ul, 
0x0000000002040004ul, 0x0000000005080008ul, 0x000000000a110011ul, 0x0000000014220022ul, 0x0000000028440044ul, 0x0000000050880088ul, 0x00000000a0100010ul, 0x0000000040200020ul, 
0x0000000204000402ul, 0x0000000508000805ul, 0x0000000a1100110aul, 0x0000001422002214ul, 0x0000002844004428ul, 0x0000005088008850ul, 0x000000a0100010a0ul, 0x0000004020002040ul, 
0x0000020400040200ul, 0x0000050800080500ul, 0x00000a1100110a00ul, 0x0000142200221400ul, 0x0000284400442800ul, 0x0000508800885000ul, 0x0000a0100010a000ul, 0x0000402000204000ul, 
0x0002040004020000ul, 0x0005080008050000ul, 0x000a1100110a0000ul, 0x0014220022140000ul, 0x0028440044280000ul, 0x0050880088500000ul, 0x00a0100010a00000ul, 0x0040200020400000ul, 
0x0204000402000000ul, 0x0508000805000000ul, 0x0a1100110a000000ul, 0x1422002214000000ul, 0x2844004428000000ul, 0x5088008850000000ul, 0xa0100010a0000000ul, 0x4020002040000000ul, 
0x0400040200000000ul, 0x0800080500000000ul, 0x1100110a00000000ul, 0x2200221400000000ul, 0x4400442800000000ul, 0x8800885000000000ul, 0x100010a000000000ul, 0x2000204000000000ul, 
0x0004020000000000ul, 0x0008050000000000ul, 0x00110a0000000000ul, 0x0022140000000000ul, 0x0044280000000000ul, 0x0088500000000000ul, 0x0010a00000000000ul, 0x0020400000000000ul};
static const u64 KING_ATTACKS[64] = {0x00181ul <<  1, 0x00705ul <<  0, 0x00705ul <<  1, 0x00705ul <<  2, 0x00705ul <<  3, 0x00705ul <<  4, 0x00705ul <<  5, 0x00301ul <<  6, 
0x30203ul <<  0, 0x70507ul <<  0, 0x70507ul <<  1, 0x70507ul <<  2, 0x70507ul <<  3, 0x70507ul <<  4, 0x70507ul <<  5, 0x30103ul <<  6, 
0x30203ul <<  8, 0x70507ul <<  8, 0x70507ul <<  9, 0x70507ul << 10, 0x70507ul << 11, 0x70507ul << 12, 0x70507ul << 13, 0x30103ul << 14, 
0x30203ul << 16, 0x70507ul << 16, 0x70507ul << 17, 0x70507ul << 18, 0x70507ul << 19, 0x70507ul << 20, 0x70507ul << 21, 0x30103ul << 22, 
0x30203ul << 24, 0x70507ul << 24, 0x70507ul << 25, 0x70507ul << 26, 0x70507ul << 27, 0x70507ul << 28, 0x70507ul << 29, 0x30103ul << 30, 
0x30203ul << 32, 0x70507ul << 32, 0x70507ul << 33, 0x70507ul << 34, 0x70507ul << 35, 0x70507ul << 36, 0x70507ul << 37, 0x30103ul << 38, 
0x30203ul << 40, 0x70507ul << 40, 0x70507ul << 41, 0x70507ul << 42, 0x70507ul << 43, 0x70507ul << 44, 0x70507ul << 45, 0x30103ul << 46, 
0x00203ul << 48, 0x00507ul << 48, 0x00507ul << 49, 0x00507ul << 50, 0x00507ul << 51, 0x00507ul << 52, 0x00507ul << 53, 0x00103ul << 54};
static const u64 WPAWN_ATTACKS[64] = {0x1ul <<  9, 0x5ul <<  8, 0x5ul <<  9, 0x5ul << 10, 0x5ul << 11, 0x5ul << 12, 0x5ul << 13, 0x1ul << 14, 
0x1ul << 17, 0x5ul << 16, 0x5ul << 17, 0x5ul << 18, 0x5ul << 19, 0x5ul << 20, 0x5ul << 21, 0x1ul << 22, 
0x1ul << 25, 0x5ul << 24, 0x5ul << 25, 0x5ul << 26, 0x5ul << 27, 0x5ul << 28, 0x5ul << 29, 0x1ul << 30, 
0x1ul << 33, 0x5ul << 32, 0x5ul << 33, 0x5ul << 34, 0x5ul << 35, 0x5ul << 36, 0x5ul << 37, 0x1ul << 38, 
0x1ul << 41, 0x5ul << 40, 0x5ul << 41, 0x5ul << 42, 0x5ul << 43, 0x5ul << 44, 0x5ul << 45, 0x1ul << 46, 
0x1ul << 49, 0x5ul << 48, 0x5ul << 49, 0x5ul << 50, 0x5ul << 51, 0x5ul << 52, 0x5ul << 53, 0x1ul << 54, 
0x1ul << 57, 0x5ul << 56, 0x5ul << 57, 0x5ul << 58, 0x5ul << 59, 0x5ul << 60, 0x5ul << 61, 0x1ul << 62, 
0x0ul <<  0, 0x0ul <<  0, 0x0ul <<  0, 0x0ul <<  0, 0x0ul <<  0, 0x0ul <<  0, 0x0ul <<  0, 0x0ul <<  0};
static const u64 BPAWN_ATTACKS[64] = {0x0ul <<  0, 0x0ul <<  0, 0x0ul <<  0, 0x0ul <<  0, 0x0ul <<  0, 0x0ul <<  0, 0x0ul <<  0, 0x0ul <<  0, 
0x1ul <<  1, 0x5ul <<  0, 0x5ul <<  1, 0x5ul <<  2, 0x5ul <<  3, 0x5ul <<  4, 0x5ul <<  5, 0x1ul <<  6, 
0x1ul <<  9, 0x5ul <<  8, 0x5ul <<  9, 0x5ul << 10, 0x5ul << 11, 0x5ul << 12, 0x5ul << 13, 0x1ul << 14, 
0x1ul << 17, 0x5ul << 16, 0x5ul << 17, 0x5ul << 18, 0x5ul << 19, 0x5ul << 20, 0x5ul << 21, 0x1ul << 22, 
0x1ul << 25, 0x5ul << 24, 0x5ul << 25, 0x5ul << 26, 0x5ul << 27, 0x5ul << 28, 0x5ul << 29, 0x1ul << 30, 
0x1ul << 33, 0x5ul << 32, 0x5ul << 33, 0x5ul << 34, 0x5ul << 35, 0x5ul << 36, 0x5ul << 37, 0x1ul << 38, 
0x1ul << 41, 0x5ul << 40, 0x5ul << 41, 0x5ul << 42, 0x5ul << 43, 0x5ul << 44, 0x5ul << 45, 0x1ul << 46, 
0x1ul << 49, 0x5ul << 48, 0x5ul << 49, 0x5ul << 50, 0x5ul << 51, 0x5ul << 52, 0x5ul << 53, 0x1ul << 54};
static const u64 CRIGHT_CHANGES[64] = {4, 0, 0, 0, 12, 0, 0, 8, 
                          0, 0, 0, 0, 0, 0, 0, 0, 
                          0, 0, 0, 0, 0, 0, 0, 0, 
                          0, 0, 0, 0, 0, 0, 0, 0, 
                          0, 0, 0, 0, 0, 0, 0, 0, 
                          0, 0, 0, 0, 0, 0, 0, 0, 
                          0, 0, 0, 0, 0, 0, 0, 0, 
                          1, 0, 0, 0, 3, 0, 0, 2};

void initRays();
void initKnightAttacks();
void initKingAttacks();
void showBitboard(u64 bitboard);

// void printBinU8(u8 num);
// void printBinU16(u16 num);
// void printBinU32(u32 num);
void printBinU64(u64 num);

void printHexU8(u8 num);
void printHexU16(u16 num);
void printHexU32(u32 num);
void printHexU64(u64 num);

u64 getRayAt(u64 num, u8 direc);

inline static u64 getMSBInd(u64 num) {
    return 63 - __builtin_clzl(num);
}
inline static u64 getLSBInd(u64 num) {
    return __builtin_ctzl(num);
}
inline static u64 getMSB(u64 num) {
    return num & (1ul << getMSBInd(num));
}
inline static u64 getLSB(u64 num) {
    return (1ul << __builtin_ctzl(num));
}
inline static u64 popMSB(u64* num) {
    u64 msb = getMSB(*num);
    *num ^= msb;
    return msb;
}
inline static u64 popLSB(u64* num) {
    u64 lsb = getLSB(*num);
    *num ^= lsb;
    return lsb;
}
inline static u64 popMSBInd(u64* num) {
    u64 msbInd = 63 - __builtin_clzl(*num);
    *num ^= 1ul << msbInd;
    return msbInd;
}
inline static u64 popLSBInd(u64* num) {
    u64 lsbInd = __builtin_ctzl(*num);
    *num &= *num - 1;
    return lsbInd;
}


u64 getBitCount(u64 num);