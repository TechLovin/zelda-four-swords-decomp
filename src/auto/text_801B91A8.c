// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x44];
    /* 0x044 */ f32 unk_0x44;
    /* 0x048 */ u8 unk_0x048[0x98 - 0x48];
    /* 0x098 */ s32 unk_0x98; /* direction index */
    /* 0x09C */ u8 unk_0x09C[0x230 - 0x9C];
    /* 0x230 */ u32 unk_0x230; /* flags */
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 mState;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250; /* timer */
    /* 0x254 */ f32 unk_0x254;
    /* 0x258 */ f32 unk_0x258;
} UnkActor;

extern const f32 lbl_8053EB20; /* 0.0f */
extern const f32 lbl_8053EB38;
extern const f32 lbl_8053EB50; /* 2.0f */
extern const f32 lbl_8053EB5C;
extern const f32 lbl_8053EB60;
extern const f32 lbl_8053EB64;

s32 fn_801CD354(s32 index);
s32 fn_801CD664(s32 max); /* random integer in [0, max) */
s32 fn_801CF6B8(UnkActor* self);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
