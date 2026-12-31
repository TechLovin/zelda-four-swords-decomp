/* Functions from 0x80128B18 to 0x80128B34, found by decomp-toolkit. */
#include "common.h"

u8 fn_80128B18(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x230) == 10;
}

s32 fn_80128B2C(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x230);
}
