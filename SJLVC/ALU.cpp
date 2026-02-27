#include "ALU.h"

int ALU::calPlus() {
    rtn = arg1 + arg2;
    flagSet();
    //OF
    OF = (arg1>0 && arg2>0 && rtn<0) || (arg1<0 && arg2<0 && rtn>=0);
    return rtn;
}

int ALU::calMinus() {
    rtn = arg1 - arg2;
    flagSet();
    //OF
    OF = (arg1>0 && arg2<0 && rtn<0) || (arg1<0 && arg2>0 && rtn>0);
    return rtn;
}

int ALU::calMultiple() {
    rtn = arg1 * arg2;
    flagSet();
    long x = arg1;
    long y = arg2;
    long tempRtn = x * y;
    //OF
    OF = (tempRtn > INT_MAX) || (tempRtn < INT_MIN);
    return rtn;
}

int ALU::calDivide() {
    rtn = arg1 / arg2;
    flagSet();
    //OF
    OF = (arg1 == INT_MIN) && (arg2 == -1);
    return rtn;
}

int ALU::calRest() {
    rtn = arg1 % arg2;
    flagSet();
    //OF
    OF = false;
    return rtn;
}

int ALU::calAnd() {
    rtn = arg1 & arg2;
    flagSet();
    //OF
    OF = false;
    return rtn;
}

int ALU::calOr() {
    rtn = arg1 | arg2;
    flagSet();
    //OF
    OF = false;
    return rtn;
}

int ALU::calNot() {
    rtn = !arg1;
    flagSet();
    //OF
    OF = false;
    return rtn;
}

int ALU::calXor() {
    rtn = arg1 ^ arg2;
    flagSet();
    //OF
    OF = false;
    return rtn;
}

void ALU::flagSet() {
    //ZF
    ZF = rtn != 0;
    //SF
    SF = rtn < 0;
}