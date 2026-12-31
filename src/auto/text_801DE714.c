// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x248];
    /* 0x248 */ s32 unk_0x248;
} UnkActor;

void fn_801CE694(UnkActor* self);

void fn_801DE714(UnkActor* self) {
    if (self->unk_0x248 == 0xA) {
        fn_801CE694(self);
    }
}
