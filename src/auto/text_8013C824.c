/* Functions from 0x8013C824 to 0x8013C86C, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkColor {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
} UnkColor; // size 0x3

typedef struct UnkStruct_8053AB10_0x28 {
    /* 0x0000 */ u8 unk_0x0000[0x4110];
    /* 0x4110 */ UnkColor unk_0x4110[4];
} UnkStruct_8053AB10_0x28;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x28];
    /* 0x28 */ UnkStruct_8053AB10_0x28* unk_0x28;
} UnkStruct_8053AB10;

typedef struct UnkStruct_8013C830 {
    /* 0x00 */ u8 unk_0x00[0xB8];
    /* 0xB8 */ UnkColor unk_0xB8;
} UnkStruct_8013C830;

extern UnkStruct_8053AB10* lbl_8053AB10;

static inline void UnkColor_set(UnkColor* self, u8 r, u8 g, u8 b) {
    self->r = r;
    self->g = g;
    self->b = b;
}

UnkStruct_8053AB10_0x28* fn_8013C824(void) {
    return lbl_8053AB10->unk_0x28;
}

void fn_8013C830(UnkStruct_8053AB10_0x28* self, s32 index, UnkStruct_8013C830* arg2) {
    if (arg2 != NULL && index >= 0 && index < 4) {
        UnkColor_set(&arg2->unk_0xB8, self->unk_0x4110[index].r, self->unk_0x4110[index].g,
                     self->unk_0x4110[index].b);
    }
}

