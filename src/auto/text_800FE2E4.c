// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkEntry_800FD498 {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ s32 mType;
    /* 0x08 */ u8 unk_0x08[0x4];
    /* 0x0C */ Vec3f mPos;
    /* 0x18 */ u8 unk_0x18[0x78];
    /* 0x90 */ u32 mFlags;
} UnkEntry_800FD498;

typedef struct UnkStruct_800FD498 {
    /* 0x00 */ u8 unk_0x00;
    /* 0x01 */ u8 unk_0x01;
    /* 0x02 */ u8 mCount;
    /* 0x03 */ u8 mNearest;
    /* 0x04 */ UnkEntry_800FD498* mEntries[1];
} UnkStruct_800FD498;

extern const f32 lbl_8053C0D8;

f32 fn_80047090(const Vec3f* vec); /* PSVECMag */

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void Vec3f_subFrom(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x - *(const __vec2x32float__*)&other->x;
    self->z -= other->z;
}

/* same as fn_800FE25C */
static inline s32 getEntryType(UnkStruct_800FD498* self, u8 idx) {
    if (idx == 0xFF) {
        return self->mEntries[self->mNearest]->mType;
    }
    return self->mEntries[idx]->mType;
}
