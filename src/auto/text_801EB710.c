// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct SinCosEntry {
    f32 sin;
    f32 cos;
} SinCosEntry;

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkEffect {
    /* 0x00 */ u8 unk_0x00[0xBB];
    /* 0xBB */ u8 mAlpha; /* name inferred */
} UnkEffect;

/* ring of seven effects around a center one, constructed by fn_801EB950 */
typedef struct UnkStruct_801EB950 {
    /* 0x00 */ Vec3f mPos;
    /* 0x0C */ s32 unk_0x0C;
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ u8 unk_0x14[0x34 - 0x14];
    /* 0x34 */ UnkEffect* mEffects[7];
    /* 0x50 */ UnkEffect* mCenterEffect;
    /* 0x54 */ f32 mAlpha;
    /* 0x58 */ f32 mTargetAlpha;
    /* 0x5C */ u8 unk_0x5C;
    /* 0x5E */ s16 mAngle;
} UnkStruct_801EB950;

extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern const f32 lbl_8053F678; /* 0.0f */
extern const f32 lbl_8053F67C; /* 1.0f */
extern const f32 lbl_8053F698; /* 14.0f */

UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);

static inline f32 sinShort(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 cosShort(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].cos;
}

static inline u8 getAlpha(const UnkStruct_801EB950* self) {
    return (s32)self->mAlpha;
}

static inline s16 getAngle(const UnkStruct_801EB950* self, s32 index) {
    return self->mAngle + index * 0x1F70;
}

static inline UnkEffect* createEffect(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4) {
    return fn_8013CC50(layer, pos, id, arg3, arg4, NULL, NULL, 1, lbl_8053F67C);
}

static inline void rotate(f32* outX, f32* outY, f32 x, f32 y, s16 angle) {
    f32 sin = sinShort(angle);
    f32 cos = cosShort(angle);
    f32 rotatedY = x * sin + y * cos;
    f32 rotatedX = x * cos - y * sin;

    *outX = rotatedX;
    *outY = rotatedY;
}

static inline void startEffect(UnkEffect** effect, s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, u8 alpha, f32 scale) {
    if (*effect == NULL) {
        *effect = fn_8013CC50(layer, pos, id, arg3, arg4, NULL, NULL, 1, scale);
        if (*effect != NULL) {
            (*effect)->mAlpha = alpha;
        }
    }
}

static inline void createEffectAt(UnkStruct_801EB950* self, s32 i, s32 layer, f32 x, f32 y, f32 z, u8 alpha) {
    Vec3f effectPos;
    f32 offsetX;
    f32 offsetY;

    rotate(&offsetX, &offsetY, lbl_8053F678, lbl_8053F698, -getAngle(self, i));
    effectPos.z = z;
    effectPos.y = y + offsetY;
    effectPos.x = x + offsetX;

    startEffect(&self->mEffects[i], layer, &effectPos, i + 0x233, self->unk_0x0C, self->unk_0x10, alpha, lbl_8053F67C);
    if (i == 0) {
        startEffect(&self->mCenterEffect, layer, &effectPos, 0x23A, self->unk_0x0C, self->unk_0x10, alpha, lbl_8053F67C);
    }
}

static inline void createEffects(UnkStruct_801EB950* self, s32 layer, f32 x, f32 y, f32 z, u8 alpha) {
    f32 offsetX = lbl_8053F678;
    f32 offsetY = lbl_8053F698;
    s32 i;

    for (i = 0; i < 7; i++) {
        s16 angle = -getAngle(self, i);
        f32 sin = sinShort(angle);
        f32 cos = cosShort(angle);
        f32 rotatedY;
        f32 rotatedX;
        Vec3f effectPos;

        rotatedX = offsetX * cos - offsetY * sin;
        rotatedY = offsetX * sin + offsetY * cos;
        effectPos.x = x + rotatedX;
        effectPos.y = y + rotatedY;
        effectPos.z = z;

        if (self->mEffects[i] == NULL) {
            self->mEffects[i] = createEffect(layer, &effectPos, i + 0x233, self->unk_0x0C, self->unk_0x10);
            if (self->mEffects[i] != NULL) {
                self->mEffects[i]->mAlpha = alpha;
            }
        }
        if (i == 0 && self->mCenterEffect == NULL) {
            self->mCenterEffect = createEffect(layer, &effectPos, 0x23A, self->unk_0x0C, self->unk_0x10);
            if (self->mCenterEffect != NULL) {
                self->mCenterEffect->mAlpha = alpha;
            }
        }
    }
}

static inline UnkEffect* spawnEffect(const UnkStruct_801EB950* self, s32 layer, const Vec3f* pos, u16 id, f32 scale) {
    return fn_8013CC50(layer, pos, id, self->unk_0x0C, self->unk_0x10, NULL, NULL, 1, scale);
}

static inline void spawnEffects(UnkStruct_801EB950* self, s32 layer, f32 x, f32 y, f32 z, f32 radius) {
    f32 offsetX = lbl_8053F678;
    u8 alpha = getAlpha(self);
    s32 i;

    for (i = 0; i < 7; i++) {
        Vec3f effectPos;
        f32 rotatedX;
        f32 rotatedY;

        rotate(&rotatedX, &rotatedY, offsetX, radius, -getAngle(self, i));
        effectPos.z = z;
        effectPos.y = y + rotatedY;
        effectPos.x = x + rotatedX;

        if (self->mEffects[i] == NULL) {
            self->mEffects[i] = spawnEffect(self, layer, &effectPos, i + 0x233, lbl_8053F67C);
            if (self->mEffects[i] != NULL) {
                self->mEffects[i]->mAlpha = alpha;
            }
        }
        if (i == 0 && self->mCenterEffect == NULL) {
            self->mCenterEffect = spawnEffect(self, layer, &effectPos, 0x23A, lbl_8053F67C);
            if (self->mCenterEffect != NULL) {
                self->mCenterEffect->mAlpha = alpha;
            }
        }
    }
}

#pragma cplusplus on
extern "C" SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern "C" const f32 lbl_8053F678; /* 0.0f */
extern "C" const f32 lbl_8053F67C; /* 1.0f */
extern "C" const f32 lbl_8053F698; /* 14.0f */
extern "C" UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
extern "C" void fn_801EB710(UnkStruct_801EB950* self, s32 layer, const Vec3f* pos) {
    f32 z;
    f32 y;
    f32 x;

    x = pos->x;
    y = pos->y;
    z = pos->z;
    self->mPos.x = x;
    self->mPos.y = y;
    self->mPos.z = z;
    self->unk_0x5C = 0;

    u8 alpha = getAlpha(self);
    for (s32 i = 0; i < 7; i++) {
        createEffectAt(self, i, layer, x, y, z, alpha);
    }
}
