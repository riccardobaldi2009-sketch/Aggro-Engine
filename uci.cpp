#include "uci.h"
#include "movegen.h"
#include "search.h"
#include <vector>
#include <sstream>
#include <iostream>
Move parseMoveUCI(Board& board,const std::string& moveStr){
    if(moveStr.size()<4)return{-1,-1,0,0};
    int from=(moveStr[0]-'a')+(moveStr[1]-'1')*8;
    int to=(moveStr[2]-'a')+(moveStr[3]-'1')*8;
    int promotion=0;
    if(moveStr.size()>=5){
        switch(moveStr[4]){
            case 'n':promotion=N;break;
            case 'b':promotion=B;break;
            case 'r':promotion=R;break;
            case 'q':promotion=Q;break;
        }
    }
    std::vector<Move> moves;
    generateLegalMoves(board,moves);
    for(const Move m:moves){
        if(m.from==from&&m.to==to&&m.promotion==promotion){
        return m;
        }
    }
    return{-1,-1,0,0};
}
static void parsePosition(Board& board,const std::vector<std::string>& tokens){
    if(tokens.size()<2)return;
    int movesIdx=-1;
    for(size_t i=0;i<tokens.size();i++){
        if(tokens[i]=="moves"){
            movesIdx=(int)i;
            break;
        }
    }
    if (tokens[1] == "startpos") {
        board.parseFEN("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1");
    } else if (tokens[1] == "fen") {
        if (tokens.size() < 8) return; 
        std::string fen = tokens[2] + " " + tokens[3] + " " + tokens[4] + " "
                        + tokens[5] + " " + tokens[6] + " " + tokens[7];
        board.parseFEN(fen);
    }
    if (movesIdx != -1) {
        for (size_t i = movesIdx + 1; i < tokens.size(); i++) {
            Move m = parseMoveUCI(board, tokens[i]);
            if (m.from == -1) break;
            UndoInfo undo;
            makeMove(board, m, undo);
        }
    }
}
void printMoveUCI(const Move& m){
    std::cout << char('a' + (m.from % 8)) << char('1' + (m.from / 8))
              << char('a' + (m.to % 8))   << char('1' + (m.to / 8));
    if (m.flags & MOVE_PROMOTION) {
        const char promoChars[] = "?nbrq";
        std::cout << promoChars[m.promotion];
    }
}
static void parseGo(Board& board,const std::string& line){
    int wtime=-1,btime=-1,winc=0,binc=0;
    int depth=-1;
    int movetime=-1;
    std::stringstream ss(line);
    std::string tok;
    while(ss>>tok){
        if(tok=="wtime")ss>>wtime;
        else if(tok=="btime")ss>>btime;
        else if(tok=="winc")ss>>winc;
        else if(tok=="binc")ss>>binc;
        else if(tok=="depth")ss>>depth;
        else if(tok=="movetime")ss>>movetime;
    }
    int timeForMove;
    if(movetime>0)timeForMove=movetime;
    else if(depth>0){
        Move best=searchBestMove(board,depth);
        std::cout<<"bestmove ";
        printMoveUCI(best);
        std::cout<<"\n"<<std::flush;
        return;
    }else if(wtime>0||btime>0){
        int myTime=board.side==WHITE?wtime:btime;
        int myInc=board.side==WHITE?winc:binc;
        timeForMove=(myTime/30)+(myInc/2);
        if(timeForMove<10)timeForMove=10;
    }else{timeForMove=-1;}
    Move best;
    if(timeForMove>0){
        best=searchBestMoveTimed(board,timeForMove);
    }else{
        best=searchBestMove(board,6);
    }
    std::cout << "bestmove ";
    printMoveUCI(best);
    std::cout << "\n" << std::flush;
}
    
void uciLoop(Board& board){
    std::string line;
    while(std::getline(std::cin,line)){
        if(line=="uci"){
            std::cout<<"id name AggroEngine\n";
            std::cout<<"id author Riccardo Baldi\n";
            std::cout<<"uciok\n"<<std::flush;
        }
        else if(line=="isready"){
            std::cout<<"readyok\n"<<std::flush;
        }
        else if(line=="quit"){
            break;
        }
        else if(line.substr(0,8)=="position"){
            std::stringstream ss(line);
            std::vector<std::string> tokens;
            std::string token;
            while(ss>>token){
                tokens.push_back(token);
            }
            parsePosition(board,tokens);
        }
        else if(line.substr(0,2)=="go"){
            parseGo(board,line);
        }
    }
}
