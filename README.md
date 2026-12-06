# Aggro-Engine
A chess engine in C++17 which I'm building to play aggressive so you actually have fun playing against it.

## Features
- Bitboard representation (LERF)
- Magic bitboards for rook/bishop attacks
- Alpha-beta search with move-ordering (MVV-LVA, killer moves, history heuristic)
- Piece-square tables
- Iterative deepening with time managment
- UCI protocol

## Build
All written for g++ in compile.bat

## Usage
Configure chess.exe in any GUI compatible with UCI

## ELO
Around 1600-1800 (estimated against stockfish lvl 0)

## License
MIT
