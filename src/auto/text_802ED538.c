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

// A player being pulled to the actor.
typedef struct UnkPulledPlayer {
    /* 0x00 */ Vec3f mPos;
    /* 0x0C */ f32 mDistance; // left to the actor
    /* 0x10 */ s16 mAngle;    // from the actor to the player
    /* 0x12 */ u8 mActive;
} UnkPulledPlayer; // size 0x14

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x27C - 0x18];
    /* 0x27C */ UnkPulledPlayer mPlayers[4];
} UnkActor;

extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern f32 lbl_80534C00[];         /* atan table */
extern const f32 lbl_80541400;     /* 0.0f */
extern const f32 lbl_80541404;     /* 32.0f */
extern const f32 lbl_80541408;     /* 3.0f */
extern const f32 lbl_8054140C;     /* 0.5f */
extern const f32 lbl_80541410;     /* 32768.0f / 3.1415927f */
extern const f32 lbl_80541414;     /* 4.0f */
extern const f32 lbl_80541418;     /* 1.0f */

f32 fn_80093340(const f32* table, f32 y, f32 x); /* atan2, in radians */
void fn_8022CA6C(s32 player, s32 arg1, u8 arg2);
u8 fn_8022D534(s32 player);
u8 fn_8022D75C(s32 player);
u8 fn_802300EC(s32 player);
u8 fn_80230188(s32 player);
s32 fn_80230224(s32 player, s32 arg1);
s32 fn_802303FC(s32 player, const Vec3f* pos, u8 arg2);
s32 fn_80230AD4(s32 player);
u8 fn_80236B50(s32 player);
s32 fn_8023DE58(s32 player);    /* the player's layer */
Vec3f* fn_8023E724(s32 player); /* the player's position */
u8 fn_8023EA28(s32 player);
u8 fn_8023F264(s32 player);

static inline s16 atan2s(f32 y, f32 x) {
    f32 radians = fn_80093340(lbl_80534C00, y, x);

    return radians * lbl_80541410;
}

static inline f32 sins(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 coss(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].cos;
}

static inline f32 fastSqrt(f32 x) {
    if (x > lbl_80541400) {
        f32 guess = __frsqrte(x);
        f32 root = guess * x;

        return (lbl_80541408 - root * guess) * root * lbl_8054140C;
    }
    return x;
}

static inline void Vec3f_Copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline BOOL isPlayerInLayer(s32 player, s32 layer) {
    return fn_8023DE58(player) == layer;
}
