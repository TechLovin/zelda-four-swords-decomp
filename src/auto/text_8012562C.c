/* Functions from 0x8012562C to 0x80125668, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkActor {
    /* 0x000 */ u8 pad_0x0[0x90];
    /* 0x090 */ u32 unk_0x90;
    /* 0x094 */ u8 pad_0x94[0x2A8];
    /* 0x33C */ s32 unk_0x33C;
    /* 0x340 */ u8 pad_0x340[0x1C];
    /* 0x35C */ s32 unk_0x35C;
    /* 0x360 */ u8 pad_0x360[0x6C];
    /* 0x3CC */ s32 unk_0x3CC;
} UnkActor;

void fn_8012562C(UnkActor* self) {
    self->unk_0x35C = self->unk_0x90 & 0xFF;
    self->unk_0x3CC = (self->unk_0x90 >> 22) & 0x1F;
}

BOOL fn_80125648(UnkActor* self) {
    switch (self->unk_0x33C) {
        case 11:
            return TRUE;
        default:
            return FALSE;
    }
}

