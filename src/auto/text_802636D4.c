// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkActor {
    /* 0x0000 */ u8 unk_0x0[0x4];
    /* 0x0004 */ s32 mId;
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x14[0x2F4 - 0x14];
    /* 0x02F4 */ Vec3f unk_0x2F4;
    /* 0x0300 */ u8 unk_0x300[0x3B4 - 0x300];
    /* 0x03B4 */ s32 mLayer;
    /* 0x03B8 */ u8 unk_0x3B8[0x3DC - 0x3B8];
    /* 0x03DC */ s32 unk_0x3DC; /* direction */
    /* 0x03E0 */ u8 unk_0x3E0[0x3FC - 0x3E0];
    /* 0x03FC */ u8 unk_0x3FC; /* frame counter */
    /* 0x03FD */ u8 unk_0x3FD; /* animation frame */
    /* 0x03FE */ u8 unk_0x3FE[0xD64 - 0x3FE];
    /* 0x0D64 */ u8 unk_0xD64;
    /* 0x0D65 */ u8 unk_0xD65[0xD70 - 0xD65];
    /* 0x0D70 */ s32 unk_0xD70; /* player index, 0-3 when valid */
} UnkActor;

extern const Vec3f lbl_8046B400[4 * 3]; /* offsets, 3 frames per direction */

Vec3f* fn_8023E724(s32 player); /* the player's position */
void* fn_801F856C(void); /* actor manager */
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
u8 fn_80251AEC(UnkActor* self, s32 state); /* requests a state change */
u8 fn_8025EB18(UnkActor* self);
void fn_80268B3C(UnkActor* self);

static inline void Vec3f_add(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}

static inline u8 isUnkD64Set(UnkActor* self) {
    return self->unk_0xD64 == 1;
}

static inline u8 hasPlayer(UnkActor* self) {
    if (isUnkD64Set(self) == TRUE && self->unk_0xD70 >= 0 && self->unk_0xD70 < 4) {
        return TRUE;
    }
    return FALSE;
}
