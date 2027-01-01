/* Functions from 0x802D06BC to 0x802D0900, found by decomp-toolkit. */
#include "common.h"

#pragma exceptions on

typedef struct Vec3 {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3;

// Spawner of enemies and items (fn_802D010C is its update function).
typedef struct UnkActor_802D06BC {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3 mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ f32 unk_0x060;
    /* 0x064 */ f32 unk_0x064;
    /* 0x068 */ f32 unk_0x068;
    /* 0x06C */ f32 unk_0x06C;
    /* 0x070 */ u8 unk_0x070[0x90 - 0x70];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x230 - 0x94];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 mSpawnTypes[3];
    /* 0x240 */ s32 mSpawnCount;
    /* 0x244 */ s32 mSpawnMax;
    /* 0x248 */ s32 mSpawnTimer;
    /* 0x24C */ s32 mSpawnInterval;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 mSpawnTypeIndex;
    /* 0x258 */ Vec3 mSpawnPos;
    /* 0x264 */ s32 unk_0x264;
    /* 0x268 */ s32 unk_0x268;
    /* 0x26C */ u8 unk_0x26C;
    /* 0x270 */ f32 unk_0x270;
    /* 0x274 */ s32 mSpawnedIds[256];
    /* 0x674 */ s32 unk_0x674;
} UnkActor_802D06BC;

extern const f32 lbl_80540E7C;
extern const f32 lbl_80540E8C;
extern const f32 lbl_80540E9C;
extern const f32 lbl_80540EA0;
extern const f32 lbl_80540EA4;
