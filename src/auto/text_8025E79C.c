// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x8];
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x14[0x3DC - 0x14];
    /* 0x03DC */ s32 unk_0x3DC; // direction
    /* 0x03E0 */ u8 unk_0x3E0[0x3E8 - 0x3E0];
    /* 0x03E8 */ s32 unk_0x3E8; // direction
    /* 0x03EC */ u8 unk_0x3EC[0x3FA - 0x3EC];
    /* 0x03FA */ u8 unk_0x3FA; // frame counter
    /* 0x03FB */ u8 unk_0x3FB[0x458 - 0x3FB];
    /* 0x0458 */ u8 unk_0x458;
    /* 0x0459 */ u8 unk_0x459[0xBA8 - 0x459];
    /* 0x0BA8 */ s32 unk_0xBA8;
    /* 0x0BAC */ s32 unk_0xBAC;
} UnkPlayer;

extern const Vec3f lbl_8046AF00[4]; // offset for each direction

s32 fn_80230CFC(s32 index);
s32 fn_80240644(UnkPlayer* player); // leader of a player
u8 fn_80240808(UnkPlayer* player);  // has a leader
u32 fn_80246B10(UnkPlayer* player, u32 mask);
s32 fn_802486A0(UnkPlayer* player);
void fn_8027221C(void* arg0, s32 arg1);

static inline void setDirection(UnkPlayer* player, s32 direction) {
    player->unk_0x3DC = direction;
    player->unk_0x3E8 = direction;
}

static inline void Vec3f_add(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}
