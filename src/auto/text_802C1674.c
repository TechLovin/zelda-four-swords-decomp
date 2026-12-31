// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct Vec2f {
    f32 x;
    f32 y;
} Vec2f;

typedef struct UnkStruct_802C1674 {
    /* 0x000 */ u8 pad_0x0[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 pad_0x8[0xC - 0x8];
    /* 0x00C */ f32 mPosX;
    /* 0x010 */ f32 mPosY;
    /* 0x014 */ u8 pad_0x14[0xC4 - 0x14];
    /* 0x0C4 */ u8 unk_0xC4;
    /* 0x0C5 */ u8 pad_0xC5[0x230 - 0xC5];
    /* 0x230 */ f32 unk_0x230;
    /* 0x234 */ f32 unk_0x234;
    /* 0x238 */ u32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ u8 pad_0x244[0x280 - 0x244];
    /* 0x280 */ s32 unk_0x280;
    /* 0x284 */ u8 pad_0x284[0x2A8 - 0x284];
    /* 0x2A8 */ u16 unk_0x2A8;
    /* 0x2AA */ u8 pad_0x2AA[0x2AF - 0x2AA];
    /* 0x2AF */ u8 unk_0x2AF;
    /* 0x2B0 */ u8 pad_0x2B0[0x2B5 - 0x2B0];
    /* 0x2B5 */ u8 unk_0x2B5;
} UnkStruct_802C1674;

void* fn_802D6A9C(void);
u8 fn_802D6D70(void* scene, Vec2f pos, Vec2f key, u32 params, u32 id);
