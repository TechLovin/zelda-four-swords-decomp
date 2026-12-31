// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; /* size = 0xC */

typedef struct UnkStruct_802A6AAC {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x240];
    /* 0x258 */ u16 mTile;
} UnkStruct_802A6AAC;

extern void* lbl_8053AC98;

void fn_802A3948(void* self, Vec3f* pos, s32 arg2, s32 layer, u16 tile);

void fn_802A6AAC(UnkStruct_802A6AAC* self, s32 arg1) {
    switch (self->mTile) {
    case 0x12:
    case 0x41:
    case 0x68:
        fn_802A3948(lbl_8053AC98, &self->mPos, arg1, self->mLayer, 0x13);
        break;
    case 0x43:
    case 0x50:
    case 0x6A:
        fn_802A3948(lbl_8053AC98, &self->mPos, arg1, self->mLayer, 0x51);
        break;
    case 0x14:
    case 0x52:
        fn_802A3948(lbl_8053AC98, &self->mPos, arg1, self->mLayer, 0x15);
        break;
    case 0x15A:
        fn_802A3948(lbl_8053AC98, &self->mPos, arg1, self->mLayer, 0x360);
        break;
    case 0x13:
    case 0x69:
        break;
    }
}
