@echo off
echo Building Phyl Chess Engine...
g++ phyl.cpp board.cpp init.cpp data.cpp movegen.cpp makemove.cpp evaluate.cpp tt.cpp search.cpp uci.cpp -O2 -o phyl.exe
echo Build complete.
pause
