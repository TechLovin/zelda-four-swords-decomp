/* Functions from 0x803A65EC to 0x803A6608, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_8053AD90 {
    /* 0x00 */ u8 unk_0x00[0x80];
    /* 0x80 */ s32 unk_0x80;
} UnkStruct_8053AD90;

extern UnkStruct_8053AD90* lbl_8053AD90;

s32 fn_803A65EC(void) {
    if (lbl_8053AD90 != NULL) {
        return lbl_8053AD90->unk_0x80;
    }
    return 5;
}
