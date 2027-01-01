// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor_8043875C {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x90 - 0x48];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x11C - 0x94];
    /* 0x11C */ u8 unk_0x11C; /* cleared to remove the actor */
    /* 0x11D */ u8 unk_0x11D[0x230 - 0x11D];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 mTimers[3];
    /* 0x240 */ u8 unk_0x240[0x24C - 0x240];
    /* 0x24C */ s32 mCount; /* number shown, negative when done */
    /* 0x250 */ s32 mTarget; /* actor id, or player index if mParams & 0xF */
    /* 0x254 */ f32 mOffsetY;
    /* 0x258 */ u8 unk_0x258[0x25C - 0x258];
    /* 0x25C */ Vec3f mScale;
    /* 0x268 */ Vec3f mTargetScale;
} UnkActor_8043875C;

void fn_801F71A4(f32* value, f32 target, f32 scale, f32 maxStep);
void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
Vec3f* fn_8023E724(s32 player); /* the player's position */
u8 fn_8023F264(s32 player);

static inline void Vec3f_add(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}
