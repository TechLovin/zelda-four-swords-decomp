// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ f32 mPosX;
    /* 0x010 */ f32 mPosY;
    /* 0x014 */ f32 mPosZ;
    /* 0x018 */ u8 unk_0x018[0x248 - 0x18];
    /* 0x248 */ s32 unk_0x248; // state, set by fn_8021DFAC
} UnkActor;

extern const f32 lbl_8053FD64; /* 350.0f */

void fn_801CE120(UnkActor* self);

void fn_8021D9D4(UnkActor* self) {
    fn_801CE120(self);
    if (self->unk_0x248 == 9 && self->mPosZ > 350.0f) {
        self->mPosZ = 350.0f;
    }
}
