// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Actor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 unk_0x004;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ f32 pos[3];
    /* 0x018 */ u8 unk_0x018[0x248 - 0x18];
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ u8 unk_0x24C[0x254 - 0x24C];
    /* 0x254 */ f32 unk_0x254;
    /* 0x258 */ u8 unk_0x258[0x564 - 0x258];
    /* 0x564 */ s32 unk_0x564;
} Actor;

typedef struct UnkStruct_802188B0 {
    /* 0x0 */ Actor* mActor;
    /* 0x4 */ u16 mTimer;
} UnkStruct_802188B0;

typedef struct UnkStruct_804C7E70 {
    /* 0x0 */ u16 unk_0x0;
} UnkStruct_804C7E70;

extern const f32 lbl_8053EDF0; /* 1.0f */
extern const f32 lbl_8053FC48; /* 0.0f */
extern const f32 lbl_8053FC4C;
extern const f32 lbl_8053FC50;

UnkStruct_804C7E70* fn_801C0D70(void); /* returns the lbl_804C7E70 singleton */
u8 fn_801C5348(Actor* actor, f32 speed);
s32 fn_801CD664(s32 max); /* random integer in [0, max) */
void* fn_801F856C(void);  /* actor manager */
s32 fn_801F9484(void* manager, s32 type, s32 arg2, f32* pos, s32 params, s32 arg5, s32 arg6);

