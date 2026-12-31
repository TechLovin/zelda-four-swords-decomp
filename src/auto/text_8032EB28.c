// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPos {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} UnkPos;

typedef struct UnkVec3 {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} UnkVec3;

typedef struct UnkActor_8032EB28 {
    /* 0x000 */ u8 unk_0x0[0x3C];
    /* 0x03C */ UnkVec3 mVelocity;
    /* 0x048 */ u8 unk_0x48[0x1E8];
    /* 0x230 */ s32 mState;
    /* 0x234 */ u8 unk_0x234[0x14];
    /* 0x248 */ s32 unk_0x248;
} UnkActor_8032EB28;

extern const f32 lbl_80541E40; /* 0.0f */

u16 fn_8022461C(UnkPos* pos, s32 layer); /* the tile type at a position */

BOOL fn_8032EB28(UnkActor_8032EB28* self, s32 layer, UnkPos* pos) {
    s32 type = fn_8022461C(pos, layer);

    if (type == 12 || type == 3 || type == 14) {
        self->mVelocity.x = self->mVelocity.y = self->mVelocity.z = lbl_80541E40;
        self->mState = 5;
        return FALSE;
    }
    if (type == 13) {
        self->unk_0x248 = 0;
        self->mVelocity.x = self->mVelocity.y = self->mVelocity.z = lbl_80541E40;
        self->mState = 6;
        return FALSE;
    }
    return type != 0;
}
