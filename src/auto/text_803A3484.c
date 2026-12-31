/* Functions from 0x803A3484 to 0x803A34A0, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_8053AD88 {
    /* 0x000 */ u8 unk_0x0[0x154];
    /* 0x154 */ s32 unk_0x154;
} UnkStruct_8053AD88;

extern UnkStruct_8053AD88* lbl_8053AD88;

s32 fn_803A3484(void) {
    if (lbl_8053AD88 != NULL) {
        return lbl_8053AD88->unk_0x154;
    }
    return 1;
}
