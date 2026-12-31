/* Functions from 0x802D6A9C to 0x802D6D70, found by decomp-toolkit. */
#include "common.h"

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f; // size 0x8

typedef struct UnkScene {
    /* 0x00000 */ u8 pad_0x00000[0x14];
    /* 0x00014 */ s32 unk_0x14;
    /* 0x00018 */ s32 unk_0x18;
    /* 0x0001C */ u8 pad_0x0001C[0xFD4C];
    /* 0x0FD68 */ u32 unk_0xFD68[10][10][32]; // bit flags; the first dimension is a guess
    /* 0x12F68 */ u8 pad_0x12F68[0x180];
    /* 0x130E8 */ Vec2f unk_0x130E8[8];
    /* 0x13128 */ s32 unk_0x13128[8];
    /* 0x13148 */ Vec2f unk_0x13148[8];
    /* 0x13188 */ u32 unk_0x13188[8];
    /* 0x131A8 */ u8 pad_0x131A8[0x4A];
    /* 0x131F2 */ u8 unk_0x131F2;
    /* 0x131F3 */ u8 unk_0x131F3;
    /* 0x131F4 */ u8 unk_0x131F4;
    /* 0x131F5 */ u8 pad_0x131F5[0x4];
    /* 0x131F9 */ u8 unk_0x131F9;
} UnkScene;

typedef struct UnkStruct_8053AAF8_04 {
    /* 0x00 */ u8 pad_0x00[0xC];
    /* 0x0C */ UnkScene* unk_0x0C;
} UnkStruct_8053AAF8_04;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 pad_0x00[0x4];
    /* 0x04 */ UnkStruct_8053AAF8_04* unk_0x04;
} UnkStruct_8053AAF8;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern s32 lbl_80539D44[]; // __float_epsilon
#define FLT_EPSILON (*(f32*)lbl_80539D44)
extern const f32 lbl_8054111C;
extern const f32 lbl_80541120;

static inline u8 isNearZero(f32 value, f32 range) {
    u8 result = FALSE;

    if (-range <= value && value <= range) {
        result = TRUE;
    }
    return result;
}

static inline u8 Vec2f_isNear(const Vec2f* a, const Vec2f* b, f32 range) {
    u8 result = FALSE;

    if (isNearZero(a->x - b->x, range) && isNearZero(a->y - b->y, range)) {
        result = TRUE;
    }
    return result;
}

static inline u8 Vec2f_equals(const Vec2f* a, const Vec2f* b) {
    return Vec2f_isNear(a, b, 32.0f * FLT_EPSILON);
}

static inline Vec2f* UnkScene_getEntryPos(UnkScene* self, s32 index) {
    return &self->unk_0x13148[index];
}

static inline u8 UnkScene_isEntryAt(UnkScene* self, s32 index, const Vec2f* pos) {
    return Vec2f_equals(&self->unk_0x13148[index], pos);
}

static inline void Vec2f_set(Vec2f* v, f32 x, f32 y) {
    v->x = x;
    v->y = y;
}

UnkScene* fn_802D6A9C(void) {
    return lbl_8053AAF8->unk_0x04->unk_0x0C;
}

void fn_802D6AAC(UnkScene* self, u8 value) {
    lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x131F9 = value;
}

BOOL fn_802D6AC4(UnkScene* self, s32 id) {
    s32 index = id / 32;
    s32 bit = id % 32;

    return ((1 << bit) & self->unk_0xFD68[self->unk_0x18][self->unk_0x14][index]) != 0;
}

void fn_802D6B24(UnkScene* self, s32 id, u8 value) {
    s32 index = id / 32;
    s32 bit = id % 32;

    if (value) {
        self->unk_0xFD68[self->unk_0x18][self->unk_0x14][index] |= 1 << bit;
    } else {
        u32 mask = -1;
        mask = getBitMask(bit) ^ mask;
        self->unk_0xFD68[self->unk_0x18][self->unk_0x14][index] &= mask;
    }
}

void fn_802D6BC8(UnkScene* self, u8 value) {
    lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x131F4 = value;
}

void fn_802D6BE0(UnkScene* self, u8 value) {
    lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x131F3 = value;
}

void fn_802D6BF8(UnkScene* self, u8 value) {
    lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x131F2 = value;
}

void fn_802D6C10(UnkScene* self, const Vec2f* pos, u32 id) {
    s32 i;

    for (i = 0; i < 8; i++) {
        if (id == fn_802D6A9C()->unk_0x13188[i]) {
            u8 isNear = FALSE;
            const Vec2f* entryPos = &fn_802D6A9C()->unk_0x13148[i];
            f32 range = 32.0f * FLT_EPSILON;

            if (isNearZero(entryPos->x - pos->x, range) && isNearZero(entryPos->y - pos->y, range)) {
                isNear = TRUE;
            }
            if (isNear) {
                Vec2f_set(&fn_802D6A9C()->unk_0x130E8[i], 0.0f, 0.0f);
                fn_802D6A9C()->unk_0x13128[i] = -1;
                Vec2f_set(&fn_802D6A9C()->unk_0x13148[i], 0.0f, 0.0f);
                fn_802D6A9C()->unk_0x13188[i] = -1;
                return;
            }
        }
    }
}

