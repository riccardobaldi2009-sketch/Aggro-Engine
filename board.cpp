#include <iostream>
#include <sstream>
#include "board.h"
void Board::reset(){
    for(int c=0;c<2;c++){
        for(int t=0;t<6;t++){
           pieceBitboards[c][t]=0ULL;
        }
    }
    for(int o=0;o<3;o++){
        occupancies[o]=0ULL;
    }
    for(int sq=0;sq<64;sq++){
        mailbox[sq]=NO_PIECE;
    }
    side=WHITE;
    castle=0;
    enpassant=NO_SQUARE;
}
void Board::printBoard() const{
    const char pieceChars[]="PNBRQKpnbrqk.";
    std::cout<<"\n";
    for(int rank=7;rank>=0;rank--){
        std::cout<<rank+1<<"  ";
        for(int file=0;file<8;file++){
            int sq = rank*8 +file;
            int piece=mailbox[sq];
            std::cout<<pieceChars[piece]<<" ";
        }
        std::cout<<"\n";
    }
    std::cout<<"   a b c d e f g h\n\n";
    std::cout<<"Side to move: "<<(side==WHITE ? "White\n":"Black\n");
    std::cout<<"En Passant: ";
    if(enpassant==NO_SQUARE){
        std::cout<<"Not possible\n";
    }else{
        char fileChar='a'+(enpassant%8);
        char rankChar='1'+(enpassant/8);
        std::cout<<fileChar<<rankChar<<"\n";
    }
    std::cout<<"Castling: ";
    std::string castlingStr;
    if (castle & WK)castlingStr+='K';
    if (castle & WQ)castlingStr+='Q';
    if (castle & BK)castlingStr+='k';
    if (castle & BQ)castlingStr+='q';
    if (castlingStr.empty())castlingStr="Not possible\n";
    std::cout<<castlingStr<<"\n";
}
void Board::setPiece(int sq,int piece){
    mailbox[sq]=piece;
    int color=piece/6;
    int type=piece%6;
    pieceBitboards[color][type]|=(1ULL<<sq);
    occupancies[color]|=(1ULL<<sq);
    occupancies[BOTH]|=(1ULL<<sq);
}
void Board::clearPiece(int sq){
    int piece=mailbox[sq];
    if(piece==NO_PIECE)return;
    int color=piece/6;
    int type=piece%6;
    pieceBitboards[color][type]&=~(1ULL<<sq);
    occupancies[color]&=~(1ULL<<sq);
    occupancies[BOTH]&=~(1ULL<<sq);
    mailbox[sq]=NO_PIECE;
}
static int mapCharToPiece(char c){
    switch(c){
        case 'P': return P;
        case 'N': return N;
        case 'B': return B;
        case 'R': return R;
        case 'Q': return Q;
        case 'K': return K;
        case 'p': return p;
        case 'n': return n;
        case 'b': return b;
        case 'r': return r;
        case 'q': return q;
        case 'k': return k;
        default:  return NO_PIECE;
    }
}
void Board::parseFEN(const std::string& fen){
    reset();
    std::stringstream ss(fen);
    std::string piecesPart,sidePart,castlePart,epPart,halfmovePart,fullmovePart;
    ss>>piecesPart>>sidePart>>castlePart>>epPart>>halfmovePart>>fullmovePart;
    int rank_fen=0;
    int file=0;
    for(char c:piecesPart){
        if(c=='/'){
            rank_fen++;file=0;
        }else if(c=='1'||c=='2'||c=='3'||c=='4'||c=='5'||c=='6'||c=='7'||c=='8'){
            file+=(c-'0');
        }else{
            int piece=mapCharToPiece(c);
            if(piece!=NO_PIECE){
                int sq=(7-rank_fen)*8+file;
                setPiece(sq,piece);
                file++;
            }
        }
    }
    if(sidePart=="w")side=WHITE;
    else if(sidePart=="b")side=BLACK;
    for (char c : castlePart) {
        if (c == 'K')      castle |= WK;
        else if (c == 'Q') castle |= WQ;
        else if (c == 'k') castle |= BK;
        else if (c == 'q') castle |= BQ;
    }
    if (epPart == "-") {
        enpassant = NO_SQUARE;
    } else {
        int fileEp = epPart[0] - 'a';
        int rankEp = epPart[1] - '1';
        enpassant = rankEp * 8 + fileEp;
    }
}
void makeMove(Board& board,const Move& m,UndoInfo& undo){
    undo.capturedPiece=board.mailbox[m.to];
    undo.castle=board.castle;
    undo.enpassant=board.enpassant;
    int piece=board.mailbox[m.from];
    int push=board.side==WHITE?8:-8;
    if(m.flags&MOVE_EN_PASSANT){
        int capturedSq=m.to-push;
        undo.capturedPiece=board.mailbox[capturedSq];
    }else{
        undo.capturedPiece=board.mailbox[m.to];
    }
    board.clearPiece(m.from);
    if(m.flags&MOVE_CASTLE){
        if(m.to==G1){
            board.clearPiece(H1);
            board.setPiece(F1,R);
        }else if(m.to==C1){
            board.clearPiece(A1);
            board.setPiece(D1,R);
        }else if(m.to==G8){
            board.clearPiece(H8);
            board.setPiece(F8,r);
        }else if(m.to==C8){
            board.clearPiece(A8);
            board.setPiece(D8,r);
        }}
    if(m.flags&MOVE_EN_PASSANT){
        int capturedSq=m.to-push;
        board.clearPiece(capturedSq);
    }else if(undo.capturedPiece!=NO_PIECE){
        board.clearPiece(m.to);
    }
    if(m.flags&MOVE_PROMOTION){
        int promoPiece=board.side==WHITE?m.promotion:m.promotion+6;
        board.setPiece(m.to,promoPiece);   
    }else{
        board.setPiece(m.to,piece);
    }
    if(m.flags&MOVE_DOUBLE_PAWN){
        board.enpassant=m.from+push;
    }else{
        board.enpassant=NO_SQUARE;
    }
    if(m.from==E1||m.to==E1)board.castle&=~(WK|WQ);
    if(m.from==E8||m.to==E8)board.castle&=~(BK|BQ);
    if(m.from==A1||m.to==A1)board.castle&=~WQ;
    if(m.from==A8||m.to==A8)board.castle&=~BQ;
    if(m.from==H1||m.to==H1)board.castle&=~WK;
    if(m.from==H8||m.to==H8)board.castle&=~BK;
    board.side=board.side==WHITE?BLACK:WHITE;
}
void undoMove(Board& board,const Move& m,const UndoInfo& undo){
    board.side=board.side==WHITE?BLACK:WHITE;
    int piece=board.mailbox[m.to];
    board.clearPiece(m.to);
    if(m.flags&MOVE_CASTLE){
        if(m.to==G1){
            board.clearPiece(F1);
            board.setPiece(H1,R);
        }else if(m.to==C1){
            board.clearPiece(D1);
            board.setPiece(A1,R);
        }else if(m.to==G8){
            board.clearPiece(F8);
            board.setPiece(H8,r);
        }else if(m.to==C8){
            board.clearPiece(D8);
            board.setPiece(A8,r);
        }
    }
    if(m.flags&MOVE_PROMOTION){
        int pawnPiece=board.side==WHITE?P:p;
        board.setPiece(m.from,pawnPiece);
    }else{
        board.setPiece(m.from,piece);
    }
    if(undo.capturedPiece!=NO_PIECE){
        if(m.flags&MOVE_EN_PASSANT){
            int push=board.side==WHITE?8:-8;
            int capturedSq=m.to-push;
            board.setPiece(capturedSq,undo.capturedPiece);
        }else{
            board.setPiece(m.to,undo.capturedPiece);
        }
    }
    board.castle=undo.castle;
    board.enpassant=undo.enpassant;
}
bool boardsEqualDebug(const Board& a, const Board& b) {
    bool ok=true;
    for(int c=0; c<2;c++){
        for(int t=0;t<6;t++) {
            if (a.pieceBitboards[c][t] != b.pieceBitboards[c][t]) {
                std::cout<<"DIFF pieceBitboards["<<c<<"]["<<t<<"]: "
                          << std::hex << a.pieceBitboards[c][t] << " vs "
                          << b.pieceBitboards[c][t] << std::dec << "\n";
                ok = false;
            }
        }
    }
    for(int i=0;i<3;i++){
        if (a.occupancies[i] != b.occupancies[i]) {
            std::cout << "DIFF occupancies[" << i << "]: "
                      << std::hex << a.occupancies[i] << " vs "
                      << b.occupancies[i] << std::dec << "\n";
            ok = false;
        }
    }
    for (int sq = 0; sq < 64; sq++) {
        if (a.mailbox[sq] != b.mailbox[sq]) {
            std::cout << "DIFF mailbox[" << sq << "]: "
                      << a.mailbox[sq] << " vs " << b.mailbox[sq] << "\n";
            ok = false;
        }
    }
    if (a.side != b.side) {
        std::cout << "DIFF side: " << a.side << " vs " << b.side << "\n";
        ok = false;
    }
    if (a.castle != b.castle) {
        std::cout << "DIFF castle: " << a.castle << " vs " << b.castle << "\n";
        ok = false;
    }
    if (a.enpassant != b.enpassant) {
        std::cout << "DIFF enpassant: " << a.enpassant << " vs " << b.enpassant << "\n";
        ok = false;
    }
    std::cout<<"DBG avvenuto"<<std::endl;
    return ok;
}