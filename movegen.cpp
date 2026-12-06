#include "movegen.h"
#include "attacks.h"
#include <iostream>
bool isSquareAttacked(const Board& board,int sq,int bySide){
    Bitboard pawnAttackers=pawnAttacks[bySide==WHITE ?BLACK:WHITE][sq];
    if(pawnAttackers&board.pieceBitboards[bySide][P])return true;
    if(knightAttacks[sq]&board.pieceBitboards[bySide][N])return true;
    if(kingAttacks[sq]&board.pieceBitboards[bySide][K])return true;
    Bitboard bishopsQueens=board.pieceBitboards[bySide][B]|board.pieceBitboards[bySide][Q];
    if(getBishopAttacks(sq,board.occupancies[BOTH])&bishopsQueens)return true;
    Bitboard rooksQueens=board.pieceBitboards[bySide][R]|board.pieceBitboards[bySide][Q];
    if(getRookAttacks(sq,board.occupancies[BOTH])&rooksQueens)return true;
    return false;
}
void generateMoves(const Board& board,std::vector<Move>& moves){
    moves.clear();
    generatePawnMoves(board,moves);
    generateKnightMoves(board,moves);
    generateSlidingMoves(board,moves);
    generateKingMoves(board,moves);
}
void generateKnightMoves(const Board& board,std::vector<Move>& moves){
    int us=board.side;
    Bitboard ourPieces=board.pieceBitboards[us][N];
    Bitboard ourOccupancy=board.occupancies[us];
    while(ourPieces){
        Square from=popLSB(ourPieces);
        Bitboard targets=knightAttacks[from];
        targets &=~ourOccupancy;
        while(targets){
            Square to=popLSB(targets);
            int flags=0;
            if(getBit(board.occupancies[us==WHITE?BLACK:WHITE],to))flags|=MOVE_CAPTURE;
            moves.push_back({from,to,0,flags});
        }
    }
}
void generateKingMoves(const Board& board,std::vector<Move>& moves){
    int us=board.side;
    Bitboard ourPieces=board.pieceBitboards[us][K];
    Bitboard ourOccupancy=board.occupancies[us];
    while(ourPieces){
        Square from=popLSB(ourPieces);
        Bitboard targets=kingAttacks[from];
        targets &=~ourOccupancy;
        while(targets){
            Square to=popLSB(targets);
            int flags=0;
            if(getBit(board.occupancies[us==WHITE?BLACK:WHITE],to))flags|=MOVE_CAPTURE;
            moves.push_back({from,to,0,flags});
        }
    }
    if(us==WHITE){
        if((board.castle&WK)
        &&!getBit(board.occupancies[BOTH],F1)
        &&!getBit(board.occupancies[BOTH],G1)
        &&!isSquareAttacked(board,E1,BLACK)
        &&!isSquareAttacked(board,F1,BLACK)
        &&!isSquareAttacked(board,G1,BLACK)){
            moves.push_back({E1,G1,0,MOVE_CASTLE});
        }
        if((board.castle&WQ)
        &&!getBit(board.occupancies[BOTH],D1)
        &&!getBit(board.occupancies[BOTH],C1)
        &&!getBit(board.occupancies[BOTH],B1)
        &&!isSquareAttacked(board,E1,BLACK)
        &&!isSquareAttacked(board,D1,BLACK)
        &&!isSquareAttacked(board,C1,BLACK)){
            moves.push_back({E1,C1,0,MOVE_CASTLE});
        }
    }else{
        if((board.castle&BK)
        &&!getBit(board.occupancies[BOTH],F8)
        &&!getBit(board.occupancies[BOTH],G8)
        &&!isSquareAttacked(board,E8,WHITE)
        &&!isSquareAttacked(board,F8,WHITE)
        &&!isSquareAttacked(board,G8,WHITE)){
            moves.push_back({E8,G8,0,MOVE_CASTLE});
        }
        if((board.castle&BQ)
        &&!getBit(board.occupancies[BOTH],D8)
        &&!getBit(board.occupancies[BOTH],C8)
        &&!getBit(board.occupancies[BOTH],B8)
        &&!isSquareAttacked(board,E8,WHITE)
        &&!isSquareAttacked(board,D8,WHITE)
        &&!isSquareAttacked(board,C8,WHITE)){
            moves.push_back({E8,C8,0,MOVE_CASTLE});
        }
    }
}
void generateSlidingMoves(const Board& board,std::vector<Move>& moves){
    int us=board.side;
    int them=(us==WHITE?BLACK:WHITE);
    Bitboard occ=board.occupancies[BOTH];
    Bitboard ourOcc=board.occupancies[us];
    Bitboard bishops=board.pieceBitboards[us][B];
    while(bishops){
        Square from=popLSB(bishops);
        Bitboard targets=getBishopAttacks(from,occ)&~ourOcc;
        while(targets){
            Square to=popLSB(targets);
            int flags=0;
            if(getBit(board.occupancies[them],to))flags|=MOVE_CAPTURE;
            moves.push_back({from,to,0,flags});
        }
    }
    Bitboard rooks=board.pieceBitboards[us][R];
    while(rooks){
        Square from=popLSB(rooks);
        Bitboard targets=getRookAttacks(from,occ)&~ourOcc;
        while(targets){
            Square to=popLSB(targets);
            int flags=0;
            if(getBit(board.occupancies[them],to))flags|=MOVE_CAPTURE;
            moves.push_back({from,to,0,flags});
        }
    }
    Bitboard queens=board.pieceBitboards[us][Q];
    while(queens){
    Square from=popLSB(queens);
    Bitboard targets=(getRookAttacks(from,occ)|getBishopAttacks(from,occ))&~ourOcc;
    while(targets){
        Square to=popLSB(targets);
        int flags=0;
        if(getBit(board.occupancies[them],to))flags|=MOVE_CAPTURE;
        moves.push_back({from,to,0,flags});
        }
    }
}
void generatePawnMoves(const Board& board,std::vector<Move>& moves){
    int us=board.side;
    int them=us==WHITE?BLACK:WHITE;
    int push=us==WHITE?8:-8;
    int dblPush=us==WHITE?16:-16;
    Bitboard startRank=us==WHITE?RANK_2:RANK_7;
    Bitboard promoRank=us==WHITE?RANK_8:RANK_1;
    Bitboard pawns=board.pieceBitboards[us][P];
    while(pawns){
        Square from=popLSB(pawns);
        int to=from+push;
        if((to>=0)&&(to<64)&&!getBit(board.occupancies[BOTH],static_cast<Square>(to))){
            if(getBit(promoRank,static_cast<Square>(to))){
                moves.push_back({from, to, N, MOVE_PROMOTION});
                moves.push_back({from, to, B, MOVE_PROMOTION});
                moves.push_back({from, to, R, MOVE_PROMOTION});
                moves.push_back({from, to, Q, MOVE_PROMOTION});
            }else{
                moves.push_back({from,to,0,0});
                if(getBit(startRank,static_cast<Square>(from))){
                    int to2=from+dblPush;
                    if(!getBit(board.occupancies[BOTH],static_cast<Square>(to2))){
                        moves.push_back({from,to2,0,MOVE_DOUBLE_PAWN});
                    }
                }
            }
        }
        Bitboard attacks=pawnAttacks[us][from];
        while(attacks){
            Square toAtt=popLSB(attacks);
            if(getBit(board.occupancies[them],toAtt)){
                if(getBit(promoRank,toAtt)){
                    moves.push_back({from, toAtt, N, MOVE_PROMOTION|MOVE_CAPTURE});
                    moves.push_back({from, toAtt, B, MOVE_PROMOTION|MOVE_CAPTURE});
                    moves.push_back({from, toAtt, R, MOVE_PROMOTION|MOVE_CAPTURE});
                    moves.push_back({from, toAtt, Q, MOVE_PROMOTION|MOVE_CAPTURE});
                }else{
                    moves.push_back({from,toAtt,0,MOVE_CAPTURE});
                }
            }else if(toAtt==board.enpassant){
                moves.push_back({from,toAtt,0,MOVE_EN_PASSANT|MOVE_CAPTURE});
            }
        }
    }
}
void generateLegalMoves(Board& board,std::vector<Move>& legalMoves){
    std::vector<Move> pseudoMoves;
    generateMoves(board,pseudoMoves);
    legalMoves.clear();
    legalMoves.reserve(pseudoMoves.size());
    int us=board.side;
    for(const Move& m:pseudoMoves){
        UndoInfo undo;
        makeMove(board,m,undo);
        int kingSq=getLSBIndex(board.pieceBitboards[us][K]);
        if(!isSquareAttacked(board,kingSq,board.side)){
            legalMoves.push_back(m);
        }
        undoMove(board,m,undo);
    }
}
void printMove(const Move& m){
    char fromFile = 'a'+(m.from % 8);
    char fromRank = '1'+(m.from / 8);
    char toFile   = 'a'+(m.to % 8);
    char toRank   = '1'+(m.to / 8);
    std::cout << fromFile << fromRank << toFile << toRank;
    if (m.flags & MOVE_PROMOTION) {
        const char promoChars[] = "?NBRQ";
        std::cout << promoChars[m.promotion];
    }
    if (m.flags & MOVE_CAPTURE)std::cout << " (cattura)";
    if (m.flags & MOVE_DOUBLE_PAWN)std::cout << " (doppio)";
    if (m.flags & MOVE_EN_PASSANT)std::cout << " (ep)";
    if (m.flags & MOVE_CASTLE)std::cout << " (arrocco)";
}
