// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect; // size: 0x10

typedef struct UnkVec2 {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} UnkVec2; // size: 0x8

typedef struct UnkActor_801229E4 {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ s32 unk_0x04;
    /* 0x08 */ u8 unk_0x08[0x4];
    /* 0x0C */ f32 mPosX;
    /* 0x10 */ f32 mPosY;
    /* 0x14 */ u8 unk_0x14[0x60 - 0x14];
    /* 0x60 */ UnkRect unk_0x60;
} UnkActor_801229E4;

extern const f32 lbl_8053C9B4;

s32 fn_8023AB94(UnkRect* rect, s32 arg1, UnkVec2* outPos);
s32 fn_8023AE34(UnkRect* rect, s32 arg1, UnkVec2* outPos);

u8 fn_801229E4(UnkActor_801229E4* self) {
    UnkRect rect;
    UnkVec2 pos;

    rect.left = self->unk_0x60.left;
    rect.top = self->unk_0x60.top;
    rect.right = self->unk_0x60.right;
    rect.bottom = self->unk_0x60.bottom;
    rect.left += self->mPosX;
    rect.top += self->mPosY;
    rect.right += self->mPosX;
    rect.bottom += self->mPosY;
    pos.y = pos.x = lbl_8053C9B4;
    if (fn_8023AE34(&rect, self->unk_0x04, &pos) >= 0) {
        return TRUE;
    }
    return fn_8023AB94(&rect, self->unk_0x04, &pos) >= 0;
}
