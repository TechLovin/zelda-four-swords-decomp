// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    u8 unk_0x0[0x11C];
    u8 unk_0x11C;
    u8 unk_0x11D[0x113];
    s32 unk_0x230;
    s32 unk_0x234;
    s32 unk_0x238;
} UnkActor;

extern const u32 lbl_80541250[2];

void fn_801F0D20(UnkActor* self, u32 soundId);

void fn_802E7698(UnkActor* self) {
    if (self->unk_0x238 == 0) {
        if (self->unk_0x230 == 0) {
            fn_801F0D20(self, lbl_80541250[self->unk_0x234]);
        }
        self->unk_0x11C = 0;
    } else {
        self->unk_0x238--;
    }
}
