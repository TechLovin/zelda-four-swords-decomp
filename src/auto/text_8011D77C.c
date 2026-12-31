// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct AnimPlayer AnimPlayer;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

/* An animation is a list of these, ended by a negative frame. */
typedef struct AnimFrame {
    /* 0x0 */ s16 frame;
    /* 0x2 */ s16 duration;
} AnimFrame;

typedef struct Actor {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x240 - 0x18];
    /* 0x240 */ Vec3f unk_0x240;
    /* 0x24C */ u8 unk_0x24C[0x258 - 0x24C];
    /* 0x258 */ f32 unk_0x258;
    /* 0x25C */ u8 unk_0x25C[0x274 - 0x25C];
    /* 0x274 */ u8 anim[1]; /* AnimPlayer, size unknown */
} Actor;

extern const AnimFrame* lbl_80539F20[1];
extern const f32 lbl_8053C860;
extern const f32 lbl_8053C8AC;

void fn_8010DF98(Actor* self);
void fn_801D2608(AnimPlayer* anim, const AnimFrame** anims, s32 count);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
void fn_801D1F14(AnimPlayer* anim, f32 value);
void* fn_802D6A9C(void);
void fn_802D7440(void* self, s32 arg1);

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}
