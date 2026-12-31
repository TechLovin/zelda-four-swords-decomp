// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x248];
    /* 0x248 */ s32 unk_0x248;
} UnkActor;

void fn_80221250(UnkActor* self);
void fn_801CE4E8(UnkActor* self);

void fn_80221BE4(UnkActor* self) {
    if (self->unk_0x248 == 2) {
        fn_80221250(self);
    } else {
        fn_801CE4E8(self);
    }
}
