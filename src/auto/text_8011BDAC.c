/* Functions from 0x8011BDAC to 0x8011BDEC, found by decomp-toolkit. */
#include "common.h"

s32 fn_8011BDAC(void *arg0) {
    switch (M2C_FIELD(arg0, s32 *, 0x238)) {
    case 12:
    case 21:
    case 24:
    case 33:
    case 34:
        return 1;
    default:
        return 0;
    }
}

s32 fn_8011BDE4(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x238);
}
