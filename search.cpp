#include "search.h"
#include "bitboard.h"
#include "movegen.h"
#include <algorithm>
#include <cstring>
#include <chrono>
#include <vector>
const int PIECE_VALUES[6]={100,320,330,500,900,20000};
const int INF=1000000;
const int MATE=100000;
const int PAWN_PST[64] = {
     0,  0,  0,  0,  0,  0,  0,  0,   // traversa 1
     5, 10, 10,-20,-20, 10, 10,  5,   // traversa 2
     5, -5,-10,  0,  0,-10, -5,  5,   // traversa 3
     0,  0,  0, 20, 20,  0,  0,  0,   // traversa 4
     5,  5, 10, 25, 25, 10,  5,  5,   // traversa 5
    10, 10, 20, 30, 30, 20, 10, 10,   // traversa 6
    50, 50, 50, 50, 50, 50, 50, 50,   // traversa 7 (vicino alla promozione)
     0,  0,  0,  0,  0,  0,  0,  0    // traversa 8
};
const int KNIGHT_PST[64] = {
    -50,-40,-30,-30,-30,-30,-40,-50,   // traversa 1
    -40,-20,  0,  0,  0,  0,-20,-40,   // traversa 2
    -30,  0, 10, 15, 15, 10,  0,-30,   // traversa 3
    -30,  5, 15, 20, 20, 15,  5,-30,   // traversa 4
    -30,  0, 15, 20, 20, 15,  0,-30,   // traversa 5
    -30,  5, 10, 15, 15, 10,  5,-30,   // traversa 6
    -40,-20,  0,  5,  5,  0,-20,-40,   // traversa 7
    -50,-40,-30,-30,-30,-30,-40,-50    // traversa 8
};
const int BISHOP_PST[64] = {
    -20,-10,-10,-10,-10,-10,-10,-20,   // traversa 1
    -10,  0,  0,  0,  0,  0,  0,-10,   // traversa 2
    -10,  0,  5, 10, 10,  5,  0,-10,   // traversa 3
    -10,  5,  5, 10, 10,  5,  5,-10,   // traversa 4
    -10,  0, 10, 10, 10, 10,  0,-10,   // traversa 5
    -10, 10, 10, 10, 10, 10, 10,-10,   // traversa 6
    -10,  5,  0,  0,  0,  0,  5,-10,   // traversa 7
    -20,-10,-10,-10,-10,-10,-10,-20    // traversa 8
};
const int ROOK_PST[64] = {
      0,  0,  0,  0,  0,  0,  0,  0,   // traversa 1
      5, 10, 10, 10, 10, 10, 10,  5,   // traversa 2
     -5,  0,  0,  0,  0,  0,  0, -5,   // traversa 3
     -5,  0,  0,  0,  0,  0,  0, -5,   // traversa 4
     -5,  0,  0,  0,  0,  0,  0, -5,   // traversa 5
     -5,  0,  0,  0,  0,  0,  0, -5,   // traversa 6
     -5,  0,  0,  0,  0,  0,  0, -5,   // traversa 7
      0,  0,  0,  5,  5,  0,  0,  0    // traversa 8
};
const int QUEEN_PST[64] = {
    -20,-10,-10, -5, -5,-10,-10,-20,   // traversa 1
    -10,  0,  0,  0,  0,  0,  0,-10,   // traversa 2
    -10,  0,  5,  5,  5,  5,  0,-10,   // traversa 3
     -5,  0,  5,  5,  5,  5,  0, -5,   // traversa 4
     -5,  0,  5,  5,  5,  5,  0, -5,   // traversa 5
    -10,  5,  5,  5,  5,  5,  0,-10,   // traversa 6
    -10,  0,  5,  0,  0,  0,  0,-10,   // traversa 7
    -20,-10,-10, -5, -5,-10,-10,-20    // traversa 8
};
const int KING_PST[64] = {
     20, 30, 10,  0,  0, 10, 30, 20,   // traversa 1 (bonus: re in basso, arroccato)
     20, 20,  0,  0,  0,  0, 20, 20,   // traversa 2 (bonus)
    -10,-20,-20,-20,-20,-20,-20,-10,   // traversa 3
    -20,-30,-30,-40,-40,-30,-30,-20,   // traversa 4
    -30,-40,-40,-50,-50,-40,-40,-30,   // traversa 5
    -30,-40,-40,-50,-50,-40,-40,-30,   // traversa 6
    -30,-40,-40,-50,-50,-40,-40,-30,   // traversa 7
    -30,-40,-40,-50,-50,-40,-40,-30    // traversa 8 (penalità: re esposto)
};
const int* PST[6]={PAWN_PST,KNIGHT_PST,BISHOP_PST,ROOK_PST,QUEEN_PST,KING_PST};
static int history[64][64]={0};
static Move killerMoves[64][2];
static bool stopSearch=false;
static long long nodeCount=0;
static std::chrono::steady_clock::time_point searchStart;
static int searchTimeLimit=0;
static bool tempoScaduto(){
    auto now=std::chrono::steady_clock::now();
    auto elapsed=std::chrono::duration_cast<std::chrono::milliseconds>(now-searchStart).count();
    return elapsed>=searchTimeLimit;
}
int evaluate(const Board& board){
    int score=0;
    for(int t=0;t<6;t++){
        Bitboard bb=board.pieceBitboards[WHITE][t];
        while(bb){
            Square sq=popLSB(bb);
            score+=PIECE_VALUES[t];
            score+=PST[t][sq];
        }
    }
    for(int t=0;t<6;t++){
        Bitboard bb=board.pieceBitboards[BLACK][t];
        while(bb){
            Square sq=popLSB(bb);
            score-=PIECE_VALUES[t];
            score-=PST[t][sq^56];
        }
    }
    return (board.side == WHITE) ? score : -score;
}
static int moveScore(const Move& m,const Board& board,int ply){
    int score=0;
    if(m.flags&MOVE_CAPTURE){
        int victim=board.mailbox[m.to];
        int attacker=board.mailbox[m.from];
        score+=10000+10*PIECE_VALUES[victim%6]-PIECE_VALUES[attacker%6];//funziona per miracolo anche per l'enpassant
    }                                                                   //perché NO_PIECE=12
    if(m.flags&MOVE_PROMOTION)score+=5000;
    if(m==killerMoves[ply][0]||m==killerMoves[ply][1])score+=4000;
    score+=std::min(history[m.from][m.to],3000);
    return score;
}
static int quiescence(Board& board,int alpha,int beta,int ply){
    if(stopSearch)return 0;
    if((nodeCount & 1023)==0&&tempoScaduto()){
        stopSearch=true;
        return 0;
    }
    nodeCount++;
    int standPat=evaluate(board);
    if(standPat>=beta)return beta;
    if(standPat>alpha)alpha=standPat;
    std::vector<Move> moves;
    generateLegalMoves(board,moves);
    std::vector<std::pair<int,Move>> scoredMoves;
    scoredMoves.reserve(moves.size());
    for(const Move& m:moves){
        if(m.flags&(MOVE_CAPTURE|MOVE_PROMOTION)){
            scoredMoves.push_back({moveScore(m,board,ply),m});
        }
    }
    std::sort(scoredMoves.begin(),scoredMoves.end(),[](const auto& a,const auto& b){return a.first>b.first;});
    for(const auto& [sc,m]:scoredMoves){
        UndoInfo undo;
        makeMove(board,m,undo);
        int score=-quiescence(board,-beta,-alpha,ply+1);
        undoMove(board,m,undo);
        if(score>=beta)return beta;
        if(score>alpha)alpha=score;
    }
    return alpha;
}
int alphaBeta(Board& board,int depth,int alpha,int beta,int ply){
    if(stopSearch)return 0;
    if((nodeCount & 1023)==0&&tempoScaduto()){
        stopSearch=true;
        return 0;
    }
    nodeCount++;
    if(depth==0)return quiescence(board,alpha,beta,ply);
    std::vector<Move> moves;
    generateLegalMoves(board,moves);
    if(moves.empty()){
        int kingSq=getLSBIndex(board.pieceBitboards[board.side][K]);
        if(isSquareAttacked(board,kingSq,board.side==WHITE?BLACK:WHITE))return -MATE;
        return 0;
    }
    std::vector<std::pair<int,Move>> scoredMoves;
    scoredMoves.reserve(moves.size());
    for(const Move& m:moves){
        scoredMoves.push_back({moveScore(m,board,ply),m});
    }
    std::sort(scoredMoves.begin(),scoredMoves.end(),[](const auto& a,const auto& b){return a.first>b.first;});
    for(const auto& [sc,m]:scoredMoves){
        if(stopSearch)return 0;
        UndoInfo undo;
        makeMove(board,m,undo);
        int kingSq=getLSBIndex(board.pieceBitboards[board.side][K]);
        int attacker=(board.side==WHITE)?BLACK:WHITE;
        bool givesCheck=isSquareAttacked(board,kingSq,attacker);
        int newDepth=givesCheck?depth:depth-1;
        int score=-alphaBeta(board,newDepth,-beta,-alpha,ply+1);
        undoMove(board,m,undo);
        if(score>=beta){
            if(!(m.flags&MOVE_CAPTURE)){
                if(!(killerMoves[ply][0]==m)){
                    killerMoves[ply][1]=killerMoves[ply][0];
                    killerMoves[ply][0]=m;
                }
                history[m.from][m.to]+=depth*depth;
            }
            return beta;
        }
        if(score>alpha)alpha=score;
    }
    return alpha;
}
static Move searchBestMoveAtDepth(Board& board,int depth){
    for(int i=0;i<64;i++){
        killerMoves[i][0]={-1,-1,0,0};
        killerMoves[i][1]={-1,-1,0,0};
    }
    memset(history,0,sizeof(history));
    std::vector<Move> moves;
    generateLegalMoves(board,moves);
    std::vector<std::pair<int,Move>> scoredMoves;
    scoredMoves.reserve(moves.size());
    for(const Move& m:moves){
        scoredMoves.push_back({moveScore(m,board,0),m});
    }
    std::sort(scoredMoves.begin(),scoredMoves.end(),[](const auto& a,const auto& b){return a.first>b.first;});
    Move bestMove=scoredMoves[0].second;
    int bestScore=-INF;
    int alpha=-INF;
    int beta=INF;
    for(const auto& [sc,m]:scoredMoves){
        if(stopSearch)break;
        UndoInfo undo;
        makeMove(board,m,undo);
        int score=-alphaBeta(board,depth-1,-beta,-alpha,1);
        undoMove(board,m,undo);
        if(score>bestScore){
            bestScore=score;
            bestMove=m;
        }
        if(score>alpha)alpha=score;
    }
    return bestMove; 
}
Move searchBestMoveTimed(Board& board,int timeMs){
    searchStart=std::chrono::steady_clock::now();
    searchTimeLimit=timeMs;
    stopSearch=false;
    nodeCount=0;
    for(int i=0;i<64;i++){
        killerMoves[i][0]={-1,-1,0,0};
        killerMoves[i][1]={-1,-1,0,0};
    }
    memset(history,0,sizeof(history));
    std::vector<Move> moves;
    generateLegalMoves(board,moves);
    if(moves.empty())return {-1,-1,0,0};
    Move bestMove=moves[0];
    for(int depth=1;depth<=64;depth++){
        Move currentBest=searchBestMoveAtDepth(board,depth);
        if(stopSearch)break;
        bestMove=currentBest;
        if(tempoScaduto())break;
    }
    return bestMove;
}
Move searchBestMove(Board& board,int depth){
    searchStart=std::chrono::steady_clock::now();
    searchTimeLimit=1000000;
    stopSearch=false;
    nodeCount=0;
    memset(history,0,sizeof(history));
    for(int i=0;i<64;i++){
        killerMoves[i][0]={-1,-1,0,0};
        killerMoves[i][1]={-1,-1,0,0};
    }
    return searchBestMoveAtDepth(board,depth);
}