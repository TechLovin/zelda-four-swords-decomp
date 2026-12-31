// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8035EFB4 {
    /* 0x000 */ u8 unk_0x0[0xC];
    /* 0x00C */ f32 mPosX;
    /* 0x010 */ f32 mPosY;
    /* 0x014 */ u8 unk_0x14[0x230 - 0x14];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ f32 unk_0x254[3]; // x positions, 32 units apart
    /* 0x260 */ f32 unk_0x260;    // y position
    /* 0x264 */ s32 unk_0x264;
    /* 0x268 */ s32 unk_0x268;
    /* 0x26C */ s32 unk_0x26C;
} UnkStruct_8035EFB4;

extern const f32 lbl_805429BC; // 0.0f
extern const f32 lbl_805429D0; // 32.0f
extern const f32 lbl_805429D4; // 64.0f

void fn_80234810(void);
void fn_802382D0(s32 playerIdx, s32 arg1);
u8 fn_8023077C(void);

void fn_8035EFB4(UnkStruct_8035EFB4* self) {
    self->unk_0x230 = 0;
    self->unk_0x234 = 0;
    self->unk_0x238 = 0;
    self->unk_0x240 = 0;
    self->unk_0x244 = 0;
    self->unk_0x248 = 0;
    self->unk_0x24C = 0;
    self->unk_0x250 = 24;
    fn_80234810();
    fn_802382D0(0, 0);
    fn_8023077C();
    self->unk_0x254[0] = lbl_805429D0 + (self->mPosX + lbl_805429BC);
    self->unk_0x254[1] = lbl_805429D0 + (self->mPosX + lbl_805429D0);
    self->unk_0x254[2] = lbl_805429D0 + (self->mPosX + lbl_805429D4);
    self->unk_0x260 = self->mPosY;
    self->unk_0x264 = 24;
    self->unk_0x268 = 0;
    self->unk_0x26C = 0;
}
