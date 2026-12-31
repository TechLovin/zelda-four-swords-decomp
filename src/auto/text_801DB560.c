// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkAnim {
    /* 0x00 */ s16** unk_0x0;
    /* 0x04 */ s32 unk_0x4;
    /* 0x08 */ s32 unk_0x8;
    /* 0x0C */ s32 unk_0xC;
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ s32 unk_0x14;
    /* 0x18 */ s32 unk_0x18;
    /* 0x1C */ s32 unk_0x1C;
    /* 0x20 */ u8 unk_0x20;
} UnkAnim;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x270];
    /* 0x270 */ UnkAnim mAnim;
} UnkActor;

void fn_801CE4BC(UnkActor* self);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);

void fn_801DB560(UnkActor* self) {
    s32 prev = self->mAnim.unk_0x10;

    fn_801CE4BC(self);
    if (prev == 8 && self->mAnim.unk_0x10 == 7) {
        fn_801F0E34(self, 0x4005B, 0);
    }
}
