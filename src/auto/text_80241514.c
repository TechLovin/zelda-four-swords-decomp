/* Functions from 0x80241514 to 0x80241544, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7F];
    /* 0x7F */ u8 unk_0x7F;
} UnkStruct_8053AAF8;

typedef struct UnkStruct_80241514 {
    /* 0x000 */ u8 unk_0x000[0x464];
    /* 0x464 */ s32 unk_0x464; /* countdown timer */
    /* 0x468 */ u8 unk_0x468[0xC18 - 0x468];
    /* 0xC18 */ s32 unk_0xC18;
} UnkStruct_80241514;

extern UnkStruct_8053AAF8* lbl_8053AAF8;

s32 fn_80241514(UnkStruct_80241514* self, s32 arg1) {
    self->unk_0xC18 = arg1;
    if (lbl_8053AAF8->unk_0x7F == 0 && self->unk_0x464 < 60) {
        self->unk_0x464 = 60;
    }
    return 1;
}
