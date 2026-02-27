#include <iostream>
#include "parser.h"
#include "debugger.h"

extern std::vector<Token> tokens;
extern Node* rootAST;
extern std::vector<Node> nodePool;
extern int nodeIdx;
extern Debugger debugger;

static bool stmtFIRST(TokenType);
static bool exprFIRST(TokenType);
static bool isTypeToken(TokenType);

Parser::Parser() : lookahead(&tokens[1]) {};

void Parser::parsing() {
    rootAST = stmtListParsing();
    //Last
    lookahead++;
    if (lookahead->type != TOKEN_END) {
        std::cerr << "The file failed to parse all code. There may be some expression which is not statement.";
        exit(1);
    }
}

Node* Parser::stmtListParsing() {
    Node* newNode = &nodePool[nodeIdx++];
    newNode->token.type = TOKEN_STMTLIST;
    if (lookahead->type == TOKEN_END || lookahead->type == TOKEN_RIGHT_BRACE) {
        lookahead--;
        return newNode;
    } else if (stmtFIRST(lookahead->type)) {
        newNode->bridge(stmtParsing());
        lookahead++;
        newNode->bridge(stmtListParsing());
        return newNode;
    } else {
        std::cerr << "There are some expression which is not statement. (1)";
        exit(1);
    }
}

Node* Parser::stmtParsing() {
    if (lookahead->type == TOKEN_IDENTIFIER) {
        return assignmentStmtParsing();
    } else if (isTypeToken(lookahead->type)) {
        return declarationStmtParsing();
    } else if (lookahead->type == TOKEN_IF) {
        return ifStmtParsing();
    } else if (lookahead->type == TOKEN_RETURN) {
        return returnStmtParsing();
    } else if (lookahead->type == TOKEN_LEFT_BRACE) {
        return blockStmtParsing();
    } else {
        std::cerr << "There are some expression which is not statement. (2)";
        exit(1);
    }
}

Node* Parser::assignmentStmtParsing() {
    Node* rootNode = &nodePool[nodeIdx++];
    Node* leftNode = &nodePool[nodeIdx++];
    Node* rightNode = &nodePool[nodeIdx++];
    if (lookahead->type == TOKEN_IDENTIFIER) {
        leftNode->token = *lookahead;
        lookahead++;
        if (lookahead->type == TOKEN_ASSIGNMENT) {
            rootNode->token = *lookahead;
            lookahead++;
            if (exprFIRST(lookahead->type)) {
                rightNode = exprParsing();
                lookahead++;
                if (lookahead->type == TOKEN_SEMICOLON) {
                    rootNode->bridge(leftNode);
                    rootNode->bridge(rightNode);
                    return rootNode;
                } else {
                    std::cerr << "Assignment statement should have ';'";
                    exit(1);
                }
            } else {
                std::cerr << "Assignment statement should have expr";
                exit(1);
            }
        } else {
            std::cerr << "Assignment statement should have '='";
            exit(1);
        }
    } else {
        std::cerr << "Assignment statement should have id";
        exit(1);
    }
}

Node* Parser::declarationStmtParsing() {
    Node* rootNode = &nodePool[nodeIdx++];
    Node* firstNode = &nodePool[nodeIdx++];
    Node* secondNode = &nodePool[nodeIdx++];
    Node* thirdNode = &nodePool[nodeIdx++];
    if (isTypeToken(lookahead->type)) {
        firstNode->token = *lookahead;
        lookahead++;
        if (lookahead->type == TOKEN_IDENTIFIER) {
            secondNode->token = *lookahead;
            lookahead++;
            thirdNode = declarationRestParsing();
            rootNode->bridge(firstNode);
            rootNode->bridge(secondNode);
            rootNode->bridge(thirdNode);
            return rootNode;
        } else {
            std::cerr << "Declaration statement should have type";
            exit(1);
        }
    } else {
        std::cerr << "Declaration statement should have type";
        exit(1);
    }
}

Node* Parser::declarationRestParsing() {
    if (lookahead->type == TOKEN_SEMICOLON) {
        return variableDeclarationParsing();
    } else if (lookahead->type == TOKEN_LEFT_PARENTHESES) {
        return functionDeclarationParsing();
    } else {
        std::cerr << "Declaration statement should have ; or (";
        exit(1);
    }
}

