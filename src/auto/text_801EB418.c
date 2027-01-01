// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on
#pragma cplusplus on

typedef struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
} SinCosEntry; // size: 0x8

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size: 0xC

typedef struct JPAEmitterManager JPAEmitterManager;

typedef struct JPABaseEmitter {
    /* 0x00 */ u8 unk_0x00[0xBB];
    /* 0xBB */ u8 mAlpha; /* name inferred */
} JPABaseEmitter;

typedef struct UnkStruct_8053AB10_0x28 {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ JPAEmitterManager* unk_0x0C;
} UnkStruct_8053AB10_0x28;

/* ring of seven effects around a center one, constructed by fn_801EB950 */
typedef struct UnkStruct_801EB950 {
    /* 0x00 */ Vec3f mPos;
    /* 0x0C */ s32 unk_0x0C;
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ u8 unk_0x14[0x34 - 0x14];
    /* 0x34 */ JPABaseEmitter* mEffects[7];
    /* 0x50 */ JPABaseEmitter* mCenterEffect;
    /* 0x54 */ f32 mAlpha;
    /* 0x58 */ f32 mTargetAlpha;
    /* 0x5C */ u8 unk_0x5C;
    /* 0x5E */ s16 mAngle;
} UnkStruct_801EB950;

extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern const f32 lbl_8053F678;     /* 0.0f */
extern const f32 lbl_8053F690;
extern const f32 lbl_8053F694;
extern const f32 lbl_8053F698; /* 14.0f */

extern "C" {
void fn_800EC240(JPAEmitterManager* self, JPABaseEmitter* emitter); // JPAEmitterManager::forceDeleteEmitter
UnkStruct_8053AB10_0x28* fn_8013C824(void);
u8 fn_8013CB44(JPABaseEmitter* emitter, const Vec3f* pos, s32 layer, s32 priority, u8 checkHeight);
s32 fn_801CD950(f32* value, f32 target, f32 step);
}

static inline f32 sinShort(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 cosShort(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].cos;
}

static inline void rotate(f32* outX, f32* outY, f32 x, f32 y, s16 angle) {
    f32 sin = sinShort(angle);
    f32 cos = cosShort(angle);
    f32 rotatedY = x * sin + y * cos;
    f32 rotatedX = x * cos - y * sin;

    *outX = rotatedX;
    *outY = rotatedY;
}

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static inline void Vec3f_set(Vec3f* vec, f32 x, f32 y, f32 z) {
    vec->x = x;
    vec->y = y;
    vec->z = z;
}

static inline void updateEffect(JPABaseEmitter** effect, const Vec3f* pos, s32 layer, s32 priority) {
    fn_8013CB44(*effect, pos, layer, priority, 1);
}

static inline void deleteEffect(JPABaseEmitter** effect) {
    JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;

    fn_800EC240(manager, *effect);
    *effect = 0;
}

static inline void moveEffect(JPABaseEmitter** effect, const Vec3f* pos, s32 layer, s32 priority, bool isFinished, u8 alpha) {
    if (*effect != 0) {
        if (isFinished) {
            deleteEffect(effect);
        } else {
            fn_8013CB44(*effect, pos, layer, priority, 1);
            (*effect)->mAlpha = alpha;
        }
    }
}

static inline JPABaseEmitter*& getEffect(UnkStruct_801EB950* self, s32 index) {
    return self->mEffects[index];
}

static inline u8 isFadedOut(const UnkStruct_801EB950* self) {
    u8 result = FALSE;

    if (self->unk_0x5C != 0 && lbl_8053F678 == self->mAlpha) {
        result = TRUE;
    }
    return result;
}

extern "C" void fn_801EB418(UnkStruct_801EB950* __restrict self, const Vec3f* __restrict pos) {
    bool isFinished;
    u8 alpha;
    s32 i;
    f32 x;
    f32 offsetY;
    f32 y;
    f32 z;
    f32 offsetX;

    self->mPos = *pos;
    self->mAngle += 0x16A;
    if (self->mAlpha != self->mTargetAlpha) {
        f32 step = lbl_8053F690;

        if (self->mAlpha > self->mTargetAlpha) {
            step = lbl_8053F694;
        }
        fn_801CD950(&self->mAlpha, self->mTargetAlpha, step);
    }

    isFinished = isFadedOut(self) ? true : false;
    alpha = (s32)self->mAlpha;
    offsetX = lbl_8053F678;
    z = pos->z;
    y = pos->y;
    offsetY = lbl_8053F698;
    x = pos->x;

    for (i = 0; i < 7; i++) {
        Vec3f effectPos;
        f32 rotatedX;
        f32 rotatedY;

        rotate(&rotatedX, &rotatedY, offsetX, offsetY, -(s16)(self->mAngle + i * 0x1F70));
        effectPos.z = z;
        effectPos.y = y + rotatedY;
        effectPos.x = x + rotatedX;

        if (getEffect(self, i) != 0) {
            if (isFinished) {
                deleteEffect(&getEffect(self, i));
            } else {
                updateEffect(&getEffect(self, i), &effectPos, self->unk_0x0C, self->unk_0x10);
                getEffect(self, i)->mAlpha = alpha;
            }
        }
        if (i == 0 && self->mCenterEffect != 0) {
            if (isFinished) {
                deleteEffect(&self->mCenterEffect);
            } else {
                updateEffect(&self->mCenterEffect, &effectPos, self->unk_0x0C, self->unk_0x10);
                self->mCenterEffect->mAlpha = alpha;
            }
        }
    }
}
