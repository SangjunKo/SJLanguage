#include <iostream>
#include <fstream>
#include <queue>

#include "common.h"
#include "token.h"
#include "scanner.h"
#include "parser.h"
#include "debugger.h"

using namespace std;

string source;
vector<Token> tokens;
Node* rootAST;
vector<Node> nodePool(100000);
int nodeIdx;
Debugger debugger;

static void lexicalAnalysis();
static void makeAST();

//debugging
static void scannerDebugging();
static void parserDebugging();
static void printNode(pair<Node*, int>);

static void lexicalAnalysis() {
    Scanner scanner(&source[0], &source[0], &source[0]);
    scanner.scanning();
    //debug
    scannerDebugging();
}

static void makeAST() {
    Parser parser;
    parser.parsing();
    //debug
    parserDebugging();
}

int main(int argc, char* argv[]) {
    if (argc == 1 || argc > 2) {
        cerr << "SJL compiler needs to precisely 2 arguments";
        exit(1);
    } else {
        //open the file
        ifstream fin(argv[1]);
        if (!fin.is_open()) {
            cerr << "The file can't be opened";
            exit(1);
        }
        //conversion to string
        fin.seekg(0, ios::end);
        int Size = fin.tellg();
        source.resize(Size);
        fin.seekg(0, ios::beg);
        fin.read(&source[0], Size);
        //
        debugger.initialize();
        //string to token
        lexicalAnalysis();
        makeAST();
    }
}

//debugging
static void scannerDebugging() {
    for (Token it : tokens) {
        if (it.type == TOKEN_CONSTANT) {
            cout << "Line : " << it.line << ", Type : " << debugger.m[it.type] << ", Value : " << it.value.num << endl;
        } else if (it.type == TOKEN_IDENTIFIER) {
            cout << "Line : " << it.line << ", Type : " << debugger.m[it.type] << ", Value : " << it.value.str << endl;
        } else {
            cout << "Line : " << it.line << ", Type : " << debugger.m[it.type] << ", No Value" << endl;
        }
    }
}

static void parserDebugging() {
    queue<pair<Node*, int>> q;
    q.push({rootAST, 1});
    while (q.size()) {
        pair<Node*, int> x = q.front();
        q.pop();
        printNode(x);
        for (Node* dx : x.first->child) {
            q.push({dx, x.second+1});
        }
    }
}

static void printNode(pair<Node*, int> x) {
    cout << "[Depth " << x.second << "] " << "Type : " << debugger.m[x.first->token.type] << endl;
}