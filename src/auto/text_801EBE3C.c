// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct AnimPlayer {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ s32 index;
    /* 0x0C */ u8 unk_0x0C[0x18];
} AnimPlayer;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x98];
    /* 0x098 */ s32 unk_0x98;
    /* 0x09C */ u8 unk_0x9C[0x1D4];
    /* 0x270 */ AnimPlayer mAnim;
} UnkActor;

s32 fn_801D2264(AnimPlayer* anim, s32 index, s32 mode);
void fn_801CE4BC(UnkActor* self);

void fn_801EBE3C(UnkActor* self) {
    fn_801D2264(&self->mAnim, self->unk_0x98, 2);
    fn_801CE4BC(self);
}
