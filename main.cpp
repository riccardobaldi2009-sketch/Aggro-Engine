#include "board.h"
#include "attacks.h"
#include "uci.h"
int main() {
    initAttacks();
    Board board;
    board.parseFEN("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1");
    uciLoop(board);
    return 0;
}
