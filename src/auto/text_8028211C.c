// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x3B4];
    /* 0x3B4 */ s32 unk_0x3B4;
    /* 0x3B8 */ u8 unk_0x3B8[0xCE8 - 0x3B8];
    /* 0xCE8 */ u8 unk_0xCE8;
    /* 0xCE9 */ u8 unk_0xCE9;
    /* 0xCEA */ u8 unk_0xCEA;
    /* 0xCEB */ u8 unk_0xCEB[0xCF4 - 0xCEB];
    /* 0xCF4 */ s32 unk_0xCF4;
} UnkActor;

void fn_8024BAEC(UnkActor* self);

void fn_8028211C(UnkActor* self) {
    if (self->unk_0xCE8 == 1 && (self->unk_0xCF4 == 0x13 || self->unk_0xCF4 == 0x16)) {
        self->unk_0xCE8 = 0;
    }
    self->unk_0xCEA = 0;
    if (self->unk_0x3B4 < 8) {
        fn_8024BAEC(self);
    }
}
