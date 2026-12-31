/* Functions from 0x801C2D40 to 0x801C2D84, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_801C2D40 {
    /* 0x00 */ u8 unk_0x00[0x44];
    /* 0x44 */ f32 unk_0x44;
    /* 0x48 */ u8 unk_0x48[0x90];
    /* 0xD8 */ s32 unk_0xD8;
    /* 0xDC */ u8 unk_0xDC[0x1C];
    /* 0xF8 */ s32 unk_0xF8;
} UnkStruct_801C2D40;

extern const f32 lbl_8053EFB8; /* -0.2f */
extern const f32 lbl_8053EFBC; /* 4.0f */

void fn_801C2D40(UnkStruct_801C2D40* arg0) {
    f32 minSpeed;

    if (arg0->unk_0xD8 > 0 && arg0->unk_0xF8 == 2) {
        return;
    }
    minSpeed = -lbl_8053EFBC;
    arg0->unk_0x44 += lbl_8053EFB8;
    if (arg0->unk_0x44 < minSpeed) {
        arg0->unk_0x44 = minSpeed;
    }
}
