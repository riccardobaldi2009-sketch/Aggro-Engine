#pragma once
#include <cstdint>
using Bitboard = uint64_t;
enum Color{WHITE,BLACK,BOTH};
enum Piece{P,N,B,R,Q,K,p,n,b,r,q,k,NO_PIECE};
constexpr int NUM_PIECES = 12;
enum Square{
    A1,B1,C1,D1,E1,F1,G1,H1,
    A2,B2,C2,D2,E2,F2,G2,H2,
    A3,B3,C3,D3,E3,F3,G3,H3,
    A4,B4,C4,D4,E4,F4,G4,H4,
    A5,B5,C5,D5,E5,F5,G5,H5,
    A6,B6,C6,D6,E6,F6,G6,H6,
    A7,B7,C7,D7,E7,F7,G7,H7,
    A8,B8,C8,D8,E8,F8,G8,H8,
    NUM_SQUARES,NO_SQUARE
};
enum Castling{WK=1,WQ,BK=4,BQ=8};
enum Direction{NORTH=8,SOUTH=-8,EAST=1,WEST=-1};
struct Move{
    int from;
    int to;
    int promotion;
    int flags;
};
constexpr int MOVE_CAPTURE=1;
constexpr int MOVE_DOUBLE_PAWN=2;
constexpr int MOVE_EN_PASSANT=4;
constexpr int MOVE_CASTLE=8;
constexpr int MOVE_PROMOTION=16;
inline bool operator==(const Move& a,const Move& b){
    return a.from==b.from&&a.to==b.to&&a.promotion==b.promotion;
}
