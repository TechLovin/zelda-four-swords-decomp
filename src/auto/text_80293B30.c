// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x00000[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10]; // by layer
} UnkScene;

/* Partial player layout: only the fields used here */
typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x4];
    /* 0x0004 */ s32 mIndex;
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x14[0x2C4 - 0x14];
    /* 0x02C4 */ Vec3f unk_0x2C4;
    /* 0x02D0 */ u8 unk_0x2D0[0x2F4 - 0x2D0];
    /* 0x02F4 */ Vec3f unk_0x2F4; // position to check
    /* 0x0300 */ u8 unk_0x300[0x3B4 - 0x300];
    /* 0x03B4 */ s32 mLayer;
    /* 0x03B8 */ u8 unk_0x3B8[0x3FB - 0x3B8];
    /* 0x03FB */ u8 unk_0x3FB;
    /* 0x03FC */ u8 unk_0x3FC; // frame counter
    /* 0x03FD */ u8 unk_0x3FD;
    /* 0x03FE */ u8 unk_0x3FE[0xBEC - 0x3FE];
    /* 0x0BEC */ void* unk_0xBEC;
    /* 0x0BF0 */ u8 unk_0xBF0[0xCB0 - 0xBF0];
    /* 0x0CB0 */ Vec3f unk_0xCB0; // last position on layers 0-7
    /* 0x0CBC */ Vec3f unk_0xCBC;
    /* 0x0CC8 */ u8 unk_0xCC8[0xCD4 - 0xCC8];
    /* 0x0CD4 */ Vec3f unk_0xCD4; // destination
    /* 0x0CE0 */ s32 unk_0xCE0;
    /* 0x0CE4 */ s32 unk_0xCE4; // layer of the destination
    /* 0x0CE8 */ u8 unk_0xCE8[0xCF4 - 0xCE8];
    /* 0x0CF4 */ s32 unk_0xCF4;
    /* 0x0CF8 */ u8 unk_0xCF8[0x124D - 0xCF8];
    /* 0x124D */ u8 unk_0x124D;
} UnkPlayer;

u16 fn_8022461C(const Vec3f* pos, s32 layer);
u8 fn_802265DC(const Vec3f* pos, s32 layer, u8 arg2);
u8 fn_8022D75C(s32 index);
s32 fn_8023DE58(s32 index);    // the player's layer
Vec3f* fn_8023E724(s32 index); // the player's position
s32 fn_80240644(UnkPlayer* player); // leader of a player
s32 fn_8024064C(UnkPlayer* player);
u8 fn_80240670(UnkPlayer* player);
u8 fn_80240808(UnkPlayer* player); // has a leader
void fn_80241454(UnkPlayer* player, s8 arg1);
u8 fn_80241E28(UnkPlayer* player, s32 id, const Vec3f* pos);
s32 fn_802486A0(UnkPlayer* player);
u8 fn_80251AEC(UnkPlayer* player, s32 state); // requests a state change
u8 fn_802684A4(UnkPlayer* player, const Vec3f* pos, s32 layer);
u8 fn_80272160(UnkPlayer* player, s32 arg1, const Vec3f* pos, s32 arg3);
void fn_8027EDDC(UnkPlayer* player);
UnkScene* fn_802D6A9C(void);
u8 fn_802DEABC(void);
u8 fn_80301CD0(s32 index);
void fn_8030BD3C(void* arg0, s32 arg1);

extern const f32 lbl_805405A8; // 16.0f
extern const f32 lbl_805405B4; // 0.0f
extern const f32 lbl_80540620; // 128.0f

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void Vec3f_set(Vec3f* self, const Vec3f* src) {
    self->x = src->x;
    self->y = src->y;
    self->z = src->z;
}

static inline u8 UnkScene_getUnk131DF(const UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
}

