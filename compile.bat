@echo off

if not exist test mkdir test

g++ -std=c++17 -static -static-libgcc -static-libstdc++ -Iinclude ^
src/main.cpp ^
src/frontend/Lexer.cpp ^
src/frontend/AST.cpp ^
src/frontend/AST/Statements/Program.cpp ^
src/frontend/AST/Statements/VarDeclaration.cpp ^
src/frontend/AST/Statements/FnDeclaration.cpp ^
src/frontend/AST/Statements/IfStatement.cpp ^
src/frontend/AST/Statements/ForStatement.cpp ^
src/frontend/AST/Statements/WhileStatement.cpp ^
src/frontend/AST/NumericLiteral.cpp ^
src/frontend/AST/StringLiteral.cpp ^
src/frontend/AST/AssignmentExpression.cpp ^
src/frontend/AST/Identifier.cpp ^
src/frontend/AST/BinaryExpression.cpp ^
src/frontend/AST/BinaryComparison.cpp ^
src/frontend/AST/CallExpression.cpp ^
src/frontend/AST/MemberExpression.cpp ^
src/frontend/AST/Property.cpp ^
src/frontend/AST/ObjectLiteral.cpp ^
src/frontend/Parser.cpp ^
src/runtime/Interpreter.cpp ^
src/runtime/Values.cpp ^
src/runtime/Environment.cpp ^
src/runtime/native/functions/NativeFunctions.cpp ^
-o test/devnagri.exe -lws2_32

if %errorlevel% equ 0 (
    echo --- Build Successful! ---
) else (
    echo --- Build Failed ---
)

pause
