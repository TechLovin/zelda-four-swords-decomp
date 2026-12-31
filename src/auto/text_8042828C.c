/* Functions from 0x8042828C to 0x8042829C, found by decomp-toolkit. */
#include "common.h"

s32 fn_8042828C(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 4);
}

s32 fn_80428294(void) {
    extern s32 lbl_8053A980;
    return lbl_8053A980;
}

