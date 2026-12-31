// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_8035EAA4 {
    /* 0x000 */ u8 unk_0x0[0x230];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234; /* timer */
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C; /* id of another actor */
} UnkActor_8035EAA4;

void fn_801F0E34(void* actor, u32 soundId, s32 arg2);
void* fn_801F856C(void);
void* fn_801F666C(void* manager, s32 id);
