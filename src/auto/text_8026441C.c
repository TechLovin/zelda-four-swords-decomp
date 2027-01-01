// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

/* same object as in text_80263860.c */
typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x8];
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x14[0x2F4 - 0x14];
    /* 0x02F4 */ Vec3f unk_0x2F4; // position of the held actor
    /* 0x0300 */ u8 unk_0x300[0x3DC - 0x300];
    /* 0x03DC */ s32 mDirection;
    /* 0x03E0 */ u8 unk_0x3E0[0x3FC - 0x3E0];
    /* 0x03FC */ u8 unk_0x3FC; // animation timer
    /* 0x03FD */ u8 unk_0x3FD; // animation frame
    /* 0x03FE */ u8 unk_0x3FE[0xD64 - 0x3FE];
    /* 0x0D64 */ u8 unk_0xD64;
    /* 0x0D65 */ u8 unk_0xD65[0xD68 - 0xD65];
    /* 0x0D68 */ s32 mActorId;
    /* 0x0D6C */ u32 mActorName;
    /* 0x0D70 */ s32 unk_0xD70; // index of the carried player
} UnkPlayer;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x1A4];
    /* 0x1A4 */ s32 unk_0x1A4;
} UnkActor;

extern const Vec3f lbl_8046B250[]; // offsets of the held actor, 4 places for each direction

UnkActor* fn_801F666C(void* manager, s32 id);
void* fn_801F856C(void); /* actor manager */
u8 fn_80251AEC(UnkPlayer* player, s32 state); /* requests a state change */
u8 fn_8025EB18(UnkPlayer* player);
void fn_80268B3C(UnkPlayer* player);

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void Vec3f_addTo(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}

static inline u8 UnkPlayer_isHolding(UnkPlayer* self) {
    return self->unk_0xD64 == 1;
}

static inline u8 UnkPlayer_isHoldingPlayer(UnkPlayer* self) {
    if (UnkPlayer_isHolding(self) == TRUE && self->unk_0xD70 >= 0 && self->unk_0xD70 < 4) {
        return TRUE;
    }
    return FALSE;
}
