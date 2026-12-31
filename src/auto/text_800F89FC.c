// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x234];
    /* 0x234 */ s32 unk_0x234;
} UnkActor;

void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);

void fn_800F89FC(UnkActor* self) {
    self->unk_0x234 = 2;
    fn_801F0E34(self, 0x50084, 0);
}
#pragma exceptions reset
