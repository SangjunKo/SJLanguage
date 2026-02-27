#pragma once

#include "common.h"
#include "value.h"

enum TokenType {
    //identifier (0)
    TOKEN_IDENTIFIER,
    //constant (1)
    TOKEN_CONSTANT,
    //operator(Unary) (2)
    TOKEN_MINUS, TOKEN_NOT,
    //operator(Binary) (4)
    TOKEN_PLUS, TOKEN_MULTIPLY, TOKEN_DIVIDE, TOKEN_REMAINDER,
    TOKEN_EQUAL_EQUAL, TOKEN_NOT_EQUAL, TOKEN_AND_AND, TOKEN_OR_OR,
    TOKEN_LESS, TOKEN_LESS_EQUAL, TOKEN_GREATER, TOKEN_GREATER_EQUAL,
    TOKEN_ASSIGNMENT,
    //delimiter (17)
    TOKEN_SEMICOLON,
    TOKEN_LEFT_PARENTHESES, TOKEN_RIGHT_PARENTHESES, TOKEN_LEFT_BRACE, TOKEN_RIGHT_BRACE,
    TOKEN_QUOTE,
    TOKEN_COMMA,
    //keyword (24)
    TOKEN_IF, TOKEN_ELSE,
    TOKEN_INT, TOKEN_BOOL, TOKEN_STRING,
    TOKEN_RETURN,
    TOKEN_TRUE, TOKEN_FALSE,
    TOKEN_PRINT,
    //exception (33)
    TOKEN_ERROR,
    //start and end (36)
    TOKEN_START, TOKEN_END,
    //only for production rule (38)
    TOKEN_STMTLIST, TOKEN_VAR_DECLARATION, TOKEN_FUNC_DECLARATION, TOKEN_PARAMETER_LIST,
    TOKEN_EXPR, TOKEN_FIFTH_EXPR, TOKEN_FOURTH_EXPR, TOKEN_THIRD_EXPR, 
    TOKEN_SECOND_EXPR, TOKEN_FIRST_EXPR, TOKEN_ZERO_EXPR,
    TOKEN_ARGUMENT_LIST,
    //for empty node (50)
    TOKEN_NULL,
};

class Token {
    public:
        int line;
        TokenType type;
        Value value;
    private:
};