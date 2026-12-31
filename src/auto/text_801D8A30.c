// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkAnim_801DA7C0 {
    /* 0x00 */ s32 pattern;
    /* 0x04 */ s32 frame;
    /* 0x08 */ s32 timer;
    /* 0x0C */ s32 step;
    /* 0x10 */ s32 mode;
    /* 0x14 */ s32 flags;
} UnkAnim_801DA7C0;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x2A8];
    /* 0x2A8 */ UnkAnim_801DA7C0 mAnim;
} UnkActor;

void fn_801DA7C0(UnkAnim_801DA7C0* self);
s32 fn_801DA96C(UnkAnim_801DA7C0* self);
void fn_801DE12C(UnkActor* self);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);

void fn_801D8A30(UnkActor* self) {
    u8 playSound = FALSE;
    s32 prevFrame = fn_801DA96C(&self->mAnim);

    fn_801DA7C0(&self->mAnim);
    switch (self->mAnim.pattern) {
        case 8:
            if (prevFrame != 0x1E && fn_801DA96C(&self->mAnim) == 0x1E) {
                playSound = TRUE;
            }
            break;
        case 14:
            if (prevFrame != 0x2C && fn_801DA96C(&self->mAnim) == 0x2C) {
                playSound = TRUE;
            }
            break;
        case 15:
            if (prevFrame != 0x2F && fn_801DA96C(&self->mAnim) == 0x2F) {
                playSound = TRUE;
            }
            break;
    }
    if (playSound) {
        fn_801F0E34(self, 0x40058, 0);
    }
    fn_801DE12C(self);
}
