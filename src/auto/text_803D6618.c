/* Functions from 0x803D6618 to 0x803D66A8, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_8053AB10_24 {
    /* 0x000 */ u8 unk_0x000[0x7F4];
    /* 0x7F4 */ u8 unk_0x7F4;
    /* 0x7F5 */ u8 unk_0x7F5;
    /* 0x7F6 */ u8 unk_0x7F6;
    /* 0x7F8 */ s32 unk_0x7F8;
} UnkStruct_8053AB10_24;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ UnkStruct_8053AB10_24* unk_0x24;
} UnkStruct_8053AB10;

typedef struct UnkStruct_803D6618 {
    /* 0x000 */ u8 unk_0x000[0x230];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ u8 unk_0x238[0x4];
    /* 0x23C */ s32 unk_0x23C;
} UnkStruct_803D6618;

extern UnkStruct_8053AB10* lbl_8053AB10;

static inline void requestUnk7F8(s32 value) {
    UnkStruct_8053AB10_24* obj = lbl_8053AB10->unk_0x24;

    if (obj->unk_0x7F5 == 0) {
        obj->unk_0x7F4 = 1;
        obj->unk_0x7F8 = value;
        obj->unk_0x7F6 = 0;
    }
}

static inline void setUnk7F8(UnkStruct_8053AB10_24* obj, s32 value) {
    if (obj->unk_0x7F5 == 0) {
        obj->unk_0x7F4 = 1;
        obj->unk_0x7F8 = value;
        obj->unk_0x7F6 = 0;
    }
}

void fn_803D6618(UnkStruct_803D6618* arg0) {
    if (arg0->unk_0x234 != -1) {
        setUnk7F8(lbl_8053AB10->unk_0x24, arg0->unk_0x234);
    } else {
        setUnk7F8(lbl_8053AB10->unk_0x24, -1);
    }

    if (arg0->unk_0x23C > 0) {
        arg0->unk_0x23C--;
        if (arg0->unk_0x23C == 0) {
            arg0->unk_0x230 = 6;
        }
    }
}
