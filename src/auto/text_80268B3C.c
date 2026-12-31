// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x00 */ u8 pad_0x0[0x10];
    /* 0x10 */ f32 unk_0x10;
} UnkActor;

extern f32 lbl_80540228; // 0.0f

s32 fn_802486A0(UnkActor* self);
u8 fn_80240808(UnkActor* self); // has a leader
void fn_802685D4(UnkActor* self);
