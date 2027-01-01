// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x00000[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10]; /* by layer */
} UnkScene;

/* same class as in text_80258890.c */
typedef struct UnkPlayer {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mId;
    /* 0x008 */ Vec3f mPos;
    /* 0x014 */ u8 unk_0x014[0x344 - 0x14];
    /* 0x344 */ Vec3f unk_0x344; /* movement */
    /* 0x350 */ u8 unk_0x350[0x3B4 - 0x350];
    /* 0x3B4 */ s32 mLayer;
    /* 0x3B8 */ u8 unk_0x3B8[0x3DC - 0x3B8];
    /* 0x3DC */ s32 mDirection;
    /* 0x3E0 */ u8 unk_0x3E0[0x3E8 - 0x3E0];
    /* 0x3E8 */ s32 unk_0x3E8;
    /* 0x3EC */ u8 unk_0x3EC[0x3F8 - 0x3EC];
    /* 0x3F8 */ u8 unk_0x3F8; /* walk animation timer */
    /* 0x3F9 */ u8 unk_0x3F9; /* walk animation frame */
    /* 0x3FA */ u8 mAnimTimer;
    /* 0x3FB */ u8 mAnimFrame;
    /* 0x3FC */ u8 unk_0x3FC[0x3FF - 0x3FC];
    /* 0x3FF */ u8 unk_0x3FF;
    /* 0x400 */ u8 unk_0x400[0x402 - 0x400];
    /* 0x402 */ u8 unk_0x402; /* effect timer */
    /* 0x403 */ u8 unk_0x403[0x410 - 0x403];
    /* 0x410 */ f32 unk_0x410; /* vertical speed */
    /* 0x414 */ u8 unk_0x414[0x1215 - 0x414];
    /* 0x1215 */ u8 unk_0x1215;
} UnkPlayer;

extern UnkStruct_8053AAF8* lbl_8053AAF8;

f32 fn_80047090(const Vec3f* vec); /* PSVECMag */
void* fn_801F856C(void);           /* actor manager */
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
u8 fn_80225BE4(const Vec3f* pos, s32 layer);
s32 fn_8023DE58(s32 player);        /* the player's layer */
Vec3f* fn_8023E724(s32 player);     /* the player's position */
s32 fn_80240644(UnkPlayer* player); /* leader of a player */
u8 fn_80240808(UnkPlayer* player);  /* has a leader */
s32 fn_80240888(UnkPlayer* player);
s32 fn_8024189C(UnkPlayer* player);
void fn_80242DAC(UnkPlayer* player);
u32 fn_80246B10(UnkPlayer* player, u32 mask);
s32 fn_802486A0(UnkPlayer* player);
s32 fn_80248778(UnkPlayer* player);
u8 fn_80251AEC(UnkPlayer* player, s32 state); /* requests a state change */
void fn_80268B3C(UnkPlayer* player);
void fn_8027E7E0(UnkPlayer* player);
void fn_8027EB04(UnkPlayer* player);
void fn_80280074(UnkPlayer* player);
UnkScene* fn_802D6A9C(void);

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - 1.0f;
}

static inline u8 UnkScene_getUnk131DF(const UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
}
