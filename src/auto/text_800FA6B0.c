// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x278];
    /* 0x278 */ u8 mAnimFrame;
    /* 0x279 */ u8 mAnimIndex;
    /* 0x27A */ u8 mAnimTimer;
    /* 0x27C */ s32 mAnim;
    /* 0x280 */ s32 mPrevAnim;
} UnkActor;

/* frames of each animation (0xFF ends it) and how long each one is shown */
extern u8 lbl_8049C61C[12];
extern u8 lbl_8049C628[12];
extern u8 lbl_80539E80[8];
extern u8 lbl_80539E88[8];
extern u8 lbl_80539E90[4];
extern u8 lbl_80539E94[4];
extern u8 lbl_80539E98[8];
extern u8 lbl_80539EA0[8];

void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
