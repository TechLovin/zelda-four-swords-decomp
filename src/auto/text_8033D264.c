// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct Box2f {
    /* 0x0 */ f32 minX;
    /* 0x4 */ f32 minY;
    /* 0x8 */ f32 maxX;
    /* 0xC */ f32 maxY;
} Box2f; // size 0x10

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 unk_0x004;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x24];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x18];
    /* 0x060 */ Box2f mBounds;
    /* 0x070 */ u8 unk_0x070[0x128];
    /* 0x198 */ s32 unk_0x198;
} UnkActor;

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    *(__vec2x32float__*)&dst->x = *(const __vec2x32float__*)&src->x;
    dst->z = src->z;
}

static inline void Vec3f_add(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    *(__vec2x32float__*)&dst->x = *(__vec2x32float__*)&dst->x + *(const __vec2x32float__*)&src->x;
    dst->z += src->z;
}

static inline void Vec3f_set(Vec3f* dst, f32 x, f32 y, f32 z) {
    dst->x = x;
    dst->y = y;
    dst->z = z;
}

#pragma exceptions on
extern const Vec3f lbl_80471E28[4];
extern const f32 lbl_805421B0;
u8 fn_801F2618(UnkActor* actor, Vec3f* normal, s32 arg2);
s32 fn_8022CAF8(s32 index);
u8 fn_8022F478(s32 index);
s32 fn_80238CB4(s32 index);
u8 fn_8023B0F4(s32 index, const Box2f* box, s32 arg2, f32 arg3, s32 arg4);
u8 fn_8033D264(UnkActor* actor, u8 direction) {
    Vec3f oldPos;
    Vec3f normal;
    Box2f box;
    u8 result = FALSE;
    s32 i;

    Vec3f_set(&actor->mVelocity, lbl_80471E28[direction].x, lbl_80471E28[direction].y, lbl_80471E28[direction].z);
    Vec3f_copy(&oldPos, &actor->mPos);
    Vec3f_add(&actor->mPos, &actor->mVelocity);
    Vec3f_set(&normal, lbl_805421B0, lbl_805421B0, lbl_805421B0);

    if (fn_801F2618(actor, &normal, 0)) {
        switch (direction) {
            case 0:
                if (normal.x >= lbl_805421B0) {
                    result = TRUE;
                }
                break;
            case 1:
                if (normal.x <= lbl_805421B0) {
                    result = TRUE;
                }
                break;
            case 2:
                if (normal.y >= lbl_805421B0) {
                    result = TRUE;
                }
                break;
            case 3:
                if (normal.y <= lbl_805421B0) {
                    result = TRUE;
                }
                break;
        }
    } else {
        result = TRUE;
    }

    if (!result) {
        result = TRUE;
        box.minX = actor->mBounds.minX;
        box.minY = actor->mBounds.minY;
        box.maxX = actor->mBounds.maxX;
        box.maxY = actor->mBounds.maxY;
        box.minX += actor->mPos.x;
        box.maxX += actor->mPos.x;
        box.minY += actor->mPos.y;
        box.maxY += actor->mPos.y;
        for (i = 0; i < 4; i++) {
            if (fn_8023B0F4(i, &box, actor->unk_0x004, lbl_805421B0, 0) &&
                (fn_8022CAF8(i) != 5 || !fn_8022F478(i)) && actor->unk_0x198 != fn_80238CB4(i)) {
                result = FALSE;
            }
        }
    }

    Vec3f_copy(&actor->mPos, &oldPos);
    Vec3f_set(&actor->mVelocity, lbl_805421B0, lbl_805421B0, lbl_805421B0);
    return result;
}
