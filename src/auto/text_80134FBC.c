/* Functions from 0x80134FBC to 0x80134FE0, found by decomp-toolkit. */
#include "common.h"

void fn_80134FBC(void *arg0, s8 arg1) {
    M2C_FIELD(arg0, s8 *, 0x96) = arg1;
}

void fn_80134FC4(void *arg0, u8 arg1) {
    M2C_FIELD(arg0, u8 *, 0x94) = arg1;
    if (M2C_FIELD(arg0, u8 *, 0x94) != 1) {
        M2C_FIELD(arg0, u8 *, 0x95) = 1;
    }
}

