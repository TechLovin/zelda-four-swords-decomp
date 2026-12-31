/* Functions from 0x80301D30 to 0x80301D54, found by decomp-toolkit. */
#include "common.h"

extern u8 lbl_8053ACE8[4];
extern u8 lbl_8053ACEC[4];
u8 fn_80301D30(s32 index) {
    if (lbl_8053ACEC[index] > 1) {
        return lbl_8053ACE8[index];
    }
    return 0;
}
