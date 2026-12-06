#pragma once
#include "board.h"
int evaluate(const Board& board);
int alphaBeta(Board& board,int depth,int alpha,int beta,int ply);
Move searchBestMoveTimed(Board& board,int timeMs);
Move searchBestMove(Board& board,int depth);