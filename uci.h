#pragma once
#include <string>
#include "board.h"
#include "types.h"
Move parseMoveUCI(Board& board,const std::string& moveStr);
void printMoveUCI(const Move& m);
void uciLoop(Board& board);
