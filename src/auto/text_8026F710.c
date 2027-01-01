// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Player_8026E464 {
    /* 0x0000 */ u8 unk_0x0[0xEF0];
    /* 0x0EF0 */ s32 unk_0xEF0[80];
} Player_8026E464;

typedef struct Unk_8026E464 {
    /* 0x00 */ u8 unk_0x0[0x4];
    /* 0x04 */ Player_8026E464* mPlayer;
    /* 0x08 */ u8 unk_0x8[0x14 - 0x8];
    /* 0x14 */ f32 unk_0x14;
    /* 0x18 */ f32 unk_0x18;
    /* 0x1C */ s32 unk_0x1C;
    /* 0x20 */ u8 unk_0x20[8];
    /* 0x28 */ u8 unk_0x28[8];
    /* 0x30 */ u8 unk_0x30[8];
    /* 0x38 */ u8 unk_0x38[8];
    /* 0x40 */ u8 unk_0x40[8]; // previous value of unk_0x48
    /* 0x48 */ u8 unk_0x48[8];
    /* 0x50 */ u8 unk_0x50[8];
    /* 0x58 */ u8 unk_0x58[8];
    /* 0x60 */ u8 unk_0x60[8];
    /* 0x68 */ u8 unk_0x68[8];
    /* 0x70 */ u8 unk_0x70[8];
    /* 0x78 */ u8 unk_0x78[8];
    /* 0x80 */ u8 unk_0x80[8];
    /* 0x88 */ u8 unk_0x88[8];
    /* 0x90 */ u8 unk_0x90[8];
    /* 0x98 */ u8 unk_0x98;
    /* 0x99 */ u8 unk_0x99;
    /* 0x9A */ u8 unk_0x9A;
    /* 0x9B */ u8 unk_0x9B[0xA0 - 0x9B];
    /* 0xA0 */ s32 unk_0xA0;
    /* 0xA4 */ s32 unk_0xA4;
    /* 0xA8 */ s32 unk_0xA8;
    /* 0xAC */ s32 unk_0xAC;
    /* 0xB0 */ s32 unk_0xB0;
    /* 0xB4 */ u8 unk_0xB4;
    /* 0xB5 */ u8 unk_0xB5; // previous value of unk_0xB4
    /* 0xB6 */ u8 unk_0xB6;
    /* 0xB7 */ u8 unk_0xB7;
    /* 0xB8 */ u8 unk_0xB8;
    /* 0xB9 */ u8 unk_0xB9;
    /* 0xBA */ u8 unk_0xBA;
    /* 0xBC */ s32 unk_0xBC;
} Unk_8026E464;

extern const f32 lbl_80540228; /* 0.0f */

static inline void Unk_8026E464_clear(Unk_8026E464* self) {
    u32 i;

    for (i = 0; i < 8; i++) {
        self->unk_0x20[i] = 0;
        self->unk_0x28[i] = 0;
        self->unk_0x38[i] = 0;
        self->unk_0x50[i] = 0;
        self->unk_0x58[i] = 0;
        self->unk_0x60[i] = 0;
        self->unk_0x68[i] = 0;
        self->unk_0x70[i] = 0;
        self->unk_0x78[i] = 0;
        self->unk_0x80[i] = 0;
        self->unk_0x88[i] = 0;
    }
    self->unk_0x98 = 0;
    self->unk_0x99 = 0;
    self->unk_0xA0 = 0;
    self->unk_0xA4 = 0;
    self->unk_0xA8 = 0;
    self->unk_0xBC = 0;
    self->unk_0xB0 = 0;
    self->unk_0xAC = 0;
    self->unk_0x14 = lbl_80540228;
    self->unk_0x18 = lbl_80540228;
}

/* same as fn_8026E464 */
static inline void Unk_8026E464_update(Unk_8026E464* self) {
    u32 i;

    for (i = 0; i < 8; i++) {
        self->unk_0x40[i] = self->unk_0x48[i];
        self->unk_0x48[i] = 0;
        self->unk_0x30[i] = 0;
    }
    for (i = 0; i < 80; i++) {
        self->mPlayer->unk_0xEF0[i] = -1;
    }
    self->unk_0xB5 = self->unk_0xB4;
    self->unk_0xB4 = 0;
    self->unk_0xB6 = 0;
    self->unk_0xB7 = 0;
    self->unk_0xB8 = 0;
    self->unk_0xB9 = 0;
    self->unk_0xBA = 0;
    self->unk_0xAC = 0;
}

void fn_8026F710(Unk_8026E464* self) {
    u32 i;

    for (i = 0; i < 8; i++) {
        self->unk_0x48[i] = 0;
        self->unk_0x30[i] = 0;
    }
    self->unk_0xB4 = 0;
    self->unk_0xB6 = 0;
    Unk_8026E464_update(self);
    self->unk_0x9A = 0;
    self->unk_0x1C = 0;
    for (i = 0; i < 8; i++) {
        self->unk_0x20[i] = 0;
        self->unk_0x28[i] = 0;
        self->unk_0x38[i] = 0;
        self->unk_0x50[i] = 0;
        self->unk_0x58[i] = 0;
        self->unk_0x60[i] = 0;
        self->unk_0x68[i] = 0;
        self->unk_0x70[i] = 0;
        self->unk_0x78[i] = 0;
        self->unk_0x80[i] = 0;
        self->unk_0x88[i] = 0;
    }
    self->unk_0x98 = 0;
    self->unk_0x99 = 0;
    self->unk_0xA0 = 0;
    self->unk_0xA4 = 0;
    self->unk_0xA8 = 0;
    self->unk_0xBC = 0;
    self->unk_0xB0 = 0;
    self->unk_0xAC = 0;
    self->unk_0x14 = lbl_80540228;
    self->unk_0x18 = lbl_80540228;
}
