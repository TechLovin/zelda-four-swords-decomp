// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x90];
    /* 0x090 */ u32 unk_0x90; // packed parameters
    /* 0x094 */ u8 unk_0x94[0x230 - 0x94];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ u8 unk_0x250;
} UnkActor;

void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);

void fn_80353B98(UnkActor* self) {
    self->unk_0x23C = 0;
    self->unk_0x234 = 9;
    self->unk_0x238 = 300;
    self->unk_0x248 = self->unk_0x90 & 3;
    self->unk_0x240 = 60;
    self->unk_0x244 = 0;
    self->unk_0x24C = (self->unk_0x90 >> 4) & 0xF;
    self->unk_0x250 = ((self->unk_0x90 >> 8) & 3) != 0;
    if (!self->unk_0x250) {
        fn_801F0E34(self, 0x50050, 0);
    } else {
        fn_801F0E34(self, 0x50055, 0);
    }
    self->unk_0x230 = 0;
}
