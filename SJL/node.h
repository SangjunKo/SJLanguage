#pragma once

#include "common.h"
#include "token.h"

struct Node{
    public : 
        int Size;
        Token token;
        std::vector<Node*> child;
        void bridge(Node*);
    private : 
};