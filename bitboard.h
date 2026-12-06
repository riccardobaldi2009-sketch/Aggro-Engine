#pragma once
#include "types.h"
constexpr Bitboard FILE_A = 0x0101010101010101ULL;
constexpr Bitboard FILE_B = FILE_A<<1;
constexpr Bitboard FILE_C = FILE_A<<2;
constexpr Bitboard FILE_D = FILE_A<<3;
constexpr Bitboard FILE_E = FILE_A<<4;
constexpr Bitboard FILE_F = FILE_A<<5;
constexpr Bitboard FILE_G = FILE_A<<6;
constexpr Bitboard FILE_H = FILE_A<<7;
constexpr Bitboard NOT_FILE_A = ~FILE_A;
constexpr Bitboard NOT_FILE_H = ~FILE_H;
constexpr Bitboard FILE_AB = FILE_A|FILE_B;
constexpr Bitboard FILE_GH = FILE_G|FILE_H;
constexpr Bitboard NOT_FILE_AB = ~FILE_AB;
constexpr Bitboard NOT_FILE_GH = ~FILE_GH;
constexpr Bitboard RANK_1 = 0xFFULL;
constexpr Bitboard RANK_2 = RANK_1<<8;
constexpr Bitboard RANK_3 = RANK_1<<16;
constexpr Bitboard RANK_4 = RANK_1<<24;
constexpr Bitboard RANK_5 = RANK_1<<32;
constexpr Bitboard RANK_6 = RANK_1<<40;
constexpr Bitboard RANK_7 = RANK_1<<48;
constexpr Bitboard RANK_8 = RANK_1<<56;
inline bool getBit(Bitboard bb,Square sq){return (bb & (1ULL<<sq))!=0;}
inline void setBit(Bitboard& bb,Square sq){bb|=(1ULL<<sq);}
inline void popBit(Bitboard& bb,Square sq){bb&=~(1ULL<<sq);}
inline int countBits(Bitboard bb){return __builtin_popcountll(bb);}
inline Square getLSBIndex(Bitboard bb){return static_cast<Square>(__builtin_ctzll(bb));}
inline Square popLSB(Bitboard& bb){Square sq=getLSBIndex(bb);bb&=bb-1;return sq;}
void printBitboard(Bitboard bb);



