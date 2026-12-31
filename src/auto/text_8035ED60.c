// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_8035ED60 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ f32 mPosX;
    /* 0x010 */ f32 mPosY;
    /* 0x014 */ u8 unk_0x014[0x230 - 0x14];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ u8 unk_0x238[0x23C - 0x238];
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ u8 unk_0x240[0x244 - 0x240];
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ u8 unk_0x24C[0x260 - 0x24C];
    /* 0x260 */ f32 unk_0x260;
    /* 0x264 */ u8 unk_0x264[0x268 - 0x264];
    /* 0x268 */ s32 unk_0x268;
} UnkActor_8035ED60;

extern const f32 lbl_805429B0;
extern const f32 lbl_805429CC;

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);

void fn_8035ED60(UnkActor_8035ED60* self) {
    UnkActor_8035ED60* target;

    self->unk_0x260 = self->mPosY;
    if (self->mPosY >= lbl_805429B0) {
        self->mPosY -= lbl_805429CC;
        if (self->unk_0x244 == 0) {
            self->unk_0x244 = 7;
            self->unk_0x248++;
            if (self->unk_0x248 >= 8) {
                self->unk_0x248 = 0;
            }
        }
        self->unk_0x268 = self->unk_0x248;
    } else {
        self->unk_0x268 = 0;
        self->unk_0x248 = 0;
        self->unk_0x244 = 0;
        target = fn_801F666C(fn_801F856C(), self->unk_0x23C);
        if (target != NULL) {
            target->unk_0x230 = 2;
        }
        self->unk_0x234 = 0x8F;
        self->unk_0x230++;
    }
}
