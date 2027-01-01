// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f;

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
} SinCosEntry;

/* See text_801DA504.c */
typedef struct UnkClass_801DA504 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x230 - 0x18];
    /* 0x230 */ u32 mFlags; /* 0x2000: faces left */
} UnkClass_801DA504;

typedef struct UnkActor {
    /* 0x00 */ u8 unk_0x00[0x3C];
    /* 0x3C */ Vec3f mVelocity;
} UnkActor;

extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern f32 lbl_80534C00[];         /* atan table */
extern f32 lbl_80539D44[];         /* __float_epsilon */

extern const f32 lbl_8053F1CC; /* 0.0f */
extern const f32 lbl_8053F1D8; /* 1.0f */
extern const f32 lbl_8053F1E4; /* 32.0f */
extern const f32 lbl_8053F1E8; /* 0.5f */
extern const f32 lbl_8053F1EC; /* 3.0f */
extern const f32 lbl_8053F1F0; /* 0.3f */
extern const f32 lbl_8053F200; /* -6.0f */
extern const f32 lbl_8053F204; /* -30.0f */
extern const f32 lbl_8053F208; /* 32768.0f / 3.1415927f */
extern const f32 lbl_8053F20C; /* 1.0f / 32768.0f */
extern const f32 lbl_8053F220;

f32 fn_80093340(const f32* table, f32 y, f32 x); /* atan2, in radians */
s32 fn_801CD664(s32 max);                        /* random integer in [0, max) */
/* the player whose direction from pos is closest to angle, or -1 */
s32 fn_801D0338(UnkClass_801DA504* self, const Vec3f* pos, s16 angle);
void* fn_801F666C(void* manager, s32 id);
void* fn_801F856C(void); /* actor manager */
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
Vec3f* fn_8023E724(s32 player); /* the player's position */

static inline s32 atan2Angle(f32 y, f32 x) {
    f32 radians = fn_80093340(lbl_80534C00, y, x);
    return radians * lbl_8053F208;
}

static inline f32 fabsf(f32 x) {
    return __fabsf(x);
}

static inline f32 sinShort(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 cosShort(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].cos;
}

static inline void Vec2f_set(Vec2f* self, f32 x, f32 y) {
    self->x = x;
    self->y = y;
}

static inline void Vec2f_rotate(Vec2f* self, s16 angle) {
    f32 x = self->x;

    self->x = x * cosShort(angle) - self->y * sinShort(angle);
    self->y = x * sinShort(angle) + self->y * cosShort(angle);
}

static inline f32 lengthSquared(f32 x, f32 y) {
    return x * x + y * y;
}

static inline f32 invSqrt(f32 x) {
    f32 guess;

    if (x <= lbl_8053F1CC) {
        return x;
    }
    guess = __frsqrte(x);
    x = lbl_8053F1E8 * guess * (lbl_8053F1EC - x * (guess * guess));
    return x;
}

static inline void Vec2f_normalize(Vec2f* self) {
    if (!(self->x * self->x + self->y * self->y <= lbl_8053F1E4 * lbl_80539D44[0])) {
        f32 scale = lengthSquared(self->x, self->y);

        scale = invSqrt(scale);
        self->x *= scale;
        self->y *= scale;
    }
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

static inline s32 getFacingAngle(UnkClass_801DA504* self) {
    return (self->mFlags & 0x2000) ? 0x2000 : -0x2000;
}

/* Where the actor shoots from */
static inline void getShotPos(UnkClass_801DA504* self, Vec3f* pos) {
    if (self->mFlags & 0x2000) {
        Vec3f_set(pos, self->mPos.x - lbl_8053F204, lbl_8053F200 + self->mPos.y, lbl_8053F1CC);
    } else {
        Vec3f_set(pos, lbl_8053F204 + self->mPos.x, lbl_8053F200 + self->mPos.y, lbl_8053F1CC);
    }
}

/* The player in front of the actor, or -1 (as in text_801D9960.c) */
static inline s32 findTarget(UnkClass_801DA504* self) {
    Vec3f pos;
    s16 angle;
    s32 player;
    s32 result = -1;

    getShotPos(self, &pos);
    angle = (self->mFlags & 0x2000) ? 0x2000 : -0x2000;
    player = fn_801D0338(self, &pos, angle);
    if (player >= 0) {
        s32 targetAngle = atan2Angle(fn_8023E724(player)->x - pos.x, fn_8023E724(player)->y - pos.y);

        if (lbl_8053F20C * fabsf((s16)(angle - targetAngle)) <= lbl_8053F1F0) {
            result = player;
        }
    }
    return result;
}

/* Direction from pos to the player in front of the actor, or straight ahead */
static inline void getShotDirection(UnkClass_801DA504* self, const Vec3f* pos, Vec2f* dir) {
    s32 player = findTarget(self);

    if (player >= 0) {
        Vec2f_set(dir, fn_8023E724(player)->x - pos->x, fn_8023E724(player)->y - pos->y);
        if (dir->x * dir->x + dir->y * dir->y <= lbl_8053F1E4 * lbl_80539D44[0]) {
            Vec2f_set(dir, lbl_8053F1D8, lbl_8053F1CC);
        } else {
            Vec2f_normalize(dir);
        }
    } else {
        s32 facing = getFacingAngle(self);

        Vec2f_set(dir, lbl_8053F1CC, lbl_8053F1D8);
        Vec2f_rotate(dir, -facing);
    }
}

s32 fn_801D95F4(UnkClass_801DA504* self) {
    s32 id;
    s32 result = FALSE;
    Vec3f pos;

    getShotPos(self, &pos);
    id = fn_801F9484(fn_801F856C(), 'BOIB', self->mLayer, &pos, 0, -1, -1);
    if (id >= 0) {
        UnkActor* actor = fn_801F666C(fn_801F856C(), id);

        if (actor != NULL) {
            Vec3f velocity;
            Vec2f dir;
            s16 angle;
            s32 player = findTarget(self);

            if (player >= 0) {
                Vec2f_set(&dir, fn_8023E724(player)->x - pos.x, fn_8023E724(player)->y - pos.y);
                if (dir.x * dir.x + dir.y * dir.y <= lbl_8053F1E4 * lbl_80539D44[0]) {
                    Vec2f_set(&dir, lbl_8053F1D8, lbl_8053F1CC);
                } else {
                    Vec2f_normalize(&dir);
                }
            } else {
                s32 facing = getFacingAngle(self);

                Vec2f_set(&dir, lbl_8053F1CC, lbl_8053F1D8);
                Vec2f_rotate(&dir, -facing);
            }
            angle = fn_801CD664(0xE39) - 0x71C;
            Vec2f_rotate(&dir, -angle);
            dir.x *= lbl_8053F220;
            dir.y *= lbl_8053F220;
            Vec3f_set(&velocity, dir.x, dir.y, lbl_8053F1CC);
            Vec3f_copy(&actor->mVelocity, &velocity);
            result = TRUE;
        }
    }
    return result;
}
