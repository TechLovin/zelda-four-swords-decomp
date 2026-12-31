// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkBox {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkBox; // size 0x10

typedef struct UnkScene {
    /* 0x00 */ u8 unk_0x00[0xCC];
    /* 0xCC */ UnkBox unk_0xCC; // layers 0-7
    /* 0xDC */ UnkBox unk_0xDC; // layers 8 and up
} UnkScene;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x230];
    /* 0x230 */ u32 unk_0x230;
    /* 0x234 */ u8 unk_0x234[0x5D8 - 0x234];
    /* 0x5D8 */ s32 unk_0x5D8; /* layer */
    /* 0x5DC */ u8 unk_0x5DC[0x5E0 - 0x5DC];
    /* 0x5E0 */ f32 unk_0x5E0; /* left */
    /* 0x5E4 */ f32 unk_0x5E4; /* top */
    /* 0x5E8 */ u8 unk_0x5E8;  /* width, in units of 16 */
    /* 0x5E9 */ u8 unk_0x5E9;  /* height, in units of 16 */
} UnkActor;

u8 fn_801CD2F8(s32 index);
UnkScene* fn_802D6A9C(void);
