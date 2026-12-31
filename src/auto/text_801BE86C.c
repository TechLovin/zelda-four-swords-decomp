// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    f32 x;
    f32 y;
} Vec2f;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct SinCosEntry {
    f32 sin;
    f32 cos;
} SinCosEntry;

typedef struct UnkActor_801BE86C {
    /* 0x000 */ u8 unk_0x0[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x8[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x18[0x24];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x48[0x4C];
    /* 0x094 */ u16 unk_0x94;
    /* 0x096 */ u8 unk_0x96[0x102];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x10C];
    /* 0x2A8 */ s16 mAngle;
} UnkActor_801BE86C;

extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern f32 lbl_80539D44[];         /* __float_epsilon */
extern const f32 lbl_8053ECA4;
extern const f32 lbl_8053ECA8;
extern const f32 lbl_8053ECAC;
extern const f32 lbl_8053ECD8; /* 32.0f */
extern const f32 lbl_8053ECDC; /* 0.0f */
extern const f32 lbl_8053ECE0; /* 0.5f */
extern const f32 lbl_8053ECE4; /* 3.0f */
extern const f32 lbl_8053ECE8; /* speed */

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);

static inline s32 spawnActor(s32 type, s32 layer, const Vec3f* pos, s32 params) {
    return fn_801F9484(fn_801F856C(), type, layer, pos, params, -1, -1);
}

static inline UnkActor_801BE86C* getActor(s32 id) {
    return id >= 0 ? (UnkActor_801BE86C*)fn_801F666C(fn_801F856C(), id) : NULL;
}

static inline f32 getSin(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 getCos(s16 angle) {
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

static inline f32 lengthSquared(f32 x, f32 y) {
    return x * x + y * y;
}

static inline void Vec2f_set(Vec2f* self, f32 x, f32 y) {
    self->x = x;
    self->y = y;
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    *(__vec2x32float__*)&dst->x = *(const __vec2x32float__*)&src->x;
    dst->z = src->z;
}

/* sends actor off along angle, on the ellipse it was spawned on */
static inline void launch(UnkActor_801BE86C* actor, BOOL inFront, s16 angle) {
    Vec3f velocity;
    Vec2f dir;
    f32 lengthSq;

    actor->unk_0x94 = inFront;
    Vec2f_set(&dir, 10.0f * getSin(angle), 6.0f * getCos(angle));
    lengthSq = lengthSquared(dir.x, dir.y);
    if (!(lengthSq <= 32.0f * lbl_80539D44[0])) {
        lengthSq = invSqrt(lengthSquared(dir.x, dir.y));
        dir.x *= lengthSq;
        dir.y *= lengthSq;
    }
    dir.x *= 10.5f;
    dir.y *= 10.5f;
    Vec3f_set(&velocity, dir.x, dir.y, 0.0f);
    Vec3f_copy(&actor->mVelocity, &velocity);
}

void fn_801BE86C(UnkActor_801BE86C* self) {
    Vec3f pos;
    s32 id;

    Vec3f_set(&pos, 10.0f * getSin(self->mAngle) + self->mPos.x, -15.0f + (6.0f * getCos(self->mAngle) + self->mPos.y), self->mPos.z);
    id = spawnActor('LNBM', self->mLayer, &pos, self->unk_0x198);
    if (id >= 0) {
        UnkActor_801BE86C* actor = fn_801F666C(fn_801F856C(), id);

        if (actor != NULL) {
            Vec3f velocity;
            Vec2f dir;
            f32 lengthSq;
            s16 angle;
            BOOL inFront = FALSE;

            if (pos.y >= -15.0f + self->mPos.y) {
                inFront = TRUE;
            }
            angle = self->mAngle;
            actor->unk_0x94 = inFront;

            Vec2f_set(&dir, 10.0f * getSin(angle), 6.0f * getCos(angle));
            lengthSq = lengthSquared(dir.x, dir.y);
            if (!(lengthSq <= 32.0f * lbl_80539D44[0])) {
                lengthSq = invSqrt(lengthSquared(dir.x, dir.y));
                dir.x *= lengthSq;
                dir.y *= lengthSq;
            }
            dir.x *= 10.5f;
            dir.y *= 10.5f;
            Vec3f_set(&velocity, dir.x, dir.y, 0.0f);
            Vec3f_copy(&actor->mVelocity, &velocity);
        }
    }
}
