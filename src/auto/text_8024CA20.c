// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xD3C - 0x8];
    /* 0xD3C */ s32 unk_0xD3C;
    /* 0xD40 */ s32 unk_0xD40;
    /* 0xD44 */ s32 unk_0xD44;
    /* 0xD48 */ u8 unk_0xD48[0xD4C - 0xD48];
    /* 0xD4C */ u8 unk_0xD4C;
    /* 0xD4D */ u8 unk_0xD4D;
    /* 0xD4E */ u8 unk_0xD4E;
    /* 0xD50 */ s32 unk_0xD50;
} UnkActor;

u8 fn_8022C1D8(s32 index);

void fn_8024CA20(UnkActor* self) {
    if (self->unk_0xD50 > 0) {
        self->unk_0xD50--;
    }
    if (self->unk_0xD4D == 0) {
        if (self->unk_0xD3C < 0) {
            self->unk_0xD44 = -1;
            self->unk_0xD4C = 0;
        } else if (self->unk_0xD44 < 0 && (self->unk_0xD4E == 0 || fn_8022C1D8(self->mLayer))) {
            self->unk_0xD44 = self->unk_0xD3C;
        }
    }
    self->unk_0xD40 = self->unk_0xD3C;
    self->unk_0xD3C = -1;
}
