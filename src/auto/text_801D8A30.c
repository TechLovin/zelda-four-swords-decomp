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

