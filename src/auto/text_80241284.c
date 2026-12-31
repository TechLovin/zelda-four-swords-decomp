/* Functions from 0x80241284 to 0x80241498, found by decomp-toolkit. */
#include "common.h"

u8 fn_802412C4(void *arg0) {
    return M2C_FIELD(arg0, u8 *, 0x458);
}

u8 fn_802412CC(void *arg0) {
    return M2C_FIELD(arg0, u8 *, 0x460);
}

u8 fn_802413E8(void *arg0) {
    return M2C_FIELD(arg0, u8 *, 0x454);
}

void fn_80241454(void *arg0, s8 arg1) {
    M2C_FIELD(arg0, s8 *, 0xC80) = arg1;
}

