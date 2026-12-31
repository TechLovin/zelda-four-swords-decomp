// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x3C4];
    /* 0x3C4 */ u16 unk_0x3C4;
    /* 0x3C6 */ u8 unk_0x3C6[0x16];
    /* 0x3DC */ s32 unk_0x3DC;
    /* 0x3E0 */ u8 unk_0x3E0[0x19];
    /* 0x3F9 */ u8 unk_0x3F9;
} UnkActor;

s32 fn_80240888(UnkActor* self);
s32 fn_802486A0(UnkActor* self);
s32 fn_80248778(UnkActor* self);

void fn_802670CC(UnkActor* self) {
    if (fn_802486A0(self) == 4 && fn_80240888(self) != fn_80248778(self)) {
        if (self->unk_0x3DC == 0) {
            self->unk_0x3C4 = 0x1BF;
        } else if (self->unk_0x3DC == 1) {
            self->unk_0x3C4 = 0x1C1;
        } else if (self->unk_0x3DC == 2) {
            self->unk_0x3C4 = 0x1C3;
        } else {
            self->unk_0x3C4 = 0x1C3;
        }
    } else {
        if (self->unk_0x3DC == 0) {
            self->unk_0x3C4 = 0x20C;
        } else if (self->unk_0x3DC == 1) {
            self->unk_0x3C4 = 0x214;
        } else if (self->unk_0x3DC == 2) {
            self->unk_0x3C4 = 0x21C;
        } else {
            self->unk_0x3C4 = 0x224;
        }
        self->unk_0x3C4 += self->unk_0x3F9;
    }
}
