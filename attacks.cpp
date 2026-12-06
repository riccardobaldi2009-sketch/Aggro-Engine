#include "attacks.h"
#include "bitboard.h"
#include <vector>
#include <iostream>
#include <cstdlib>
Bitboard knightAttacks[64];
Bitboard kingAttacks[64];
Bitboard pawnAttacks[2][64];
Bitboard rookMasks[64];
Bitboard bishopMasks[64];
static const int rookDirs[8]={ 0,-1,0,1,1,0,-1,0};
static const int bishopDirs[8]={1,1,1,-1,-1,1,-1,-1};
int rookShifts[64];  
int bishopShifts[64]; 
Bitboard rookMagics[64];        
Bitboard bishopMagics[64];  
Bitboard rookAttacks[64][4096]; 
Bitboard bishopAttacks[64][512];
static void initKnightAttacks(){
    const int dx[8]={1,2,2,1,-1,-2,-2,-1};
    const int dy[8]={2,1,-1,-2,2,1,-1,-2};
    for(int sq=0;sq<64;sq++){
        int file=sq%8;
        int rank=sq/8;
        Bitboard bb=0;
        for(int i=0;i<8;i++){
            int newFile=file+dx[i];
            int newRank=rank+dy[i];
            if(newFile>=0&&newFile<8&&newRank>=0&&newRank<8){
                int targetSq=newRank*8+newFile;
                bb|=(1ULL<<targetSq);
            }
        }
        knightAttacks[sq]=bb;
    }
}
static void initKingAttacks(){
    const int dx[8]={1,1,1,0,0,-1,-1,-1};
    const int dy[8]={0,1,-1,-1,1,1,0,-1};
    for(int sq=0;sq<64;sq++){
        int file=sq%8;
        int rank=sq/8;
        Bitboard bb=0;
        for(int i=0;i<8;i++){
            int newFile=file+dx[i];
            int newRank=rank+dy[i];
            if(newFile>=0&&newFile<8&&newRank>=0&&newRank<8){
                int targetSq=newRank*8+newFile;
                bb|=(1ULL<<targetSq);
            }
        }
        kingAttacks[sq]=bb;
    }
}
static void initPawnAttacks(){
    for(int sq=0;sq<64;sq++){
        int file=sq%8;
        int rank=sq/8;
        Bitboard whiteBB=0;
        if(file>0&&rank<7){
            whiteBB|=(1ULL<<((rank+1)*8+(file-1)));
        }
        if(file<7&&rank<7){
            whiteBB|=(1ULL<<((rank+1)*8+(file+1)));
        }
        pawnAttacks[WHITE][sq]=whiteBB;
        Bitboard blackBB=0;
        if(file>0&&rank>0){
            blackBB|=(1ULL<<((rank-1)*8+(file-1)));
        }
        if(file<7&&rank>0){
            blackBB|=(1ULL<<((rank-1)*8+(file+1)));
        }
        pawnAttacks[BLACK][sq]=blackBB;
    }
}
static Bitboard getSlidingAttacks(int sq,Bitboard occupancy,const int* dirs,int num_dirs){
    Bitboard attacks=0;
    int file=sq%8;
    int rank=sq/8;
    for(int d=0;d<num_dirs;d++){
        int df=dirs[d*2];
        int dr=dirs[d*2+1];
        int f=file+df;
        int r=rank+dr;
        while(f>=0&&f<8&&r>=0&&r<8){
            int targetSq=r*8+f;
            attacks|=(1ULL<<targetSq);
            if(getBit(occupancy,static_cast<Square>(targetSq)))break;
            f+=df;
            r+=dr;
        }
    }
    return attacks;
}
static Bitboard getRookMask(int sq){
    Bitboard mask=0;
    int file=sq%8;
    int rank=sq/8;
    static const int dirs[8]={0,1,0,-1,1,0,-1,0};
    for(int d=0;d<4;d++){
        int df=dirs[d*2];
        int dr=dirs[d*2+1];
        int f=file+df;
        int r=rank+dr;
        while(f>=0&&f<8&&r>=0&&r<8){
            int targetSq=r*8+f;
            int nextF=f+df;
            int nextR=r+dr;
            bool isEdge=(nextF<0||nextF>=8||nextR<0||nextR>=8);
            if(!isEdge){
                mask|=(1ULL<<targetSq);
            }
            f+=df;
            r+=dr;
        }
    }
    return mask;
}
static Bitboard getBishopMask(int sq){
    Bitboard mask=0;
    int file=sq%8;
    int rank=sq/8;
    static const int dirs[8]={1,1,1,-1,-1,1,-1,-1};
    for(int d=0;d<4;d++){
        int df=dirs[d*2];
        int dr=dirs[d*2+1];
        int f=file+df;
        int r=rank+dr;
        while(f>=0&&f<8&&r>=0&&r<8){
            int targetSq=r*8+f;
            int nextF=f+df;
            int nextR=r+dr;
            bool isEdge=(nextF<0||nextF>=8||nextR<0||nextR>=8);
            if(!isEdge){
                mask|=(1ULL<<targetSq);
            }
            f+=df;
            r+=dr;
        }
    }
    return mask;
}
static Bitboard rngState=0x123456789ABCDEFULL;
static Bitboard rand64(){
    rngState ^= rngState >> 12;
    rngState ^= rngState << 25;
    rngState ^= rngState >> 27;
    return rngState * 0x2545F4914F6CDD1DULL;
}
static Bitboard randomSparse(){
    return rand64()&rand64()&rand64();
}
static Bitboard findMagic(int sq,Bitboard mask,bool isRook){
    int shift=64-countBits(mask);
    int numSubsets=1<<countBits(mask);
    const int* dirs=isRook?rookDirs:bishopDirs;
    std::vector<Bitboard>subsets(numSubsets);
    std::vector<Bitboard>attacks(numSubsets);
    Bitboard s=0;
    int i=0;
    do{
        subsets[i]=s;
        attacks[i]=getSlidingAttacks(sq,s,dirs,4);
        s=(s-mask)&mask;
        i++;
    }while(s!=0);
    for(int attempt=0;attempt<10000000;attempt++){
        Bitboard magic=randomSparse();
        Bitboard table[4096]={0};
        bool ok=true;
        for(int j=0;j<numSubsets;j++){
            int idx=(int)((subsets[j]*magic)>>shift);
            if(table[idx]!=0&&table[idx]!=attacks[j]){ok=false;break;}
            table[idx]=attacks[j];
        }
        if(ok)return magic;
    }
    return 0;
}
static void initRookMasks(){
    for(int sq=0;sq<64;sq++){
        rookMasks[sq]=getRookMask(sq);
        rookShifts[sq]=64-countBits(rookMasks[sq]);
    }
}
static void initBishopMasks(){
    for(int sq=0;sq<64;sq++){
        bishopMasks[sq]=getBishopMask(sq);
        bishopShifts[sq]=64-countBits(bishopMasks[sq]);
    }
}
static void initRookAttacks() {
    for (int sq = 0; sq < 64; sq++) {
        rookMagics[sq] = findMagic(sq, rookMasks[sq], true);
    if (rookMagics[sq] == 0) {
        std::cerr << "ERRORE: findMagic fallita per sq=" << sq << "\n";
        std::abort();
    }
        Bitboard subset = 0;
        do {
            Bitboard attacks = getSlidingAttacks(sq, subset, rookDirs, 4);
            int idx = (int)((subset * rookMagics[sq]) >> rookShifts[sq]);
            rookAttacks[sq][idx] = attacks;
            subset = (subset - rookMasks[sq]) & rookMasks[sq];
        } while (subset != 0);
    }
}
static void initBishopAttacks() {
    for (int sq = 0; sq < 64; sq++) {
        bishopMagics[sq] = findMagic(sq, bishopMasks[sq], false);
        Bitboard subset = 0;
        do {
            Bitboard attacks = getSlidingAttacks(sq, subset, bishopDirs, 4);
            int idx = (int)((subset * bishopMagics[sq]) >> bishopShifts[sq]);
            bishopAttacks[sq][idx] = attacks;
            subset = (subset - bishopMasks[sq]) & bishopMasks[sq];
        } while (subset != 0);
    }
}
Bitboard getRookAttacks_A(int sq, Bitboard occ) {
    return getSlidingAttacks(sq, occ, rookDirs, 4);
}
Bitboard getBishopAttacks_A(int sq, Bitboard occ) {
    return getSlidingAttacks(sq, occ, bishopDirs, 4);
}
Bitboard getQueenAttacks_A(int sq, Bitboard occ) {
    return getSlidingAttacks(sq, occ, rookDirs, 4) |
           getSlidingAttacks(sq, occ, bishopDirs, 4);
}
void initAttacks(){
    initKnightAttacks();
    initKingAttacks();
    initPawnAttacks();
    initRookMasks();
    initBishopMasks();
    initRookAttacks();
    initBishopAttacks();
}