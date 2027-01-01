// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#define FP_NAN 1
#define FP_INFINITE 2
#define FP_ZERO 3
#define FP_NORMAL 4
#define FP_SUBNORMAL 5

#pragma cplusplus on

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct UnkActor {
    s32 getLayer() const { return mLayer; }

    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x198 - 0x18];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x264 - 0x19C];
    /* 0x264 */ f32 mTargetDistance;
    /* 0x268 */ u16 mTargetAngle;
    /* 0x26C */ s32 mTargetDirection; // 0-3, from fn_801F681C
    /* 0x270 */ s32 mTargetPlayer;
};

extern "C" {
extern f32 lbl_80534C00[];     // atan table
extern f32 lbl_80539D38[];     // __float_nan
extern const f32 lbl_80542418; // 32768.0f / 3.1415927f

f32 fn_80093340(const f32* table, f32 y, f32 x); // atan2, in radians
void fn_801EEC98(UnkActor* self, s32 id, u16* angle, s32* direction, f32* distance, s32* player, s32 arg6, s32 arg7);
s32 fn_801F681C(u16 angle); // direction (0-3) of an angle
u8 fn_8022B7C4(s32 player);
s32 fn_8022CAF8(s32 player);
u8 fn_80233E40(s32 player);
s32 fn_8023DE58(s32 player);    // the player's layer
Vec3f* fn_8023E724(s32 player); // the player's position
}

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

static inline s32 atan2Angle(f32 y, f32 x) {
    f32 radians = fn_80093340(lbl_80534C00, y, x);
    return radians * lbl_80542418;
}

static inline f32 getLength(f32 x, f32 y) {
    f32 length = x * x + y * y;
    return sqrtf(length);
}

#pragma cplusplus reset

#pragma cplusplus on
extern "C" s32 fn_80346330(UnkActor* self) {
    self->mTargetDistance = 0.0f;
    self->mTargetAngle = 0;
    self->mTargetDirection = -1;
    self->mTargetPlayer = -1;
    fn_801EEC98(self, self->mId, &self->mTargetAngle, &self->mTargetDirection, &self->mTargetDistance, &self->mTargetPlayer, 0, 0);

    if (self->mTargetDirection >= 0 && self->mTargetDistance < 32.0f && self->mTargetPlayer >= 0 &&
        (fn_80233E40(self->mTargetPlayer) == TRUE || fn_8022B7C4(self->mTargetPlayer) == TRUE)) {
        return TRUE;
    }

    for (s32 i = 0; i < 4; i++) {
        if (fn_8022CAF8(i) != 4 && fn_8022CAF8(i) != 5 && self->mTargetPlayer != i && self->getLayer() == fn_8023DE58(i) &&
            (fn_80233E40(i) == TRUE || fn_8022B7C4(i) == TRUE)) {
            f32 dx = self->mPos.x - fn_8023E724(i)->x;
            f32 dy = self->mPos.y - fn_8023E724(i)->y;

            if (getLength(dx, dy) < 32.0f) {
                self->mTargetDistance = getLength(dx, dy);
                self->mTargetAngle = atan2Angle(-dx, -dy);
                self->mTargetPlayer = i;
                self->mTargetDirection = fn_801F681C(self->mTargetAngle);
                return TRUE;
            }
        }
    }
    return FALSE;
}
#pragma cplusplus reset
