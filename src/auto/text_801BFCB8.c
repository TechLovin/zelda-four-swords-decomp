// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x248];
    /* 0x248 */ s32 mState;
    /* 0x24C */ u8 unk_0x24C[0x54];
    /* 0x2A0 */ f32 unk_0x2A0;
} UnkActor;

extern const f32 lbl_8053ED30; // 1.0f
extern const f32 lbl_8053ED3C; // 1.5f

void fn_801CE4BC(UnkActor* self);

void fn_801BFCB8(UnkActor* self) {
    f32 speed = lbl_8053ED30;

    switch (self->mState) {
        case 1:
        case 3:
        case 4:
            speed = lbl_8053ED3C;
            break;
    }
    self->unk_0x2A0 = speed;
    fn_801CE4BC(self);
}
