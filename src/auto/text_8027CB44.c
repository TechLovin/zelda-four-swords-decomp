// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x0000 */ u8 pad_0x0[0x3FA];
    /* 0x03FA */ u8 unk_0x3FA;
    /* 0x03FB */ u8 unk_0x3FB;
} UnkActor;

BOOL fn_80251AEC(UnkActor* self, s32 arg1);
void fn_802685D4(UnkActor* self);

void fn_8027CB44(UnkActor* self) {
    if (self->unk_0x3FA < 15) {
        self->unk_0x3FA++;
    } else {
        fn_80251AEC(self, 0);
    }
    self->unk_0x3FB = 2;
    fn_802685D4(self);
}
