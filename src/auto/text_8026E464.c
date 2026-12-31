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
    /* 0x08 */ u8 unk_0x8[0x30 - 0x8];
    /* 0x30 */ u8 unk_0x30[8];
    /* 0x38 */ u8 unk_0x38[8];
    /* 0x40 */ u8 unk_0x40[8]; // previous value of unk_0x48
    /* 0x48 */ u8 unk_0x48[8];
    /* 0x50 */ u8 unk_0x50[0xAC - 0x50];
    /* 0xAC */ s32 unk_0xAC;
    /* 0xB0 */ u8 unk_0xB0[0xB4 - 0xB0];
    /* 0xB4 */ u8 unk_0xB4;
    /* 0xB5 */ u8 unk_0xB5; // previous value of unk_0xB4
    /* 0xB6 */ u8 unk_0xB6;
    /* 0xB7 */ u8 unk_0xB7;
    /* 0xB8 */ u8 unk_0xB8;
    /* 0xB9 */ u8 unk_0xB9;
    /* 0xBA */ u8 unk_0xBA;
} Unk_8026E464;

void fn_8026E464(Unk_8026E464* self) {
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
