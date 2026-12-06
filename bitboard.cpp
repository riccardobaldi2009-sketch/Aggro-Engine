#include <iostream>
#include "bitboard.h"
void printBitboard(Bitboard bb){
    for(int rank=7;rank>=0;rank--){
        for(int file=0;file<=7;file++){
            int sq = rank * 8 + file;
            if(getBit(bb,static_cast<Square>(sq))){std::cout<<"X ";}else{std::cout<<". ";}
        }
        std::cout<<"\n";
    }
    std::cout<<" a b c d e f g h\n";
}