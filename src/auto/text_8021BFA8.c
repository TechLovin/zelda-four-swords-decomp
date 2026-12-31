/* Functions from 0x8021BFA8 to 0x8021C090, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkAnim_8021BFA8 {
    /* 0x0 */ s32 mFrame;
    /* 0x4 */ s32 mIndex; // index in the frame table
    /* 0x8 */ s32 mTimer;
} UnkAnim_8021BFA8;

extern const u8 lbl_8053FCE0[4]; // frames, looping
extern const u8 lbl_8053FCE4[5]; // frames, stopping at the last one
extern const u8 lbl_8053FCEC[5]; // durations of the lbl_8053FCE4 frames

