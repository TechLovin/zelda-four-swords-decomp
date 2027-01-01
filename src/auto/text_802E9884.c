// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkStruct_802E9884 {
    /* 0x000 */ u8 unk_0x000[0x23C];
    /* 0x23C */ s32 mState;
    /* 0x240 */ u8 unk_0x240[0x270 - 0x240];
    /* 0x270 */ f32 mSize; /* width, the height is 3/4 of it */
    /* 0x274 */ u8 unk_0x274[0x28D - 0x274];
    /* 0x28D */ u8 mDirection; /* up to 3: opposite screen edges, see below */
    /* 0x28E */ u8 unk_0x28E[0x290 - 0x28E];
    /* 0x290 */ const u8* mPath; /* list of directions, ended by 0xFF */
    /* 0x294 */ u8 unk_0x294[0x297 - 0x294];
    /* 0x297 */ u8 unk_0x297; /* set until the far edge is reached */
} UnkStruct_802E9884;

void* fn_802D6A9C(void);
void fn_802D9CB0(void* self);
