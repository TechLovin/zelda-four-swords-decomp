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

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7F];
    /* 0x7F */ u8 unk_0x7F;
} UnkStruct_8053AAF8;

typedef struct UnkPlayer {
    /* 0x000 */ u8 unk_0x000[0x8];
    /* 0x008 */ Vec3f mPos;
    /* 0x014 */ u8 unk_0x014[0x338 - 0x14];
    /* 0x338 */ Vec3f unk_0x338; /* follows mPos, or a point 16 units ahead */
    /* 0x344 */ u8 unk_0x344[0x3DC - 0x344];
    /* 0x3DC */ s32 mDirection;
    /* 0x3E0 */ u8 unk_0x3E0[0xB90 - 0x3E0];
    /* 0xB90 */ f32 unk_0xB90;
} UnkPlayer;

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern f32 lbl_80539D44[];       // __float_epsilon
extern const f32 lbl_80540410;   /* 0.0f */
extern const f32 lbl_8054041C;   /* 0.5f */
extern const f32 lbl_80540420;   /* 3.0f */
extern const f32 lbl_8054042C;   /* 16.0f */
extern const f32 lbl_80540430;
extern const f32 lbl_80540434;
extern const f32 lbl_80540438;   /* 32.0f */

f32 fn_80047090(const Vec3f* vec); /* PSVECMag */
u8 fn_80241200(UnkPlayer* player);
s32 fn_80241794(UnkPlayer* player);
}

static inline void Vec3f_addTo(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}

static inline void Vec3f_subFrom(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x - *(const __vec2x32float__*)&other->x;
    self->z -= other->z;
}

static inline Vec3f operator-(const Vec3f& a, const Vec3f& b) {
    Vec3f result(a);

    Vec3f_subFrom(&result, &b);
    return result;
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

    if (x <= lbl_80540410) {
        return x;
    }
    guess = __frsqrte(x);
    return lbl_8054041C * guess * (lbl_80540420 - x * (guess * guess));
}

static inline void Vec3f_normalize(Vec3f* self) {
    f32 squared = Vec3f_squared(self);

    if (!(squared <= lbl_80540438 * lbl_80539D44[0])) {
        Vec3f_scale(self, invSqrt(squared));
    }
}
