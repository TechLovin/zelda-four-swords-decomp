// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkActor_80336040 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x24C - 0x18];
    /* 0x24C */ s32 mPlayer;
    /* 0x250 */ s32 mOtherPlayer;
    /* 0x254 */ u8 unk_0x254[0xC];
    /* 0x260 */ s32 mFrame;
    /* 0x264 */ s32 mOtherFrame;
    /* 0x268 */ u8 unk_0x268[0x4];
    /* 0x26C */ s32 mTimer;
    /* 0x270 */ s32 mSprite;
    /* 0x274 */ s32 mOtherSprite;
} UnkActor_80336040;

extern const Vec3f lbl_80471AE0[16]; /* offsets, 4 steps for each direction */

s32 fn_80230CFC(s32 index); /* the player's direction */
void fn_80230498(s32 index, const Vec3f* pos, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);

static inline void Vec3f_set(Vec3f* v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

#pragma cplusplus on
static inline void Vec3f_add(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}
#pragma cplusplus reset

BOOL fn_80336040(UnkActor_80336040* self) {
    Vec3f pos;
    Vec3f otherPos;
    Vec3f offset;
    const Vec3f* entry;
    s32 direction;
    s32 phase;
    s32 step;
    BOOL done = FALSE;

    self->mTimer++;
    if (self->mTimer < 8) {
        self->mFrame = 0;
        step = 0;
    } else if (self->mTimer < 16) {
        self->mFrame = 1;
        step = 0;
    } else if (self->mTimer < 24) {
        self->mFrame = 2;
        step = 1;
    } else {
        self->mFrame = 3;
        step = 2;
    }

    direction = fn_80230CFC(self->mPlayer);
    if (direction == 0) {
        self->mSprite = 0x2B0;
    } else if (direction == 1) {
        self->mSprite = 0x2B4;
    } else if (direction == 2) {
        self->mSprite = 0x2B8;
    } else {
        self->mSprite = 0x2BC;
    }
    self->mSprite += self->mFrame;

    phase = self->mTimer % 36;
    if (phase < 6) {
        self->mOtherFrame = 0;
    } else if (phase < 12) {
        self->mOtherFrame = 1;
    } else if (phase < 18) {
        self->mOtherFrame = 0;
    } else if (phase < 24) {
        self->mOtherFrame = 2;
    } else if (phase < 30) {
        self->mOtherFrame = 3;
    } else {
        self->mOtherFrame = 2;
    }
    self->mOtherSprite = (u16)(self->mOtherFrame + 0x296);

    if (self->mTimer > 40) {
        done = TRUE;
    }

    Vec3f_copy(&pos, &self->mPos);
    Vec3f_copy(&otherPos, &self->mPos);
    entry = (const Vec3f*)lbl_80471AE0 + (step + direction * 4);
    Vec3f_set(&offset, entry->x, entry->y, entry->z);
    Vec3f_add(&otherPos, &offset);
    fn_80230498(self->mPlayer, &pos, self->mSprite, 0xFF, -0x80, -0x80, 1);
    fn_80230498(self->mOtherPlayer, &otherPos, self->mOtherSprite, 0xFF, -0x80, -0x80, 1);
    return done;
}
