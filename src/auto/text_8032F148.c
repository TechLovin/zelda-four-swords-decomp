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

#pragma cplusplus on

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct UnkBox {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
}; // size 0x10

struct UnkScene {
    const UnkBox& getLayerBox(int layer) const { return layer < 8 ? unk_0xCC : unk_0xDC; }

    /* 0x00 */ u8 unk_0x00[0xCC];
    /* 0xCC */ UnkBox unk_0xCC; // layers 0-7
    /* 0xDC */ UnkBox unk_0xDC; // layers 8 and up
};

struct UnkActor {
    s32 getLayer() const { return mLayer; }

    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
};

extern "C" {
extern f32 lbl_80534C00[];       // atan table
extern f32 lbl_80539D38[];       // __float_nan
extern const f32 lbl_80541E98;   // -1.0f
extern const f32 lbl_80541E9C;   // 0.0f
extern const f64 lbl_80541EA0;   // 0.5
extern const f64 lbl_80541EA8;   // 3.0
extern const f64 lbl_80541EB0;   // 0.0
extern const f32 lbl_80541EB8;   // 32768.0f / 3.1415927f

f32 fn_80093340(const f32* table, f32 y, f32 x); // atan2, in radians
UnkActor* fn_801F666C(void* manager, s32 id);
s32 fn_801F681C(u16 angle); // direction (0-3) of an angle
void* fn_801F856C(void);    // actor manager
u8 fn_8022D534(s32 player);
u8 fn_8022DCD8(s32 player);
u8 fn_8022F478(s32 player);
u8 fn_80236B50(s32 player);
s32 fn_8023DE58(s32 player);    // the player's layer
Vec3f* fn_8023E724(s32 player); // the player's position
u8 fn_8023F264(s32 player);
UnkScene* fn_802D6A9C(void);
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

static inline u16 atan2Angle(f32 y, f32 x) {
    f32 radians = fn_80093340(lbl_80534C00, y, x);
    return radians * lbl_80541EB8;
}

static inline f32 getLength(f32 x, f32 y) {
    f32 length = x * x + y * y;
    return sqrtf(length);
}

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8032F148(void* self, s32 id, u16* outAngle, s32* outDirection, f32* outDistance, s32* outPlayer, s32 player) {
    UnkActor* actor = fn_801F666C(fn_801F856C(), id);
    f32 distance = lbl_80541E98;
    u16 angle = 0;
    s32 found = -1;
    s32 layerMatch;

    if (actor == NULL) {
        if (outDirection != NULL) {
            *outDirection = -1;
        }
        if (outPlayer != NULL) {
            *outPlayer = -1;
        }
        return;
    }

    layerMatch = 0;
    if (fn_8023DE58(player) < 8 && actor->mLayer == 8) {
        layerMatch = 2;
    } else if (actor->getLayer() == fn_8023DE58(player)) {
        layerMatch = 1;
    }

    if (fn_8023F264(player) && !fn_8022DCD8(player) && layerMatch != 0 && !fn_8022F478(player) && !fn_80236B50(player) &&
        !fn_8022D534(player)) {
        f32 dx;
        f32 dy;

        if (layerMatch == 1) {
            dx = actor->mPos.x - fn_8023E724(player)->x;
            dy = actor->mPos.y - fn_8023E724(player)->y;
        } else {
            s32 layer = fn_8023DE58(player);
            UnkBox box = fn_802D6A9C()->getLayerBox(layer);

            dx = actor->mPos.x - (fn_8023E724(player)->x - box.left);
            dy = actor->mPos.y - (fn_8023E724(player)->y - box.top);
        }
        distance = getLength(dx, dy);
        angle = atan2Angle(-dx, -dy);
        found = player;
    }

    if (found < 0) {
        if (outDirection != NULL) {
            *outDirection = -1;
        }
        if (outPlayer != NULL) {
            *outPlayer = -1;
        }
        return;
    }

    if (outAngle != NULL) {
        *outAngle = angle;
    }
    if (outDirection != NULL) {
        *outDirection = fn_801F681C(angle);
    }
    if (outDistance != NULL) {
        *outDistance = distance;
    }
    if (outPlayer != NULL) {
        *outPlayer = found;
    }
}
#pragma cplusplus reset
