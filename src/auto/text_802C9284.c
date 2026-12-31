/* Functions from 0x802C9284 to 0x802C92D0, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x90];
    /* 0x090 */ u32 unk_0x90; // packed parameters
    /* 0x094 */ u8 unk_0x94[0x234 - 0x94];
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
} UnkActor;

void fn_802C9284(UnkActor* self) {
    self->unk_0x234 = self->unk_0x90 & 0x3FF;
    self->unk_0x238 = (self->unk_0x90 >> 16) & 0xF;
    self->unk_0x23C = (self->unk_0x90 >> 20) & 7;
    self->unk_0x240 = (self->unk_0x90 >> 23) & 7;
    self->unk_0x244 = (self->unk_0x90 >> 12) & 0xF;
    self->unk_0x248 = (self->unk_0x90 >> 10) & 3;
}
