// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct JAISound JAISound;

typedef struct UnkStruct_80458F9C {
    /* 0x00 */ u8 pad_0x0[0x58];
    /* 0x58 */ s32 unk_0x58;
    /* 0x5C */ s32 unk_0x5C;
    /* 0x60 */ s32 unk_0x60;
    /* 0x64 */ s32 unk_0x64;
    /* 0x68 */ u8 unk_0x68;
    /* 0x69 */ u8 pad_0x69[0x80 - 0x69];
    /* 0x80 */ JAISound* mSound;
} UnkStruct_80458F9C;

void fn_800256C8(JAISound* self, u32 fadeCount); /* JAISound::stop */

void fn_80458F9C(UnkStruct_80458F9C* self, u32 fadeCount) {
    if (self->mSound != NULL) {
        fn_800256C8(self->mSound, fadeCount);
    }
    self->unk_0x68 = 0;
    self->unk_0x64 = -1;
    self->unk_0x58 = 0;
    self->unk_0x5C = 0;
    self->unk_0x60 = 0;
}
