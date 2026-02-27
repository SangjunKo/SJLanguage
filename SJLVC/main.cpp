#include <iostream>
#include <fstream>

#include "common.h"

using namespace std;

vector<unsigned char> object;

static void makeObjectCode(string&);
static void makeObjectCodeDebugging();

int main(int argc, char* argv[]) {
    if (argc == 1 || argc > 2) {
        cerr << "SJL Virtual Computer needs to precisely 2 arguments";
        exit(1);
    } else {
        //open the file
        ifstream fin(argv[1]);
        if (!fin.is_open()) {
            cerr << "The file can't be opened";
            exit(1);
        }
        //receive the object text file
        string tmpObject;
        fin.seekg(0, ios::end);
        int Size = fin.tellg();
        tmpObject.resize(Size);
        fin.seekg(0, ios::beg);
        fin.read(&tmpObject[0], Size);
        makeObjectCode(tmpObject);
    }
}

static void makeObjectCode(string& str) {
    int tmpPtr = 0;
    while (tmpPtr < str.size()) {
        if (str[tmpPtr] == '\n' || str[tmpPtr] == ' ' || str[tmpPtr] == 0) {
            tmpPtr++;
            continue;
        }
        unsigned char v = 0;
        for (int i = 0; i < 8; i ++) {
            v <<= 1;
            v += str[tmpPtr+i]-'0';
            //cout << str[tmpPtr+i] << ", v : " << (int)v << endl;
        }
        object.push_back(v);
        tmpPtr += 8;
    }

    makeObjectCodeDebugging();
}

static void makeObjectCodeDebugging() {
    int i = 0;
    for (unsigned char x : object) {
        i++;
        cout << hex << uppercase << (int)x << ' ';
    }
}