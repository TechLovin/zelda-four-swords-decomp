// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_80357B14 {
    u8 pad_0x0[0xC];
    /* 0x00C */ f32 mPosX;
    /* 0x010 */ f32 mPosY;
    u8 pad_0x14[0x60 - 0x14];
    /* 0x060 */ f32 unk_0x60;
    /* 0x064 */ f32 unk_0x64;
    /* 0x068 */ f32 unk_0x68;
    /* 0x06C */ f32 unk_0x6C;
    u8 pad_0x70[0x80 - 0x70];
    /* 0x080 */ f32 unk_0x80;
    /* 0x084 */ f32 unk_0x84;
    /* 0x088 */ f32 unk_0x88;
    /* 0x08C */ f32 unk_0x8C;
    u8 pad_0x90[0x230 - 0x90];
    /* 0x230 */ s32 unk_0x230;
} UnkStruct_80357B14;

extern const f32 lbl_80542834; /* -12.0f */
extern const f32 lbl_80542838; /* 12.0f */
extern const f32 lbl_8054283C; /* 16.0f */

/* Sets both hitboxes and snaps the position to the 16-unit tile grid. */
void fn_80357B14(UnkStruct_80357B14* self) {
    self->unk_0x80 = lbl_80542834;
    self->unk_0x84 = lbl_80542834;
    self->unk_0x88 = lbl_80542838;
    self->unk_0x8C = lbl_80542838;
    self->unk_0x60 = lbl_80542834;
    self->unk_0x64 = lbl_80542834;
    self->unk_0x68 = lbl_80542838;
    self->unk_0x6C = lbl_80542838;
    self->mPosX = lbl_8054283C * ((s32)self->mPosX / 16);
    self->mPosY = lbl_8054283C * ((s32)self->mPosY / 16);
    self->unk_0x230 = 0;
}
