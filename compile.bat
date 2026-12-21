@echo off

if not exist test mkdir test

g++ -std=c++17 -static -static-libgcc -static-libstdc++ -Iinclude src/main.cpp src/frontend/Lexer.cpp src/frontend/AST.cpp src/frontend/Parser.cpp src/runtime/Interpreter.cpp src/runtime/Values.cpp src/runtime/Environment.cpp src/runtime/native/functions/NativeFunctions.cpp -o test/devnagri.exe -lws2_32
if %errorlevel% equ 0 (
    echo --- Build Successful! ---
) else (
    echo --- Build Failed ---
)
pause