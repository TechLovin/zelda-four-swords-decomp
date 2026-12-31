/* Functions from 0x801FF630 to 0x801FF674, found by decomp-toolkit. */
#include "common.h"

s32 fn_801FF654(s32 arg0) {
    return arg0 + 0x60;
}

s32 fn_801FF65C(s32 arg0) {
    return arg0 + 0x70;
}

void fn_801FF664(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x110) = arg1;
}

void fn_801FF66C(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x170) = arg1;
}

