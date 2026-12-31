// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x248];
    /* 0x248 */ s32 unk_0x248; // state, set by fn_801C3B7C
} UnkActor;

extern void fn_801C3B7C(void* arg0, u32 arg1);

void fn_801C26FC(UnkActor* self) {
    if (self->unk_0x248 != 0xE) {
        fn_801C3B7C(self, 0xE);
    }
}
