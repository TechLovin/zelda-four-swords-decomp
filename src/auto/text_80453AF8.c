/* Functions from 0x80453AF8 to 0x80453B14, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_8053AF48 {
    /* 0x00 */ u8 unk_0x0[0x58];
    /* 0x58 */ s32 unk_0x58;
} UnkStruct_8053AF48;

extern UnkStruct_8053AF48* lbl_8053AF48;

s32 fn_80453AF8(void) {
    if (lbl_8053AF48 != NULL) {
        return lbl_8053AF48->unk_0x58;
    }
    return 9;
}
