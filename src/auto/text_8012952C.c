// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_8012952C {
    /* 0x000 */ u8 unk_0x000[0x230];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C; /* id of the actor spawned by fn_80129200, -1 if none */
} UnkActor_8012952C;

s32 fn_80129200(UnkActor_8012952C* self);

void fn_8012952C(UnkActor_8012952C* self, s32 state) {
    switch (state) {
        case 0:
            break;
        case 1:
            self->unk_0x23C = -1;
            self->unk_0x238 = 0;
            break;
        case 2:
            fn_80129200(self);
            break;
    }
    self->mState = state;
}
