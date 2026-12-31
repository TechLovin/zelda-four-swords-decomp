// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkPlayer {
    /* 0x000 */ u8 unk_0x0[0x344];
    /* 0x344 */ f32 unk_0x344;
    /* 0x348 */ f32 unk_0x348;
    /* 0x34C */ f32 unk_0x34C;
    /* 0x350 */ u8 unk_0x350[0x3B4 - 0x350];
    /* 0x3B4 */ s32 unk_0x3B4; // layer
    /* 0x3B8 */ u8 unk_0x3B8[0x3FC - 0x3B8];
    /* 0x3FC */ u8 unk_0x3FC;
    /* 0x3FD */ u8 unk_0x3FD[0x458 - 0x3FD];
    /* 0x458 */ u8 unk_0x458;
    /* 0x459 */ u8 unk_0x459[0xCB0 - 0x459];
    /* 0xCB0 */ Vec3f unk_0xCB0;
} UnkPlayer;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ void* unk_0x20;
} UnkStruct_8053AB10;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_80540360;
extern const f32 lbl_8054036C;
extern const f32 lbl_80540380;
extern const f32 lbl_80540384;
extern const f32 lbl_805403AC;
extern const f32 lbl_805403B4;

void* fn_802D6A9C(void);
void fn_802D79E8(void* self, s32 index, f32 arg2, f32 arg3, u8 arg4);
void fn_802F601C(void* self, Vec3f* pos, s32 type, Vec3f* direction, f32 arg4, f32 arg5);

void fn_80282094(UnkPlayer* self) {
    self->unk_0x458 = 0;
    self->unk_0x344 = lbl_805403AC;
    self->unk_0x348 = lbl_80540380;
    self->unk_0x34C = lbl_80540360;
    fn_802D79E8(fn_802D6A9C(), self->unk_0x3B4, lbl_80540384, lbl_80540360, 0);
    fn_802F601C(lbl_8053AB10->unk_0x20, &self->unk_0xCB0, 1, NULL, lbl_8054036C, lbl_805403B4);
    self->unk_0x3FC = 20;
}
