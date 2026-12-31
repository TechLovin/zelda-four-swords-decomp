/* Functions from 0x8037EB0C to 0x8037EB4C, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_8053AD78 {
    /* 0x00 */ u8 pad_0x00[0x5C];
    /* 0x5C */ f32 unk_0x5C;
    /* 0x60 */ f32 unk_0x60;
    /* 0x64 */ f32 unk_0x64;
    /* 0x68 */ f32 unk_0x68;
    /* 0x6C */ u8 pad_0x6C[0xE6 - 0x6C];
    /* 0xE6 */ u8 unk_0xE6;
} UnkStruct_8053AD78;

extern UnkStruct_8053AD78* lbl_8053AD78;

void fn_8037EB0C(f32* arg0, f32* arg1, f32* arg2, f32* arg3, u8* arg4) {
    *arg0 = lbl_8053AD78->unk_0x5C;
    *arg1 = lbl_8053AD78->unk_0x64;
    *arg2 = lbl_8053AD78->unk_0x60;
    *arg3 = lbl_8053AD78->unk_0x68;
    *arg4 = lbl_8053AD78->unk_0xE6;
}
