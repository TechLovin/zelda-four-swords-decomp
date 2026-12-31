// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x0000 */ u8 pad_0x0[0x3FC];
    /* 0x03FC */ u8 unk_0x3FC;
    /* 0x03FD */ u8 unk_0x3FD;
} UnkActor;

BOOL fn_80251AEC(UnkActor* self, s32 arg1);
void fn_80268B3C(UnkActor* self);

void fn_8027761C(UnkActor* self) {
    if (self->unk_0x3FC >= 24) {
        self->unk_0x3FD = 3;
        fn_80251AEC(self, 15);
    } else {
        self->unk_0x3FD = (self->unk_0x3FC >> 1) % 3;
    }
    self->unk_0x3FC++;
    fn_80268B3C(self);
}
