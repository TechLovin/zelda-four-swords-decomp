/* Functions from 0x8003D488 to 0x8003ED08, found by decomp-toolkit. */
#include "common.h"

s32 fn_8003E804(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x524);
}

s32 fn_8003E80C(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x4F0) = arg1;
    return 1;
}

s32 fn_8003E9FC(void) {
    return 0;
}
