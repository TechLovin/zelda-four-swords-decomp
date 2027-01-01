// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#define FP_NAN 1
#define FP_INFINITE 2
#define FP_ZERO 3
#define FP_NORMAL 4
#define FP_SUBNORMAL 5

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct JPABaseEmitter {
    /* 0x00 */ u8 unk_0x00[0xBB];
    /* 0xBB */ u8 mAlpha; /* name inferred */
} JPABaseEmitter;

typedef struct UnkActor_802E80A0 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x238 - 0x18];
    /* 0x238 */ JPABaseEmitter* mKeyEmitter; // follows the nearest key
    /* 0x23C */ JPABaseEmitter* unk_0x23C;
    /* 0x240 */ JPABaseEmitter* unk_0x240;
} UnkActor_802E80A0;

// 'KEY0' actor
typedef struct UnkKeyActor {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0xC4 - 0x18];
    /* 0x0C4 */ u8 mCarried; // name inferred
    /* 0x0C5 */ u8 unk_0x0C5[0xC8 - 0xC5];
    /* 0x0C8 */ s32 mPlayer;
    /* 0x0CC */ u8 unk_0x0CC[0x240 - 0xCC];
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ u8 unk_0x244[0x280 - 0x244];
    /* 0x280 */ s32 unk_0x280;
} UnkKeyActor;

extern f32 lbl_80539D38[]; // __float_nan
extern const f32 lbl_8054126C; // 1.0f
extern const f32 lbl_80541288;

u8 fn_8013CB44(JPABaseEmitter* emitter, const Vec3f* pos, s32 layer, s32 priority, u8 checkHeight);
JPABaseEmitter* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F78F4(void* manager, u32 name, s32 prevId); /* next actor id with that name, -1 if none */
void* fn_801F856C(void); /* actor manager */
Vec3f* fn_8023E7B0(s32 player);

static inline int fpclassifyf(f32 x) {
    switch (*(s32*)&x & 0x7F800000) {
    case 0x7F800000:
        if (*(s32*)&x & 0x007FFFFF) {
            return FP_NAN;
        } else {
            return FP_INFINITE;
        }
        break;
    case 0:
        if (*(s32*)&x & 0x007FFFFF) {
            return FP_SUBNORMAL;
        } else {
            return FP_ZERO;
        }
        break;
    }
    return FP_NORMAL;
}

static inline f32 sqrtf(f32 x) {
    if (x > 0.0f) {
        f64 guess = __frsqrte(x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        return x * guess;
    } else if (x < 0.0) {
        return lbl_80539D38[0];
    } else if (fpclassifyf(x) == FP_NAN) {
        return lbl_80539D38[0];
    }
    return x;
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    *(__vec2x32float__*)&dst->x = *(const __vec2x32float__*)&src->x;
    dst->z = src->z;
}

static inline f32 length(f32 x, f32 y) {
    return sqrtf(x * x + y * y);
}

/* finds the key closest to the actor; distances count up to 64 */
static inline void findNearestKey(UnkActor_802E80A0* self, Vec3f* pos, s32* nearestId, s32* minDistance) {
    s32 id = -1;

    while (TRUE) {
        UnkKeyActor* key;

        id = fn_801F78F4(fn_801F856C(), 'KEY0', id);
        if (id < 0) {
            break;
        }
        key = fn_801F666C(fn_801F856C(), id);
        if (key != NULL && key->unk_0x280 == 6 && key->unk_0x240 != 0) {
            s32 distance;

            Vec3f_copy(pos, &key->mPos);
            distance = length(pos->x - self->mPos.x, pos->y - self->mPos.y);
            if (distance > 64) {
                distance = 64;
            }
            if (*minDistance < 0) {
                *minDistance = distance;
                *nearestId = id;
            } else if (distance < *minDistance) {
                *minDistance = distance;
                *nearestId = id;
            }
        }
    }
}

void fn_802E80A0(UnkActor_802E80A0* self) {
    Vec3f pos;
    s32 nearestId = -1;
    s32 minDistance = -1;
    s32 id = -1;

    while (TRUE) {
        UnkKeyActor* key;

        if (!nextActorId('KEY0', &id)) {
            break;
        }
        key = fn_801F666C(fn_801F856C(), id);
        if (key != NULL && key->unk_0x280 == 6 && key->unk_0x240 != 0) {
            f32 dx;
            f32 dy;
            s32 distance;

            Vec3f_copy(&pos, &key->mPos);
            dx = pos.x - self->mPos.x;
            dy = pos.y - self->mPos.y;
            distance = sqrtf(dx * dx + dy * dy);
            if (distance > 64) {
                distance = 64;
            }
            if (minDistance < 0) {
                minDistance = distance;
                nearestId = id;
            } else if (distance < minDistance) {
                minDistance = distance;
                nearestId = id;
            }
        }
    }

    if (nearestId >= 0) {
        UnkKeyActor* key = fn_801F666C(fn_801F856C(), nearestId);
        s32 alpha = (64 - minDistance) * 4;

        Vec3f_copy(&pos, &key->mPos);
        if (self->mKeyEmitter == NULL) {
            self->mKeyEmitter = fn_8013CC50(self->mLayer, &pos, 0x314, 0, 2, NULL, NULL, 1, lbl_8054126C);
        }
        if (self->unk_0x23C == NULL) {
            self->unk_0x23C = fn_8013CC50(self->mLayer, &self->mPos, 0x312, 0, 0, NULL, NULL, 1, lbl_8054126C);
        }
        if (self->unk_0x240 == NULL) {
            self->unk_0x240 = fn_8013CC50(self->mLayer, &self->mPos, 0x313, 0, 0, NULL, NULL, 1, lbl_8054126C);
        }
        if (self->mKeyEmitter != NULL) {
            if (key->mCarried) {
                const Vec3f* playerPos = fn_8023E7B0(key->mPlayer);

                pos.x = playerPos->x;
                pos.y = playerPos->y;
                pos.z = playerPos->z;
                fn_8013CB44(self->mKeyEmitter, &pos, -1, 3, 1);
            } else {
                pos.z += lbl_80541288;
                fn_8013CB44(self->mKeyEmitter, &pos, 0, 0, 1);
            }
            self->mKeyEmitter->mAlpha = alpha;
        }
        if (self->unk_0x23C != NULL) {
            self->unk_0x23C->mAlpha = alpha;
        }
        if (self->unk_0x240 != NULL) {
            self->unk_0x240->mAlpha = alpha;
        }
    }
}
