/* Functions from 0x8041499C to 0x804149E0, found by decomp-toolkit. */
#include "common.h"

typedef struct GXColor {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
} GXColor; // size 0x4

/* where the 0xC8-byte entries start is a guess */
typedef struct UnkEntry_8050EC80 {
    /* 0x00 */ u8 unk_0x00[0x73];
    /* 0x73 */ u8 unk_0x73; // flags
    /* 0x74 */ u8 unk_0x74[0x54];
} UnkEntry_8050EC80; // size 0xC8

typedef struct UnkStruct_8050EC80 {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ s32 mIndex;
    /* 0x14 */ UnkEntry_8050EC80 mEntries[43];
} UnkStruct_8050EC80;

extern UnkStruct_8050EC80 lbl_8050EC80;

void fn_8041499C(GXColor* __restrict dst, const GXColor* __restrict src) {
    dst->r = src->r;
    dst->g = src->g;
    dst->b = src->b;
    dst->a = src->a;
}

s32 fn_804149C0(void) {
    return lbl_8050EC80.mEntries[lbl_8050EC80.mIndex].unk_0x73 & 1;
}

