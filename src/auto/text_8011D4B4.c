/* Functions from 0x8011D4B4 to 0x8011D4D0, found by decomp-toolkit. */
#include "common.h"

u8 fn_8011D4B4(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x234) == 9;
}

s32 fn_8011D4C8(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x234);
}
