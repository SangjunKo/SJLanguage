#pragma once

#include "common.h"
#include <iostream>

struct Register{
    public:
        Register(std::string, int);

        std::string name;
        int value;
        void printBinary();
        void printValue();
    private:
};

struct FlagRegister{
    public:
        FlagRegister(std::string, bool);

        std::string name;
        bool value;
        void printBinary();
        void printValue();
    private:
};

struct RegisterCollection{
    public:
        RegisterCollection();

        Register VAR1;
        Register VAR2;
        Register VAR3;
        Register VAR4;
        Register VAR5;
        Register VAR6;
        Register VAR7;
        Register VAR8;

        Register RIP;
        Register IR;
        Register RSP;
        Register RBP;
        Register RET;

        FlagRegister ZF;
        FlagRegister CF;
        FlagRegister SF;
        FlagRegister OF;
    private:
};