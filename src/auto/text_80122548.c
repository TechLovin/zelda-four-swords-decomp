// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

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

typedef struct UnkActor_80122548 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x98 - 0x18];
    /* 0x098 */ s32 unk_0x98; /* direction */
    /* 0x09C */ u8 unk_0x09C[0x230 - 0x9C];
    /* 0x230 */ AnimPlayer mAnim;
    /* 0x268 */ u8 unk_0x268[0x331 - 0x268];
    /* 0x331 */ u8 unk_0x331;
    /* 0x332 */ u8 unk_0x332[0x344 - 0x332];
    /* 0x344 */ s32 unk_0x344;
    /* 0x348 */ u8 unk_0x348[0x374 - 0x348];
    /* 0x374 */ s32 unk_0x374; /* frames until the direction changes */
    /* 0x378 */ s32 unk_0x378;
    /* 0x37C */ f32 unk_0x37C;
} UnkActor_80122548;

extern const f32 lbl_8053C9B4; /* 0.0f */
extern const f32 lbl_8053C9BC;
extern const f32 lbl_8053C9C4;
extern const f32 lbl_8053CA00;

s32 fn_801CD950(f32* value, f32 target, f32 step);
void fn_801D1F14(AnimPlayer* anim, f32 value);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
s32 fn_8022EA0C(s32 index);
s32 fn_80230CFC(s32 index);     /* the player's direction */
Vec3f* fn_8023E724(s32 player); /* the player's position */

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

// Same as fn_8012285C, inlined here.
static inline s32 getPlayerIndex(UnkActor_80122548* self) {
    s32 index = self->unk_0x344;

    if (index < 0 || index >= 4) {
        return -1;
    }
    return fn_8022EA0C(index);
}

/* fn_80122730 with useAltAnim = FALSE, delayed = TRUE */
static inline void setDirection(UnkActor_80122548* self, s32 direction) {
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
