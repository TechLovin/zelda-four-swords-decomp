/* Functions from 0x80282AA8 to 0x80282ACC, found by decomp-toolkit. */
#include "common.h"

void fn_80282AA8(void *arg0) {
    s32 state = M2C_FIELD(arg0, s32 *, 0x1244);

    if (state != 0xF && state != 0x10) {
        M2C_FIELD(arg0, s32 *, 0xBE4) = 0;
        M2C_FIELD(arg0, u8 *, 0xBE8) = 0;
    }
}
