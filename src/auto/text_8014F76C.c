// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x3C];
    /* 0x03C */ Vec3f unk_0x03C;
    /* 0x048 */ u8 unk_0x048[0x250 - 0x48];
    /* 0x250 */ s32 unk_0x250; /* actor ID, -1 for none */
} UnkActor;

extern const f32 lbl_8053D1D4; /* 0.0f */
extern const f32 lbl_8053D1EC;

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);

static inline void Vec3f_set(Vec3f* dst, f32 x, f32 y, f32 z) {
    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

#pragma cplusplus on
struct TVec3f {
    TVec3f(f32 x_, f32 y_, f32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    TVec3f& operator=(const TVec3f& other) {
        (__vec2x32float__&)x = (const __vec2x32float__&)other.x;
        z = other.z;
        return *this;
    }

    f32 x;
    f32 y;
    f32 z;
};
#pragma cplusplus reset

void fn_8014F76C(UnkActor* self) {
    s32 id = self->unk_0x250;

    if (id >= 0) {
        UnkActor* actor = fn_801F666C(fn_801F856C(), id);

        if (actor != NULL) {
            Vec3f vec;

            Vec3f_set(&vec, lbl_8053D1D4, lbl_8053D1D4, lbl_8053D1D4);
            vec.z = lbl_8053D1EC;
            Vec3f_copy(&actor->unk_0x03C, &vec);
            self->unk_0x250 = -1;
            fn_801F0E34(self, 0x40008, 0);
        }
    }
}