Node* Parser::variableDeclarationParsing() {
    if (lookahead->type == TOKEN_SEMICOLON) {
        Node* rootNode = &nodePool[nodeIdx++];
        rootNode->Size = 0;
        rootNode->token.type = TOKEN_VAR_DECLARATION;
        return rootNode;
    } else {
        std::cerr << "Variable declaration statement should have ;";
        exit(1);
        //가능성 x
    }
}

Node* Parser::functionDeclarationParsing() {
    Node* rootNode = &nodePool[nodeIdx++];
    if (lookahead->type == TOKEN_LEFT_PARENTHESES) {
        lookahead++;
        rootNode->bridge(parameterListParsing());
        lookahead++;
        if (lookahead->type == TOKEN_RIGHT_PARENTHESES) {
            lookahead++;
            rootNode->bridge(blockStmtParsing());
            return rootNode;
        } else {
            std::cerr << "Function declaration statement should have )";
            exit(1);
        }
    } else {
        std::cerr << "Function declaration statement should have (";
        exit(1);
    }
}

Node* Parser::parameterListParsing() {
    Node* rootNode = &nodePool[nodeIdx++];
    rootNode->token.type = TOKEN_PARAMETER_LIST;
    if (isTypeToken(lookahead->type)) {
        while (true) {
            rootNode->bridge(parameterParsing());
            lookahead++;
            if (lookahead->type != TOKEN_COMMA) {
                lookahead--;
                return rootNode;
            }
            lookahead++;
        }
    } else {
        lookahead--;
        return rootNode;
    }
}

Node* Parser::parameterParsing() {
    Node* rootNode = &nodePool[nodeIdx++];
    Node* childNode = &nodePool[nodeIdx++];
    if (isTypeToken(lookahead->type)) {
        rootNode->token = *lookahead;
        lookahead++;
        if (lookahead->type == TOKEN_IDENTIFIER) {
            childNode->token = *lookahead;
            rootNode->bridge(childNode);
            return rootNode;
        } else {
            std::cerr << "Parameter should have id";
            exit(1);
        }
    } else {
        std::cerr << "Parameter should have type";
        exit(1);
    }
}

Node* Parser::ifStmtParsing() {
    Node* rootNode = &nodePool[nodeIdx++];
    if (lookahead->type == TOKEN_IF) {
        rootNode->token = *lookahead;
        lookahead++;
        if (lookahead->type == TOKEN_LEFT_PARENTHESES) {
            lookahead++;
            if (exprFIRST(lookahead->type)) {
                rootNode->bridge(exprParsing());
                lookahead++;
                if (lookahead->type == TOKEN_RIGHT_PARENTHESES) {
                    lookahead++;
                    if (stmtFIRST(lookahead->type)) {
                        rootNode->bridge(stmtParsing());
                        lookahead++;
                        rootNode->bridge(elseStmtParsing());
                        return rootNode;
                    } else {
                        std::cerr << "If statement should have executive statement";
                        exit(1);
                    }
                } else {
                    std::cerr << "If statement should have condition expression ')'";
                    exit(1);
                }
            } else {
                std::cerr << "The condition expression is abnormal form";
                exit(1);
            }
        } else {
            std::cerr << "If statement should have condition expression '('";
            exit(1);
        }
    } else {
        std::cerr << "If statement should have \"if\"";
        exit(1);
        //불가능
    }
}

Node* Parser::elseStmtParsing() {
    Node* rootNode = &nodePool[nodeIdx++];
    rootNode->token.type = TOKEN_NULL;
    if (lookahead->type == TOKEN_ELSE) {
        lookahead++;
        if (stmtFIRST(lookahead->type)) {
            rootNode = stmtParsing();
        } else {
            std::cerr << "There is no statement in else statement";
            exit(1);
        }
        return rootNode;
    } else {
        lookahead--;
        return rootNode;
    }
}

