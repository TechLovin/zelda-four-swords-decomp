/* Functions from 0x801B2138 to 0x801B22F4, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkActor_801B2138 {
    /* 0x000 */ u8 unk_0x000[0x98];
    /* 0x098 */ s32 mDirection;
    /* 0x09C */ u8 unk_0x09C[0x234 - 0x9C];
    /* 0x234 */ s32 mAnimTimer;
    /* 0x238 */ u8 unk_0x238[0x240 - 0x238];
    /* 0x240 */ s32 mAnimStep;
    /* 0x244 */ u8 unk_0x244[0x24C - 0x244];
    /* 0x24C */ s32 mAnimFrame;
    /* 0x250 */ s32 mAnim;
    /* 0x254 */ s32 mPrevAnim;
    /* 0x258 */ u8 unk_0x258;
    /* 0x259 */ u8 unk_0x259;
} UnkActor_801B2138;

extern s32 lbl_804A35A0[3];
