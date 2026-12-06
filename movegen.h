#pragma once
#include "board.h"
#include "types.h"
#include <vector>
bool isSquareAttacked(const Board& board,int sq,int bySide);
void generateMoves(const Board& board,std::vector<Move>& moves);
void generatePawnMoves(const Board& board,std::vector<Move>& moves);
void generateKnightMoves(const Board& board,std::vector<Move>& moves);
void generateSlidingMoves(const Board& board,std::vector<Move>& moves);
void generateKingMoves(const Board& board,std::vector<Move>& moves);
void generateLegalMoves(Board& board,std::vector<Move>& legalMoves);
void printMove(const Move& m);

