/* Functions from 0x80267018 to 0x802670CC, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x3B4];
    /* 0x3B4 */ s32 mLayer;
    /* 0x3B8 */ u8 unk_0x3B8[0xC];
    /* 0x3C4 */ u16 unk_0x3C4;
    /* 0x3C6 */ u8 unk_0x3C6[0x16];
    /* 0x3DC */ s32 unk_0x3DC;
    /* 0x3E0 */ u8 unk_0x3E0[0x19];
    /* 0x3F9 */ u8 unk_0x3F9;
} UnkActor;

void fn_80267018(UnkActor* self) {
    if (self->mLayer < 8) {
        if (self->unk_0x3DC == 0) {
            self->unk_0x3C4 = 0x375;
        } else if (self->unk_0x3DC == 1) {
            self->unk_0x3C4 = 0x37D;
        } else if (self->unk_0x3DC == 2) {
            self->unk_0x3C4 = 0x385;
        } else {
            self->unk_0x3C4 = 0x38D;
        }
    } else {
        if (self->unk_0x3DC == 0) {
            self->unk_0x3C4 = 0x395;
        } else if (self->unk_0x3DC == 1) {
            self->unk_0x3C4 = 0x39D;
        } else if (self->unk_0x3DC == 2) {
            self->unk_0x3C4 = 0x3A5;
        } else {
            self->unk_0x3C4 = 0x3AD;
        }
    }
    self->unk_0x3C4 += self->unk_0x3F9;
}
