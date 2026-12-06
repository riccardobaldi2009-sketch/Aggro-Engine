#include "perft.h"
#include "movegen.h"
long long perft(Board& board,int depth){
    if(depth==0)return 1;
    std::vector<Move> moves;
    generateLegalMoves(board,moves);
    if(depth==1)return moves.size();
    long long nodes=0;
    for(const Move& m:moves){
        UndoInfo undo;
        makeMove(board,m,undo);
        nodes+=perft(board,depth-1);
        undoMove(board,m,undo);
    }
    return nodes;
}