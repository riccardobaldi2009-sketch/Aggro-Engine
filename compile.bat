@echo off
g++ -std=c++17 -O2 -Wall -Wextra main.cpp bitboard.cpp board.cpp attacks.cpp movegen.cpp perft.cpp search.cpp uci.cpp -o chess.exe
if %errorlevel% neq 0 (
    echo.
    echo COMPILAZIONE FALLITA
    pause
    exit /b 1
)
echo Compilazione OK
pause