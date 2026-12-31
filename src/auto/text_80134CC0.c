/* Functions from 0x80134CC0 to 0x80134D20, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_8053AAF8 {
    /* 0x000 */ u8 unk_0x00[0x4C];
    /* 0x04C */ s32 unk_0x4C;
    /* 0x050 */ u8 unk_0x50[0x38];
    /* 0x088 */ u8 unk_0x88;
    /* 0x089 */ u8 unk_0x89[0x7F];
    /* 0x108 */ s32 unk_0x108;
} UnkStruct_8053AAF8;

typedef struct UnkStruct_8053AB10_2C {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ u8 unk_0x0C;
} UnkStruct_8053AB10_2C;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x2C];
    /* 0x2C */ UnkStruct_8053AB10_2C* unk_0x2C;
} UnkStruct_8053AB10;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;

static inline u8 UnkStruct_8053AAF8_IsActive(UnkStruct_8053AAF8* arg0) {
    return arg0->unk_0x4C == 0xB ? TRUE : arg0->unk_0x88 == 2;
}

void fn_80134CC0(UnkStruct_8053AAF8* arg0, s32 arg1) {
    arg0->unk_0x108 = arg1;
}

u8 fn_80134CC8(UnkStruct_8053AAF8* arg0) {
    u8 var_r0;

    if (arg0->unk_0x4C == 0xB) {
        var_r0 = 1;
    } else {
        var_r0 = arg0->unk_0x88 == 2;
    }
    if (var_r0) {
        return lbl_8053AB10->unk_0x2C->unk_0x0C == 0;
    }
    return 0;
}

void fn_80134D14(u8 arg0) {
    lbl_8053AAF8->unk_0x88 = arg0;
}

