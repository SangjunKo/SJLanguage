#include "register.h"

Register::Register(std::string n, int v) : name(n), value(v) {}

FlagRegister::FlagRegister(std::string n, bool v) : name(n), value(v) {}

//생성자
RegisterCollection::RegisterCollection() :
    VAR1("VAR1", 0), VAR2("VAR2", 0), VAR3("VAR3", 0), VAR4("VAR4", 0),
    VAR5("VAR5", 0), VAR6("VAR6", 0), VAR7("VAR7", 0), VAR8("VAR8", 0),
    RIP("RIP", 0), IR("IR", 0),
    RSP("RSP", 0), RBP("RBP", 0),
    RET("RET", 0),

    ZF("ZF", false), SF("SF", false), OF("OF", false), CF("CF", false)
    {}

void Register::printBinary() {
    for (int expr = 31; expr >= 0; expr--) {
        std::cout << name << " : " << ((value>>expr)&1) << std::endl;
    }
}

void Register::printValue() {
    std::cout << name << " : " << value << std::endl;
}

void FlagRegister::printBinary() {
    std::cout << name << " : ";
    if (value) std::cout << 1 << std::endl;
    else std::cout << 0 << std::endl;
}

void FlagRegister::printValue() {
    std::cout << name << " : " << value << std::endl;
}