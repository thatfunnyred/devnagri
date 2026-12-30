#include "frontend/Parser.hpp"

// definition for ParseVarDeclaration, returns AST::VarDeclaration,
// creates a VarDeclaration AST node, follows the structure LET/CONST foo = bar
unique_ptr<AST::VarDeclaration> Parser::ParseVarDeclaration()
{

    // eat the current token and check if it is a const -> **LET** foo = bar
    bool isConstant = eat().tokenType == Lexer::Const;

    // expect an identifier token for the identifier string, throw an error if none found -> LET **foo** = bar
    string identifier = expect(Lexer::Identifier, "Expected an identifier after declaration key word, none found.").value;

    // create a VarDeclaration node
    unique_ptr<AST::VarDeclaration> varDec = make_unique<AST::VarDeclaration>();
    
    // populate the values of VarDeclaration
    varDec->identifier = identifier;
    varDec->isConstant = isConstant;

    // check the current token is '=' 
    if(at().tokenType != Lexer::Equals)
    {
        // CASE: LET/CONST foo

        // check if the var declaration is constant, constants should be assigned
        if(isConstant) 
        {

            // throw an error if not assigned and exit with code SUCCESS
            cerr << "Cannot leave a constant variable undefined.";
            exit(0);
        }

        // return the varDeclaration with no value assigned
        return varDec;
    }

    // eat the '=' -> LET foo **=** bar
    eat();

    // parse the right hand side of the equation -> LET foo = **bar**
    varDec->value = ParseExpression();
    return varDec;
}
