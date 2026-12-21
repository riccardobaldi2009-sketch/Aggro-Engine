#include <iostream>
#include "board.h"
#include "attacks.h"
#include "uci.h"
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    initAttacks();
    Board board;
    board.parseFEN("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1");
    uciLoop(board);
    return 0;
}
