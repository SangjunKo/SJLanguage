#pragma once

#include "common.h"

struct ALU{
    public:
        int arg1, arg2, rtn;
        bool ZF, CF, SF, OF;
        int calPlus();
        int calMinus();
        int calMultiple();
        int calDivide();
        int calRest();
        int calAnd();
        int calOr();
        int calNot();
        int calXor();
        
        private:
        void flagSet();
};