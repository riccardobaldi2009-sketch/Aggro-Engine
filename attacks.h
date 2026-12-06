#pragma once
#include "types.h"
extern Bitboard knightAttacks[64];
extern Bitboard kingAttacks[64];
extern Bitboard pawnAttacks[2][64];
extern Bitboard rookMasks[64];
extern Bitboard bishopMasks[64];
extern Bitboard rookMagics[64];
extern Bitboard bishopMagics[64];
extern int rookShifts[64];
extern int bishopShifts[64];
extern Bitboard rookAttacks[64][4096];
extern Bitboard bishopAttacks[64][512];
Bitboard getRookAttacks_A(int sq, Bitboard occ);
Bitboard getBishopAttacks_A(int sq, Bitboard occ);
Bitboard getQueenAttacks_A(int sq, Bitboard occ);
inline Bitboard getRookAttacks(int sq, Bitboard occ) {
    return rookAttacks[sq][((occ & rookMasks[sq]) * rookMagics[sq]) >> rookShifts[sq]];
}
inline Bitboard getBishopAttacks(int sq, Bitboard occ) {
    return bishopAttacks[sq][((occ & bishopMasks[sq]) * bishopMagics[sq]) >> bishopShifts[sq]];
}
void initAttacks();
