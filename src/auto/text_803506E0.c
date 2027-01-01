// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma exceptions on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f;

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x260 - 0x18];
    /* 0x260 */ s32 unk_0x260;
    /* 0x264 */ u8 unk_0x264[0x268 - 0x264];
    /* 0x268 */ s32 unk_0x268; /* direction 0-7 the players push, -1 if none */
    /* 0x26C */ u8 unk_0x26C[0x270 - 0x26C];
    /* 0x270 */ s32 unk_0x270; /* bit per side: a player is in range of it */
} UnkActor;

extern const f32 lbl_805425D8; /* 0.0f */
extern const f32 lbl_80542614; /* 32.0f */
extern const f32 lbl_80542618; /* 64.0f */
extern const f32 lbl_8054261C; /* 8.0f */
extern const f32 lbl_80542620; /* -32.0f */

extern Vec2f lbl_8050AED8[4]; /* offsets of the sides: right, left, bottom, top */
extern s8 lbl_8053AD40;       /* lbl_8050AED8 is initialised */

void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
s32 fn_8022CAF8(s32 player);
u8 fn_8022F514(s32 player);
Vec3f* fn_8023E724(s32 player); /* the player's position */

static inline f32 square(f32 x) {
    return x * x;
}

static inline void Vec2f_set(Vec2f* self, f32 x, f32 y) {
    self->x = x;
    self->y = y;
}

