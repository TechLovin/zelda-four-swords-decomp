// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x60];
    /* 0x060 */ f32 unk_0x60;
    /* 0x064 */ f32 unk_0x64;
    /* 0x068 */ f32 unk_0x68;
    /* 0x06C */ f32 unk_0x6C;
    /* 0x070 */ u8 unk_0x70[0x54];
    /* 0x0C4 */ u8 unk_0xC4;
    /* 0x0C5 */ u8 unk_0xC5[0x183];
    /* 0x248 */ s32 unk_0x248; /* state, set by fn_80205E0C */
} UnkActor;

extern const f32 lbl_8053F8AC;

s32 fn_801F285C(UnkActor* self, f32* outPos, s32* arg2, s32 arg3, s32 player);
u8 fn_801F37AC(UnkActor* self, s32 damage, f32* pos, s32 arg3, s32 type, s32 attacker);
void fn_80205E0C(UnkActor* self, s32 state);
s32 fn_8023B6CC(s32 player);
f32* fn_8023E724(s32 player); /* the player's position */
