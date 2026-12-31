// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkActor_801B73B8 {
    /* 0x000 */ u8 unk_0x000[0x60];
    /* 0x060 */ f32 unk_0x60;
    /* 0x064 */ f32 unk_0x64;
    /* 0x068 */ f32 unk_0x68;
    /* 0x06C */ f32 unk_0x6C;
    /* 0x070 */ u8 unk_0x070[0x10];
    /* 0x080 */ f32 unk_0x80;
    /* 0x084 */ f32 unk_0x84;
    /* 0x088 */ f32 unk_0x88;
    /* 0x08C */ f32 unk_0x8C;
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x230 - 0x94];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ f32 unk_0x25C;
    /* 0x260 */ f32 unk_0x260;
    /* 0x264 */ Vec3f unk_0x264[4]; /* the players' positions */
    /* 0x294 */ void* unk_0x294[4];
} UnkActor_801B73B8;

extern u8 lbl_8053AC00;
extern const f32 lbl_8053EAE0;
extern const f32 lbl_8053EAE4;
extern const f32 lbl_8053EAE8;
extern const f32 lbl_8053EAEC;

void* fn_80119DD0(void);
void fn_80119468(void* self, s32 arg1, s32 arg2);
u8 fn_801B7550(void);
Vec3f* fn_8023E724(s32 player); /* the player's position */
void fn_8023EE28(s32 index);
