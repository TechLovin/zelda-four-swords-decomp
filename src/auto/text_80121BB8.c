// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f; // size 0x8

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct AnimPlayer {
    /* 0x00 */ u8 unk_0x0[0x8];
    /* 0x08 */ s32 unk_0x8; /* current animation */
    /* 0x0C */ u8 unk_0xC[0x38 - 0xC];
} AnimPlayer; /* size = 0x38 */

typedef struct UnkRail {
    /* 0x00 */ u8 unk_0x00[0xF4];
    /* 0xF4 */ s32 unk_0xF4;
    /* 0xF8 */ u8 unk_0xF8[0x10C - 0xF8];
} UnkRail;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x98 - 0x48];
    /* 0x098 */ s32 unk_0x98; /* direction */
    /* 0x09C */ u8 unk_0x09C[0x230 - 0x9C];
    /* 0x230 */ AnimPlayer mAnim;
    /* 0x268 */ UnkRail mRail;
    /* 0x374 */ s32 unk_0x374; /* frames until the direction changes */
} UnkActor;

extern const f32 lbl_8053C9B4; /* 0.0f */

u8 fn_800FD894(UnkRail* self, s32 type, u8* indices, s32 max);
s32 fn_800FDEA0(UnkRail* self, Vec3f* pos, Vec3f* velocity, s32* layer, s16* angle, s16 maxTurn, f32 speed);
void fn_801D1F14(AnimPlayer* anim, f32 value);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
s32 fn_801F681C(u16 angle); // direction (0-3) of an angle

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    *(__vec2x32float__*)&dst->x = *(const __vec2x32float__*)&src->x;
    dst->z = src->z;
}

static inline void Vec3f_add(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}

/* one step along the rail, starting from mPos + (x, y); returns fn_800FDEA0's result */
static inline s32 moveOnRail(UnkActor* self, f32 x, f32 y, f32 speed, s16* angle) {
    Vec3f velocity;
    Vec3f pos;
    Vec3f railPos;
    s32 layer;
    s32 result;

    Vec3f_set(&velocity, lbl_8053C9B4, lbl_8053C9B4, lbl_8053C9B4);
    layer = self->mLayer;
    Vec3f_copy(&pos, &self->mPos);
    pos.x += x;
    pos.y += y;
    Vec3f_copy(&railPos, &pos);
    result = fn_800FDEA0(&self->mRail, &railPos, &velocity, &layer, angle, 0x200, speed);
    self->mVelocity.x = velocity.x;
    self->mVelocity.y = velocity.y;
    self->mVelocity.z = velocity.z;
    Vec3f_add(&self->mPos, &self->mVelocity);
    return result;
}

/* fn_80122730 with useAltAnim = FALSE, delayed = TRUE */
static inline void setDirection(UnkActor* self, s32 direction) {
    if (direction < 0) {
        return;
    }
    self->unk_0x374++;
    if (self->unk_0x374 >= 10) {
        self->unk_0x374 = 10;
    }
    if (self->unk_0x374 < 10) {
        return;
    }
    self->unk_0x374 = 0;
    self->unk_0x98 = direction;
    if (direction != self->mAnim.unk_0x8) {
        fn_801D22DC(&self->mAnim, direction, 2, 0);
        fn_801D1F14(&self->mAnim, lbl_8053C9B4);
    }
}

BOOL fn_80121BB8(UnkActor* self, const Vec2f* offset, f32 speed) {
    s32 result;
    Vec3f velocity;
    Vec3f pos;
    Vec3f railPos;
    s32 layer;
    s16 angle;
    f32 x;
    f32 y;

    if (self->mRail.unk_0xF4 <= 0) {
        return TRUE;
    }

    x = offset->x;
    y = offset->y;
    angle = 0;
    Vec3f_set(&velocity, lbl_8053C9B4, lbl_8053C9B4, lbl_8053C9B4);
    layer = self->mLayer;
    Vec3f_copy(&pos, &self->mPos);
    pos.x += x;
    pos.y += y;
    Vec3f_copy(&railPos, &pos);
    result = fn_800FDEA0(&self->mRail, &railPos, &velocity, &layer, &angle, 0x200, speed);
    self->mVelocity.x = velocity.x;
    self->mVelocity.y = velocity.y;
    self->mVelocity.z = velocity.z;
    Vec3f_add(&self->mPos, &self->mVelocity);
    setDirection(self, fn_801F681C(angle));

    if (result == 3 || (result == 1 && fn_800FD894(&self->mRail, -1, NULL, 0) == 1)) {
        return TRUE;
    }
    return FALSE;
}
