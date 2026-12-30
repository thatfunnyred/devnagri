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
src/frontend/AST/Literals/NumericLiteral.cpp ^
src/frontend/AST/Literals/StringLiteral.cpp ^
src/frontend/AST/Literals/ObjectLiteral.cpp ^
src/frontend/AST/Expressions/AssignmentExpression.cpp ^
src/frontend/AST/Expressions/Identifier.cpp ^
src/frontend/AST/Expressions/BinaryExpression.cpp ^
src/frontend/AST/Expressions/BinaryComparison.cpp ^
src/frontend/AST/Expressions/CallExpression.cpp ^
src/frontend/AST/Expressions/MemberExpression.cpp ^
src/frontend/AST/Expressions/Property.cpp ^
src/frontend/Parser.cpp ^
src/frontend/Parser/Statements/ParseStatement.cpp ^
src/frontend/Parser/Statements/ParseVarDeclaration.cpp ^
src/frontend/Parser/Statements/ParseFnDeclaration.cpp ^
src/frontend/Parser/Statements/ParseIfStatement.cpp ^
src/frontend/Parser/Statements/ParseWhileStatement.cpp ^
src/frontend/Parser/Statements/ParseForStatement.cpp ^
src/frontend/Parser/Expressions/ParseExpression.cpp ^
src/frontend/Parser/Expressions/ParseAssignmentExpression.cpp ^
src/frontend/Parser/Expressions/ParseBinaryComparison.cpp ^
src/frontend/Parser/Expressions/ParseObjectExpression.cpp ^
src/frontend/Parser/Expressions/ParsePrimaryExpression.cpp ^
src/frontend/Parser/Expressions/ParseAdditiveExpression.cpp ^
src/frontend/Parser/Expressions/ParseMultiplicativeExpression.cpp ^
src/frontend/Parser/Expressions/ParseCallMemberExpression.cpp ^
src/frontend/Parser/Expressions/ParseCallExpression.cpp ^
src/frontend/Parser/Expressions/ParseMemberExpression.cpp ^
src/frontend/Parser/Miscellaneous/ParseArgs.cpp ^
src/frontend/Parser/ProduceAST.cpp ^
src/runtime/Interpreter.cpp ^
src/runtime/Values.cpp ^
src/runtime/Environment.cpp ^
src/runtime/native/functions/NativeFunctions.cpp ^
src/utils/Logger.cpp ^
-o test/devnagri.exe -lws2_32

if %errorlevel% equ 0 (
    echo --- Build Successful! ---
) else (
    echo --- Build Failed ---
)

pause
