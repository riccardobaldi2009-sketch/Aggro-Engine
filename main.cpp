#include "board.h"
#include "attacks.h"
#include "uci.h"
#include <iostream>
int main() {
    std::cout << "1. Avvio\n" << std::flush;
    initAttacks();
    std::cout << "2. initAttacks completato\n" << std::flush;
    Board board;
    board.parseFEN("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1");
    std::cout << "3. parseFEN completato\n" << std::flush;
    uciLoop(board);
    std::cout << "4. uciLoop terminato\n" << std::flush;
    return 0;
}
