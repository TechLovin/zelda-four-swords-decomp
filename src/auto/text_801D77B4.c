/* Functions from 0x801D77B4 to 0x801D789C, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_801D77B4 {
    /* 0x00 */ s32 unk_0x00;
    /* 0x04 */ s32 unk_0x04;
    /* 0x08 */ s32 unk_0x08;
    /* 0x0C */ s32 unk_0x0C;
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ s32 unk_0x14;
    /* 0x18 */ s32 unk_0x18;
    /* 0x1C */ s32 unk_0x1C;
    /* 0x20 */ s32 unk_0x20;
    /* 0x24 */ s32 unk_0x24;
    /* 0x28 */ s32 unk_0x28;
    /* 0x2C */ s32 unk_0x2C;
    /* 0x30 */ s32 unk_0x30;
    /* 0x34 */ s32 unk_0x34;
    /* 0x38 */ s32 unk_0x38;
    /* 0x3C */ s32 unk_0x3C;
    /* 0x40 */ s32 unk_0x40;
    /* 0x44 */ s32 unk_0x44;
    /* 0x48 */ f32 unk_0x48;
    /* 0x4C */ f32 unk_0x4C;
    /* 0x50 */ f32 unk_0x50;
    /* 0x54 */ s16 unk_0x54;
    /* 0x56 */ s16 unk_0x56;
    /* 0x58 */ u8 unk_0x58;
    /* 0x5C */ f32 unk_0x5C;
    /* 0x60 */ f32 unk_0x60;
    /* 0x64 */ s32 unk_0x64;
} UnkStruct_801D77B4;

typedef struct UnkStruct_801D7830 {
    /* 0x00 */ s32 unk_0x00;
    /* 0x04 */ u8 unk_0x04;
    /* 0x05 */ u8 unk_0x05;
    /* 0x08 */ f32 mVelocityX;
    /* 0x0C */ f32 mVelocityY;
    /* 0x10 */ f32 mVelocityZ;
} UnkStruct_801D7830;

extern const f32 lbl_8053F150; /* 0.0f */
extern const f32 lbl_8053F190; /* 0.97f */
extern const f32 lbl_8053F194; /* -0.2f */
extern const f32 lbl_8053F198; /* -4.0f */

void fn_801D77B4(UnkStruct_801D77B4* self) {
    self->unk_0x00 = -1;
    self->unk_0x04 = -1;
    self->unk_0x08 = -1;
    self->unk_0x0C = -1;
    self->unk_0x10 = -1;
    self->unk_0x14 = -1;
    self->unk_0x18 = -1;
    self->unk_0x1C = -1;
    self->unk_0x20 = -1;
    self->unk_0x24 = -1;
    self->unk_0x28 = -1;
    self->unk_0x2C = -1;
    self->unk_0x30 = -1;
    self->unk_0x34 = -1;
    self->unk_0x38 = -1;
    self->unk_0x3C = -1;
    self->unk_0x40 = 0;
    self->unk_0x44 = 0;
    self->unk_0x48 = lbl_8053F150;
    self->unk_0x4C = lbl_8053F150;
    self->unk_0x50 = lbl_8053F150;
    self->unk_0x54 = 0;
    self->unk_0x56 = 0;
    self->unk_0x58 = 0;
    self->unk_0x5C = lbl_8053F150;
    self->unk_0x60 = lbl_8053F150;
    self->unk_0x64 = 0;
}

void fn_801D7830(UnkStruct_801D7830* self) {
    self->mVelocityX *= lbl_8053F190;
    self->mVelocityY *= lbl_8053F190;
    self->mVelocityZ += lbl_8053F194;
    if (self->mVelocityZ < lbl_8053F198) {
        self->mVelocityZ = lbl_8053F198;
    }
}

void fn_801D7874(UnkStruct_801D7830* self) {
    self->unk_0x00 = -1;
    self->unk_0x04 = 0;
    self->unk_0x05 = 0;
    self->mVelocityX = lbl_8053F150;
    self->mVelocityY = lbl_8053F150;
    self->mVelocityZ = lbl_8053F150;
}

