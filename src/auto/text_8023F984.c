/* Functions from 0x8023F984 to 0x8023F9B8, found by decomp-toolkit. */
#include "common.h"

u8 fn_8023F984(void *arg0) {
    return M2C_FIELD(arg0, u8 *, 0xCAC);
}

s32 fn_8023F9B0(void) {
    extern s32 lbl_8053AAF8;
    return lbl_8053AAF8;
}
