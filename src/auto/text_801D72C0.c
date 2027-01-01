// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
} SinCosEntry;

typedef struct UnkActor {
    /* 0x00 */ u8 unk_0x00[0x3C];
    /* 0x3C */ Vec3f mVelocity;
} UnkActor;

/* same object as in text_801D74E0.c */
typedef struct UnkStruct_801D72C0 {
    /* 0x00 */ s32 mIds[16];
    /* 0x40 */ s32 mLayer;
    /* 0x44 */ s32 mState;
    /* 0x48 */ Vec3f mPos;
    /* 0x54 */ s16 mAngle;
    /* 0x56 */ s16 unk_0x56;
    /* 0x58 */ u8 unk_0x58;
    /* 0x5C */ f32 mRadius;
    /* 0x60 */ f32 unk_0x60;
    /* 0x64 */ s32 unk_0x64;
} UnkStruct_801D72C0;

extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern f32 lbl_80539D44[];         // __float_epsilon
extern const f32 lbl_8053F150;     // 0.0f
extern const f32 lbl_8053F158;     // 32.0f
extern const f32 lbl_8053F160;     // 0.5f
extern const f32 lbl_8053F164;     // 3.0f
extern const f32 lbl_8053F16C;     // -22.0f
extern const f32 lbl_8053F170;     // -25.0f
extern const f32 lbl_8053F18C;

u8 fn_801CD2F8(s32 layer);
void* fn_801F856C(void); /* actor manager */
UnkActor* fn_801F666C(void* manager, s32 id);

static inline f32 sinS(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 cosS(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].cos;
}

static inline f32 invSqrt(f32 x) {
    f32 guess;

    if (x <= 0.0f) {
        return x;
    }
    guess = __frsqrte(x);
    x = 0.5f * guess * (3.0f - x * (guess * guess));
    return x;
}

static inline void Vec3f_set(Vec3f* v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    *(__vec2x32float__*)&dst->x = *(const __vec2x32float__*)&src->x;
    dst->z = src->z;
}

static inline void Vec3f_sub(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x - *(const __vec2x32float__*)&other->x;
    self->z -= other->z;
}

static inline void Vec3f_scale(Vec3f* self, f32 scale) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x * scale;
    self->z *= scale;
}

static inline f32 Vec3f_lengthSq(const Vec3f* v) {
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline void Vec3f_normalize(Vec3f* self) {
    f32 lengthSq = Vec3f_lengthSq(self);

    if (!(lengthSq <= 32.0f * lbl_80539D44[0])) {
        lengthSq = invSqrt(lengthSq);
        Vec3f_scale(self, lengthSq);
    }
}

static inline void Vec3f_rotate(Vec3f* dst, const Vec3f* center, f32 x, f32 y, s16 angle) {
    f32 sin = sinS(angle);
    f32 cos = cosS(angle);

    Vec3f_set(dst, center->x + (x * cos - y * sin), center->y + (x * sin + y * cos), center->z);
}

void fn_801D72C0(UnkStruct_801D72C0* self, const Vec3f* pos) {
    s32 i;

    Vec3f_set(&self->mPos, pos->x, lbl_8053F16C + pos->y, pos->z);
    if (fn_801CD2F8(self->mLayer)) {
        self->mPos.y = lbl_8053F170 + pos->y;
    }

    for (i = 0; i < 16; i++) {
        s32 id = self->mIds[i];

        if (id >= 0) {
            UnkActor* actor = fn_801F666C(fn_801F856C(), id);

            if (actor != NULL) {
                Vec3f dir;
                Vec3f velocity;
                s16 angle = self->mAngle + i * 0xFFF;
                f32 radius = self->mRadius;
                f32 sin = sinS(-angle);
                f32 cos = cosS(-angle);

                dir.z = self->mPos.z;
                dir.x = self->mPos.x + (lbl_8053F150 * cos - radius * sin);
                dir.y = self->mPos.y + (lbl_8053F150 * sin + radius * cos);
                Vec3f_sub(&dir, &self->mPos);
                Vec3f_normalize(&dir);
                Vec3f_scale(&dir, lbl_8053F18C);
                Vec3f_set(&velocity, dir.x, dir.y, lbl_8053F150);
                Vec3f_copy(&actor->mVelocity, &velocity);
            }
        }
    }
    self->mState = 4;
}
