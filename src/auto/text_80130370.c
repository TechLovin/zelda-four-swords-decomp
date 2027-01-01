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
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x238 - 0x18];
    /* 0x238 */ s32 unk_0x238; /* ID of the actor the players walk to */
} UnkActor;

extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern f32 lbl_80534C00[];         /* atan table */
extern const f32 lbl_8053CC78;
extern const f32 lbl_8053CC7C;
extern const f32 lbl_8053CC80;
extern const f32 lbl_8053CC84; /* 32768.0f / 3.1415927f */

f32 fn_80093340(const f32* table, f32 y, f32 x); /* atan2, in radians */
s32 fn_801CD950(f32* value, f32 target, f32 step);
UnkActor* fn_801F666C(void* manager, s32 id);
s32 fn_801F681C(u16 angle); /* direction (0-3) of an angle */
void* fn_801F856C(void);    /* actor manager */
s32 fn_802303FC(s32 index, const Vec3f* pos, u8 arg2);
void fn_80230498(s32 index, const Vec3f* pos, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
void fn_80230BF4(s32 index, s32 value);
Vec3f* fn_8023E724(s32 player); /* the player's position */

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void Vec3f_addXY(Vec3f* self, f32 x, f32 y) {
    self->x += x;
    self->y += y;
}

static inline s32 atan2Angle(f32 y, f32 x) {
    f32 radians = fn_80093340(lbl_80534C00, y, x);
    return radians * lbl_8053CC84;
}

/* angle of the direction from one position to another */
static inline s32 Vec3f_getAngleTo(const Vec3f* from, const Vec3f* to) {
    return atan2Angle(to->x - from->x, to->y - from->y);
}

/* moves value towards *target, FALSE once it's there */
static inline s32 approach(f32* value, const f32* target, f32 step) {
    return fn_801CD950(value, *target, step);
}

s32 fn_80130370(UnkActor* self) {
    Vec3f target;
    Vec3f pos;
    s32 allReached;
    u8 reachedX;
    u8 reachedY;
    s32 i;
    UnkActor* actor = fn_801F666C(fn_801F856C(), self->unk_0x238);

    if (actor == NULL) {
        return 0;
    }

    Vec3f_copy(&target, &actor->mPos);
    Vec3f_addXY(&target, lbl_8053CC78, lbl_8053CC7C);
    allReached = 1;
    for (i = 0; i < 4; i++) {
        u16 angle;
        s32 direction;
        f32 stepX;
        f32 stepY;
        const Vec3f* to = &target;

        target.x += lbl_8053CC80;
        Vec3f_copy(&pos, fn_8023E724(i));
        angle = atan2Angle(to->x - pos.x, to->y - pos.y);
        direction = fn_801F681C(angle);
        stepX = lbl_8052EBC0[angle >> 5].sin;
        stepY = lbl_8052EBC0[angle >> 5].cos;
        if (fn_801CD950(&pos.x, to->x, stepX)) {
            allReached = 0;
            reachedX = 0;
        } else {
            reachedX = 1;
        }
        if (fn_801CD950(&pos.y, to->y, stepY)) {
            allReached = 0;
            reachedY = 0;
        } else {
            reachedY = 1;
        }
        fn_80230BF4(i, direction);
        if (reachedX && reachedY) {
            fn_80230BF4(i, 3);
            fn_80230498(i, fn_8023E724(i), 0x3F, 0xFF, -0x80, -0x80, 1);
        } else {
            fn_802303FC(i, &pos, 0xFF);
        }
    }
    return allReached;
}