Node* Parser::returnStmtParsing() {
    Node* rootNode = &nodePool[nodeIdx++];
    if (lookahead->type == TOKEN_RETURN) {
        rootNode->token = *lookahead;
        lookahead++;
        if (exprFIRST(lookahead->type)) {
            rootNode->bridge(exprParsing());
            lookahead++;
            if (lookahead->type == TOKEN_SEMICOLON) {
                return rootNode;
            } else {
                std::cerr << "The return statement should have ';'";
                exit(1);
            }
        } else {
            std::cerr << "The return statement should have expression";
            exit(1);
        }
    } else {
        std::cerr << "The return statement should have \"return\"";
        exit(1);
        //불가능
    }
}

Node* Parser::blockStmtParsing() {
    if (lookahead->type == TOKEN_LEFT_BRACE) {
        lookahead++;
        Node* rootNode = stmtListParsing();
        lookahead++;
        if (lookahead->type == TOKEN_RIGHT_BRACE) {
            return rootNode;
        } else {
            std::cerr << "The block statement should have '}'";
            exit(1);
        }
    } else {
        std::cerr << "The block statment should have '{'";
        exit(1);
    }
}

Node* Parser::exprParsing() {
    Node* rootNode = &nodePool[nodeIdx++];
    rootNode->token.type = TOKEN_EXPR;
    rootNode->bridge(fifthExprParsing());
    while (true) {
        lookahead++;
        if (lookahead->type == TOKEN_AND_AND || lookahead->type == TOKEN_OR_OR) {
            Node* childNode = &nodePool[nodeIdx++];
            childNode->token = *lookahead;
            lookahead++;
            childNode->bridge(fifthExprParsing());
            rootNode->bridge(childNode);
        } else {
            lookahead--;
            return rootNode;
        }
    }
}

//std::cout << "expr : " << debugger.m[lookahead->type] << ", value : " << lookahead->value.str << std::endl;

Node* Parser::fifthExprParsing() {
    Node* rootNode = &nodePool[nodeIdx++];
    rootNode->token.type = TOKEN_FIFTH_EXPR;
    rootNode->bridge(fourthExprParsing());
    while (true) {
        lookahead++;
        if (lookahead->type == TOKEN_EQUAL_EQUAL || lookahead->type == TOKEN_NOT_EQUAL) {
            Node* childNode = &nodePool[nodeIdx++];
            childNode->token = *lookahead;
            lookahead++;
            childNode->bridge(fourthExprParsing());
            rootNode->bridge(childNode);
        } else {
            lookahead--;
            return rootNode;
        }
    }
}

Node* Parser::fourthExprParsing() {
    Node* rootNode = &nodePool[nodeIdx++];
    rootNode->token.type = TOKEN_FOURTH_EXPR;
    rootNode->bridge(thirdExprParsing());
    while (true) {
        lookahead++;
        if (lookahead->type == TOKEN_LESS || lookahead->type == TOKEN_LESS_EQUAL ||
            lookahead->type == TOKEN_GREATER || lookahead->type == TOKEN_GREATER_EQUAL) {
            Node* childNode = &nodePool[nodeIdx++];
            childNode->token = *lookahead;
            lookahead++;
            childNode->bridge(thirdExprParsing());
            rootNode->bridge(childNode);
        } else {
            lookahead--;
            return rootNode;
        }
    }
}

Node* Parser::thirdExprParsing() {
    Node* rootNode = &nodePool[nodeIdx++];
    rootNode->token.type = TOKEN_THIRD_EXPR;
    rootNode->bridge(secondExprParsing());
    while (true) {
        lookahead++;
        if (lookahead->type == TOKEN_PLUS || lookahead->type == TOKEN_MINUS) {
            Node* childNode = &nodePool[nodeIdx++];
            childNode->token = *lookahead;
            lookahead++;
            childNode->bridge(secondExprParsing());
            rootNode->bridge(childNode);
        } else {
            lookahead--;
            return rootNode;
        }
    }
}

Node* Parser::secondExprParsing() {
    Node* rootNode = &nodePool[nodeIdx++];
    rootNode->token.type = TOKEN_SECOND_EXPR;
    rootNode->bridge(firstExprParsing());
    while (true) {
        lookahead++;
        if (lookahead->type == TOKEN_MULTIPLY || lookahead->type == TOKEN_DIVIDE ||
            lookahead->type == TOKEN_REMAINDER) {
            Node* childNode = &nodePool[nodeIdx++];
            childNode->token = *lookahead;
            lookahead++;
            childNode->bridge(firstExprParsing());
            rootNode->bridge(childNode);
        } else {
            lookahead--;        
            return rootNode;
        }
    }
}

