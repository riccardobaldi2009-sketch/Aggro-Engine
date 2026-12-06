#pragma once
#include <string>
#include "types.h"
#include "bitboard.h"
struct Board{
    Bitboard pieceBitboards[2][6];
    Bitboard occupancies[3];
    int mailbox[64];
    int side;
    int castle;
    int enpassant;
    void reset();
    void parseFEN(const std::string& fen);
    void setPiece(int sq,int piece);
    void clearPiece(int sq);
    void printBoard() const;
};
struct UndoInfo{
    int capturedPiece;
    int castle;
    int enpassant;
};
void makeMove(Board& board,const Move& m,UndoInfo& undo);
void undoMove(Board& board,const Move& m,const UndoInfo& undo);
bool boardsEqualDebug(const Board& a, const Board& b);