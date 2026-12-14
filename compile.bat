@echo off

if not exist test mkdir test

g++ -std=c++17 -Iinclude src/main.cpp src/Lexer.cpp src/AST.cpp src/Parser.cpp src/Interpreter.cpp src/Values.cpp src/Environment.cpp -o test/devnagri.exe -lws2_32
if %errorlevel% equ 0 (
    echo --- Build Successful! ---
) else (
    echo --- Build Failed ---
)
pause