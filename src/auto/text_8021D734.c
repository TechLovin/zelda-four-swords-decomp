// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x248];
    /* 0x248 */ s32 unk_0x248; // state, set by fn_8021DFAC
} UnkActor;

extern void fn_8021DFAC(void* arg0, u32 arg1);

void fn_8021D734(UnkActor* self) {
    if (self->unk_0x248 != 8) {
        fn_8021DFAC(self, 8);
    }
}
