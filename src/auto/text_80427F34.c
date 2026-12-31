/* Functions from 0x80427F34 to 0x80427F60, found by decomp-toolkit. */
#include "common.h"

extern s32 lbl_804B15C0[4];
s32 fn_80427F34(s32 index) {
    if (index >= 0 && index < 4) {
        return lbl_804B15C0[index];
    }
    return 0;
}
