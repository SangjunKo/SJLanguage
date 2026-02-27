#pragma once

#include "common.h"
#include "token.h"
#include "node.h"

struct Parser{
    public:
        Parser();
        void parsing();
    private:
        Token* lookahead;
        //parsing method
        Node* stmtListParsing();
        Node* stmtParsing();
        Node* assignmentStmtParsing();
        Node* declarationStmtParsing();
        Node* ifStmtParsing();
        Node* returnStmtParsing();
        Node* blockStmtParsing();

        Node* declarationRestParsing();
        Node* variableDeclarationParsing();
        Node* functionDeclarationParsing();
        Node* parameterListParsing();
        Node* parameterParsing();
        Node* elseStmtParsing();
        
        Node* exprParsing();
        Node* fifthExprParsing();
        Node* fourthExprParsing();
        Node* thirdExprParsing();
        Node* secondExprParsing();
        Node* firstExprParsing();
        Node* zeroExprParsing();
        
        Node* valueParsing();
        Node* idValueParsing();
        Node* functionValueParsing();
        Node* argumentListParsing();
        Node* argumentParsing();
};