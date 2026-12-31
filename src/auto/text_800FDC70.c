// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
struct Vec3f {
    Vec3f() {}
    Vec3f(const Vec3f& other) {
        __vec2x32float__ xy = *(const __vec2x32float__*)&other.x;
        f32 otherZ = other.z;

        *(__vec2x32float__*)&x = xy;
        z = otherZ;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
};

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

extern f32 lbl_80539D44[]; // __float_epsilon
extern const f32 lbl_8053C0B4; /* 0.5f */
extern const f32 lbl_8053C0B8; /* 0.0f */
extern const f32 lbl_8053C0BC; /* 32.0f */
extern const f32 lbl_8053C0C0; /* 3.0f */

extern "C" f32 fn_80047090(const Vec3f* vec); /* PSVECMag */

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

static inline void Vec3f_scale(Vec3f* self, f32 scale) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x * scale;
    self->z *= scale;
}

static inline f32 Vec3f_squared(const Vec3f* self) {
    return self->x * self->x + self->y * self->y + self->z * self->z;
}

static inline f32 invSqrt(f32 x) {
    f32 guess;

    if (x <= lbl_8053C0B8) {
        return x;
    }
    guess = __frsqrte(x);
    return lbl_8053C0B4 * guess * (lbl_8053C0C0 - x * (guess * guess));
}

static inline void Vec3f_normalize(Vec3f* self) {
    f32 squared = Vec3f_squared(self);

    if (!(squared <= lbl_8053C0BC * lbl_80539D44[0])) {
        Vec3f_scale(self, invSqrt(squared));
    }
}

static inline void Vec3f_sub(Vec3f* self, const Vec3f& a, const Vec3f& b) {
    Vec3f_copy(self, &a);
    Vec3f_subFrom(self, &b);
}

static inline Vec3f getEntryPos(const UnkStruct_800FD498* self, u8 idx) {
    if (idx == 0xFF) {
        return self->mEntries[self->mNearest]->mPos;
    }
    return self->mEntries[idx]->mPos;
}

extern "C" Vec3f fn_800FDC70(const UnkStruct_800FD498* self, const Vec3f* pos, s32 frames, u8 idx) {
    Vec3f step;
    f32 distance;

    Vec3f_sub(&step, getEntryPos(self, idx), *pos);
    distance = fn_80047090(&step);
    if (frames == 0) {
        return step;
    }
    Vec3f_normalize(&step);
    Vec3f_scale(&step, distance / frames);
    return step;
}
