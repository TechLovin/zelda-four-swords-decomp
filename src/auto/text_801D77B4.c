/* Functions from 0x801D77B4 to 0x801D789C, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_801D77B4 {
    /* 0x00 */ s32 unk_0x00[16];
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

static inline void resetIds(UnkStruct_801D77B4* self, s32 id) {
    self->unk_0x00[0] = id;
    self->unk_0x00[1] = id;
    self->unk_0x00[2] = id;
    self->unk_0x00[3] = id;
    self->unk_0x00[4] = id;
    self->unk_0x00[5] = id;
    self->unk_0x00[6] = id;
    self->unk_0x00[7] = id;
    self->unk_0x00[8] = id;
    self->unk_0x00[9] = id;
    self->unk_0x00[10] = id;
    self->unk_0x00[11] = id;
    self->unk_0x00[12] = id;
    self->unk_0x00[13] = id;
    self->unk_0x00[14] = id;
    self->unk_0x00[15] = id;
}

UnkStruct_801D77B4* fn_801D77B4(UnkStruct_801D77B4* self) {
    self->unk_0x00[0] = -1;
    self->unk_0x00[1] = -1;
    self->unk_0x00[2] = -1;
    self->unk_0x00[3] = -1;
    self->unk_0x00[4] = -1;
    self->unk_0x00[5] = -1;
    self->unk_0x00[6] = -1;
    self->unk_0x00[7] = -1;
    self->unk_0x00[8] = -1;
    self->unk_0x00[9] = -1;
    self->unk_0x00[10] = -1;
    self->unk_0x00[11] = -1;
    self->unk_0x00[12] = -1;
    self->unk_0x00[13] = -1;
    self->unk_0x00[14] = -1;
    self->unk_0x00[15] = -1;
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
    return self;
}

void fn_801D7830(UnkStruct_801D7830* self) {
    self->mVelocityX *= 0.97f;
    self->mVelocityY *= 0.97f;
    self->mVelocityZ += -0.2f;
    if (self->mVelocityZ < -4.0f) {
        self->mVelocityZ = -4.0f;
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

