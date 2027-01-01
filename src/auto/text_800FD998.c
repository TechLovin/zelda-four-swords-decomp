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

    void set(f32 newX, f32 newY, f32 newZ) {
        x = newX;
        y = newY;
        z = newZ;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
};

typedef struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
} SinCosEntry;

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

extern SinCosEntry lbl_8052EBC0[]; // JMath sin/cos table, 2048 entries
extern f32 lbl_80539D44[]; // __float_epsilon
extern const f32 lbl_8053C0B4; /* 0.5f */
extern const f32 lbl_8053C0B8; /* 0.0f */
extern const f32 lbl_8053C0BC; /* 32.0f */
extern const f32 lbl_8053C0C0; /* 3.0f */

extern "C" f32 fn_80047090(const Vec3f* vec); /* PSVECMag */

static inline void Vec3f_addTo(Vec3f* dst, const Vec3f* a, const Vec3f* b) {
    *(__vec2x32float__*)&dst->x = *(const __vec2x32float__*)&a->x + *(const __vec2x32float__*)&b->x;
    dst->z = a->z + b->z;
}

static inline void Vec3f_subTo(Vec3f* dst, const Vec3f* a, const Vec3f* b) {
    *(__vec2x32float__*)&dst->x = *(const __vec2x32float__*)&a->x - *(const __vec2x32float__*)&b->x;
    dst->z = a->z - b->z;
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

static inline Vec3f Vec3f_minus(const Vec3f& a, const Vec3f& b) {
    Vec3f result(a);

    Vec3f_subTo(&result, &result, &b);
    return result;
}

static inline f32 getCos(u16 angle) {
    return lbl_8052EBC0[angle >> 5].cos;
}

static inline Vec3f getEntryPos(const UnkStruct_800FD498* self, u8 idx) {
    if (idx == 0xFF) {
        return self->mEntries[self->mNearest]->mPos;
    }
    return self->mEntries[idx]->mPos;
}

extern "C" Vec3f fn_800FD998(const UnkStruct_800FD498* self, const Vec3f* pos, s32 frame, s32 frames, u8 idx) {
    Vec3f diff;
    Vec3f center;
    Vec3f target(getEntryPos(self, idx));
    Vec3f dir;
    Vec3f current;
    Vec3f previous;
    Vec3f step;
    f32 radius;
    u16 angleStep;

    Vec3f_addTo(&center, pos, &target);
    Vec3f_scale(&center, lbl_8053C0B4);
    Vec3f_subTo(&diff, &target, pos);
    radius = lbl_8053C0B4 * fn_80047090(&diff);
    if (frames == 0) {
        return diff;
    }
    if (frame == 0) {
        diff.set(lbl_8053C0B8, lbl_8053C0B8, lbl_8053C0B8);
        return diff;
    }

    angleStep = 0x8000 / frames;
    Vec3f_subTo(&dir, pos, &center);
    Vec3f_normalize(&dir);

    current.set(dir.x, dir.y, dir.z);
    Vec3f_scale(&current, radius * getCos(frame * angleStep));
    previous.set(dir.x, dir.y, dir.z);
    Vec3f_scale(&previous, radius * getCos((frame - 1) * angleStep));
    Vec3f_subTo(&step, &current, &previous);
    return step;
}
