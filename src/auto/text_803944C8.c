/* Functions from 0x803944C8 to 0x803944EC, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_8053AD78 {
    /* 0x00 */ u8 unk_0x00[0x48];
    /* 0x48 */ s32 unk_0x48;
    /* 0x4C */ u8 unk_0x4C[0x9E];
    /* 0xEA */ u8 unk_0xEA;
    /* 0xEB */ u8 unk_0xEB;
} UnkStruct_8053AD78;

typedef struct UnkStruct_803944C8 {
    /* 0x000 */ u8 unk_0x000[0x3B1];
    /* 0x3B1 */ u8 unk_0x3B1;
} UnkStruct_803944C8;

extern UnkStruct_8053AD78* lbl_8053AD78;

void fn_803944C8(UnkStruct_803944C8* self, s32 arg1, u8 arg2, u8 arg3) {
    self->unk_0x3B1 = 1;
    lbl_8053AD78->unk_0x48 = arg1;
    lbl_8053AD78->unk_0xEA = arg2;
    lbl_8053AD78->unk_0xEB = arg3;
}
