// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct {
    /* 0x000 */ u8 unk_0x0[0x458];
    /* 0x458 */ u8 unk_0x458;
    /* 0x459 */ u8 unk_0x459[0xB28 - 0x459];
    /* 0xB28 */ s32 unk_0xB28;
    /* 0xB2C */ u8 unk_0xB2C[0xB84 - 0xB2C];
    /* 0xB84 */ u8 unk_0xB84;
    /* 0xB88 */ s32 unk_0xB88;
    /* 0xB8C */ s32 unk_0xB8C;
} UnkStruct_8025A04C;

s32 fn_80241794(UnkStruct_8025A04C* self);

void fn_8025A04C(UnkStruct_8025A04C* self) {
    self->unk_0x458 = 0;
    if (fn_80241794(self) <= 0) {
        self->unk_0xB84 = 0;
    } else {
        self->unk_0xB84 = 1;
    }
    self->unk_0xB88 = 0;
    self->unk_0xB28 = -1;
    self->unk_0xB8C = 0;
}
