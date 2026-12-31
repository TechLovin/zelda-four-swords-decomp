// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; /* size = 0xC */

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x00C - 0x008];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x098 - 0x018];
    /* 0x098 */ s32 mDirection;
    /* 0x09C */ u8 unk_0x09C[0x248 - 0x09C];
    /* 0x248 */ s32 mState;
} UnkActor;

extern void* lbl_8053AC98;

extern const f32 lbl_8053FF08; /* 1.0f */
extern const f32 lbl_8053FF0C; /* -1.0f */
extern const f32 lbl_8053FF10; /* -8.0f */
extern const f32 lbl_8053FF14; /* 8.0f */
extern const f32 lbl_8053FF18; /* 16.0f */
extern const f32 lbl_8053FF1C; /* 0.0f */
extern const f32 lbl_8053FF20; /* -16.0f */

void fn_802A20F0(void* self, Vec3f* pos, s32 arg2, s32 layer, s32 arg4, s32 arg5);

static inline void hitTile(UnkActor* self, f32 x, f32 y) {
    Vec3f pos;

    pos.x = x;
    pos.y = y;
    pos.z = lbl_8053FF1C;
    fn_802A20F0(lbl_8053AC98, &pos, -1, self->mLayer, 0, 0);
}
