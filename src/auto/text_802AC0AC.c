// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct {
    /* 0x00 */ u8 unk_0x00[0x7E];
    /* 0x7E */ u8 unk_0x7E;
} UnkStruct_8053AAF8;

typedef struct {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x90 - 0x8];
    /* 0x090 */ u32 mParams; // 0x0000000F: tile type, 0x00000F00: layer offset, 0xFFFF0000: tile index
    /* 0x094 */ u8 unk_0x094[0x11C - 0x94];
    /* 0x11C */ u8 unk_0x11C; // active
    /* 0x11D */ u8 unk_0x11D[0x230 - 0x11D];
    /* 0x230 */ s32 mState; // 0: waiting to place the tiles, 1: tiles placed
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 mTimer;
    /* 0x23C */ s32 unk_0x23C; // stay active after placing the tiles
    /* 0x240 */ s32 unk_0x240;
} UnkActor_802AC0AC;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern void* lbl_8053AC98;

u8 fn_8023061C(s32 index, s32 arg1);
u8 fn_80230534(s32 index);
void fn_8029EC84(void* self, s32 index, s32 layer, s32 layerOffset, s32 upperTile, s32 lowerTile);
u8 fn_80388EEC(s32 player);
