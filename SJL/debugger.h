#pragma once

#include "common.h"
#include "token.h"

#include <map>

struct Debugger{
    public : 
        std::map<TokenType, std::string> m;
        void initialize();
    private :
};