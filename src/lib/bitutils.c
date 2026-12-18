#include "bitutils.h"
const u64 RANK_1 = 0xfful;
const u64 RANK_2 = 0xfful << 8;
const u64 RANK_3 = 0xfful << 16;
const u64 RANK_4 = 0xfful << 24;
const u64 RANK_5 = 0xfful << 32;
const u64 RANK_6 = 0xfful << 40;
const u64 RANK_7 = 0xfful << 48;
const u64 RANK_8 = 0xfful << 56;

const u64 FILE_A = 0x0101010101010101ul;
const u64 FILE_B = FILE_A << 1;
const u64 FILE_AB = FILE_A | FILE_B;
const u64 FILE_C = FILE_A << 2;
const u64 FILE_D = FILE_A << 3;
const u64 FILE_E = FILE_A << 4;
const u64 FILE_F = FILE_A << 5;
const u64 FILE_G = FILE_A << 6;
const u64 FILE_H = FILE_A << 7;
const u64 FILE_GH = FILE_G | FILE_H;

const u64 LOW = 1ul;
const u64 HIGH = 1ul << 63;


u64 RAYS[512];
u64 BETWEEN[64][64];


void initRays() {
    int direcs[8] = {1, 9, 8, 7, -1, -9, -8, -7};
    u64 wraparound[8] = {FILE_A, FILE_A, 0, FILE_H, FILE_H, FILE_H, 0, FILE_A};
    for(int i=0;i<8;i++) {
        for(int j=0;j<8;j++) {
            for(int k=0;k<8;k++) {
                u64 pos = 1ul << (j + i * 8);
                u64 ray = pos;
                int direc = direcs[k];
                while(pos) {
                    pos = direc > 0 ? pos << direc : pos >> -direc;
                    pos &= ~wraparound[k];
                    ray |= pos;
                }
                RAYS[j + i * 8 + k * 64] = ray;
            }
        }
    }
    for(int i=0;i<64;i++) {
        for(int j=0;j<64;j++) {
            BETWEEN[i][j] = 
                ((RAYS[i + 4 * 64] & RAYS[j + 0 * 64]) |
                (RAYS[i + 5 * 64] & RAYS[j + 1 * 64]) |
                (RAYS[i + 6 * 64] & RAYS[j + 2 * 64]) |
                (RAYS[i + 7 * 64] & RAYS[j + 3 * 64]) |
                (RAYS[i + 0 * 64] & RAYS[j + 4 * 64]) |
                (RAYS[i + 1 * 64] & RAYS[j + 5 * 64]) |
                (RAYS[i + 2 * 64] & RAYS[j + 6 * 64]) |
                (RAYS[i + 3 * 64] & RAYS[j + 7 * 64])) & ~((1ul << i) | (1ul << j));
        }
    }
}
//gets the ray from the LSB of num
u64 getRayAt(u64 pos, u8 direc) {
    return RAYS[getLSBInd(pos) + (direc * 64)];
}

void showBitboard(u64 bitboard) {
    for(int i=0;i<8;i++) {
        for(int j=0;j<8;j++) {
            int ind = j + (7 - i) * 8;
            printf("%ld ", (bitboard >> ind) & 1);
        }
        printf("\n");
    }
    printf("\n");
}
void printBinU8(u8 num) {
    for(int i=0;i<8;i++) {
        printf("%d", (num >> (7 - i)) & 1);
    }
    printf("\n");
}
void printBinU16(u16 num) {
    for(int i=0;i<16;i++){ 
        printf("%d", (num >> (15 - i)) & 1);
    }
    printf("\n");
}
void printBinU32(u32 num) {
    for(int i=0;i<32;i++) {
        printf("%d", (num >> (31 - i)) & 1);
    }
    printf("\n");
}
void printBinU64(u64 num) {
    for(int i=0;i<8;i++) {
        for(int j=0;j<8;j++) {
            printf("%ld", (num >> (56 + j - i * 8)) & 1);
        }  
        printf("\n");
    }
    printf("\n");
}
void printHexU8(u8 num) {
    printf("0x");
    for(int i=0;i<2;i++) {
        // 01001000
        printf("%c", "0123456789abcdef"[(num >> (4 - i * 4)) & 15]);
    }
    printf("\n");
}
void printHexU16(u16 num) {
    printf("0x%04hx\n", num);
}
void printHexU32(u32 num) {
    printf("0x%08x\n", num);
}
void printHexU64(u64 num) {
    printf("0x%016lx\n", num);
}
u64 getBitCount(u64 num) {
    return __builtin_popcountl(num);
}
