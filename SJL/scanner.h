#pragma once

#include "common.h"

class Scanner {
    public:
        Scanner(char*, char*, char*);
        void scanning();
    private:
        //variable
        int line;
        char* start;
        char* current;
        char* begin;
        ////scan method
        void scanComment();
        void scanDigit();
        void scanIdentifier();
        void scanElse();
        ////union method
        char lookahead();
        bool isEnd();
        //Exception
        bool lineCheck();
        bool spaceCheck();
        bool commentCheck();
};