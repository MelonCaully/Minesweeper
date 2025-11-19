@echo off
setlocal

rmdir /s /q build
mkdir build
cd build

cmake ..

msbuild Minesweeper.sln

cd Debug
Minesweeper.exe

endlocal