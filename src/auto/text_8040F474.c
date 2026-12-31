/* Functions from 0x8040F474 to 0x8040F480, found by decomp-toolkit. */
#include "common.h"

extern void *lbl_8053ADF8;
s32 fn_8040F474(void) {
    return M2C_FIELD(lbl_8053ADF8, s32 *, 0x668);
}
