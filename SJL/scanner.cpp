#include <iostream>

#include "scanner.h"
#include "token.h"

extern std::string source;
extern std::vector<Token> tokens;

const int MAX_TRIE = 100;

std::vector<std::vector<int>> trie;
int idxTrie;

//union
static bool isDigit(char);
static bool isString(char);
static TokenType checkKeyword(const std::string&);
static void init_trie();
static void make_trie(const std::string&, TokenType);

Scanner::Scanner(char* b, char* s, char* c) : begin(b), start(s), current(c), line(1) {}

void Scanner::scanning() {
    Token token;
    token.line = line;
    token.type = TOKEN_START;
    tokens.push_back(token);
    init_trie();
    for (; current - begin < source.size() && *current != '\0'; current ++) {
        std::cout << *current << std::endl;
        start = current;
        if (lineCheck()) continue;
        if (spaceCheck()) continue;
        if (commentCheck()) {
            scanComment();
            continue;
        }
        //constant
        if (isDigit(*current)) {
            scanDigit();
            continue;
        }
        //identifier
        if (isString(*current)) {
            std::cout << "check : " << *current << std::endl;
            scanIdentifier();
            continue;
        }
        //operator
        scanElse();
    }
    token.type = TOKEN_END;
    tokens.push_back(token);
}

void Scanner::scanComment() {
    while (lookahead() != '\n' && lookahead() != '\0') {
        current++;
    }
}

void Scanner::scanDigit() {
    //overhead check
    //??
    //////////////
    while (isDigit(lookahead())) {
        current++;
    }
    //start~current
    std::string subString = source.substr(start-begin, current-start+1);
    Token token;
    token.line = line;
    token.type = TOKEN_CONSTANT;
    token.value.num = std::stoi(subString);
    tokens.push_back(token);
}

void Scanner::scanIdentifier() {
    //check both identifier and keyword
    while (isString(lookahead())) {
        current++;
    }
    std::string subString = source.substr(start-begin, current-start+1);
    Token token;
    token.line = line;
    token.type = (TokenType)checkKeyword(subString);
    token.value.str = subString;
    tokens.push_back(token);
}

void Scanner::scanElse() {
    TokenType t = TOKEN_ERROR;
    switch (*current) {
        case '!':
            if (lookahead() == '=') {
                current++;
                t = TOKEN_NOT_EQUAL;
            } else {
                t = TOKEN_NOT;
            }
            break;
        case '+':
            t = TOKEN_PLUS;
            break;
        case '-':
            t = TOKEN_MINUS;
            break;
        case '*':
            t = TOKEN_MULTIPLY;
            break;
        case '/':
            t = TOKEN_DIVIDE;
            break;
        case '%':
            t = TOKEN_REMAINDER;
            break;
        case '=':
            if (lookahead() == '=') {
                current++;
                t = TOKEN_EQUAL_EQUAL;
            } else {
                t = TOKEN_ASSIGNMENT;
            }
            break;
        case '&':
            if (lookahead() == '&') {
                current++;
                t = TOKEN_AND_AND;
            }
            break;
        case '|':
            if (lookahead() == '|') {
                current++;
                t = TOKEN_OR_OR;
            }
            break;
        case '<':
            if (lookahead() == '=') {
                current++;
                t = TOKEN_LESS_EQUAL;
            } else {
                t = TOKEN_LESS;
            }
            break;
        case '>':
            if (lookahead() == '=') {
                current++;
                t = TOKEN_GREATER_EQUAL;
            } else {
                t = TOKEN_GREATER;
            }
            break;
        case ';':
            t = TOKEN_SEMICOLON;
            break;
        case '(':
            t = TOKEN_LEFT_PARENTHESES;
            break;
        case ')':
            t = TOKEN_RIGHT_PARENTHESES;
            break;
        case '{':
            t = TOKEN_LEFT_BRACE;
            break;
        case '}':
            t = TOKEN_RIGHT_BRACE;
            break;
        case '"':
            t = TOKEN_QUOTE;
            break;
        case ',':
            t = TOKEN_COMMA;
            break;
    }
    Token token;
    token.line = line;
    token.type = t;
    if (token.type == TOKEN_ERROR) {
        std::cerr << "Line [" << line << "] : There are no word matching '" << *current << "'\n";
        exit(1);
    }
    tokens.push_back(token);
}
///////

bool Scanner::isEnd() {
    return (current-begin == source.size());
}

char Scanner::lookahead() {
    if (current-begin == source.size()-1) return '\0';
    return *(current+1);
}

bool Scanner::lineCheck() {
    if (*current == '\n') {
        line++;
        return true;
    }
    return false;
}

bool Scanner::spaceCheck() {
    if (*current == ' ' || *current == '\r' || *current == '\t') {
        return true;
    }
    return false;
}

bool Scanner::commentCheck() {
    if (*current == '/' && lookahead() == '/') {
        return true;
    }
    return false;
}

//union
static bool isDigit(char c) {
    return ('0' <= c && c <= '9');
}

static bool isString(char c) {
    return (c == '_') || ('A' <= c && c <= 'Z') || ('a' <= c && c <= 'z') || ('0' <= c && c <= '9');
}

static TokenType checkKeyword(const std::string& str) {
    int idxCurrent = 0;
    for (int i = 0; i < str.size(); i ++) {
        if ('a'>str[i] || 'z'<str[i]) return TOKEN_IDENTIFIER;
        idxCurrent = trie[idxCurrent][str[i]-'a'];
        if (i < str.size()-1 && idxCurrent <= 0) return TOKEN_IDENTIFIER;
    }
    if (idxCurrent >= 0) return TOKEN_IDENTIFIER;
    return (TokenType)(-idxCurrent);
}

static void init_trie() {
    trie.resize(MAX_TRIE, std::vector<int>(26, -(int)TOKEN_IDENTIFIER));
    make_trie("if", TOKEN_IF);
    make_trie("else", TOKEN_ELSE);
    make_trie("int", TOKEN_INT);
    make_trie("bool", TOKEN_BOOL);
    make_trie("string", TOKEN_STRING);
    make_trie("return", TOKEN_RETURN);
    make_trie("true", TOKEN_TRUE);
    make_trie("false", TOKEN_FALSE);
    make_trie("print", TOKEN_PRINT);
}

static void make_trie(const std::string& str, TokenType type) {
    int idxCurrent = 0;
    for (int i = 0; i < str.size(); i ++) {
        int cnd = trie[idxCurrent][str[i]-'a'];
        if (cnd > 0) idxCurrent = cnd; //already exist
        else if (i != (int)str.size()-1){ //not last string
            trie[idxCurrent][str[i]-'a'] = ++idxTrie;
            idxCurrent = idxTrie;
        } else { //last string
            trie[idxCurrent][str[i]-'a'] = -(int)type;
        }
    }
    //예약어가 겹치면 좀 수정해야할듯. 지금은 안겹쳐서 문제없어 보임.
}