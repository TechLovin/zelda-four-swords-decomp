// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

/* Partial player layout: only the fields used here */
typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x4];
    /* 0x0004 */ s32 mIndex;
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x14[0x2F4 - 0x14];
    /* 0x02F4 */ Vec3f unk_0x2F4;
    /* 0x0300 */ u8 unk_0x300[0x3B4 - 0x300];
    /* 0x03B4 */ s32 mLayer;
    /* 0x03B8 */ u8 unk_0x3B8[0x3DC - 0x3B8];
    /* 0x03DC */ s32 mDirection;
    /* 0x03E0 */ u8 unk_0x3E0[0x3E8 - 0x3E0];
    /* 0x03E8 */ s32 unk_0x3E8; // direction
    /* 0x03EC */ u8 unk_0x3EC[0x3FC - 0x3EC];
    /* 0x03FC */ u8 unk_0x3FC; // frame counter
    /* 0x03FD */ u8 unk_0x3FD[0xCD4 - 0x3FD];
    /* 0x0CD4 */ Vec3f unk_0xCD4; // destination
    /* 0x0CE0 */ s32 unk_0xCE0;
    /* 0x0CE4 */ s32 unk_0xCE4; // layer of the destination
    /* 0x0CE8 */ u8 unk_0xCE8[0x124D - 0xCE8];
    /* 0x124D */ u8 unk_0x124D;
} UnkPlayer;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ void* unk_0x24; // camera
} UnkStruct_8053AB10;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_805405A8; // 16.0f
extern const f32 lbl_805405B4;
extern const f32 lbl_80540600;
extern const f32 lbl_80540640; // 150.0f

void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
u8 fn_80240670(UnkPlayer* player);
void fn_80241454(UnkPlayer* player, s8 arg1);
void fn_8024F0E8(UnkPlayer* player, s32 sound);
u8 fn_80251AEC(UnkPlayer* player, s32 state); /* requests a state change */
u8 fn_8025F684(UnkPlayer* player);
u8 fn_80303750(s32 player);
u8 fn_8030C210(void* self, Vec3f* pos);

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void setDirection(UnkPlayer* player, s32 direction) {
    player->mDirection = direction;
    player->unk_0x3E8 = direction;
}

static inline void createEffect(UnkPlayer* player, u16 id) {
    fn_8013CC50(player->unk_0xCE4, &player->unk_0xCD4, id, 1, 1, NULL, NULL, 1, lbl_80540600);
}
