/* Functions from 0x8019CDC4 to 0x8019CF08, found by decomp-toolkit. */
#include "common.h"
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

/* where the 0xC8-byte entries start is a guess */
typedef struct UnkEntry_8050EC80 {
    /* 0x00 */ u8 unk_0x00[0x14];
    /* 0x14 */ u32 unk_0x14; // 4 bits for each of 8 indices
    /* 0x18 */ u8 unk_0x18[0xB0];
} UnkEntry_8050EC80; // size 0xC8

typedef struct UnkStruct_8050EC80 {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ s32 mIndex;
    /* 0x14 */ UnkEntry_8050EC80 mEntries[43];
} UnkStruct_8050EC80;

typedef struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x24D];
    /* 0x24D */ u8 unk_0x24D;
    /* 0x24E */ u8 unk_0x24E[0x106];
} UnkStruct_80529DEC; // size 0x354

typedef struct UnkStruct_8019CEF8 {
    /* 0x000 */ u8 unk_0x000[0x24C];
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ f32 unk_0x254;
} UnkStruct_8019CEF8;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x54];
    /* 0x54 */ s32 unk_0x54;
    /* 0x58 */ u8 unk_0x58[0x1C];
    /* 0x74 */ s32 unk_0x74;
    /* 0x78 */ s32 unk_0x78;
    /* 0x7C */ u8 unk_0x7C[9];
    /* 0x85 */ u8 unk_0x85;
} UnkStruct_8053AAF8;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8050EC80 lbl_8050EC80;
extern UnkStruct_80529DEC lbl_80529DEC;

void fn_8019CDC4(s32 arg0) {
    UnkStruct_8053AAF8* obj = lbl_8053AAF8;

    obj->unk_0x85 = 1;
    obj->unk_0x74 = 0;
    obj->unk_0x78 = 0;
    obj->unk_0x54 = arg0;
}

void fn_8019CDE4(s32 index, s32 bit) {
    if (index < 0 || index > 7) {
        return;
    }
    if (bit < 0 || bit > 3) {
        return;
    }
    lbl_8050EC80.mEntries[lbl_8050EC80.mIndex].unk_0x14 |= 1 << (index * 4 + bit);
}

BOOL fn_8019CE40(s32 index, s32 bit) {
    u32 mask;

    if (index < 0 || index > 7) {
        return FALSE;
    }
    if (bit < 0 || bit > 3) {
        return FALSE;
    }
    mask = 1 << (index * 4 + bit);
    return (mask & lbl_8050EC80.mEntries[lbl_8050EC80.mIndex].unk_0x14) != 0;
}

void fn_8019CEAC(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0xB0) = arg1;
}

s32 fn_8019CEB4(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0xB0);
}

void fn_8019CEBC(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x28C) = arg1;
}

void fn_8019CEC4(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x2F8) = arg1;
}

void fn_8019CECC(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void fn_8019CEE8(u8 arg0) {
    lbl_80529DEC.unk_0x24D = arg0;
}

void fn_8019CEF8(UnkStruct_8019CEF8* self, s32 arg1, s32 arg2, f32 arg3) {
    self->unk_0x250 = arg1;
    self->unk_0x254 = arg3;
    self->unk_0x24C = arg2;
}