Node* Parser::firstExprParsing() {
    Node* rootNode = &nodePool[nodeIdx++];
    rootNode->token.type = TOKEN_FIRST_EXPR;
    if (lookahead->type == TOKEN_NOT || lookahead->type == TOKEN_MINUS) {
        Node* childNode = &nodePool[nodeIdx++];
        childNode->token = *lookahead;
        lookahead++;
        rootNode->bridge(childNode);
        rootNode->bridge(firstExprParsing());
    } else {
        rootNode->bridge(zeroExprParsing());
    }
    return rootNode;
}

Node* Parser::zeroExprParsing() {
    Node* rootNode = &nodePool[nodeIdx++];
    rootNode->token.type = TOKEN_ZERO_EXPR;
    if (lookahead->type == TOKEN_CONSTANT) {
        Node* childNode = &nodePool[nodeIdx++];
        childNode->token = *lookahead;
        rootNode->bridge(childNode);
    } else if (lookahead->type == TOKEN_IDENTIFIER) {
        Node* childNode = &nodePool[nodeIdx++];
        childNode->token = *lookahead;
        lookahead++;
        rootNode->bridge(childNode);
        rootNode->bridge(valueParsing());
    } else if (lookahead->type == TOKEN_LEFT_PARENTHESES) {
        lookahead++;
        rootNode->bridge(exprParsing());
        lookahead++;
        if (lookahead->type != TOKEN_RIGHT_PARENTHESES) {
            std::cerr << "There is no ')'";
            exit(1);
        }
    } else {
        std::cerr << "Zero Expression should have digit or id or '('";
        exit(1);
    }
    return rootNode;
}

Node* Parser::valueParsing() {
    if (lookahead->type == TOKEN_LEFT_PARENTHESES) {
        return functionValueParsing();
    } else {
        lookahead--;
        return idValueParsing();
    }
}

Node* Parser::idValueParsing() {
    Node* rootNode = &nodePool[nodeIdx++];
    rootNode->token.type = TOKEN_NULL;
    return rootNode;
}

Node* Parser::functionValueParsing() {
    if (lookahead->type == TOKEN_LEFT_PARENTHESES) {
        lookahead++;
        Node* rootNode = argumentListParsing();
        lookahead++;
        if (lookahead->type == TOKEN_RIGHT_PARENTHESES) {
            return rootNode;
        } else {
            std::cerr << "The function value expressing should have ')'";
            exit(1);
        }
    } else {
        std::cerr << "The function value expressing should have '('";
        exit(1);
    }
}

Node* Parser::argumentListParsing() {
    Node* rootNode = &nodePool[nodeIdx++];
    rootNode->token.type = TOKEN_ARGUMENT_LIST;
    if (exprFIRST(lookahead->type)) {
        while (true) {
            rootNode->bridge(argumentParsing());
            lookahead++;
            if (lookahead->type != TOKEN_COMMA) {
                lookahead--;
                return rootNode;
            }
            lookahead++;
        }
    } else {
        lookahead--;
        return rootNode;
    }
}

Node* Parser::argumentParsing() {
    return exprParsing();
}

static bool stmtFIRST(TokenType tt) {
    if (tt == TOKEN_IDENTIFIER || tt == TOKEN_IF || tt == TOKEN_RETURN || tt == TOKEN_LEFT_BRACE ||
        isTypeToken(tt)) return true;
        else return false;
    //FIRST(stmt) = id, type, if, return, {
}

static bool exprFIRST(TokenType tt) {
    if (tt == TOKEN_NOT || tt == TOKEN_MINUS || tt == TOKEN_CONSTANT || tt == TOKEN_IDENTIFIER ||
        tt == TOKEN_LEFT_PARENTHESES) return true;
        else return false;
    //FIRST(expr) = !, -, digit, id, (
}

static bool isTypeToken(TokenType tt) {
    if (26<=tt && tt<=28) return true;
    else return false;
}